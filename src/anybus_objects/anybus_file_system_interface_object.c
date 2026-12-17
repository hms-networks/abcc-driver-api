/*******************************************************************************
** Copyright 2019-present HMS Industrial Networks AB.
** Licensed under the MIT License.
********************************************************************************
** File Description:
** Source file for the Anybus File System Interface object.
********************************************************************************
*/

#include "../abcc_api_config.h"

#if ANB_FSI_OBJ_ENABLE

#include "abcc.h"
#include "abp_fsi.h"
#include "anybus_file_system_interface_object.h"

/*******************************************************************************
** Private constants.
********************************************************************************
*/

/*******************************************************************************
** Private typedefs
********************************************************************************
*/

/*------------------------------------------------------------------------------
** Bookkeeping data for the FSI object.
**------------------------------------------------------------------------------
*/
typedef struct
{
   BOOL                      fInUse;
   UINT8                     bSrcId;
   ANB_FSI_CompletionCbfType pnCallback;

   union
   {
      struct
      {
         UINT32*  plFileSize;
      }
      sFClose;

      struct
      {
         UINT8*   pbDest;
         UINT16*  piActualSize;
      }
      sFRead;

      struct
      {
         UINT16*  piActualSize;
      }
      sFWrite;

      struct
      {
         ANB_FSI_DirEntryType*   psDirEntry;
      }
      sDRead;
   } uArgs;
}
anb_fsi_TransactionEntryType;

#if ANB_FSI_WRITE_FILE_ENABLED
/*------------------------------------------------------------------------------
** States of the complete file write, see ANB_FSI_WriteFile().
**------------------------------------------------------------------------------
*/
typedef enum
{
   ANB_FSI_WF_ST_IDLE = 0,
   ANB_FSI_WF_ST_CREATE_WAIT,
   ANB_FSI_WF_ST_PROBE_OPEN_WAIT,
   ANB_FSI_WF_ST_PROBE_CLOSE_WAIT,
   ANB_FSI_WF_ST_OLD_DELETE_WAIT,
   ANB_FSI_WF_ST_OPEN_WAIT,
   ANB_FSI_WF_ST_WRITE_WAIT,
   ANB_FSI_WF_ST_READ_WAIT,
   ANB_FSI_WF_ST_CLOSE_WAIT,
   ANB_FSI_WF_ST_FILE_DELETE_WAIT,
   ANB_FSI_WF_ST_INST_DELETE_WAIT
}
anb_fsi_WriteFileStateType;

/*------------------------------------------------------------------------------
** Data of the complete file write. Only one write can be active at a time.
**------------------------------------------------------------------------------
*/
typedef struct
{
   anb_fsi_WriteFileStateType   eState;
   UINT16                       iInstance;       /* 0 = no instance created */
   UINT16                       iFlags;          /* ANB_FSI_WRITE_FILE_... */
   BOOL                         fProbeDone;      /* Existence check started */
   BOOL                         fProbeOpen;      /* File open for the check */
   BOOL                         fFileExists;     /* The check found the file */
   BOOL                         fOpenDone;       /* Open for writing started */
   BOOL                         fFileOpen;
   BOOL                         fFileCreated;    /* TRUE once the open succeeded */
   BOOL                         fAbortRequested;
   BOOL                         fSourceDone;     /* All data has been handed out */
   char*                        pacName;
   void*                        pxContext;       /* For the callbacks */
   ANB_FSI_WriteFileDoneCbfType pnDone;

   ANB_FSI_WriteFileResultType  eResult;         /* First error, or OK */
   ABP_MsgErrorCodeType         eMsgResult;
   UINT8                        bFsiError;
   UINT32                       lBytesWritten;

#if ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN
   BOOL                         fFragSizeChanged; /* Message fragment size enlarged */
   UINT16                       iSavedFragSize;   /* Size to restore when done */
#endif
   UINT32                       lFileSize;       /* Written by FileClose */
   UINT16                       iActualSize;     /* Written by FileWrite */

   /*
   ** Data source. A memory buffer is copied directly into the command message,
   ** no additional buffer is needed. The read callback delivers native format
   ** data (one octet per UINT8 element) into abBlock, as the data of a partial
   ** write has to be kept for the next command.
   */
#if ANB_FSI_WRITE_FILE_CBF_ENABLED
   ANB_FSI_WriteFileReadCbfType pnRead;
   BOOL                         fReadPending;    /* The application owns abBlock */
   UINT16                       iReadMax;        /* Size offered to the callback */
   UINT16                       iBlockSize;      /* Octets pending in abBlock */
   UINT16                       iBlockOffset;
   UINT8                        abBlock[ ABCC_CFG_MAX_MSG_SIZE ];
   UINT8                        abCookie[ 2 ];   /* Directly behind abBlock */
#else
   const UINT8*                 pbData;          /* Next octet to send, together */
   UINT16                       iDataOctet;      /* with an octet offset (0 or 1) */
   UINT32                       lRemaining;      /* Octets left in the buffer */
   UINT16                       iBlockSize;      /* Octets in the command sent */
#endif
}
anb_fsi_WriteFileType;

/*------------------------------------------------------------------------------
** Flag bits that are allowed in ANB_FSI_WriteFile(). All other bits are
** reserved for future use.
**------------------------------------------------------------------------------
*/
#define ANB_FSI_WF_FLAGS_MASK    ( ANB_FSI_WRITE_FILE_OVERWRITE | ANB_FSI_WRITE_FILE_KEEP_FRAG )

#if ANB_FSI_WRITE_FILE_CBF_ENABLED
/*------------------------------------------------------------------------------
** Magic cookie behind the block buffer, to detect an application that writes
** beyond the buffer it owns. It consists of two octets and not of one UINT16,
** so that no padding between the buffer and the cookie can hide an overrun.
**------------------------------------------------------------------------------
*/
#define ANB_FSI_WF_COOKIE_0      ( 0xA5 )
#define ANB_FSI_WF_COOKIE_1      ( 0x5A )
#endif
#endif /* ANB_FSI_WRITE_FILE_ENABLED */

/*******************************************************************************
** Private forward declarations
********************************************************************************
*/

static ABCC_ErrorCodeType anb_fsi_FileWriteSend( UINT16 iInstance, const void* pxSrc, UINT16 iSrcOctetOffset, BOOL fPacked, UINT16 iReqSize, UINT16* piActSize, ANB_FSI_CompletionCbfType pnCallback );

/*******************************************************************************
** Private Globals
********************************************************************************
*/

static anb_fsi_TransactionEntryType anb_fsi_TransactionList[ ANB_FSI_MAX_CONCURRENT_OPERATIONS ];

#if ANB_FSI_WRITE_FILE_ENABLED
static anb_fsi_WriteFileType anb_fsi_sWriteFile;
#endif

/*******************************************************************************
** Public Globals
********************************************************************************
*/

/*******************************************************************************
** Private Services
********************************************************************************
*/

/*------------------------------------------------------------------------------
** Allocate a transaction entry.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    Pointer to a transaction entry.
**    NULL if no free entry was available.
**------------------------------------------------------------------------------
*/
static anb_fsi_TransactionEntryType* anb_fsi_AllocTransactionEntry( void )
{
   int xIndex;

   for( xIndex = 0; xIndex < ANB_FSI_MAX_CONCURRENT_OPERATIONS; xIndex++ )
   {
      if( !anb_fsi_TransactionList[ xIndex ].fInUse )
      {
         anb_fsi_TransactionList[ xIndex ].fInUse = TRUE;

         return( &anb_fsi_TransactionList[ xIndex ] );
      }
   }

   return( NULL );
}

/*------------------------------------------------------------------------------
** Free a transaction entry
**------------------------------------------------------------------------------
** Arguments:
**    psEntry - Transaction entry to free.
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_FreeTransactionEntry( anb_fsi_TransactionEntryType* psEntry )
{
   if( !psEntry )
   {
      ABCC_LOG_FATAL( ABCC_EC_UNEXPECTED_NULL_PTR,
         0,
         "Attempt to free NULL entry\n" );
   }

   psEntry->fInUse = FALSE;
   psEntry->bSrcId = 0;
   psEntry->pnCallback = NULL;
}

/*------------------------------------------------------------------------------
** Find transcation entry associated with a certain Source ID value.
**------------------------------------------------------------------------------
** Arguments:
**    bSrcId - Source ID value from the response message.
** Returns:
**    Pointer to transaction entry.
**    NULL if no match was found for the provided source ID.
**------------------------------------------------------------------------------
*/
static anb_fsi_TransactionEntryType* anb_fsi_FindTransactionEntry( UINT8 bSrcId )
{
   int xIndex;

   for( xIndex = 0; xIndex < ANB_FSI_MAX_CONCURRENT_OPERATIONS; xIndex++ )
   {
      if( ( anb_fsi_TransactionList[ xIndex ].fInUse ) &&
          ( anb_fsi_TransactionList[ xIndex ].bSrcId == bSrcId ) )
      {
         return( &anb_fsi_TransactionList[ xIndex ] );
      }
   }

   return( NULL );
}

/*------------------------------------------------------------------------------
** Sanity check and length calculation for filename/path strings.
**------------------------------------------------------------------------------
** Arguments:
**    pacString - Pointer to filename/path string buffer.
** Returns:
**    Size of string, or zero on error.
**------------------------------------------------------------------------------
*/
static UINT16 anb_fsi_ValidateFilePathName( const char* pacString )
{
   UINT16 iSize;

   if( pacString == NULL )
   {
      return( 0 );
   }

   iSize = (UINT16)strlen( pacString );
   if( ( iSize < 1 ) || ( iSize > ABP_FSI_MAX_PATH_LENGTH ) || ( iSize > ABCC_CFG_MAX_MSG_SIZE ) )
   {
      return( 0 );
   }

   return( iSize );
}

/*------------------------------------------------------------------------------
** Message handler for answers from the FSI object. This function is
** responsible for validating FSI answers, and routing the relevant data to the
** correct completion callback function.
**------------------------------------------------------------------------------
** Arguments:
**    psMsg - Pointer to message buffer.
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_MsgResponseHandler( ABP_MsgType* psMsg )
{
   ABP_MsgErrorCodeType          eMsgResult;
   UINT8                         bFsiError;
   UINT16                        iInstance;

   UINT16                        iDataSize;
   anb_fsi_TransactionEntryType* psEntry;

   psEntry = anb_fsi_FindTransactionEntry( ABCC_GetMsgSourceId( psMsg ) );
   if( !psEntry )
   {
      ABCC_LOG_FATAL( ABCC_EC_UNEXPECTED_NULL_PTR,
         0,
         "Failed to find transaction entry\n" );
   }

   iInstance = ABCC_GetMsgInstance( psMsg );

   if( ABCC_VerifyMessage( psMsg ) == ABCC_EC_NO_ERROR )
   {
      eMsgResult = ABP_ERR_NO_ERROR;
      bFsiError = 0;
   }
   else
   {
      eMsgResult = ABCC_GetErrorCode( psMsg );
      if( eMsgResult == ABP_ERR_OBJ_SPECIFIC )
      {
         ABCC_GetMsgData8( psMsg, &bFsiError, 1 );
      }
      else
      {
         bFsiError = 0;
      }
   }

   /*
   ** Some commands require extra operations or assignments before the
   ** completion callback function can be called.
   */
   switch( ABCC_GetMsgCmdBits( psMsg ) )
   {
      case ABP_CMD_CREATE:
         /*
         ** The instance number for the created instance is available in the
         ** data field, not in the 'iInstance' field in the message header.
         */
         if( eMsgResult == ABP_ERR_NO_ERROR )
         {
            ABCC_GetMsgData16( psMsg, &iInstance, 0 );
         }
         else
         {
            iInstance = 0;
         }
         break;

      case ABP_CMD_DELETE:
         /*
         ** The instance number of the deleted instance is available in the
         ** 'MsgExt' field, not in the 'iInstance' field header.
         */
         iInstance = ABCC_GetMsgCmdExt( psMsg );
         break;

      case ABP_FSI_CMD_FILE_CLOSE:
         /*
         ** FileClose has a 'total file size' value that should be propagated
         ** back to the caller.
         */
         if( eMsgResult == ABP_ERR_NO_ERROR )
         {
            ABCC_GetMsgData32( psMsg, psEntry->uArgs.sFClose.plFileSize, 0 );
         }
         else
         {
            *psEntry->uArgs.sFClose.plFileSize = 0;
         }
         break;

      case ABP_FSI_CMD_FILE_READ:
         /*
         ** A FileRead has data that needs to be copied back to the caller.
         ** Also propagate the actual size back, it is not certain that the
         ** response contained all the data that the caller asked for.
         */
         if( eMsgResult == ABP_ERR_NO_ERROR )
         {
            iDataSize = ABCC_GetMsgDataSize( psMsg );
            ABCC_GetMsgString( psMsg, (char*)psEntry->uArgs.sFRead.pbDest, iDataSize, 0 );
         }
         else
         {
            iDataSize = 0;
         }
         *psEntry->uArgs.sFRead.piActualSize = iDataSize;
         break;

      case ABP_FSI_CMD_FILE_WRITE:
         /*
         ** A FileWrite may not store the data size that the command asked
         ** for, propagate the actual size back to the caller.
         */
         if( eMsgResult == ABP_ERR_NO_ERROR )
         {
            iDataSize = ABCC_GetMsgCmdExt( psMsg );
         }
         else
         {
            iDataSize = 0;
         }
         *psEntry->uArgs.sFWrite.piActualSize = iDataSize;
         break;

      case ABP_FSI_CMD_DIRECTORY_READ:
         /*
         ** Propagate the directory entry data back to the caller.
         */
         if( eMsgResult == ABP_ERR_NO_ERROR )
         {
            iDataSize = ABCC_GetMsgDataSize( psMsg );
            if( iDataSize > 0 )
            {
               ABCC_GetMsgData32( psMsg, &(psEntry->uArgs.sDRead.psDirEntry->lSize), 0 );
               ABCC_GetMsgData8( psMsg, &(psEntry->uArgs.sDRead.psDirEntry->bFlags), ABP_UINT32_SIZEOF );
               iDataSize -= ( ABP_UINT32_SIZEOF + ABP_UINT8_SIZEOF );
               ABCC_GetMsgString( psMsg, psEntry->uArgs.sDRead.psDirEntry->acName, iDataSize, ABP_UINT32_SIZEOF + ABP_UINT8_SIZEOF );
               psEntry->uArgs.sDRead.psDirEntry->acName[ iDataSize ] = '\0';
            }
            else
            {
               /*
               ** No data - end of directory TOD
               */
               psEntry->uArgs.sDRead.psDirEntry->lSize = 0;
               psEntry->uArgs.sDRead.psDirEntry->bFlags = 0;
               psEntry->uArgs.sDRead.psDirEntry->acName[ 0 ] = '\0';
            }
         }
         else
         {
            iDataSize = 0;
         }
         break;

      default:
         /*
         ** Command needed no extra handling.
         */
         break;
   }

   {
      ANB_FSI_CompletionCbfType pnCallback;

      pnCallback = psEntry->pnCallback;
      anb_fsi_FreeTransactionEntry( psEntry );

      pnCallback( iInstance, eMsgResult, bFsiError );
   }

   return;
}

#if ANB_FSI_WRITE_FILE_ENABLED
static void anb_fsi_WriteFileResponse( UINT16 iInstance, ABP_MsgErrorCodeType eMsgResult, UINT8 bFsiError );

#if ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN
/*------------------------------------------------------------------------------
** Enlarge the SPI message fragment size to the maximum allowed, so that a
** write command fits into a single SPI frame. The size before is remembered, see
** anb_fsi_WriteFileRestoreFrag(). If the size cannot be changed the
** transfer still works, but with fragmented messages. Nothing is changed if
** ANB_FSI_WRITE_FILE_KEEP_FRAG is set.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_WriteFileEnlargeFrag( void )
{
   UINT16 iFragSize;

   if( ( anb_fsi_sWriteFile.iFlags & ANB_FSI_WRITE_FILE_KEEP_FRAG ) != 0 )
   {
      return;
   }

   iFragSize = ABCC_GetMsgFragSize();

   if( ( iFragSize < ABCC_CFG_SPI_MAX_MSG_FRAG_LEN ) &&
       ( ABCC_SetMsgFragSize( ABCC_CFG_SPI_MAX_MSG_FRAG_LEN ) == ABCC_EC_NO_ERROR ) )
   {
      anb_fsi_sWriteFile.iSavedFragSize = iFragSize;
      anb_fsi_sWriteFile.fFragSizeChanged = TRUE;
   }

   return;
}

/*------------------------------------------------------------------------------
** Set the SPI message fragment size back to the value from before the transfer
** if it was enlarged. The driver uses the restored size from the next SPI
** transaction on.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_WriteFileRestoreFrag( void )
{
   if( anb_fsi_sWriteFile.fFragSizeChanged )
   {
      anb_fsi_sWriteFile.fFragSizeChanged = FALSE;
      (void)ABCC_SetMsgFragSize( anb_fsi_sWriteFile.iSavedFragSize );
   }

   return;
}
#endif /* ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN */

/*------------------------------------------------------------------------------
** Clear the complete file write data.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_WriteFileReset( void )
{
   anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_IDLE;
   anb_fsi_sWriteFile.iInstance = 0;
#if ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN
   anb_fsi_sWriteFile.fFragSizeChanged = FALSE;
   anb_fsi_sWriteFile.iSavedFragSize = 0;
#endif
   anb_fsi_sWriteFile.iFlags = 0;
   anb_fsi_sWriteFile.fProbeDone = FALSE;
   anb_fsi_sWriteFile.fProbeOpen = FALSE;
   anb_fsi_sWriteFile.fFileExists = FALSE;
   anb_fsi_sWriteFile.fOpenDone = FALSE;
   anb_fsi_sWriteFile.fFileOpen = FALSE;
   anb_fsi_sWriteFile.fFileCreated = FALSE;
   anb_fsi_sWriteFile.fAbortRequested = FALSE;
   anb_fsi_sWriteFile.fSourceDone = FALSE;
   anb_fsi_sWriteFile.pacName = NULL;
   anb_fsi_sWriteFile.pxContext = NULL;
   anb_fsi_sWriteFile.pnDone = NULL;
   anb_fsi_sWriteFile.eResult = ANB_FSI_WRITE_FILE_OK;
   anb_fsi_sWriteFile.eMsgResult = ABP_ERR_NO_ERROR;
   anb_fsi_sWriteFile.bFsiError = 0;
   anb_fsi_sWriteFile.lBytesWritten = 0;
   anb_fsi_sWriteFile.lFileSize = 0;
   anb_fsi_sWriteFile.iActualSize = 0;
   anb_fsi_sWriteFile.iBlockSize = 0;
#if ANB_FSI_WRITE_FILE_CBF_ENABLED
   anb_fsi_sWriteFile.pnRead = NULL;
   anb_fsi_sWriteFile.fReadPending = FALSE;
   anb_fsi_sWriteFile.iReadMax = 0;
   anb_fsi_sWriteFile.iBlockOffset = 0;
   anb_fsi_sWriteFile.abCookie[ 0 ] = ANB_FSI_WF_COOKIE_0;
   anb_fsi_sWriteFile.abCookie[ 1 ] = ANB_FSI_WF_COOKIE_1;
#else
   anb_fsi_sWriteFile.pbData = NULL;
   anb_fsi_sWriteFile.iDataOctet = 0;
   anb_fsi_sWriteFile.lRemaining = 0;
#endif

   return;
}

/*------------------------------------------------------------------------------
** Remember the first error of the complete file write. Later errors, for
** example from the clean up commands, do not overwrite it.
**------------------------------------------------------------------------------
** Arguments:
**    eResult    - Result to store.
**    eMsgResult - Error code of the failed FSI command, if applicable.
**    bFsiError  - Object-specific error code, if applicable.
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_WriteFileSetError( ANB_FSI_WriteFileResultType eResult, ABP_MsgErrorCodeType eMsgResult, UINT8 bFsiError )
{
   if( anb_fsi_sWriteFile.eResult == ANB_FSI_WRITE_FILE_OK )
   {
      anb_fsi_sWriteFile.eResult = eResult;
      anb_fsi_sWriteFile.eMsgResult = eMsgResult;
      anb_fsi_sWriteFile.bFsiError = bFsiError;
   }

   return;
}

/*------------------------------------------------------------------------------
** End the complete file write and report the result. The state is reset before
** the callback is called, so that a new write can be started from there.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_WriteFileFinish( void )
{
   ANB_FSI_WriteFileDoneCbfType pnDone;
   void*                        pxContext;
   ANB_FSI_WriteFileResultType  eResult;
   ABP_MsgErrorCodeType         eMsgResult;
   UINT8                        bFsiError;
   UINT32                       lBytesWritten;

   pnDone = anb_fsi_sWriteFile.pnDone;
   pxContext = anb_fsi_sWriteFile.pxContext;
   eResult = anb_fsi_sWriteFile.eResult;
   eMsgResult = anb_fsi_sWriteFile.eMsgResult;
   bFsiError = anb_fsi_sWriteFile.bFsiError;
   lBytesWritten = anb_fsi_sWriteFile.lBytesWritten;

#if ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN
   anb_fsi_WriteFileRestoreFrag();
#endif
   anb_fsi_WriteFileReset();

   pnDone( pxContext, eResult, eMsgResult, bFsiError, lBytesWritten );

   return;
}

#if ANB_FSI_WRITE_FILE_CBF_ENABLED
/*------------------------------------------------------------------------------
** Check the magic cookie behind the block buffer. If it is damaged, the
** application has written beyond the buffer, and the memory behind it is
** damaged as well. This is logged as fatal, like a corrupted message buffer in
** the driver. If the log handler returns, or fatal logging is disabled, the
** caller ends the transfer.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    TRUE if the cookie is intact, FALSE if it is damaged.
**------------------------------------------------------------------------------
*/
static BOOL anb_fsi_WriteFileCookieOk( void )
{
   if( ( anb_fsi_sWriteFile.abCookie[ 0 ] != ANB_FSI_WF_COOKIE_0 ) ||
       ( anb_fsi_sWriteFile.abCookie[ 1 ] != ANB_FSI_WF_COOKIE_1 ) )
   {
      ABCC_LOG_FATAL( ABCC_EC_MSG_BUFFER_CORRUPTED,
         ( ( (UINT32)anb_fsi_sWriteFile.abCookie[ 0 ] << 8 ) | (UINT32)anb_fsi_sWriteFile.abCookie[ 1 ] ),
         "Write file buffer overrun, cookie: 0x%02x%02x\n",
         (unsigned int)anb_fsi_sWriteFile.abCookie[ 0 ],
         (unsigned int)anb_fsi_sWriteFile.abCookie[ 1 ] );
      return( FALSE );
   }

   return( TRUE );
}

/*------------------------------------------------------------------------------
** Fill the block buffer with the next data from the read callback. If the
** callback fills the buffer, 'iBlockSize' is set to the number of octets
** stored, 0 if there is no more data. If the callback takes over the buffer,
** the data is delivered later by ANB_FSI_WriteFileBufferDone().
**------------------------------------------------------------------------------
** Arguments:
**    iMaxSize - Maximum number of octets to store.
** Returns:
**    ANB_FSI_WRITE_FILE_READ_DONE if the buffer has been filled,
**    ANB_FSI_WRITE_FILE_READ_PENDING if the application fills it later,
**    ANB_FSI_WRITE_FILE_READ_ERROR if the read callback failed.
**------------------------------------------------------------------------------
*/
static ANB_FSI_WriteFileReadResultType anb_fsi_WriteFileFillBlock( UINT16 iMaxSize )
{
   ANB_FSI_WriteFileReadResultType eReadResult;
   UINT16                          iSize;

   iSize = 0;
   anb_fsi_sWriteFile.iBlockOffset = 0;

   eReadResult = anb_fsi_sWriteFile.pnRead( anb_fsi_sWriteFile.pxContext, anb_fsi_sWriteFile.abBlock, iMaxSize, &iSize );

   if( ( eReadResult != ANB_FSI_WRITE_FILE_READ_PENDING ) && !anb_fsi_WriteFileCookieOk() )
   {
      return( ANB_FSI_WRITE_FILE_READ_ERROR );
   }

   switch( eReadResult )
   {
      case ANB_FSI_WRITE_FILE_READ_DONE:
      {
         if( iSize > iMaxSize )
         {
            ABCC_LOG_WARNING( ABCC_EC_PARAMETER_NOT_VALID,
               (UINT32)iSize,
               "Write file read callback size %u > buffer size %u\n",
               (unsigned int)iSize,
               (unsigned int)iMaxSize );
            eReadResult = ANB_FSI_WRITE_FILE_READ_ERROR;
         }
         else
         {
            anb_fsi_sWriteFile.iBlockSize = iSize;
         }
         break;
      }

      case ANB_FSI_WRITE_FILE_READ_PENDING:
         anb_fsi_sWriteFile.iReadMax = iMaxSize;
         break;

      case ANB_FSI_WRITE_FILE_READ_ERROR:
      default:
         eReadResult = ANB_FSI_WRITE_FILE_READ_ERROR;
         break;
   }

   return( eReadResult );
}
#else
/*------------------------------------------------------------------------------
** Move on in the memory buffer after the module has accepted data. With octet
** packed data (16 bit chars) two octets make one element, otherwise each octet
** is an element. The octet offset is therefore always 0 or 1.
**------------------------------------------------------------------------------
** Arguments:
**    iOctets - Number of octets accepted by the module.
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_WriteFileAdvance( UINT16 iOctets )
{
   UINT32 lNext;

   lNext = (UINT32)anb_fsi_sWriteFile.iDataOctet + iOctets;
#ifdef ABCC_SYS_16_BIT_CHAR
   anb_fsi_sWriteFile.pbData += ( lNext >> 1 );
   anb_fsi_sWriteFile.iDataOctet = (UINT16)( lNext & 1 );
#else
   anb_fsi_sWriteFile.pbData += lNext;
   anb_fsi_sWriteFile.iDataOctet = 0;
#endif
   anb_fsi_sWriteFile.lRemaining -= iOctets;

   return;
}
#endif /* ANB_FSI_WRITE_FILE_CBF_ENABLED */

/*------------------------------------------------------------------------------
** Get the next block of data and send it with a FileWrite command.
**
** Data left over from a partial write is sent first. A memory buffer is copied
** directly into the message, only what the module has accepted is consumed
** (see anb_fsi_WriteFileAdvance()). Returns
** ABCC_EC_NO_ERROR without sending anything if all data has been handed out.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    ABCC_EC_NO_ERROR if a command was sent or no more data is available
**    (see 'fSourceDone'), or if the application has taken over the buffer of
**    the read callback (see 'fReadPending'). Otherwise the error from
**    ANB_FSI_FileWrite(), or ABCC_EC_INTERNAL_ERROR if the read callback failed
**    (the result is then already stored).
**------------------------------------------------------------------------------
*/
static ABCC_ErrorCodeType anb_fsi_WriteFileSendBlock( void )
{
#if ANB_FSI_WRITE_FILE_CBF_ENABLED
   if( anb_fsi_sWriteFile.iBlockSize == 0 )
   {
      switch( anb_fsi_WriteFileFillBlock( ABCC_GetMaxMessageSize() ) )
      {
         case ANB_FSI_WRITE_FILE_READ_DONE:
            break;

         case ANB_FSI_WRITE_FILE_READ_PENDING:
            anb_fsi_sWriteFile.fReadPending = TRUE;
            return( ABCC_EC_NO_ERROR );

         case ANB_FSI_WRITE_FILE_READ_ERROR:
         default:
            anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_SOURCE_ERROR, ABP_ERR_NO_ERROR, 0 );
            return( ABCC_EC_INTERNAL_ERROR );
      }

      if( anb_fsi_sWriteFile.iBlockSize == 0 )
      {
         anb_fsi_sWriteFile.fSourceDone = TRUE;
         return( ABCC_EC_NO_ERROR );
      }
   }

   return( ANB_FSI_FileWrite( anb_fsi_sWriteFile.iInstance, &anb_fsi_sWriteFile.abBlock[ anb_fsi_sWriteFile.iBlockOffset ], anb_fsi_sWriteFile.iBlockSize, &anb_fsi_sWriteFile.iActualSize, anb_fsi_WriteFileResponse ) );
#else
   UINT16 iMaxSize;

   if( anb_fsi_sWriteFile.lRemaining == 0 )
   {
      anb_fsi_sWriteFile.fSourceDone = TRUE;
      return( ABCC_EC_NO_ERROR );
   }

   iMaxSize = ABCC_GetMaxMessageSize();
   if( anb_fsi_sWriteFile.lRemaining < iMaxSize )
   {
      anb_fsi_sWriteFile.iBlockSize = (UINT16)anb_fsi_sWriteFile.lRemaining;
   }
   else
   {
      anb_fsi_sWriteFile.iBlockSize = iMaxSize;
   }

   return( anb_fsi_FileWriteSend( anb_fsi_sWriteFile.iInstance, anb_fsi_sWriteFile.pbData, anb_fsi_sWriteFile.iDataOctet, TRUE, anb_fsi_sWriteFile.iBlockSize, &anb_fsi_sWriteFile.iActualSize, anb_fsi_WriteFileResponse ) );
#endif
}

/*------------------------------------------------------------------------------
** Decide and send the next command of the complete file write.
**
** Normal sequence: check if the file exists (open for reading and close), if
** it exists and overwriting is allowed delete it, open the file for writing,
** write the data block by block and close the file.
**
** After an error or abort the sequence is cut short: a file opened for the
** check or for writing is closed, a partially written file is deleted and the
** FSI instance is deleted. A file that already existed is never deleted in
** this case. Commands that fail during the clean up are skipped, the first
** error is the reported result.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_WriteFileContinue( void )
{
   ABCC_ErrorCodeType eError;

   if( anb_fsi_sWriteFile.fAbortRequested )
   {
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_ABORTED, ABP_ERR_NO_ERROR, 0 );
   }

   /*
   ** Check if the file exists, by trying to open it for reading.
   */
   if( ( anb_fsi_sWriteFile.eResult == ANB_FSI_WRITE_FILE_OK ) &&
       ( anb_fsi_sWriteFile.iInstance != 0 ) &&
       !anb_fsi_sWriteFile.fProbeDone )
   {
      anb_fsi_sWriteFile.fProbeDone = TRUE;
      eError = ANB_FSI_FileOpen( anb_fsi_sWriteFile.iInstance, anb_fsi_sWriteFile.pacName, ABP_FSI_FILE_OPEN_READ_MODE, anb_fsi_WriteFileResponse );
      if( eError == ABCC_EC_NO_ERROR )
      {
         anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_PROBE_OPEN_WAIT;
         return;
      }
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_NO_RESOURCES, ABP_ERR_NO_ERROR, 0 );
   }

   if( anb_fsi_sWriteFile.fProbeOpen )
   {
      anb_fsi_sWriteFile.fProbeOpen = FALSE;
      eError = ANB_FSI_FileClose( anb_fsi_sWriteFile.iInstance, &anb_fsi_sWriteFile.lFileSize, anb_fsi_WriteFileResponse );
      if( eError == ABCC_EC_NO_ERROR )
      {
         anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_PROBE_CLOSE_WAIT;
         return;
      }
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_NO_RESOURCES, ABP_ERR_NO_ERROR, 0 );
   }

   if( ( anb_fsi_sWriteFile.eResult == ANB_FSI_WRITE_FILE_OK ) &&
       anb_fsi_sWriteFile.fFileExists )
   {
      if( ( anb_fsi_sWriteFile.iFlags & ANB_FSI_WRITE_FILE_OVERWRITE ) == 0 )
      {
         anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_FILE_EXISTS, ABP_ERR_NO_ERROR, 0 );
      }
      else
      {
         anb_fsi_sWriteFile.fFileExists = FALSE;
         eError = ANB_FSI_FileDelete( anb_fsi_sWriteFile.iInstance, anb_fsi_sWriteFile.pacName, anb_fsi_WriteFileResponse );
         if( eError == ABCC_EC_NO_ERROR )
         {
            anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_OLD_DELETE_WAIT;
            return;
         }
         anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_NO_RESOURCES, ABP_ERR_NO_ERROR, 0 );
      }
   }

   if( ( anb_fsi_sWriteFile.eResult == ANB_FSI_WRITE_FILE_OK ) &&
       !anb_fsi_sWriteFile.fOpenDone )
   {
      anb_fsi_sWriteFile.fOpenDone = TRUE;
      eError = ANB_FSI_FileOpen( anb_fsi_sWriteFile.iInstance, anb_fsi_sWriteFile.pacName, ABP_FSI_FILE_OPEN_WRITE_MODE, anb_fsi_WriteFileResponse );
      if( eError == ABCC_EC_NO_ERROR )
      {
         anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_OPEN_WAIT;
         return;
      }
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_NO_RESOURCES, ABP_ERR_NO_ERROR, 0 );
   }

   if( anb_fsi_sWriteFile.fFileOpen &&
       ( anb_fsi_sWriteFile.eResult == ANB_FSI_WRITE_FILE_OK ) &&
       !anb_fsi_sWriteFile.fSourceDone )
   {
      eError = anb_fsi_WriteFileSendBlock();
#if ANB_FSI_WRITE_FILE_CBF_ENABLED
      if( ( eError == ABCC_EC_NO_ERROR ) && anb_fsi_sWriteFile.fReadPending )
      {
         anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_READ_WAIT;
         return;
      }
#endif
      if( ( eError == ABCC_EC_NO_ERROR ) && !anb_fsi_sWriteFile.fSourceDone )
      {
         anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_WRITE_WAIT;
         return;
      }

      if( eError != ABCC_EC_NO_ERROR )
      {
         anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_NO_RESOURCES, ABP_ERR_NO_ERROR, 0 );
      }
   }

   if( anb_fsi_sWriteFile.fFileOpen )
   {
      anb_fsi_sWriteFile.fFileOpen = FALSE;
      eError = ANB_FSI_FileClose( anb_fsi_sWriteFile.iInstance, &anb_fsi_sWriteFile.lFileSize, anb_fsi_WriteFileResponse );
      if( eError == ABCC_EC_NO_ERROR )
      {
         anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_CLOSE_WAIT;
         return;
      }
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_NO_RESOURCES, ABP_ERR_NO_ERROR, 0 );
   }

   if( anb_fsi_sWriteFile.fFileCreated )
   {
      anb_fsi_sWriteFile.fFileCreated = FALSE;
      if( anb_fsi_sWriteFile.eResult != ANB_FSI_WRITE_FILE_OK )
      {
         /*
         ** Do not leave an incomplete file in the module, for example a
         ** firmware file that would be taken for a valid one.
         */
         eError = ANB_FSI_FileDelete( anb_fsi_sWriteFile.iInstance, anb_fsi_sWriteFile.pacName, anb_fsi_WriteFileResponse );
         if( eError == ABCC_EC_NO_ERROR )
         {
            anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_FILE_DELETE_WAIT;
            return;
         }
      }
   }

   if( anb_fsi_sWriteFile.iInstance != 0 )
   {
      UINT16 iInstance;

      iInstance = anb_fsi_sWriteFile.iInstance;
      anb_fsi_sWriteFile.iInstance = 0;
      eError = ANB_FSI_Delete( iInstance, anb_fsi_WriteFileResponse );
      if( eError == ABCC_EC_NO_ERROR )
      {
         anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_INST_DELETE_WAIT;
         return;
      }
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_NO_RESOURCES, ABP_ERR_NO_ERROR, 0 );
   }

   anb_fsi_WriteFileFinish();

   return;
}

/*------------------------------------------------------------------------------
** Completion callback for all FSI commands of the complete file write.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance that the command targeted.
**    eMsgResult - Result of the FSI command.
**    bFsiError  - Object-specific error code if 'eMsgResult' was
**                 ABP_ERR_OBJ_SPECIFIC.
** Returns:
**    -
**------------------------------------------------------------------------------
*/
static void anb_fsi_WriteFileResponse( UINT16 iInstance, ABP_MsgErrorCodeType eMsgResult, UINT8 bFsiError )
{
   BOOL fFailed;

   fFailed = ( eMsgResult != ABP_ERR_NO_ERROR );

   switch( anb_fsi_sWriteFile.eState )
   {
      case ANB_FSI_WF_ST_CREATE_WAIT:
      {
         if( fFailed )
         {
            anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_MODULE_ERROR, eMsgResult, bFsiError );
         }
         else
         {
            anb_fsi_sWriteFile.iInstance = iInstance;
         }
         break;
      }

      case ANB_FSI_WF_ST_PROBE_OPEN_WAIT:
      {
         /*
         ** If the file could not be opened for reading, the module does not
         ** tell if the reason is a missing file or something else. A failing
         ** open is therefore taken as "file does not exist". A real problem
         ** shows up when the file is opened for writing.
         */
         if( !fFailed )
         {
            anb_fsi_sWriteFile.fProbeOpen = TRUE;
            anb_fsi_sWriteFile.fFileExists = TRUE;
         }
         else if( ( eMsgResult != ABP_ERR_OBJ_SPECIFIC ) ||
                  ( bFsiError != ABP_FSI_ERR_FILE_OPEN_FAILED ) )
         {
            anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_MODULE_ERROR, eMsgResult, bFsiError );
         }
         break;
      }

      case ANB_FSI_WF_ST_OPEN_WAIT:
      {
         if( fFailed )
         {
            anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_MODULE_ERROR, eMsgResult, bFsiError );
         }
         else
         {
            anb_fsi_sWriteFile.fFileOpen = TRUE;
            anb_fsi_sWriteFile.fFileCreated = TRUE;
         }
         break;
      }

      case ANB_FSI_WF_ST_WRITE_WAIT:
      {
         if( fFailed )
         {
            anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_MODULE_ERROR, eMsgResult, bFsiError );
         }
         else if( ( anb_fsi_sWriteFile.iActualSize == 0 ) ||
                  ( anb_fsi_sWriteFile.iActualSize > anb_fsi_sWriteFile.iBlockSize ) )
         {
            /*
            ** The module accepted no data, retrying would never end, or it
            ** reports more than was sent.
            */
            anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_MODULE_ERROR, ABP_ERR_NO_ERROR, 0 );
         }
         else
         {
            anb_fsi_sWriteFile.lBytesWritten += anb_fsi_sWriteFile.iActualSize;

#if ANB_FSI_WRITE_FILE_CBF_ENABLED
            anb_fsi_sWriteFile.iBlockOffset = (UINT16)( anb_fsi_sWriteFile.iBlockOffset + anb_fsi_sWriteFile.iActualSize );
            anb_fsi_sWriteFile.iBlockSize = (UINT16)( anb_fsi_sWriteFile.iBlockSize - anb_fsi_sWriteFile.iActualSize );
#else
            anb_fsi_WriteFileAdvance( anb_fsi_sWriteFile.iActualSize );
            anb_fsi_sWriteFile.iBlockSize = 0;
#endif
         }
         break;
      }

      case ANB_FSI_WF_ST_PROBE_CLOSE_WAIT:
      case ANB_FSI_WF_ST_OLD_DELETE_WAIT:
      case ANB_FSI_WF_ST_CLOSE_WAIT:
         if( fFailed )
         {
            anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_MODULE_ERROR, eMsgResult, bFsiError );
         }
         break;

      case ANB_FSI_WF_ST_FILE_DELETE_WAIT:
      case ANB_FSI_WF_ST_INST_DELETE_WAIT:
      {
         /*
         ** A failure in the clean up does not change the reported result,
         ** which is the first error. If there was none, report this one.
         */
         if( fFailed )
         {
            anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_MODULE_ERROR, eMsgResult, bFsiError );
         }
         break;
      }

      default:
         /*
         ** No write active, ignore.
         */
         return;
   }

   anb_fsi_WriteFileContinue();

   return;
}

/*------------------------------------------------------------------------------
** Common start of the complete file write, see ANB_FSI_WriteFile().
**------------------------------------------------------------------------------
** Arguments:
**    pacName    - Path + name of the file.
**    iFlags     - ANB_FSI_WRITE_FILE_... flags.
**    pxContext  - User context pointer for the callbacks.
**    pnDone     - Done callback.
** Returns:
**    ABCC_EC_NO_ERROR if the first command was sent, otherwise the error. The
**    write data is cleared in the latter case.
**------------------------------------------------------------------------------
*/
static ABCC_ErrorCodeType anb_fsi_WriteFileStart( char* pacName, UINT16 iFlags, void* pxContext, ANB_FSI_WriteFileDoneCbfType pnDone )
{
   ABCC_ErrorCodeType eError;

   anb_fsi_sWriteFile.pacName = pacName;
   anb_fsi_sWriteFile.iFlags = iFlags;
   anb_fsi_sWriteFile.pxContext = pxContext;
   anb_fsi_sWriteFile.pnDone = pnDone;

#if ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN
   anb_fsi_WriteFileEnlargeFrag();
#endif

   eError = ANB_FSI_Create( anb_fsi_WriteFileResponse );
   if( eError == ABCC_EC_NO_ERROR )
   {
      anb_fsi_sWriteFile.eState = ANB_FSI_WF_ST_CREATE_WAIT;
   }
   else
   {
#if ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN
      anb_fsi_WriteFileRestoreFrag();
#endif
      anb_fsi_WriteFileReset();
   }

   return( eError );
}
#endif /* ANB_FSI_WRITE_FILE_ENABLED */

/*******************************************************************************
** Public Services
********************************************************************************
*/

void ANB_FSI_Init( void )
{
   int xIndex;

   for( xIndex = 0; xIndex < ANB_FSI_MAX_CONCURRENT_OPERATIONS; xIndex++ )
   {
      anb_fsi_TransactionList[ xIndex ].fInUse = FALSE;
      anb_fsi_TransactionList[ xIndex ].bSrcId = 0;
      anb_fsi_TransactionList[ xIndex ].pnCallback = NULL;
   }

#if ANB_FSI_WRITE_FILE_ENABLED
#if ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN
   anb_fsi_WriteFileRestoreFrag();
#endif
   anb_fsi_WriteFileReset();
#endif

   return;
}

ABCC_ErrorCodeType ANB_FSI_Create( ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   if( pnCallback == NULL )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, ABP_INST_OBJ, 0, ABP_CMD_CREATE, 0, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_Delete( UINT16 iInstance, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   if( ( iInstance == 0 ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, ABP_INST_OBJ, 0, ABP_CMD_DELETE, 0, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, iInstance );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_FileOpen( UINT16 iInstance, char* pacName, UINT8 bMode, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   UINT16                        iSize;

   if( ( iInstance == 0 ) ||
       ( pacName == NULL ) ||
       ( ( bMode != ABP_FSI_FILE_OPEN_READ_MODE ) &&
         ( bMode != ABP_FSI_FILE_OPEN_WRITE_MODE ) &&
         ( bMode != ABP_FSI_FILE_OPEN_APPEND_MODE ) ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   iSize = anb_fsi_ValidateFilePathName( pacName );
   if( iSize == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_FILE_OPEN, iSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt0( psMsg, bMode );
   ABCC_SetMsgCmdExt1( psMsg, 0 );
   ABCC_SetMsgString( psMsg, pacName, iSize, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_FileClose( UINT16 iInstance, UINT32* plFileSize, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   if( ( iInstance == 0 ) ||
       ( plFileSize == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_FILE_CLOSE, 0, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;
   psEntry->uArgs.sFClose.plFileSize = plFileSize;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_FileDelete( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   UINT16                        iSize;

   if( ( iInstance == 0 ) ||
       ( pacName == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   iSize = anb_fsi_ValidateFilePathName( pacName );
   if( iSize == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_FILE_DELETE, iSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );
   ABCC_SetMsgString( psMsg, pacName, iSize, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_FileCopy( UINT16 iInstance, char* pacSrc, char* pacDest, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   UINT16                        iSizeSrc;
   UINT16                        iSizeDest;
   UINT16                        iMsgSize;

   if( ( iInstance == 0 ) ||
       ( pacSrc == NULL ) ||
       ( pacDest == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   iSizeSrc = anb_fsi_ValidateFilePathName( pacSrc );
   if( iSizeSrc == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }
   iSizeDest = anb_fsi_ValidateFilePathName( pacDest );
   if( iSizeDest == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }
   if( ( iSizeSrc + ABP_CHAR_SIZEOF + iSizeDest ) > ABCC_CFG_MAX_MSG_SIZE )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   /*
   ** The check above limits the sum to ABCC_CFG_MAX_MSG_SIZE,
   ** so it fits into a UINT16.
   */
   iMsgSize = (UINT16)( iSizeSrc + ABP_CHAR_SIZEOF + iSizeDest );

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_FILE_COPY, iMsgSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );
   ABCC_SetMsgString( psMsg, pacSrc, iSizeSrc, 0 );
   ABCC_SetMsgData8( psMsg, 0, iSizeSrc ); /* NUL character */
   ABCC_SetMsgString( psMsg, pacDest, iSizeDest, (UINT16)( iSizeSrc + ABP_CHAR_SIZEOF ) );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_FileRename( UINT16 iInstance, char* pacOld, char* pacNew, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   UINT16                        iSizeOld;
   UINT16                        iSizeNew;
   UINT16                        iMsgSize;

   if( ( iInstance == 0 ) ||
       ( pacOld == NULL ) ||
       ( pacNew == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   iSizeOld = anb_fsi_ValidateFilePathName( pacOld );
   if( iSizeOld == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }
   iSizeNew = anb_fsi_ValidateFilePathName( pacNew );
   if( iSizeNew == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }
   if( ( iSizeOld + ABP_CHAR_SIZEOF + iSizeNew ) > ABCC_CFG_MAX_MSG_SIZE )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   /*
   ** The check above limits the sum to ABCC_CFG_MAX_MSG_SIZE,
   ** so it fits into a UINT16.
   */
   iMsgSize = (UINT16)( iSizeOld + ABP_CHAR_SIZEOF + iSizeNew );

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_FILE_RENAME, iMsgSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );
   ABCC_SetMsgString( psMsg, pacOld, iSizeOld, 0 );
   ABCC_SetMsgData8( psMsg, 0, iSizeOld ); /* NUL character */
   ABCC_SetMsgString( psMsg, pacNew, iSizeNew, (UINT16)( iSizeOld + ABP_CHAR_SIZEOF ) );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_FileRead( UINT16 iInstance, UINT8* pbDest, UINT16 iReqSize, UINT16* piActSize, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   if( ( iInstance == 0 ) ||
       ( pbDest == NULL ) ||
       ( iReqSize == 0 ) ||
       ( iReqSize > ABCC_CFG_MAX_MSG_SIZE ) ||
       ( piActSize == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_FILE_READ, 0, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, iReqSize );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;
   psEntry->uArgs.sFRead.pbDest = pbDest;
   psEntry->uArgs.sFRead.piActualSize = piActSize;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

/*------------------------------------------------------------------------------
** Send a FileWrite command. Common part of ANB_FSI_FileWrite() and the complete
** file write.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance       - FSI instance number to use.
**    pxSrc           - Source of the data.
**    iSrcOctetOffset - Octet offset in the source, only used if 'fPacked'.
**    fPacked         - TRUE if the source is octet packed (two octets per
**                      UINT16 on platforms with 16 bit chars), FALSE if it is
**                      in native format (one octet per UINT8).
**    iReqSize        - Number of octets to write.
**    piActSize       - See ANB_FSI_FileWrite().
**    pnCallback      - Completion callback.
** Returns:
**    See ANB_FSI_FileWrite().
**------------------------------------------------------------------------------
*/
static ABCC_ErrorCodeType anb_fsi_FileWriteSend( UINT16 iInstance, const void* pxSrc, UINT16 iSrcOctetOffset, BOOL fPacked, UINT16 iReqSize, UINT16* piActSize, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   if( ( iInstance == 0 ) ||
       ( pxSrc == NULL ) ||
       ( iReqSize == 0 ) ||
       ( iReqSize > ABCC_CFG_MAX_MSG_SIZE ) ||
       ( piActSize == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_FILE_WRITE, iReqSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );
   if( fPacked )
   {
      ABCC_PORT_CopyOctets( ABCC_GetMsgDataPtr( psMsg ), 0, pxSrc, iSrcOctetOffset, iReqSize );
   }
   else
   {
      ABCC_SetMsgString( psMsg, (const char*)pxSrc, iReqSize, 0 );
   }

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;
   psEntry->uArgs.sFWrite.piActualSize = piActSize;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_FileWrite( UINT16 iInstance, UINT8* pbSrc, UINT16 iReqSize, UINT16* piActSize, ANB_FSI_CompletionCbfType pnCallback )
{
   return( anb_fsi_FileWriteSend( iInstance, pbSrc, 0, FALSE, iReqSize, piActSize, pnCallback ) );
}

ABCC_ErrorCodeType ANB_FSI_DirectoryOpen( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   UINT16       iSize;

   if( ( iInstance == 0 ) ||
       ( pacName == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   iSize = anb_fsi_ValidateFilePathName( pacName );
   if( iSize == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_DIRECTORY_OPEN, iSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );
   ABCC_SetMsgString( psMsg, pacName, iSize, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_DirectoryClose( UINT16 iInstance, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   if( ( iInstance == 0 ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_DIRECTORY_CLOSE, 0, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_DirectoryDelete( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   UINT16                        iSize;

   if( ( iInstance == 0 ) ||
       ( pacName == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   iSize = anb_fsi_ValidateFilePathName( pacName );
   if( iSize == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_DIRECTORY_DELETE, iSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );
   ABCC_SetMsgString( psMsg, pacName, iSize, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_DirectoryRead( UINT16 iInstance, ANB_FSI_DirEntryType* psDest, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   if( ( iInstance == 0 ) ||
       ( psDest == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_DIRECTORY_READ, 0, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;
   psEntry->uArgs.sDRead.psDirEntry = psDest;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_DirectoryCreate( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   UINT16                        iSize;

   if( ( iInstance == 0 ) ||
       ( pacName == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   iSize = anb_fsi_ValidateFilePathName( pacName );
   if( iSize == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_DIRECTORY_CREATE, iSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );
   ABCC_SetMsgString( psMsg, pacName, iSize, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

ABCC_ErrorCodeType ANB_FSI_DirectoryChange( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback )
{
   ABP_MsgType*                  psMsg;
   anb_fsi_TransactionEntryType* psEntry;

   UINT16                        iSize;

   if( ( iInstance == 0 ) ||
       ( pacName == NULL ) ||
       ( pnCallback == NULL ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   iSize = anb_fsi_ValidateFilePathName( pacName );
   if( iSize == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   psEntry = anb_fsi_AllocTransactionEntry();
   if( !psEntry )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   psMsg = ABCC_GetCmdMsgBuffer();
   if( psMsg == NULL )
   {
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_OUT_OF_MSG_BUFFERS );
   }

   ABCC_SetMsgHeader( psMsg, ABP_OBJ_NUM_FSI, iInstance, 0, ABP_FSI_CMD_DIRECTORY_CHANGE, iSize, ABCC_GetNewSourceId() );
   ABCC_SetMsgCmdExt( psMsg, 0 );
   ABCC_SetMsgString( psMsg, pacName, iSize, 0 );

   psEntry->bSrcId = ABCC_GetMsgSourceId( psMsg );
   psEntry->pnCallback = pnCallback;

   if( ABCC_SendCmdMsg( psMsg, anb_fsi_MsgResponseHandler ) != ABCC_EC_NO_ERROR )
   {
      ABCC_ReturnMsgBuffer( &psMsg );
      anb_fsi_FreeTransactionEntry( psEntry );
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

#if ANB_FSI_WRITE_FILE_ENABLED
/*------------------------------------------------------------------------------
** Common checks of the parameters shared by the write functions.
**------------------------------------------------------------------------------
** Arguments:
**    pacName - Path + name of the file.
**    iFlags  - ANB_FSI_WRITE_FILE_... flags.
**    pnDone  - Done callback.
** Returns:
**    ABCC_EC_NO_ERROR if the parameters and the state allow to start a write.
**------------------------------------------------------------------------------
*/
static ABCC_ErrorCodeType anb_fsi_WriteFileCheckStart( const char* pacName, UINT16 iFlags, ANB_FSI_WriteFileDoneCbfType pnDone )
{
   if( ( pacName == NULL ) || ( pnDone == NULL ) )
   {
      return( ABCC_EC_UNEXPECTED_NULL_PTR );
   }

   if( ( anb_fsi_ValidateFilePathName( pacName ) == 0 ) ||
       ( ( iFlags & (UINT16)~ANB_FSI_WF_FLAGS_MASK ) != 0 ) )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   if( anb_fsi_sWriteFile.eState != ANB_FSI_WF_ST_IDLE )
   {
      return( ABCC_EC_NO_RESOURCES );
   }

   return( ABCC_EC_NO_ERROR );
}

#if ANB_FSI_WRITE_FILE_CBF_ENABLED
ABCC_ErrorCodeType ANB_FSI_WriteFile( char* pacName, UINT16 iFlags, ANB_FSI_WriteFileReadCbfType pnRead, void* pxContext, ANB_FSI_WriteFileDoneCbfType pnDone )
{
   ABCC_ErrorCodeType eError;

   if( pnRead == NULL )
   {
      return( ABCC_EC_UNEXPECTED_NULL_PTR );
   }

   eError = anb_fsi_WriteFileCheckStart( pacName, iFlags, pnDone );
   if( eError != ABCC_EC_NO_ERROR )
   {
      return( eError );
   }

   anb_fsi_sWriteFile.pnRead = pnRead;

   return( anb_fsi_WriteFileStart( pacName, iFlags, pxContext, pnDone ) );
}
#else
ABCC_ErrorCodeType ANB_FSI_WriteFile( char* pacName, UINT16 iFlags, const void* pxData, UINT32 lSize, void* pxContext, ANB_FSI_WriteFileDoneCbfType pnDone )
{
   ABCC_ErrorCodeType eError;

   if( pxData == NULL )
   {
      return( ABCC_EC_UNEXPECTED_NULL_PTR );
   }

   eError = anb_fsi_WriteFileCheckStart( pacName, iFlags, pnDone );
   if( eError != ABCC_EC_NO_ERROR )
   {
      return( eError );
   }

   if( lSize == 0 )
   {
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   anb_fsi_sWriteFile.pbData = (const UINT8*)pxData;
   anb_fsi_sWriteFile.iDataOctet = 0;
   anb_fsi_sWriteFile.lRemaining = lSize;

   return( anb_fsi_WriteFileStart( pacName, iFlags, pxContext, pnDone ) );
}
#endif /* ANB_FSI_WRITE_FILE_CBF_ENABLED */

#if ANB_FSI_WRITE_FILE_CBF_ENABLED
ABCC_ErrorCodeType ANB_FSI_WriteFileBufferDone( BOOL fSuccess, UINT16 iSize )
{
   if( !anb_fsi_sWriteFile.fReadPending )
   {
      return( ABCC_EC_INCORRECT_STATE );
   }

   if( !anb_fsi_WriteFileCookieOk() )
   {
      /*
      ** The application wrote beyond the buffer, end the transfer.
      */
      anb_fsi_sWriteFile.fReadPending = FALSE;
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_SOURCE_ERROR, ABP_ERR_NO_ERROR, 0 );
      anb_fsi_WriteFileContinue();
      return( ABCC_EC_MSG_BUFFER_CORRUPTED );
   }

   if( fSuccess && ( iSize > anb_fsi_sWriteFile.iReadMax ) )
   {
      ABCC_LOG_WARNING( ABCC_EC_PARAMETER_NOT_VALID,
         (UINT32)iSize,
         "Write file buffer size %u > buffer size %u\n",
         (unsigned int)iSize,
         (unsigned int)anb_fsi_sWriteFile.iReadMax );
      /*
      ** The same as for a read callback that reports a too large size, the
      ** transfer is ended.
      */
      anb_fsi_sWriteFile.fReadPending = FALSE;
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_SOURCE_ERROR, ABP_ERR_NO_ERROR, 0 );
      anb_fsi_WriteFileContinue();
      return( ABCC_EC_PARAMETER_NOT_VALID );
   }

   anb_fsi_sWriteFile.fReadPending = FALSE;

   if( fSuccess )
   {
      anb_fsi_sWriteFile.iBlockSize = iSize;
      if( iSize == 0 )
      {
         anb_fsi_sWriteFile.fSourceDone = TRUE;
      }
   }
   else
   {
      anb_fsi_WriteFileSetError( ANB_FSI_WRITE_FILE_SOURCE_ERROR, ABP_ERR_NO_ERROR, 0 );
   }

   /*
   ** Send the data, or end the transfer if this was the last block, or the
   ** source failed, or an abort is pending.
   */
   anb_fsi_WriteFileContinue();

   return( ABCC_EC_NO_ERROR );
}
#endif /* ANB_FSI_WRITE_FILE_CBF_ENABLED */

ABCC_ErrorCodeType ANB_FSI_WriteFileAbort( void )
{
   if( anb_fsi_sWriteFile.eState == ANB_FSI_WF_ST_IDLE )
   {
      return( ABCC_EC_INCORRECT_STATE );
   }

   /*
   ** The command that is already sent is completed first, the abort is acted
   ** on in anb_fsi_WriteFileContinue().
   */
   anb_fsi_sWriteFile.fAbortRequested = TRUE;

   return( ABCC_EC_NO_ERROR );
}
#endif /* ANB_FSI_WRITE_FILE_ENABLED */

#endif /* ANB_FSI_OBJ_ENABLE */
