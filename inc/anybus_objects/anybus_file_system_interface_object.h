/*******************************************************************************
** Copyright 2019-present HMS Industrial Networks AB.
** Licensed under the MIT License.
********************************************************************************
** File Description:
** Public header file for the Anybus File System Interface object.
**
** Before any filesystem operations can be performed a Filesystem Interface
** (FSI) instance has to be created. The created instance is provided in
** subsequent calls to the available functions. Several instances are supported
** in parallel by the CompactCom (typically 4 but may differ).
**
** This implementation supports up to ANB_FSI_MAX_CONCURRENT_OPERATIONS
** concurrent operations (outstanding commands waiting for a response). The
** internal resources tied to an operation can be re-used once the completion
** callback is invoked.
********************************************************************************
*/

#ifndef ANB_FSI_OBJ_H
#define ANB_FSI_OBJ_H

#include "../../src/abcc_api_config.h"

#if ANB_FSI_OBJ_ENABLE

#include "abcc.h"
#include "abp_fsi.h"

/*******************************************************************************
** Public constants
********************************************************************************
*/

/*******************************************************************************
** Public typedefs
********************************************************************************
*/

/*------------------------------------------------------------------------------
** Directory entry information. Used by ANB_FSI_DirectoryRead().
**------------------------------------------------------------------------------
*/
typedef struct
{
   UINT32   lSize; /* Size of entry in octets. */
   UINT8    bFlags; /* See ABP_FSI_DIRECTORY_READ_* in abp_fsi.h for details. */
   char     acName[ ABP_FSI_MAX_PATH_LENGTH + 1 ]; /* '+1' for terminating NUL. */
}
ANB_FSI_DirEntryType;

/*------------------------------------------------------------------------------
** Completion callback for the FSI operations.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance that the FSI command targeted, if applicable.
**    eMsgResult - Result of the FSI command.
**    bFsiError  - Object-specific error code (ABP_FSI_ERR_...) if 'eMsgResult'
**                 was ABP_ERR_OBJ_SPECIFIC.
** Returns:
**    -
**------------------------------------------------------------------------------
*/
typedef void (*ANB_FSI_CompletionCbfType)( UINT16 iInstance, ABP_MsgErrorCodeType eMsgResult, UINT8 bFsiError );

#if ANB_FSI_WRITE_FILE_ENABLED
/*------------------------------------------------------------------------------
** Result of a complete file write, see ANB_FSI_WriteFile().
**------------------------------------------------------------------------------
*/
typedef enum
{
   ANB_FSI_WRITE_FILE_OK = 0,        /* File written completely. */
   ANB_FSI_WRITE_FILE_MODULE_ERROR,  /* The module rejected a command. */
   ANB_FSI_WRITE_FILE_SOURCE_ERROR,  /* The read callback failed or overran. */
   ANB_FSI_WRITE_FILE_NO_RESOURCES,  /* A command could not be sent. */
   ANB_FSI_WRITE_FILE_FILE_EXISTS,   /* File exists, overwrite not allowed. */
   ANB_FSI_WRITE_FILE_ABORTED,       /* Stopped by Abort, file deleted. */
   ANB_FSI_WRITE_FILE_MODULE_RESET   /* Module restarted, file may remain. */
}
ANB_FSI_WriteFileResultType;

/*------------------------------------------------------------------------------
** Flags for ANB_FSI_WriteFile(). Combine with
** bitwise OR. All other bits are reserved for future use and must be 0,
** otherwise the call is rejected with ABCC_EC_PARAMETER_NOT_VALID.
**------------------------------------------------------------------------------
*/
/*
** Replace the file if it already exists. Without this flag the transfer ends
** with ANB_FSI_WRITE_FILE_FILE_EXISTS.
*/
#define ANB_FSI_WRITE_FILE_OVERWRITE      ( 0x0001 )
/*
** Do not change the SPI message fragment size for the transfer, so the SPI
** frame size stays constant. Only relevant if
** ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN is enabled, otherwise ignored.
*/
#define ANB_FSI_WRITE_FILE_KEEP_FRAG      ( 0x0002 )

/*------------------------------------------------------------------------------
** Completion callback for ANB_FSI_WriteFile().
** Called once when the transfer has ended, after the file has been closed and
** the FSI instance deleted. A new transfer may be started from the callback.
** It is always called from ABCC_API_Run() (see ANB_FSI_WriteFileRun()), never
** from within ANB_FSI_WriteFile(), ANB_FSI_WriteFileAbort() or
** ANB_FSI_WriteFileBufferDone().
**
** If the transfer did not complete successfully, the partially written file
** is deleted from the module (best effort). A file that existed before is not
** deleted unless it was replaced (ANB_FSI_WRITE_FILE_OVERWRITE).
**
** If the driver is restarted during the transfer (ABCC_API_Restart()), the
** module and its FSI instance are gone, no clean up is possible. 'eResult' is
** then ANB_FSI_WRITE_FILE_MODULE_RESET, and a partially written file may remain
** in the module. With a read callback, the done callback is called after the
** application has returned the buffer with ANB_FSI_WriteFileBufferDone(), as
** the buffer is not released while the application owns it.
**
** If ANB_FSI_WriteFileAbort() is called after all data has been written, the
** abort has no effect. The file is kept and 'eResult' is
** ANB_FSI_WRITE_FILE_OK. To delete it anyway, the application has to do that
** separately.
**------------------------------------------------------------------------------
** Arguments:
**    pxContext     - User context pointer passed to ANB_FSI_WriteFile().
**    eResult       - Result of the transfer.
**    eMsgResult    - Error code of the first failed FSI command if 'eResult' is
**                    ANB_FSI_WRITE_FILE_MODULE_ERROR, otherwise
**                    ABP_ERR_NO_ERROR.
**    bFsiError     - Object-specific error code (ABP_FSI_ERR_...) if
**                    'eMsgResult' is ABP_ERR_OBJ_SPECIFIC, otherwise 0.
**    lBytesWritten - Number of octets the module has accepted. Valid also if
**                    the transfer failed or was aborted.
** Returns:
**    -
**------------------------------------------------------------------------------
*/
typedef void (*ANB_FSI_WriteFileDoneCbfType)( void* pxContext, ANB_FSI_WriteFileResultType eResult, ABP_MsgErrorCodeType eMsgResult, UINT8 bFsiError, UINT32 lBytesWritten );

#if ANB_FSI_WRITE_FILE_CBF_ENABLED
/*------------------------------------------------------------------------------
** Return value of the read callback of ANB_FSI_WriteFile().
**------------------------------------------------------------------------------
*/
typedef enum
{
   ANB_FSI_WRITE_FILE_READ_ERROR = 0,  /* The data could not be read. */
   ANB_FSI_WRITE_FILE_READ_DONE,       /* The buffer has been filled. */
   ANB_FSI_WRITE_FILE_READ_PENDING     /* The application fills the buffer. */
}
ANB_FSI_WriteFileReadResultType;

/*------------------------------------------------------------------------------
** Read callback for ANB_FSI_WriteFile(). Provides the data to write in
** blocks.
**
** The callback either fills the buffer before it returns, or it takes the
** ownership of the buffer and returns it later with
** ANB_FSI_WriteFileBufferDone(). The latter allows the data to be fetched
** asynchronously, for example from an external flash with DMA, without
** blocking the driver.
**
** On platforms with 16 bit chars (ABCC_SYS_16_BIT_CHAR), the destination buffer
** is octet packed: two octets per 16 bit element, the first octet in the low
** byte. All bits of the buffer are sent to the module. 'iMaxSize' and 'piSize'
** count octets. ABCC_PORT_CopyOctets() can be used to store octets.
**
** The destination buffer is an internal static buffer of ABCC_CFG_MAX_MSG_SIZE
** octets. It is needed because the module may accept less data than sent in a
** FileWrite command, and the callback cannot be rewound: the data that has not
** been accepted stays in the buffer and is sent first. The callback is called
** again only when the module has accepted all data of the previous call. The
** application owns the buffer from the call until the callback returns
** ANB_FSI_WRITE_FILE_READ_DONE or ANB_FSI_WRITE_FILE_READ_ERROR, or until
** ANB_FSI_WriteFileBufferDone() has been called after the callback started
** to take the buffer over (ANB_FSI_WRITE_FILE_READ_PENDING). It must not be
** used after that.
**
** A magic cookie behind the buffer detects writes beyond 'iMaxSize'. It is
** checked when the buffer is returned. If it is damaged, a fatal event
** (ABCC_EC_MSG_BUFFER_CORRUPTED) is logged, as other memory is damaged as well,
** and the transfer is ended with ANB_FSI_WRITE_FILE_SOURCE_ERROR. If the
** callback reports a size larger than 'iMaxSize', or the application does so
** in ANB_FSI_WriteFileBufferDone(), a warning is logged and the transfer is
** ended with ANB_FSI_WRITE_FILE_SOURCE_ERROR.
**------------------------------------------------------------------------------
** Arguments:
**    pxContext - User context pointer passed to ANB_FSI_WriteFile().
**    pxDest    - Destination buffer for the next block of data. Its element
**                type depends on the platform: UINT8 (one octet per element),
**                or UINT16 (two octets per element, packed) if
**                ABCC_SYS_16_BIT_CHAR is defined.
**    iMaxSize  - Size of the destination buffer in octets.
**    piSize    - Pointer to UINT16, set this to the number of octets stored in
**                the buffer (1..iMaxSize) if ANB_FSI_WRITE_FILE_READ_DONE is
**                returned. Set to 0 when the end of the data has been reached.
**                Not used if another value is returned.
** Returns:
**    ANB_FSI_WRITE_FILE_READ_DONE if the buffer has been filled and '*piSize'
**    is set.
**    ANB_FSI_WRITE_FILE_READ_PENDING if the application has taken over the
**    buffer and fills it later. The transfer waits until the application calls
**    ANB_FSI_WriteFileBufferDone().
**    ANB_FSI_WRITE_FILE_READ_ERROR if the data could not be read. The transfer
**    is then ended with ANB_FSI_WRITE_FILE_SOURCE_ERROR. Any other value is
**    handled as an error.
**------------------------------------------------------------------------------
*/
typedef ANB_FSI_WriteFileReadResultType (*ANB_FSI_WriteFileReadCbfType)( void* pxContext, void* pxDest, UINT16 iMaxSize, UINT16* piSize );
#endif /* ANB_FSI_WRITE_FILE_CBF_ENABLED */
#endif /* ANB_FSI_WRITE_FILE_ENABLED */

/*******************************************************************************
** Public globals
********************************************************************************
*/

/*******************************************************************************
** Public services
********************************************************************************
*/

/*------------------------------------------------------------------------------
** Clear FSI object bookkeeping data at startup.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    -
**------------------------------------------------------------------------------
*/
EXTFUNC void ANB_FSI_Init( void );

/*------------------------------------------------------------------------------
** Create an FSI instance. Must be performed before any other file/directory
** operations are possible. The instance returned in the callback is used in
** subsequent FSI calls.
**
** The instance has to be deleted to free up resources within the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**    pnCallback - Completion callback. If the command was successfull the
**                 instance number of the new instance is reported via the
**                 callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_Create( ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Deletes an FSI instance.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to delete.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_Delete( UINT16 iInstance, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Opens a file.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pacName    - Path + name of the file to open, relative to the current path.
**    bMode      - Mode, see "ABP_FSI_FILE_OPEN_..." in "abp_fsi.h".
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileOpen( UINT16 iInstance, char* pacName, UINT8 bMode, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Closes a file.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    plFileSize - Pointer to UINT32, the size of the file will be stored here
**                 on completion.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileClose( UINT16 iInstance, UINT32* plFileSize, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Delete a file.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pacName    - Path + name of the file to delete, relative to the current
**                 path.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileDelete( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Copy a file.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pacSrc     - Path + name of the source file, relative to the current path.
**    pacDest    - Path + name of the destination file, relative to the current
**                 path.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileCopy( UINT16 iInstance, char* pacSrc, char* pacDest, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Rename a file.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pacOld     - Old path + name, relative to the current path.
**    pacNew     - New path + name, relative to the current path.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileRename( UINT16 iInstance, char* pacOld, char* pacNew, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Read data from a file.
**
** Note that multiple reads may be required to read the complete file. When
** the actual read size equals 0 EOF (end of file) has been reached.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pbDest     - Pointer to local destination buffer.
**    iReqSize   - Requested size to read.
**    piActSize  - Pointer to UINT16, actual size read will be stored here on
**                 completion.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileRead( UINT16 iInstance, UINT8* pbDest, UINT16 iReqSize, UINT16* piActSize, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Read data from a file, extended version of ANB_FSI_FileRead().
**
** The data can be stored in a native or in an octet packed buffer. This matters
** on platforms with 16 bit chars (ABCC_SYS_16_BIT_CHAR): native means one octet
** per UINT8 element, packed means two octets per 16 bit element. On other
** platforms both formats are the same. ANB_FSI_FileRead() is the same as this
** function with 'iDestOctetOffset' 0 and 'fPacked' FALSE.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance        - FSI instance number to use.
**    pxDest           - Pointer to local destination buffer.
**    iDestOctetOffset - Octet offset in the destination buffer where the data
**                       is stored. Only used if 'fPacked' is TRUE.
**    fPacked          - TRUE if the destination buffer is octet packed, FALSE
**                       if it is in native format.
**    iReqSize         - Requested size to read in octets.
**    piActSize        - Pointer to UINT16, actual size read in octets will be
**                       stored here on completion.
**    pnCallback       - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileReadExt( UINT16 iInstance, void* pxDest, UINT16 iDestOctetOffset, BOOL fPacked, UINT16 iReqSize, UINT16* piActSize, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Write data to a file.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pbSrc      - Pointer to local source buffer.
**    iReqSize   - Requested size to write.
**    piActSize  - Pointer to UINT16, actual size written will be stored here on
**                 completion.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileWrite( UINT16 iInstance, UINT8* pbSrc, UINT16 iReqSize, UINT16* piActSize, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Write data to a file, extended version of ANB_FSI_FileWrite().
**
** The data can be taken from a native or from an octet packed buffer, see
** ANB_FSI_FileReadExt(). ANB_FSI_FileWrite() is the same as this function with
** 'iSrcOctetOffset' 0 and 'fPacked' FALSE.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance       - FSI instance number to use.
**    pxSrc           - Pointer to local source buffer.
**    iSrcOctetOffset - Octet offset in the source buffer where the data starts.
**                      Only used if 'fPacked' is TRUE.
**    fPacked         - TRUE if the source buffer is octet packed, FALSE if it
**                      is in native format.
**    iReqSize        - Requested size to write in octets.
**    piActSize       - Pointer to UINT16, actual size written in octets will be
**                      stored here on completion.
**    pnCallback      - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_FileWriteExt( UINT16 iInstance, const void* pxSrc, UINT16 iSrcOctetOffset, BOOL fPacked, UINT16 iReqSize, UINT16* piActSize, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Open a directory.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pacName    - Path + name of the directory, relative to the current path.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_DirectoryOpen( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Close a directory.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_DirectoryClose( UINT16 iInstance, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Delete a directory
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pacName    - Path + name of the directory to open, relative to the current
**                 path.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_DirectoryDelete( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Read a directory entry.
**
** A directory may contain multiple entries with the next entry being returned
** in the completion callback for each call to this function. As long as the
** name in the directory entry has a non-zero length there are more entries in
** the directory.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    psDest     - Pointer to "ANB_FSI_DirEntryType" structure, directory data
**                 will be stored here on completion.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_DirectoryRead( UINT16 iInstance, ANB_FSI_DirEntryType* psDest, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Create a directory.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pacName    - Path + name of the directory to create, relative to the
**                 current path.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_DirectoryCreate( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback );

/*------------------------------------------------------------------------------
** Change the current directory.
**------------------------------------------------------------------------------
** Arguments:
**    iInstance  - FSI instance number to use.
**    pacName    - Path + name of the directory to change to, relative to the
**                 current path.
**    pnCallback - Completion callback.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_PARAMETER_NOT_VALID, ABCC_EC_NO_RESOURCES or
**    ABCC_EC_OUT_OF_MSG_BUFFERS on failure.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_DirectoryChange( UINT16 iInstance, char* pacName, ANB_FSI_CompletionCbfType pnCallback );

#if ANB_FSI_WRITE_FILE_ENABLED
/*------------------------------------------------------------------------------
** Write a complete file to the file system of the module with a single call,
** for example a module firmware file.
**
** The function creates an FSI instance, checks if the file exists, opens the
** file for writing, writes the data in blocks, closes the file and deletes the
** instance. The operation is asynchronous, the result is reported in the done
** callback. Only one transfer can be active at a time.
**
** The data source is selected at compile time with
** ANB_FSI_WRITE_FILE_CBF_ENABLED, which also defines the parameters:
** - 0 (default): the data is a memory buffer ('pxData' and 'lSize').
** - 1: the data is provided block by block by a read callback ('pnRead'). The
**   data does not need to be available in memory as a whole. The callback is
**   called each time a new block is needed, from ABCC_API_Run(). It must not
**   block for long. It is not called again until the module has accepted all
**   data of the previous block. Data that is only partly accepted is kept in an
**   internal static block buffer of ABCC_CFG_MAX_MSG_SIZE octets. The memory
**   buffer source does not need this buffer, as it is copied directly into the
**   messages.
**
** The file name, the data buffer and the context must remain valid and
** unchanged until the done callback has been called.
**
** The responses of the module only select the next step. The next command is
** sent by ABCC_API_Run() (ANB_FSI_WriteFileRun()), after the message buffer of
** the response has been released. This includes the first command (Create),
** this function only starts the transfer. If a command cannot be sent for
** lack of message buffers or other resources, it is tried again at the next
** call of ABCC_API_Run(), up to
** ANB_FSI_WRITE_FILE_SEND_RETRIES times (default 0, see abcc_api_config.h).
** After that the transfer ends with ANB_FSI_WRITE_FILE_NO_RESOURCES. The
** clean up (close and delete the file, delete the instance) can fail for the
** same reason, a file or an instance may then remain in the module. As the
** commands are sent after the buffer of the response has been released, one
** free message buffer is sufficient for the transfer.
**
** This function, ANB_FSI_WriteFileAbort() and ANB_FSI_WriteFileBufferDone() may
** be called from any context, as long as the critical sections of the driver
** are implemented as required for that (ABCC_PORT_EnterCritical() and
** ABCC_PORT_ExitCritical(), see abcc_port.h). The callbacks are always called
** from ABCC_API_Run(). It is simplest to use all of them from the same context
** as ABCC_API_Run().
**
** On platforms with 16 bit chars (ABCC_SYS_16_BIT_CHAR) a data buffer is octet
** packed, two octets per UINT16, and 'lSize' counts octets.
**
** If the file already exists the transfer ends with
** ANB_FSI_WRITE_FILE_FILE_EXISTS and the file is left untouched,
** unless ANB_FSI_WRITE_FILE_OVERWRITE is set in 'iFlags'. The existing file is
** then deleted before the new one is written. The check opens the file for
** reading: a failing open is taken as "file does not exist", as the module does
** not report the reason.
**
** If ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN is enabled, the SPI message fragment
** size is set to ABCC_CFG_SPI_MAX_MSG_FRAG_LEN for the duration of the transfer
** and set back to the previous value, as given by ABCC_GetMsgFragSize(), before
** the done callback is called. This can be suppressed with
** ANB_FSI_WRITE_FILE_KEEP_FRAG, to keep the SPI frame size constant. The
** application should not change the fragment size while a transfer is active.
**------------------------------------------------------------------------------
** Arguments:
**    pacName   - Path + name of the file, relative to the current path.
**    iFlags    - Bitwise OR of ANB_FSI_WRITE_FILE_OVERWRITE and
**                ANB_FSI_WRITE_FILE_KEEP_FRAG. Reserved bits must be 0.
**    pxData    - Pointer to the data to write (memory buffer source only).
**    lSize     - Number of octets to write (> 0, memory buffer source only).
**    pnRead    - Read callback providing the data (read callback source
**                only).
**    pxContext - User context pointer, passed to the read callback and to the
**                done callback. May be NULL.
**    pnDone    - Done callback.
** Returns:
**    ABCC_EC_NO_ERROR if the transfer was started, the result is then reported
**    via the done callback.
**    ABCC_EC_UNEXPECTED_NULL_PTR if 'pacName', 'pnDone', 'pxData' (memory
**    buffer source) or 'pnRead' (read callback source) is NULL.
**    ABCC_EC_PARAMETER_NOT_VALID if the file name is not valid, 'lSize' is 0 or
**    reserved flags are set.
**    ABCC_EC_NO_RESOURCES if a transfer is already active.
**    The done callback is not called if an error is returned.
**------------------------------------------------------------------------------
*/
#if ANB_FSI_WRITE_FILE_CBF_ENABLED
EXTFUNC ABCC_ErrorCodeType ANB_FSI_WriteFile( char* pacName, UINT16 iFlags, ANB_FSI_WriteFileReadCbfType pnRead, void* pxContext, ANB_FSI_WriteFileDoneCbfType pnDone );
#else
EXTFUNC ABCC_ErrorCodeType ANB_FSI_WriteFile( char* pacName, UINT16 iFlags, const void* pxData, UINT32 lSize, void* pxContext, ANB_FSI_WriteFileDoneCbfType pnDone );
#endif

#if ANB_FSI_WRITE_FILE_CBF_ENABLED
/*------------------------------------------------------------------------------
** Return the buffer to the driver after the read callback of
** ANB_FSI_WriteFile() has returned ANB_FSI_WRITE_FILE_READ_PENDING and the
** application has filled the buffer.
**
** The transfer continues at the next call of ABCC_API_Run(). This function
** only hands the buffer back, it neither sends a command nor calls a callback.
** It may be called from any context (see ANB_FSI_WriteFile() for the
** requirements), for example from the completion interrupt of a DMA transfer.
** It can be called as soon as the read callback has been called, also before
** the callback has returned ANB_FSI_WRITE_FILE_READ_PENDING, for example if
** the completion interrupt of a DMA transfer started by the callback comes
** early. The completion is not lost. It is only used if the callback returns
** ANB_FSI_WRITE_FILE_READ_PENDING. If the callback returns
** ANB_FSI_WRITE_FILE_READ_DONE or ANB_FSI_WRITE_FILE_READ_ERROR, a call from
** within the callback has no effect. If no buffer is owned, the call is
** rejected with ABCC_EC_INCORRECT_STATE.
**
** If the transfer is aborted while the application owns the buffer, the abort
** takes effect when this function is called.
**------------------------------------------------------------------------------
** Arguments:
**    fSuccess - TRUE if the buffer has been filled, FALSE if the data could not
**               be read. The transfer is then ended with
**               ANB_FSI_WRITE_FILE_SOURCE_ERROR.
**    iSize    - Number of octets stored in the buffer (1..iMaxSize of the read
**               callback), 0 if the end of the data has been reached. Not used
**               if 'fSuccess' is FALSE.
** Returns:
**    ABCC_EC_NO_ERROR on success.
**    ABCC_EC_INCORRECT_STATE if the application does not own a buffer.
**    ABCC_EC_PARAMETER_NOT_VALID if 'iSize' is larger than 'iMaxSize'. A
**    warning is logged and the transfer is ended with
**    ANB_FSI_WRITE_FILE_SOURCE_ERROR, as for a read callback that reports a too
**    large size.
**    ABCC_EC_MSG_BUFFER_CORRUPTED if the application has written beyond the
**    buffer (magic cookie damaged). A fatal event is logged, and the transfer
**    is ended with ANB_FSI_WRITE_FILE_SOURCE_ERROR.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_WriteFileBufferDone( BOOL fSuccess, UINT16 iSize );
#endif /* ANB_FSI_WRITE_FILE_CBF_ENABLED */

/*------------------------------------------------------------------------------
** Abort a running ANB_FSI_WriteFile() transfer.
**
** The command that is already sent to the module is completed first. After
** that the file is closed and the partially written file deleted, the FSI
** instance is deleted and the done callback is called with
** ANB_FSI_WRITE_FILE_ABORTED. The done callback is called from
** ABCC_API_Run(), not from this function. A file that existed before is not
** deleted unless it was replaced (ANB_FSI_WRITE_FILE_OVERWRITE).
**
** Only an incomplete file is deleted. Once all data has been written, the
** file is complete and is kept: the call is refused, and the done callback
** reports ANB_FSI_WRITE_FILE_OK. With a memory buffer as source this is the
** case when the last block has been accepted by the module. With a read
** callback it is the case when the callback has reported the end (size 0).
** A complete file that is not wanted has to be deleted by the application
** with a separate FSI command.
**
** If the application owns the buffer of the read callback (see
** ANB_FSI_WriteFileBufferDone()), the abort takes effect when the buffer has
** been returned.
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    ABCC_EC_NO_ERROR if the abort was requested.
**    ABCC_EC_INCORRECT_STATE if no transfer is active, all data has been
**    written, or the transfer has ended and the done callback is about to be
**    called.
**------------------------------------------------------------------------------
*/
EXTFUNC ABCC_ErrorCodeType ANB_FSI_WriteFileAbort( void );

/*------------------------------------------------------------------------------
** Execute the next step of a running ANB_FSI_WriteFile() transfer: send the
** next command, call the read callback and call the done callback. This
** function is called by ABCC_API_Run(). The application does not call it.
**
** The responses of the module only select the next step. The commands are sent
** from here, so that the message buffer of a response has been released before
** the next command is sent, and a command that cannot be sent for lack of
** resources can be tried again (see ANB_FSI_WRITE_FILE_SEND_RETRIES).
**------------------------------------------------------------------------------
** Arguments:
**    -
** Returns:
**    -
**------------------------------------------------------------------------------
*/
EXTFUNC void ANB_FSI_WriteFileRun( void );
#endif /* ANB_FSI_WRITE_FILE_ENABLED */

#endif /* ANB_FSI_OBJ_ENABLE */

#endif  /* inclusion lock */
