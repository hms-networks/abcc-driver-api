/*******************************************************************************
** Copyright 2026-present HMS Industrial Networks AB.
** Licensed under the MIT License.
********************************************************************************
** File Description:
** File with templates for the callback functions that the ABCC driver API
** calls to fetch or store host application data, e.g. the attributes of the
** Application Object (0xFF) and of the network specific host objects. The
** callbacks are referenced by the command handler lookup table
** (ABCC_API_COMMAND_RESPONSE_LIST in abcc_driver_config.h, macros in
** abcc_api_command_handler_lookup.h).
**
** This file is not intended to be compiled as it is. The whole file is
** masked by one global #if 0 and only contains templates. Each function starts
** with an #error directive, so that every function that is used has to be
** ported deliberately after it has been copied out of the masked file. The
** functions are grouped by object:
**    - Application Object (0xFF) and network independent attributes
**    - PROFIBUS DP-V1 (0xFD)
**    - DeviceNet (0xFC)
**    - CANopen (0xFB)
**    - Modbus (0xFA)
**    - Ethernet (0xF9)
**    - EtherNet/IP (0xF8)
**    - CC-Link (0xF7)
**    - PROFINET IO (0xF6)
**    - EtherCAT (0xF5)
**    - BACnet (0xEF)
**    - Sync (0xEE)
**    - POWERLINK (0xE9)
**    - CC-Link IE Field (0xE6)
**    - OPC UA (0xE3)
**    - CC-Link IE TSN (0xE1)
**
** How to use this file:
** 1. Copy the functions of the objects that are needed for the supported
**    networks to your own source file (outside of the #if 0 block). Remove all
**    other functions.
** 2. Replace each "PORTING ALERT!" comment and each "TODO" placeholder with
**    code that fetches, generates or stores the value described in the
**    function header, then remove the #error directive.
** 3. Make sure the corresponding ..._CBFUNC macro is listed in
**    ABCC_API_COMMAND_RESPONSE_LIST in abcc_driver_config.h. Callbacks which
**    are not listed are never called by the driver.
**
** Each function header gives the object, instance and attribute number the
** callback belongs to. The "_Get" functions return the value to the module,
** the "_Set" functions are used to hand a value from the module to the host
** application. For the simplest working example, refer to
** implemented_callback_functions.c.
**
** Error reporting: The "_Get", "_Set" and "_GetEnumString" callbacks can report
** an error to the module, e.g. that a value is out of range or that an
** attribute cannot be read in the current state. This requires that
** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1 (abcc_api_config.h). The
** callback then calls ABCC_API_SetCbfError() before it returns, and the driver
** API answers the command with an error response instead of the normal
** response. The error code is an ABP error code, optionally with an object
** specific error code (ABP_ERR_OBJ_SPECIFIC). The prototypes of the callbacks
** are the same as shown in this file. Example in a "_Set" callback:
**
**    ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 );
**
** See abcc_api.h for the details, also for attributes with variable data size.
********************************************************************************
*/

/*
** NOTE: This file only contains templates and is not intended to be compiled
** as it is. Everything below is therefore masked by the following #if 0, which
** ends at the end of the file. Do not remove it. Copy the functions you need
** to your own source file instead, where they are active.
*/
#if 0

/*------------------------------------------------------------------------------
** Callback function to perform a reset of the device, requested by the network.
**------------------------------------------------------------------------------
** Arguments:
**       eResetType - The type of reset to be performed.
**          ABP_RESET_POWER_ON                 - Power-on reset
**          ABP_RESET_FACTORY_DEFAULT          - Factory default reset
**          ABP_RESET_POWER_ON_FACTORY_DEFAULT - Power-on + Factory reset
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfApplicationObj_Reset( ABP_ResetType eResetType )
{
   #error "ABCC_CbfApplicationObj_Reset()" has not been ported!

   if( ( eResetType == ABP_RESET_FACTORY_DEFAULT ) ||
       ( eResetType == ABP_RESET_POWER_ON_FACTORY_DEFAULT ) )
   {
      /*
      ** PORTING ALERT!
      **
      ** Restore any relevant NVS parameters to their factory defaults, i.e.
      ** field-configurable settings and similar, so that the host application
      ** device returns to an 'as shipped' state.
      */
   }

   if( ( eResetType == ABP_RESET_POWER_ON ) ||
       ( eResetType == ABP_RESET_POWER_ON_FACTORY_DEFAULT ) )
   {
      /*
      ** PORTING ALERT!
      **
      ** If any other software parts needs to be prepared for restart of the
      ** ABCC, this is the time to do that.
      */

      ABCC_API_Restart();
   }

   return;
}

/*------------------------------------------------------------------------------
** Callback function to accept or decline a reset of the device, requested by
** the network. This is only a request and not the command to perform the actual
** reset.
**------------------------------------------------------------------------------
** Arguments:
**       eResetType - The type of reset that is requested.
**          ABP_RESET_POWER_ON                 - Power-on reset
**          ABP_RESET_FACTORY_DEFAULT          - Factory default reset
**          ABP_RESET_POWER_ON_FACTORY_DEFAULT - Power-on + Factory reset
**
** Returns:
**       True:  The reset request is accepted and a reset command of the type
**              specified in argument eResetType can be sent by the CompactCom.
**       False: The reset request is declined and no reset command shall be sent
**              by the CompactCom.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfApplicationObj_ResetRequest( ABP_ResetType eResetType )
{
   #error "ABCC_CbfApplicationObj_ResetRequest()" has not been ported!

   BOOL8 fResetAck = TRUE;

   if( ( eResetType == ABP_RESET_FACTORY_DEFAULT ) ||
       ( eResetType == ABP_RESET_POWER_ON_FACTORY_DEFAULT ) )
   {
      /*
      ** PORTING ALERT!
      **
      ** The automation network has requested a 'set factory defaults', if
      ** the host application is not in a state where this can be executed
      ** this function should return 'FALSE'.
      */
      if( /* TODO */ )
      {
         fResetAck = FALSE;
      }
   }

   if( ( eResetType == ABP_RESET_POWER_ON ) ||
       ( eResetType == ABP_RESET_POWER_ON_FACTORY_DEFAULT ) )
   {
      /*
      ** PORTING ALERT!
      **
      ** The automation network has requested a 'power cycle', if the host
      ** application is not in a state where this can be executed this
      ** function should return 'FALSE'.
      */
      if( /* TODO */ )
      {
         fResetAck = FALSE;
      }
   }

   return( fResetAck );
}

/*------------------------------------------------------------------------------
** Callback function to provide whether the device is configured from it's
** out-of-box (default) values or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  The device is configured.
**       False: The device is in out-of-box (default) state.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfApplicationObjConfigured_Get( void )
{
   #error "ABCC_CbfApplicationObjConfigured_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Configured', and return that.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x01.
   */

   BOOL8 fConfigured;

   fConfigured = /* TODO */;

   return( fConfigured );
}

/*------------------------------------------------------------------------------
** Callback function to provide the supported languages of the device to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed ENUM array with
**                         little-endian byte order shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjSupportedLang_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfApplicationObjSupportedLang_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Supported languages', write that to the
   ** data buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x02.
   */

   UINT16 iOffset;

   iOffset = 0;
   while( /* TODO */ )
   {
      ABCC_SetData8( pvPackedArrDest, /* TODO */, iOffset );
      iOffset += ABP_UINT8_SIZEOF;
   }

   return( iOffset );
}

/*------------------------------------------------------------------------------
** Callback function to provide the language strings supported by the device.
**------------------------------------------------------------------------------
** Arguments:
**       bEnumValue     - The enum value of the requested string.
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       True:  Enumeration value is in range (supported).
**       False: Enumeration value is out of range (not supported).
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfApplicationObjSupportedLang_GetEnumString( UINT8 bEnumValue, char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfApplicationObjSupportedLang_GetEnumString()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Supported languages', write that to the
   ** data buffer given by "pcPackedStrDest", and return TRUE if this was successful.
   ** Unlike the ordinary string callbacks, this callback returns only a
   ** boolean; The Command Handler determines the response length with strlen().
   ** Copying only iStrLen bytes leaves the destination unterminated, so reused
   ** message-buffer contents can be included in the response or read past the
   ** buffer.
   ** Please reserve space for and explicitly write a NUL terminator before
   ** returning TRUE.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x02.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT8  bIndex;
   UINT16 iStrLen;

   for( bIndex = 0; /* TODO */; bIndex++ )
   {
      if( /* TODO */[ bIndex ] == bEnumValue )
      {
         iStrLen = (UINT16)strlen( /* TODO */[ bIndex ] );
         if( iStrLen >= iBuffSizeBytes )
         {
            return( FALSE );
         }
         ABCC_SetString( pcPackedStrDest, /* TODO */[ bIndex ], iStrLen, 0 );
         ABCC_SetData8( pcPackedStrDest, 0, iStrLen );

         return( TRUE );
      }
   }

   return( FALSE );
}

/*------------------------------------------------------------------------------
** Callback function to provide the device's serial number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Serial number of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfApplicationObjSerialNum_Get( void )
{
   #error "ABCC_CbfApplicationObjSerialNum_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Serial number', and return that.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x03.
   */

   UINT32 lSerialNumber;

   lSerialNumber = /* TODO */;

   return( lSerialNumber );
}

/*------------------------------------------------------------------------------
** Callback function to provide the parameter control sum. The parameter control
** sum can help improving startup time on some network protocols.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed UINT8 array of
**                         maximum length 16 (size 16 in bytes) and
**                         little-endian byte order shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes. Expect this to be 16.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjParamControlSum_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfApplicationObjParamControlSum_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Parameter control sum', write that to the
   ** data buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x04.
   */

   UINT8 abParamControlSum[ ABP_APP_IA_PAR_CRTL_SUM_DS ];

   abParamControlSum[  0 ] = /* TODO */;
   abParamControlSum[  1 ] = /* TODO */;
   abParamControlSum[  2 ] = /* TODO */;
   abParamControlSum[  3 ] = /* TODO */;
   abParamControlSum[  4 ] = /* TODO */;
   abParamControlSum[  5 ] = /* TODO */;
   abParamControlSum[  6 ] = /* TODO */;
   abParamControlSum[  7 ] = /* TODO */;
   abParamControlSum[  8 ] = /* TODO */;
   abParamControlSum[  9 ] = /* TODO */;
   abParamControlSum[ 10 ] = /* TODO */;
   abParamControlSum[ 11 ] = /* TODO */;
   abParamControlSum[ 12 ] = /* TODO */;
   abParamControlSum[ 13 ] = /* TODO */;
   abParamControlSum[ 14 ] = /* TODO */;
   abParamControlSum[ 15 ] = /* TODO */;

   ABCC_SetString( pvPackedArrDest,
                   (char*)abParamControlSum,
                   ABP_APP_IA_PAR_CRTL_SUM_DS,
                   0 );

   return( ABP_APP_IA_PAR_CRTL_SUM_DS );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Firmware Available flag that is stored in
** non-volatile storage on the device.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  New firmware image in the CompactCom candidate area.
**       False: No new firmware image in the CompactCom candidate area.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfApplicationObjFirmwareAvailable_Get( void )
{
   #error "ABCC_CbfApplicationObjFirmwareAvailable_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Candidate firmware available', and return
   ** that.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x05.
   */

   BOOL8 fCandFirmwareAvailable;

   fCandFirmwareAvailable = /* TODO */;

   return( fCandFirmwareAvailable );
}

/*------------------------------------------------------------------------------
** Callback function to set the Firmware Available flag in non-volatile storage
** on the device.
**------------------------------------------------------------------------------
** Arguments:
**       fValue - Firmware Available flag.
**         True:  New firmware image in the CompactCom candidate area.
**         False: No new firmware image in the CompactCom candidate area.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfApplicationObjFirmwareAvailable_Set( BOOL8 fValue )
{
   #error "ABCC_CbfApplicationObjFirmwareAvailable_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Candidate firmware available' to local storage.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x05.
   */

   /* TODO */ = fValue;

   return;
}

/*------------------------------------------------------------------------------
** Callback function to state whether the network address is configurable via
** hardware, such as switches or similar. This information is required by some
** network protocols, e.g., EtherNet/IP.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Address of the module is configurable via hardware switches.
**       False: Address of the module is not hardware configurable.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfApplicationObjHWConfAddress_Get( void )
{
   #error "ABCC_CbfApplicationObjHWConfAddress_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Hardware configurable address', and return
   ** that.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x06.
   */

   BOOL8 fHardwareConfigurableAddress;

   fHardwareConfigurableAddress = /* TODO */;

   return( fHardwareConfigurableAddress );
}

/*------------------------------------------------------------------------------
** Callback function to provide the network-independent vendor name to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfApplicationObjVendorName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x08.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the network-independent product name to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjProductName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfApplicationObjProductName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product name', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x09.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the firmware version of the device.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed UINT8 array of
**                         length 3 (size 3 in bytes) and little-endian byte
**                         order shall be written. The most significant byte
**                         is the major version, the middle is the minor
**                         version, and the least significant is the build
**                         version. Use APPL_FwVersionType as assistance.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the array in bytes, always 3 in this case. Needed for internal
**       logic of the driver.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjFWVersion_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfApplicationObjFWVersion_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Firmware version', write that to the data
   ** buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x0A.
   */

   UINT8 bMajor;
   UINT8 bMinor;
   UINT8 bBuild;

   bMajor = /* TODO */;
   bMinor = /* TODO */;
   bBuild = /* TODO */;

   ABCC_SetData8( pvPackedArrDest, bMajor, 0 );
   ABCC_SetData8( pvPackedArrDest, bMinor, 1 );
   ABCC_SetData8( pvPackedArrDest, bBuild, 2 );

   return( ABP_APP_IA_FW_VERSION_DS );
}

/*------------------------------------------------------------------------------
** Callback function to provide the hardware version of the device.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Hardware version.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjHWVersion_Get( void )
{
   #error "ABCC_CbfApplicationObjHWVersion_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Hardware version', and return that.
   **
   ** Object 0xFF, instance 0x0001, attribute 0x0B.
   */

   UINT16 iHardwareVersion;

   iHardwareVersion = /* TODO */;

   return( iHardwareVersion );
}

/*------------------------------------------------------------------------------
** PROFIBUS DP-V1 Host Object (0xFD)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to retrieve the PNO Ident Number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       PROFIBUS PNO Ident Number of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjPNOIdentNumber_Get( void )
{
   #error "ABCC_CbfProfibusObjPNOIdentNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'PNO Ident Number', and return that.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x01.
   */

   UINT16 iIdentNumber;

   iIdentNumber = /* TODO */;

   return( iIdentNumber );
}

/*------------------------------------------------------------------------------
** Callback function to provide the PROFIBUS Parametrization Data to the
** host application.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc - Pointer to buffer containing the data
**                        as a packed array of UINT8.
**       iSizeBytes    -  Size of the buffer in bytes, up to 244 bytes.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfProfibusObjPrmData_Set( void* pvPackedArrSrc, UINT16 iSizeBytes )
{
   #error "ABCC_CbfProfibusObjPrmData_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Parameterization data' to local storage.
   **
   ** The module attempts to forward the parameterization data to this
   ** attribute during network startup. Maximum 244 bytes.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x02.
   */

   UINT16 iOffset;
   UINT8 bValue;

   for( iOffset = 0; iOffset < iSizeBytes; iOffset += ABP_UINT8_SIZEOF )
   {
      ABCC_GetData8( pvPackedArrSrc, &bValue, iOffset );
      /* TODO */[ iOffset ] = bValue;
   }

   return;
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Expected Configuration Data to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data
**                         as a packed array of UINT8.
**       iBuffSizeBytes -  Size of the buffer in bytes, up to 244 bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjExpectedCfgData_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfibusObjExpectedCfgData_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Expected configuration', write that to the
   ** data buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Specifies the Expected Configuration Data, which is also used for
   ** evaluation of the Actual Configuration Data. Maximum 244 bytes. If it
   ** does not match the process data map, or does not fit into the
   ** Configuration Data Buffer, the module enters the EXCEPTION state
   ** (exception code 06h).
   **
   ** Object 0xFD, instance 0x0001, attribute 0x03.
   */

   UINT16 iOffset;

   iOffset = 0;
   while( /* TODO */ )
   {
      ABCC_SetData8( pvPackedArrDest, /* TODO */, iOffset );
      iOffset += ABP_UINT8_SIZEOF;
   }

   return( iOffset );
}

/*------------------------------------------------------------------------------
** Callback function to provide the PLC Actual Configuration Data to the
** host application for evaluation.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc - Pointer to buffer containing the data
**                        as a packed array of UINT8.
**       iSizeBytes    -  Size of the buffer in bytes, up to 244 bytes.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfProfibusObjExpectedCfgData_Set( void* pvPackedArrSrc, UINT16 iSizeBytes )
{
   #error "ABCC_CbfProfibusObjExpectedCfgData_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Expected configuration' to local storage.
   **
   ** Receives the Expected Configuration Data, which is used for evaluation of
   ** the Actual Configuration Data. Maximum 244 bytes.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x03.
   */

   UINT16 iOffset;
   UINT8 bValue;

   for( iOffset = 0; iOffset < iSizeBytes; iOffset += ABP_UINT8_SIZEOF )
   {
      ABCC_GetData8( pvPackedArrSrc, &bValue, iOffset );
      /* TODO */[ iOffset ] = bValue;
   }

   return;
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether CompactCom will support SSA or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True: SSA is enabled.
**       False: SSA is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfProfibusObjSsaEnabled_Get( void )
{
   #error "ABCC_CbfProfibusObjSsaEnabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'SSA enabled', and return that.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x04.
   */

   BOOL8 fSsaEnabled;

   fSsaEnabled = /* TODO */;

   return( fSsaEnabled );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Alarm Settings to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing a packed struct of
**                         2 x UINT8, 1 x BOOL8.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 3 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjAlarmSettings_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfibusObjAlarmSettings_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Alarm settings', write that to the data
   ** buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** The module supports the diagnostic alarm only (bit 5 of the supported
   ** alarm types). The required alarm types must be 0, and the sequence mode
   ** must be enabled (TRUE).
   **
   ** Object 0xFD, instance 0x0001, attribute 0x07.
   */

   UINT8 bSupportedAlarmTypes;
   UINT8 bRequiredAlarmTypes;
   BOOL8 fSequenceModeEnabled;

   bSupportedAlarmTypes = 0x20;
   bRequiredAlarmTypes = 0;
   fSequenceModeEnabled = TRUE;

   ABCC_SetData8( pvPackedArrDest, bSupportedAlarmTypes, 0 );
   ABCC_SetData8( pvPackedArrDest, bRequiredAlarmTypes, 1 );
   ABCC_SetData8( pvPackedArrDest, fSequenceModeEnabled, 2 );

   return( ABP_DPV1_IA_ALARM_SETTINGS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer ID.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       PROFIBUS Manufacturer ID of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjManufacturerId_Get( void )
{
   #error "ABCC_CbfProfibusObjManufacturerId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer ID', and return that.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x08.
   */

   UINT16 iManufacturerId;

   iManufacturerId = /* TODO */;

   return( iManufacturerId );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Order ID.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjOrderId_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfibusObjOrderId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Order ID', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x09.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Serial Number.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjSerialNo_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfibusObjSerialNo_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Serial Number', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x0A.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Hardware Revision.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       PROFIBUS Hardware Revision of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjHardwareRev_Get( void )
{
   #error "ABCC_CbfProfibusObjHardwareRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Hardware Revision', and return that.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x0B.
   */

   UINT16 iHardwareRevision;

   iHardwareRevision = /* TODO */;

   return( iHardwareRevision );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Software Revision.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed struct of
**                         1 x CHAR, 3 x UINT8 shall be written.
**                         Example V03.04.01 = ("\x56\x03\x04\x01").
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 4 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjSoftwareRev_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfibusObjSoftwareRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Software Revision', write that to the
   ** data buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x0C.
   */

   char cSymbol;
   UINT8 bMajorVersion;
   UINT8 bMinorVersion;
   UINT8 bInternalChange;

   cSymbol = /* TODO */;
   bMajorVersion = /* TODO */;
   bMinorVersion = /* TODO */;
   bInternalChange = /* TODO */;

   ABCC_SetData8( pvPackedArrDest, (UINT8)cSymbol, 0 );
   ABCC_SetData8( pvPackedArrDest, bMajorVersion, 1 );
   ABCC_SetData8( pvPackedArrDest, bMinorVersion, 2 );
   ABCC_SetData8( pvPackedArrDest, bInternalChange, 3 );

   return( ABP_DPV1_IA_SW_REV_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Revision Counter to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Revision Counter of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjRevCounter_Get( void )
{
   #error "ABCC_CbfProfibusObjRevCounter_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Revision Counter', and return that.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x0D.
   */

   UINT16 iRevisionCounter;

   iRevisionCounter = /* TODO */;

   return( iRevisionCounter );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Profile ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Profile ID of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjProfileID_Get( void )
{
   #error "ABCC_CbfProfibusObjProfileID_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Profile ID', and return that.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x0E.
   */

   UINT16 iProfileId;

   iProfileId = /* TODO */;

   return( iProfileId );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Profile Specific Type to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Profile Specific Type of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjProfileSpecType_Get( void )
{
   #error "ABCC_CbfProfibusObjProfileSpecType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Profile specific type', and return that.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x0F.
   */

   UINT16 iProfileSpecificType;

   iProfileSpecificType = /* TODO */;

   return( iProfileSpecificType );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the IM Version to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing a packed struct of
**                         2 x UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 2 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjImVersion_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfibusObjImVersion_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'IM Version', write that to the data buffer
   ** given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x10.
   */

   UINT8 bMajor;
   UINT8 bMinor;

   bMajor = /* TODO */;
   bMinor = /* TODO */;

   ABCC_SetData8( pvPackedArrDest, bMajor, 0 );
   ABCC_SetData8( pvPackedArrDest, bMinor, 1 );

   return( ABP_DPV1_IA_IM_VERSION_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the IM Supported bit field to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       IM Supported bit field of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjImSupported_Get( void )
{
   #error "ABCC_CbfProfibusObjImSupported_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'IM Supported', and return that.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x11.
   */

   UINT16 iImSupported;

   iImSupported = /* TODO */;

   return( iImSupported );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the IM Header Data to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data
**                         as an array of UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes, up to 10 bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjImHeader_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfibusObjImHeader_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'IM Header', write that to the data buffer
   ** given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xFD, instance 0x0001, attribute 0x12.
   */

   UINT16 iOffset;

   iOffset = 0;
   while( /* TODO */ )
   {
      ABCC_SetData8( pvPackedArrDest, /* TODO */, iOffset );
      iOffset += ABP_UINT8_SIZEOF;
   }

   return( iOffset );
}

/*------------------------------------------------------------------------------
** DeviceNet Host Object (0xFC)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to retrieve the DeviceNet Vendor ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       DeviceNet Vendor ID of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjVendorID_Get( void )
{
   #error "ABCC_CbfDeviceNetObjVendorID_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor ID', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x01.
   */

   UINT16 iVendorId;

   iVendorId = /* TODO */;

   return( iVendorId );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the DeviceNet Device Type to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       DeviceNet Device Type of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjDeviceType_Get( void )
{
   #error "ABCC_CbfDeviceNetObjDeviceType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device Type', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x02.
   */

   UINT16 iDeviceType;

   iDeviceType = /* TODO */;

   return( iDeviceType );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the DeviceNet Product Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       DeviceNet Product Code of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjProductCode_Get( void )
{
   #error "ABCC_CbfDeviceNetObjProductCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product Code', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x03.
   */

   UINT16 iProductCode;

   iProductCode = /* TODO */;

   return( iProductCode );
}

/*------------------------------------------------------------------------------
** Callback function to provide the software revision of the device.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed UINT8 array of
**                         length 2 (size 2 in bytes) and little-endian byte
**                         order shall be written. The most significant byte
**                         is the major version and the least significant is
**                         the minor version.
**       iBuffSizeBytes - Size of the buffer in bytes. Always 2 in this case.
**
** Returns:
**       Size of the array in bytes, always 2 in this case. Needed for internal
**       logic of the driver.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjRevision_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfDeviceNetObjRevision_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Revision', write that to the data buffer
   ** given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x04.
   */

   UINT8 bMajor;
   UINT8 bMinor;

   bMajor = /* TODO */;
   bMinor = /* TODO */;

   ABCC_SetData8( pvPackedArrDest, bMajor, 0 );
   ABCC_SetData8( pvPackedArrDest, bMinor, 1 );

   return( ABP_DEV_IA_REVISION_DS );
}

/*------------------------------------------------------------------------------
** Callback function to provide the device's serial number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Serial number of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfDeviceNetObjSerialNumber_Get( void )
{
   #error "ABCC_CbfDeviceNetObjSerialNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Serial Number', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x05.
   */

   UINT32 lSerialNumber;

   lSerialNumber = /* TODO */;

   return( lSerialNumber );
}

/*------------------------------------------------------------------------------
** Callback function to provide the product name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjProductName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfDeviceNetObjProductName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product Name', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x06.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to set the Producing Instance Number.
**
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Producing Instance Number
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjProducingInstance_Get( void )
{
   #error "ABCC_CbfDeviceNetObjProducingInstance_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Producing Instance No.', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x07.
   */

   UINT16 iProducingInstance;

   iProducingInstance = /* TODO */;

   return( iProducingInstance );
}

/*------------------------------------------------------------------------------
** Callback function to set the Consuming Instance Number.
**
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Consuming Instance Number
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjConsumingInstance_Get( void )
{
   #error "ABCC_CbfDeviceNetObjConsumingInstance_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Consuming Instance No.', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x08.
   */

   UINT16 iConsumingInstance;

   iConsumingInstance = /* TODO */;

   return( iConsumingInstance );
}

/*------------------------------------------------------------------------------
** Callback function to provide whether the node address shall be
** settable from the network or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Node address shall be settable from the network.
**       False: Node address shall not be settable from the network.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfDeviceNetObjAddressFromNet_Get( void )
{
   #error "ABCC_CbfDeviceNetObjAddressFromNet_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable Address from Net', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x09.
   */

   BOOL8 fEnableAddressFromNet;

   fEnableAddressFromNet = /* TODO */;

   return( fEnableAddressFromNet );
}

/*------------------------------------------------------------------------------
** Callback function to provide whether the baud rate shall be
** settable from the network or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Baud rate shall be settable from the network.
**       False: Baud rate shall not be settable from the network.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfDeviceNetObjBaudRateFromNet_Get( void )
{
   #error "ABCC_CbfDeviceNetObjBaudRateFromNet_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable Baud Rate from Net', and return
   ** that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x0A.
   */

   BOOL8 fEnableBaudRateFromNet;

   fEnableBaudRateFromNet = /* TODO */;

   return( fEnableBaudRateFromNet );
}

/*------------------------------------------------------------------------------
** Callback function to provide whether requests to unknown CIP objects shall be
** forwarded to the application or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Requests to unknown CIP objects will be forwarded to the
**              application.
**       False: Requests to unknown CIP objects will not be forwarded to the
**              application.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfDeviceNetObjCipForwarding_Get( void )
{
   #error "ABCC_CbfDeviceNetObjCipForwarding_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable CIP forwarding', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x0B.
   */

   BOOL8 fEnableCipForwarding;

   fEnableCipForwarding = /* TODO */;

   return( fEnableCipForwarding );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether CompactCom will support the CIP
** Parameter Object or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  CIP Parameter Object is enabled.
**       False: CIP Parameter Object is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfDeviceNetObjParamObject_Get( void )
{
   #error "ABCC_CbfDeviceNetObjParamObject_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable Parameter Object', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x0C.
   */

   BOOL8 fEnableParameterObject;

   fEnableParameterObject = /* TODO */;

   return( fEnableParameterObject );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether CompactCom will support DeviceNet
** QuickConnect or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  DeviceNet QuickConnect is enabled.
**       False: DeviceNet QuickConnect is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfDeviceNetObjEnableQuickConnect_Get( void )
{
   #error "ABCC_CbfDeviceNetObjEnableQuickConnect_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable Quick Connect', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x0D.
   */

   BOOL8 fEnableQuickConnect;

   fEnableQuickConnect = /* TODO */;

   return( fEnableQuickConnect );
}

/*------------------------------------------------------------------------------
** Callback function to set the CIP object number where the network data
** parameters (ADIs) shall be accessible.
** Valid object numbers are within the vendor specific ranges (0064h - 00C7h and
** 0300h - 04FFh). Any other value will disable the ADI object.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       CIP object number where the network data parameters (ADIs) shall be
**       accessible.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjAdiObjectNumber_Get( void )
{
   #error "ABCC_CbfDeviceNetObjAdiObjectNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Anybus CompactCom ADI Object Number', and
   ** return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x14.
   */

   UINT16 iAdiObjectNumber;

   iAdiObjectNumber = /* TODO */;

   return( iAdiObjectNumber );
}

/*------------------------------------------------------------------------------
** Callback function to enable the CompactCom to function as a Group 2 Only
** Slave. This is a legacy feature for communicating with some master
** devices that do not support UCMM.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Group 2 Only enabled
**       False: Group 2 Only disabled
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfDeviceNetObjGroup2Only_Get( void )
{
   #error "ABCC_CbfDeviceNetObjGroup2Only_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable Group 2 Only mode', and return that.
   **
   ** Object 0xFC, instance 0x0001, attribute 0x17.
   */

   BOOL8 fEnableG2OnlyMode;

   fEnableG2OnlyMode = /* TODO */;

   return( fEnableG2OnlyMode );
}

/*------------------------------------------------------------------------------
** CANopen Object (0xFB)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to provide the Vendor ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Vendor ID of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfCANopenObjVendorId_Get( void )
{
   #error "ABCC_CbfCANopenObjVendorId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor ID', and return that.
   **
   ** Replaces the vendor ID in object entry 1018h (Identity Object). A unique
   ** Vendor ID has to be requested and assigned if the product is to be
   ** certified, or if LSS services are used in the network.
   **
   ** Object 0xFB, instance 0x0001, attribute 0x01.
   */

   UINT32 lVendorId;

   lVendorId = /* TODO */;

   return( lVendorId );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Product Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Product Code of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfCANopenObjProductCode_Get( void )
{
   #error "ABCC_CbfCANopenObjProductCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product Code', and return that.
   **
   ** Replaces the product code in object entry 1018h (Identity Object).
   **
   ** Object 0xFB, instance 0x0001, attribute 0x02.
   */

   UINT32 lProductCode;

   lProductCode = /* TODO */;

   return( lProductCode );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Major Revision to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Major Revision of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCANopenObjMajorRev_Get( void )
{
   #error "ABCC_CbfCANopenObjMajorRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Major revision', and return that.
   **
   ** Replaces the major revision in object entry 1018h (Identity Object).
   **
   ** Object 0xFB, instance 0x0001, attribute 0x03.
   */

   UINT16 iMajorRevision;

   iMajorRevision = /* TODO */;

   return( iMajorRevision );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Minor Revision to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Minor Revision of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCANopenObjMinorRev_Get( void )
{
   #error "ABCC_CbfCANopenObjMinorRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Minor revision', and return that.
   **
   ** Replaces the minor revision in object entry 1018h (Identity Object).
   **
   ** Object 0xFB, instance 0x0001, attribute 0x04.
   */

   UINT16 iMinorRevision;

   iMinorRevision = /* TODO */;

   return( iMinorRevision );
}

/*------------------------------------------------------------------------------
** Callback function to provide the device's serial number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Serial number of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfCANopenObjSerialNumber_Get( void )
{
   #error "ABCC_CbfCANopenObjSerialNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Serial Number', and return that.
   **
   ** Object 0xFB, instance 0x0001, attribute 0x05.
   */

   UINT32 lSerialNumber;

   lSerialNumber = /* TODO */;

   return( lSerialNumber );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Manufacturer Device Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCANopenObjManfDevName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCANopenObjManfDevName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer Device Name', write that to
   ** the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Replaces object entry 1008h (Manufacturer Device Name). Maximum 64 bytes.
   **
   ** Object 0xFB, instance 0x0001, attribute 0x06.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Manufacturer Hardware Version to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCANopenObjManfHwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCANopenObjManfHwVer_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer Hardware Version', write that
   ** to the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Specifies the value of object entry 1009h (Manufacturer Hardware
   ** Version). Maximum 64 bytes.
   **
   ** Object 0xFB, instance 0x0001, attribute 0x07.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Manufacturer Software Version to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCANopenObjManfSwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCANopenObjManfSwVer_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer Software Version', write that
   ** to the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Replaces object entry 100Ah (Manufacturer Software Version). Maximum 64
   ** bytes.
   **
   ** Object 0xFB, instance 0x0001, attribute 0x08.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Device Type to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Device Type of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfCANopenObjDeviceType_Get( void )
{
   #error "ABCC_CbfCANopenObjDeviceType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device Type', and return that.
   **
   ** Replaces object entry 1000h (Device type). Default: 0000 0000h.
   **
   ** Object 0xFB, instance 0x0001, attribute 0x0A.
   */

   UINT32 lDeviceType;

   lDeviceType = /* TODO */;

   return( lDeviceType );
}

/*------------------------------------------------------------------------------
** Modbus Host Object (0xFA)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to provide the Vendor Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer, up to 244 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfModbusObjVendorName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Returned in the response to a "Read Device Identification" request.
   ** Maximum 244 bytes, longer strings are ignored and the default value is
   ** used instead. Default: "HMS".
   **
   ** Object 0xFA, instance 0x0001, attribute 0x01.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Product Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer, up to 244 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjProductCode_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfModbusObjProductCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product Code', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Returned in the response to a "Read Device Identification" request, and
   ** used as identification on the web site and for SHICP (IPconfig). Maximum
   ** 244 bytes, longer strings are ignored and the default value is used
   ** instead. Default: "Anybus CompactCom 40 Modbus-TCP".
   **
   ** Object 0xFA, instance 0x0001, attribute 0x02.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Revision to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer, up to 244 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjRevision_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfModbusObjRevision_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Major Minor Revision', write that to the
   ** data buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Returned in the response to a "Read Device Identification" request.
   ** Maximum 244 bytes, longer strings are ignored and the default value is
   ** used instead. Default: the firmware revision of the module.
   **
   ** Object 0xFA, instance 0x0001, attribute 0x03.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Vendor URL to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer, up to 244 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjVendorUrl_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfModbusObjVendorUrl_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor URL', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Returned in the response to a "Read Device Identification" request.
   ** Maximum 244 bytes, longer strings are ignored and the default value is
   ** used instead. Default: empty string.
   **
   ** Object 0xFA, instance 0x0001, attribute 0x04.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Product Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer, up to 244 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjProductName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfModbusObjProductName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product name', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Returned in the response to a "Read Device Identification" request.
   ** Maximum 244 bytes, longer strings are ignored and the default value is
   ** used instead. Default: empty string.
   **
   ** Object 0xFA, instance 0x0001, attribute 0x05.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Model Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer, up to 244 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjModelName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfModbusObjModelName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Model name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Returned in the response to a "Read Device Identification" request.
   ** Maximum 244 bytes, longer strings are ignored and the default value is
   ** used instead. Default: empty string.
   **
   ** Object 0xFA, instance 0x0001, attribute 0x06.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the User Application Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer, up to 244 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjUserAppName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfModbusObjUserAppName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'User Application Name', write that to the
   ** data buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Returned in the response to a "Read Device Identification" request.
   ** Maximum 244 bytes, longer strings are ignored and the default value is
   ** used instead. Default: empty string.
   **
   ** Object 0xFA, instance 0x0001, attribute 0x07.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the number of bits used for indexing the
** network data parameters (ADIs).
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Number of ADI indexing bits (0 - 7).
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfModbusObjAdiIndexingBits_Get( void )
{
   #error "ABCC_CbfModbusObjAdiIndexingBits_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'No. of ADI indexing bits', and return that.
   **
   ** Number of Modbus registers per ADI as a power of two: 00h = 1 register,
   ** 01h = 2, 02h = 4, 03h = 8, 04h = 16 (default), 05h = 32, 06h = 64, 07h =
   ** 128. Other values are invalid.
   **
   ** Object 0xFA, instance 0x0001, attribute 0x09.
   */

   UINT8 bAdiIndexingBits;

   bAdiIndexingBits = /* TODO */;

   return( bAdiIndexingBits );
}

/*------------------------------------------------------------------------------
** Callback function to state whether Modbus message forwarding is enabled or
** not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Modbus messages are forwarded to the application.
**       False: The CompactCom interprets all supported Modbus messages.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfModbusObjEnaMsgFwd_Get( void )
{
   #error "ABCC_CbfModbusObjEnaMsgFwd_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable Modbus message forwarding', and
   ** return that.
   **
   ** If TRUE, the module forwards all Modbus messages to the host application
   ** with the command Process_modbus_message (object command 10h), which then
   ** has to be handled by the application. Default: FALSE.
   **
   ** Object 0xFA, instance 0x0001, attribute 0x0A.
   */

   BOOL8 fEnableMsgForwarding;

   fEnableMsgForwarding = /* TODO */;

   return( fEnableMsgForwarding );
}

/*------------------------------------------------------------------------------
** Callback function to provide the offsets for the various Modbus read/write
** holding register commands. The offset will be added to the requested register
** before forwarded internally.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed SINT16 array of
**                         length 2 (size 4 in bytes) and little-endian byte
**                         order shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the array in bytes, always 4 in this case. Needed for internal
**       logic of the driver.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjReadWriteOffset_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfModbusObjReadWriteOffset_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Modbus read/write registers command
   ** offset', write that to the data buffer given by "pvPackedArrDest", and
   ** return the size of the data.
   **
   ** Object 0xFA, instance 0x0001, attribute 0x0B.
   */

   UINT16 iReadOffset;
   UINT16 iWriteOffset;

   iReadOffset = /* TODO */;
   iWriteOffset = /* TODO */;

   ABCC_SetData16( pvPackedArrDest, iReadOffset, 0 );
   ABCC_SetData16( pvPackedArrDest, iWriteOffset, 2 );

   return( ABP_MOD_IA_RW_OFFSET_DS );
}

/*------------------------------------------------------------------------------
** Ethernet Host Object (0xF9)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to retrieve the MAC address to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data
**                         as a packed array of UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes (6 bytes).
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjMacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEthernetObjMacAddress_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'MAC address', write that to the data
   ** buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x01.
   */

   UINT8 abMacAddress[ ABP_ETN_IA_MAC_ADDRESS_DS ];

   abMacAddress[ 0 ] = /* TODO */;
   abMacAddress[ 1 ] = /* TODO */;
   abMacAddress[ 2 ] = /* TODO */;
   abMacAddress[ 3 ] = /* TODO */;
   abMacAddress[ 4 ] = /* TODO */;
   abMacAddress[ 5 ] = /* TODO */;

   ABCC_SetString( pvPackedArrDest,
                   (char*)abMacAddress,
                   ABP_ETN_IA_MAC_ADDRESS_DS,
                   0 );

   return( ABP_ETN_IA_MAC_ADDRESS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether CompactCom will support HICP or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True: HICP is enabled.
**       False: HICP is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjHicpEnabled_Get( void )
{
   #error "ABCC_CbfEthernetObjHicpEnabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable HICP', and return that.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x02.
   */

   BOOL8 fEnableHicp;

   fEnableHicp = /* TODO */;

   return( fEnableHicp );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether the web server in the CompactCom is
** enabled or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Web server is enabled.
**       False: Web server is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjWebEnabled_Get( void )
{
   #error "ABCC_CbfEthernetObjWebEnabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable Web Server', and return that.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x03.
   */

   BOOL8 fEnableWebServer;

   fEnableWebServer = /* TODO */;

   return( fEnableWebServer );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether the network data parameters (ADI) shall
** be accessible through the web server in the CompactCom or not.
** enabled or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Web server ADI access is enabled.
**       False: Web server ADI access is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjWebAdiEnabled_Get( void )
{
   #error "ABCC_CbfEthernetObjWebAdiEnabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable Web ADI access', and return that.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x05.
   */

   BOOL8 fEnableWebAdiAccess;

   fEnableWebAdiAccess = /* TODO */;

   return( fEnableWebAdiAccess );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether the FTP server in the CompactCom is
** enabled or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  FTP server is enabled.
**       False: FTP server is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjFtpEnabled_Get( void )
{
   #error "ABCC_CbfEthernetObjFtpEnabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable FTP server', and return that.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x06.
   */

   BOOL8 fEnableFtpServer;

   fEnableFtpServer = /* TODO */;

   return( fEnableFtpServer );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether the Admin mode in the CompactCom is
** enabled or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Admin mode is enabled.
**       False: Admin mode is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjAdminMode_Get( void )
{
   #error "ABCC_CbfEthernetObjAdminMode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable admin mode', and return that.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x07.
   */

   BOOL8 fEnableAdminMode;

   fEnableAdminMode = /* TODO */;

   return( fEnableAdminMode );
}

/*------------------------------------------------------------------------------
** Callback function to set the network status bitfield.
**------------------------------------------------------------------------------
** Arguments:
**       iNwStatus - Network status bitfield.
**                   Bit 0 (Link) - 0: Link down, 1: Link up
**                   Bit 1 (IP established) - 0: IP address not established,
**                                            1: IP address established
**                   Bit 2 (reserved)
**                   Bit 3 (Link port 1) - 0: Link down, 1: Link up
**                   Bit 4 (Link port 2) - 0: Link down, 1: Link up
**                   Bit 5-15 (reserved)
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfEthernetObjNetworkStatus_Set( UINT16 iNwStatus )
{
   #error "ABCC_CbfEthernetObjNetworkStatus_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Network status' to local storage.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x08.
   */

   /* TODO */ = iNwStatus;

   return;
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Port 1 MAC address to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data
**                         as a packed array of UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes (6 bytes).
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjPort1MacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEthernetObjPort1MacAddress_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Port 1 MAC address', write that to the
   ** data buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x09.
   */

   UINT8 abMacAddress[ ABP_ETN_IA_PORT1_MAC_ADDRESS_DS ];

   abMacAddress[ 0 ] = /* TODO */;
   abMacAddress[ 1 ] = /* TODO */;
   abMacAddress[ 2 ] = /* TODO */;
   abMacAddress[ 3 ] = /* TODO */;
   abMacAddress[ 4 ] = /* TODO */;
   abMacAddress[ 5 ] = /* TODO */;

   ABCC_SetString( pvPackedArrDest,
                   (char*)abMacAddress,
                   ABP_ETN_IA_PORT1_MAC_ADDRESS_DS,
                   0 );

   return( ABP_ETN_IA_PORT1_MAC_ADDRESS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Port 2 MAC address to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data
**                         as a packed array of UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes (6 bytes).
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjPort2MacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEthernetObjPort2MacAddress_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Port 2 MAC address', write that to the
   ** data buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x0A.
   */

   UINT8 abMacAddress[ ABP_ETN_IA_PORT2_MAC_ADDRESS_DS ];

   abMacAddress[ 0 ] = /* TODO */;
   abMacAddress[ 1 ] = /* TODO */;
   abMacAddress[ 2 ] = /* TODO */;
   abMacAddress[ 3 ] = /* TODO */;
   abMacAddress[ 4 ] = /* TODO */;
   abMacAddress[ 5 ] = /* TODO */;

   ABCC_SetString( pvPackedArrDest,
                   (char*)abMacAddress,
                   ABP_ETN_IA_PORT2_MAC_ADDRESS_DS,
                   0 );

   return( ABP_ETN_IA_PORT2_MAC_ADDRESS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether Address Conflict Detection (ACD) is
** enabled or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  ACD is enabled.
**       False: ACD is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjAcdEnabled_Get( void )
{
   #error "ABCC_CbfEthernetObjAcdEnabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable ACD', and return that.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x0B.
   */

   BOOL8 fEnableAcd;

   fEnableAcd = /* TODO */;

   return( fEnableAcd );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether reset via HICP shall be possible or
** not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Reset via HICP is enabled.
**       False: Reset via HICP is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjHicpResetEnabled_Get( void )
{
   #error "ABCC_CbfEthernetObjHicpResetEnabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable reset from HICP', and return that.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x0F.
   */

   BOOL8 fEnableResetFromHicp;

   fEnableResetFromHicp = /* TODO */;

   return( fEnableResetFromHicp );
}

/*------------------------------------------------------------------------------
** Callback function to provide the current IP address configuration to the
** host application.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc - Pointer to buffer where a packed UINT32 array of
**                        length 3 (size 12 in bytes) is available.
**                           Element 1 (IP address)
**                           Element 2 (Subnet mask)
**                           Element 3 (Default gateway)
**       iSizeBytes     - Size of the buffer in bytes, 12 in this case.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfEthernetObjIpConfiguration_Set( void* pvPackedArrSrc, UINT16 iSizeBytes )
{
   #error "ABCC_CbfEthernetObjIpConfiguration_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'IP configuration' to local storage.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x10.
   */

   UINT32 lIpAddress;
   UINT32 lNetMask;
   UINT32 lGateway;

   ABCC_GetData32( pvPackedArrSrc, &lIpAddress, 0 );
   /* TODO */ = lIpAddress;

   ABCC_GetData32( pvPackedArrSrc, &lNetMask, 4 );
   /* TODO */ = lNetMask;

   ABCC_GetData32( pvPackedArrSrc, &lGateway, 8 );
   /* TODO */ = lGateway;

   return;
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the SNMP read-only community string.
** Note: consider storing the string in non-volatile memory.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the written SNMP read-only community string
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjSnmpReadOnlyString_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEthernetObjSnmpReadOnlyString_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'SNMP read-only community string', write
   ** that to the data buffer given by "pcPackedStrDest", and return the size
   ** of the data.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x14.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the SNMP read-write community string.
** Note: consider storing the string in non-volatile memory.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the written SNMP read-write community string
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjSnmpReadWriteString_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEthernetObjSnmpReadWriteString_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'SNMP read-write community string', write
   ** that to the data buffer given by "pcPackedStrDest", and return the size
   ** of the data.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x15.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether DHCP client is enabled or not.
** Note: only available on PROFINET and EtherNet/IP.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  DHCP client is enabled.
**       False: DHCP client is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjDhcpClientEnabled_Get( void )
{
   #error "ABCC_CbfEthernetObjDhcpClientEnabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable DHCP Client', and return that.
   **
   ** Object 0xF9, instance 0x0001, attribute 0x18.
   */

   BOOL8 fEnableDhcpClient;

   fEnableDhcpClient = /* TODO */;

   return( fEnableDhcpClient );
}

/*------------------------------------------------------------------------------
** EtherNet/IP Host Object (0xF8)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to provide the EtherNet/IP Vendor ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       EtherNet/IP Vendor ID of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetIpObjVendorId_Get( void )
{
   #error "ABCC_CbfEthernetIpObjVendorId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor ID', and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x01.
   */

   UINT16 iVendorId;

   iVendorId = /* TODO */;

   return( iVendorId );
}

/*------------------------------------------------------------------------------
** Callback function to provide the EtherNet/IP Device Type to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       EtherNet/IP Device Type of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetIpObjDeviceType_Get( void )
{
   #error "ABCC_CbfEthernetIpObjDeviceType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device Type', and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x02.
   */

   UINT16 iDeviceType;

   iDeviceType = /* TODO */;

   return( iDeviceType );
}

/*------------------------------------------------------------------------------
** Callback function to provide the EtherNet/IP Product Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       EtherNet/IP Product Code of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetIpObjProductCode_Get( void )
{
   #error "ABCC_CbfEthernetIpObjProductCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product Code', and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x03.
   */

   UINT16 iProductCode;

   iProductCode = /* TODO */;

   return( iProductCode );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Revision to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed struct of two UINT8
**                         (Major, Minor) shall be written.
**       iBuffSizeBytes  - Size of the buffer (2 bytes).
**
** Returns:
**       Size of the inserted struct in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetIpObjRevision_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEthernetIpObjRevision_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Revision', write that to the data buffer
   ** given by "pvPackedArrDest", and return the size of the data.
   **
   ** Software revision of the device, replaces the revision of the CIP
   ** Identity Object. It has to match the revision (major.minor) given in the
   ** EDS file.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x04.
   */

   UINT8 bMajor;
   UINT8 bMinor;

   bMajor = /* TODO */;
   bMinor = /* TODO */;

   ABCC_SetData8( pvPackedArrDest, bMajor, 0 );
   ABCC_SetData8( pvPackedArrDest, bMinor, 1 );

   return( ABP_EIP_IA_REVISION_DS );
}

/*------------------------------------------------------------------------------
** Callback function to provide the device's serial number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Serial number of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfEthernetIpObjSerialNumber_Get( void )
{
   #error "ABCC_CbfEthernetIpObjSerialNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Serial Number', and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x05.
   */

   UINT32 lSerialNumber;

   lSerialNumber = /* TODO */;

   return( lSerialNumber );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Product Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer (32 bytes).
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetIpObjProductName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEthernetIpObjProductName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product Name', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Replaces the product name of the CIP Identity Object. Maximum 32 bytes.
   ** It has to match the product name in the EDS file. Changing the identity
   ** attributes requires a Vendor ID of your own.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x06.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide whether the communication settings shall be
** settable from the network or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Communication settings shall be settable from the network.
**       False: Communication settings shall not be settable from the network.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetIpObjCommSettingsFromNet_Get( void )
{
   #error "ABCC_CbfEthernetIpObjCommSettingsFromNet_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable communication settings from net',
   ** and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x09.
   */

   BOOL8 fEnableCommSettingsFromNet;

   fEnableCommSettingsFromNet = /* TODO */;

   return( fEnableCommSettingsFromNet );
}

/*------------------------------------------------------------------------------
** Callback function to provide whether requests to unknown CIP objects shall be
** forwarded to the application or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Requests to unknown CIP objects will be forwarded to the
**              application.
**       False: Requests to unknown CIP objects will not be forwarded to the
**              application.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetIpObjCipForwarding_Get( void )
{
   #error "ABCC_CbfEthernetIpObjCipForwarding_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable CIP forwarding', and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x0B.
   */

   BOOL8 fEnableCipForwarding;

   fEnableCipForwarding = /* TODO */;

   return( fEnableCipForwarding );
}

/*------------------------------------------------------------------------------
** Callback function to provide whether CompactCom will accept Class1 connection
** requests that have sizes less than or equal to the configured IO sizes.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Strict IO match is disabled.
**       False: Strict IO match is enabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetIpObjDisableStrictIoMatch_Get( void )
{
   #error "ABCC_CbfEthernetIpObjDisableStrictIoMatch_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Disable Strict IO Match', and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x10.
   */

   BOOL8 fDisableStrictIoMatch;

   fDisableStrictIoMatch = /* TODO */;

   return( fDisableStrictIoMatch );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether CompactCom will support EtherNet/IP
** QuickConnect or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  EtherNet/IP QuickConnect is enabled.
**       False: EtherNet/IP QuickConnect is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetIpObjEnableQuickConnect_Get( void )
{
   #error "ABCC_CbfEthernetIpObjEnableQuickConnect_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable EtherNet/IP QuickConnect', and
   ** return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x1A.
   */

   BOOL8 fEnableEipQuickConnect;

   fEnableEipQuickConnect = /* TODO */;

   return( fEnableEipQuickConnect );
}

/*------------------------------------------------------------------------------
** Callback function to set the CIP object number where the network data
** parameters (ADIs) shall be accessible.
** Valid object numbers are within the vendor specific ranges (0064h - 00C7h and
** 0300h - 04FFh). Any other value will disable the ADI object.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       CIP object number where the network data parameters (ADIs) shall be
**       accessible.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetIpObjAdiObjectNumber_Get( void )
{
   #error "ABCC_CbfEthernetIpObjAdiObjectNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'ABCC ADI Object Number', and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x1E.
   */

   UINT16 iAdiObjectNumber;

   iAdiObjectNumber = /* TODO */;

   return( iAdiObjectNumber );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether CompactCom will support EtherNet/IP
** Device Level Ring (DLR) redundancy protocol or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  EtherNet/IP DLR is enabled.
**       False: EtherNet/IP DLR is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetIpObjEnableDLR_Get( void )
{
   #error "ABCC_CbfEthernetIpObjEnableDLR_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable DLR', and return that.
   **
   ** Object 0xF8, instance 0x0001, attribute 0x1F.
   */

   BOOL8 fEnableDlr;

   fEnableDlr = /* TODO */;

   return( fEnableDlr );
}

/*------------------------------------------------------------------------------
** CC-Link Host Object (0xF7)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to retrieve the Vendor Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Vendor Code of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkObjVendorCode_Get( void )
{
   #error "ABCC_CbfCCLinkObjVendorCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor Code', and return that.
   **
   ** Object 0xF7, instance 0x0001, attribute 0x01.
   */

   UINT16 iVendorCode;

   iVendorCode = /* TODO */;

   return( iVendorCode );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the SW Version to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       SW Version of the device.
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfCCLinkObjSwVersion_Get( void )
{
   #error "ABCC_CbfCCLinkObjSwVersion_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'SW Version', and return that.
   **
   ** Object 0xF7, instance 0x0001, attribute 0x02.
   */

   UINT8 bSoftwareVersion;

   bSoftwareVersion = /* TODO */;

   return( bSoftwareVersion );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Model Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Model Code of the device.
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfCCLinkObjModelCode_Get( void )
{
   #error "ABCC_CbfCCLinkObjModelCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Model Code', and return that.
   **
   ** Object 0xF7, instance 0x0001, attribute 0x03.
   */

   UINT8 bModelCode;

   bModelCode = /* TODO */;

   return( bModelCode );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Network Settings to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing a packed struct of
**                         3 x UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 3 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkObjNetworkSettings_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCCLinkObjNetworkSettings_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Network Settings', write that to the data
   ** buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xF7, instance 0x0001, attribute 0x04.
   */

   UINT8 bCclVersion;
   UINT8 bOccupiedStations;
   UINT8 bExtensionCycles;

   bCclVersion = /* TODO */;
   bOccupiedStations = /* TODO */;
   bExtensionCycles = /* TODO */;

   ABCC_SetData8( pvPackedArrDest, bCclVersion, 0 );
   ABCC_SetData8( pvPackedArrDest, bOccupiedStations, 1 );
   ABCC_SetData8( pvPackedArrDest, bExtensionCycles, 2 );

   return( ABP_CCL_IA_NETWORK_SETTINGS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the System Area Handler to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       System Area Handler of the device.
**------------------------------------------------------------------------------
*/
INT16 ABCC_CbfCCLinkObjSysAreaHandler_Get( void )
{
   #error "ABCC_CbfCCLinkObjSysAreaHandler_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'System Area Handler', and return that.
   **
   ** Object 0xF7, instance 0x0001, attribute 0x05.
   */

   INT16 iSystemAreaHandler;

   iSystemAreaHandler = /* TODO */;

   return( iSystemAreaHandler );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Output Hold/Clear Action to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Output Hold/Clear Action of the device.
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfCCLinkObjOutputHoldClear_Get( void )
{
   #error "ABCC_CbfCCLinkObjOutputHoldClear_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Output Hold/Clear', and return that.
   **
   ** Object 0xF7, instance 0x0001, attribute 0x06.
   */

   UINT8 bHoldClear;

   bHoldClear = /* TODO */;

   return( bHoldClear );
}

/*------------------------------------------------------------------------------
** PROFINET IO Object (0xF6)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Device ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       PROFINET Device ID of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjDeviceId_Get( void )
{
   #error "ABCC_CbfProfinetIoObjDeviceId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device ID', and return that.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x01.
   */

   UINT16 iDeviceId;

   iDeviceId = /* TODO */;

   return( iDeviceId );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Vendor ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       PROFINET Vendor ID of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjVendorId_Get( void )
{
   #error "ABCC_CbfProfinetIoObjVendorId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor ID', and return that.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x02.
   */

   UINT16 iVendorId;

   iVendorId = /* TODO */;

   return( iVendorId );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Station Type to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjStationType_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfinetIoObjStationType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Station Type', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x03.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the maximum number of simultaneous application
** relationships (ARs) that the device supports.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Maximum number of simultaneous application relationships (ARs).
**       Valid range: 1-4
**       Note: With S2 redundancy enabled, the minimum number of ARs is 2.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfProfinetIoObjMaxAr_Get( void )
{
   #error "ABCC_CbfProfinetIoObjMaxAr_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'MaxAr', and return that.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x04.
   */

   UINT32 lMaxAr;

   lMaxAr = /* TODO */;

   return( lMaxAr );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Order ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjOrderId_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfinetIoObjOrderId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'I&M Order ID', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x08.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Serial Number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjSerialNumber_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfinetIoObjSerialNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'I&M Serial Number', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x09.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET hardware revision.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       PROFINET hardware revision.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjHwRevision_Get( void )
{
   #error "ABCC_CbfProfinetIoObjHwRevision_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'I&M Hardware Revision', and return that.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x0A.
   */

   UINT16 iHardwareRevision;

   iHardwareRevision = /* TODO */;

   return( iHardwareRevision );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET software revision.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed struct of
**                         1 x CHAR, 3 x UINT8 shall be written.
**                         Example V03.04.01 = ("\x56\x03\x04\x01").
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 4 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjSwRevision_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfinetIoObjSwRevision_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'I&M Software Revision', write that to the
   ** data buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x0B.
   */

   char cSymbol;
   UINT8 bMajorVersion;
   UINT8 bMinorVersion;
   UINT8 bInternalChange;

   cSymbol = /* TODO */;
   bMajorVersion = /* TODO */;
   bMinorVersion = /* TODO */;
   bInternalChange = /* TODO */;

   ABCC_SetData8( pvPackedArrDest, (UINT8)cSymbol, 0 );
   ABCC_SetData8( pvPackedArrDest, bMajorVersion, 1 );
   ABCC_SetData8( pvPackedArrDest, bMinorVersion, 2 );
   ABCC_SetData8( pvPackedArrDest, bInternalChange, 3 );

   return( ABP_PNIO_IA_IM_SW_REV_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET revision counter.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       PROFINET revision counter.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjRevisionCounter_Get( void )
{
   #error "ABCC_CbfProfinetIoObjRevisionCounter_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'I&M Revision Counter', and return that.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x0C.
   */

   UINT16 iRevisionCounter;

   iRevisionCounter = /* TODO */;

   return( iRevisionCounter );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Port 1 MAC address
** to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data
**                         as a packed array of UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes (6 bytes).
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjPort1MacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfinetIoObjPort1MacAddress_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Port 1 MAC address', write that to the data
   ** buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x11.
   */

   UINT8 abMacAddress[ ABP_PNIO_IA_PORT1_MAC_ADDRESS_DS ];

   abMacAddress[ 0 ] = /* TODO */;
   abMacAddress[ 1 ] = /* TODO */;
   abMacAddress[ 2 ] = /* TODO */;
   abMacAddress[ 3 ] = /* TODO */;
   abMacAddress[ 4 ] = /* TODO */;
   abMacAddress[ 5 ] = /* TODO */;

   ABCC_SetString( pvPackedArrDest,
                   (char*)abMacAddress,
                   ABP_PNIO_IA_PORT1_MAC_ADDRESS_DS,
                   0 );

   return( ABP_PNIO_IA_PORT1_MAC_ADDRESS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Port 2 MAC address
** to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data
**                         as a packed array of UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes (6 bytes).
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjPort2MacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfinetIoObjPort2MacAddress_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Port 2 MAC address', write that to the data
   ** buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x12.
   */

   UINT8 abMacAddress[ ABP_PNIO_IA_PORT2_MAC_ADDRESS_DS ];

   abMacAddress[ 0 ] = /* TODO */;
   abMacAddress[ 1 ] = /* TODO */;
   abMacAddress[ 2 ] = /* TODO */;
   abMacAddress[ 3 ] = /* TODO */;
   abMacAddress[ 4 ] = /* TODO */;
   abMacAddress[ 5 ] = /* TODO */;

   ABCC_SetString( pvPackedArrDest,
                   (char*)abMacAddress,
                   ABP_PNIO_IA_PORT2_MAC_ADDRESS_DS,
                   0 );

   return( ABP_PNIO_IA_PORT2_MAC_ADDRESS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to provide the I&M5 Module Order ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes (64 bytes).
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjModuleOrderId_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfinetIoObjModuleOrderId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'IM Module Order ID', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** I&M5 parameter: Order ID of the communication interface. Maximum 64
   ** bytes. Not available for Anybus IP.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x19.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the I&M5 Annotation to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes (64 bytes).
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjAnnotation_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfProfinetIoObjAnnotation_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'IM Annotation', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** I&M5 parameter: description of the communication interface. Maximum 64
   ** bytes. Not available for Anybus IP.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x1A.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to state whether the optional I&M5 records are available
** to the network or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  I&M5 record data can be read from the network.
**       False: I&M5 record data is not available to the network.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfProfinetIoObjIM5Enabled_Get( void )
{
   #error "ABCC_CbfProfinetIoObjIM5Enabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'IM5 Enabled', and return that.
   **
   ** TRUE: I&M5 enabled (default). FALSE: I&M5 disabled. When I&M5 is
   ** disabled, set IM5_Supported to "false" in the GSDML file as well.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x1B.
   */

   BOOL8 fIm5Enabled;

   fIm5Enabled = /* TODO */;

   return( fIm5Enabled );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether CompactCom will support PROFINET S2
** redundancy protocol or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  PROFINET S2 redundancy is enabled.
**       False: PROFINET S2 redundancy is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfProfinetIoObjS2Enabled_Get( void )
{
   #error "ABCC_CbfProfinetIoObjS2Enabled_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'S2 Enabled', and return that.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x1C.
   */

   BOOL8 fS2Enabled;

   fS2Enabled = /* TODO */;

   return( fS2Enabled );
}

/*------------------------------------------------------------------------------
** Callback function to provide the primary AR handle for the PROFINET S2
** redundancy protocol.
**------------------------------------------------------------------------------
** Arguments:
**       iPrimaryAR - Primary AR handle.
**                    0 indicates "no S2 connection".
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfProfinetIoObjS2PrimaryArHandle_Set( UINT16 iPrimaryAR )
{
   #error "ABCC_CbfProfinetIoObjS2PrimaryArHandle_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'S2 Primary AR Handle' to local storage.
   **
   ** Object 0xF6, instance 0x0001, attribute 0x1D.
   */

   /* TODO */ = iPrimaryAR;

   return;
}

/*------------------------------------------------------------------------------
** EtherCAT Object (0xF5)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to provide the Vendor ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Vendor ID of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfEtherCATObjVendorId_Get( void )
{
   #error "ABCC_CbfEtherCATObjVendorId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor ID', and return that.
   **
   ** Replaces the vendor ID in object entry 1018h (Identity Object). The
   ** default E000 001Bh is an HMS secondary Vendor ID which cannot be used for
   ** the conformance test. For a certified product it has to be replaced by
   ** the Vendor ID of the product vendor, issued by the ETG.
   **
   ** Object 0xF5, instance 0x0001, attribute 0x01.
   */

   UINT32 lVendorId;

   lVendorId = /* TODO */;

   return( lVendorId );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Product Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Product Code of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfEtherCATObjProductCode_Get( void )
{
   #error "ABCC_CbfEtherCATObjProductCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product Code', and return that.
   **
   ** Replaces the product code in object entry 1018h (Identity Object).
   **
   ** Object 0xF5, instance 0x0001, attribute 0x02.
   */

   UINT32 lProductCode;

   lProductCode = /* TODO */;

   return( lProductCode );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Major Revision to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Major Revision of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEtherCATObjMajorRev_Get( void )
{
   #error "ABCC_CbfEtherCATObjMajorRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Major revision', and return that.
   **
   ** Replaces the major revision in object entry 1018h (Identity Object).
   **
   ** Object 0xF5, instance 0x0001, attribute 0x03.
   */

   UINT16 iMajorRevision;

   iMajorRevision = /* TODO */;

   return( iMajorRevision );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Minor Revision to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Minor Revision of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEtherCATObjMinorRev_Get( void )
{
   #error "ABCC_CbfEtherCATObjMinorRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Minor revision', and return that.
   **
   ** Replaces the minor revision in object entry 1018h (Identity Object).
   **
   ** Object 0xF5, instance 0x0001, attribute 0x04.
   */

   UINT16 iMinorRevision;

   iMinorRevision = /* TODO */;

   return( iMinorRevision );
}

/*------------------------------------------------------------------------------
** Callback function to provide the device's serial number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Serial number of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfEtherCATObjSerialNumber_Get( void )
{
   #error "ABCC_CbfEtherCATObjSerialNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Serial Number', and return that.
   **
   ** Object 0xF5, instance 0x0001, attribute 0x05.
   */

   UINT32 lSerialNumber;

   lSerialNumber = /* TODO */;

   return( lSerialNumber );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Manufacturer Device Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEtherCATObjManfDevName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEtherCATObjManfDevName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer Device Name', write that to
   ** the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Replaces object entry 1008h (Manufacturer Device Name). Maximum 64 bytes.
   **
   ** Object 0xF5, instance 0x0001, attribute 0x06.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Manufacturer Hardware Version to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEtherCATObjManfHwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEtherCATObjManfHwVer_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer Hardware Version', write that
   ** to the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Specifies the value of object entry 1009h (Manufacturer Hardware
   ** Version). Maximum 64 bytes. Default format: X.YY (major.minor).
   **
   ** Object 0xF5, instance 0x0001, attribute 0x07.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Manufacturer Software Version to the
** CompactCom. Replaces CoE object entry 100Ah (Manufacturer Software Version).
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEtherCATObjManfSwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfEtherCATObjManfSwVer_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer Software Version', write that
   ** to the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Specifies the value of object entry 100Ah (Manufacturer Software
   ** Version). Maximum 64 bytes. Default format: X.YY.ZZ (major.minor.build).
   **
   ** Object 0xF5, instance 0x0001, attribute 0x08.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Device Type to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Device Type of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfEtherCATObjDeviceType_Get( void )
{
   #error "ABCC_CbfEtherCATObjDeviceType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device Type', and return that.
   **
   ** If implemented, replaces the default value of object entry 1000h (Device
   ** type). Default: 0000 0000h (no profile).
   **
   ** Object 0xF5, instance 0x0001, attribute 0x0A.
   */

   UINT32 lDeviceType;

   lDeviceType = /* TODO */;

   return( lDeviceType );
}

/*------------------------------------------------------------------------------
** Callback function to state whether the file over EtherCAT (FoE) is enabled or
** not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  FoE is enabled.
**       False: FoE is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEtherCATObjEnableFoE_Get( void )
{
   #error "ABCC_CbfEtherCATObjEnableFoE_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable FoE', and return that.
   **
   ** Object 0xF5, instance 0x0001, attribute 0x10.
   */

   BOOL8 fEnableFoE;

   fEnableFoE = /* TODO */;

   return( fEnableFoE );
}

/*------------------------------------------------------------------------------
** Callback function to state whether the Ethernet over EtherCAT (EoE) is
** enabled
** or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  EoE is enabled.
**       False: EoE is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEtherCATObjEnableEoE_Get( void )
{
   #error "ABCC_CbfEtherCATObjEnableEoE_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable EoE', and return that.
   **
   ** Object 0xF5, instance 0x0001, attribute 0x11.
   */

   BOOL8 fEnableEoE;

   fEnableEoE = /* TODO */;

   return( fEnableEoE );
}

/*------------------------------------------------------------------------------
** Callback function to state whether to use the device ID as configured alias.
** The alias is what appears in EtherCAT configuration tools, etc.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Device ID is used as alias.
**       False: Device ID is not used as alias.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEtherCATObjDeviceIDAsAlias_Get( void )
{
   #error "ABCC_CbfEtherCATObjDeviceIDAsAlias_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Set Device ID as Configured station alias',
   ** and return that.
   **
   ** Object 0xF5, instance 0x0001, attribute 0x13.
   */

   BOOL8 fDevIDAsCfgStatAlias;

   fDevIDAsCfgStatAlias = /* TODO */;

   return( fDevIDAsCfgStatAlias );
}

/*------------------------------------------------------------------------------
** Callback function to enable/disable the
** optional CoE Error Register object 0x1001.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Enable Error Register object 0x1001.
**       False: Disable Error Register object 0x1001.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEtherCATObjErrRegObjEnable_Get( void )
{
   #error "ABCC_CbfEtherCATObjErrRegObjEnable_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable error register object', and return
   ** that.
   **
   ** Object 0xF5, instance 0x0001, attribute 0x1F.
   */

   BOOL8 fEnableErrorRegObj;

   fEnableErrorRegObj = /* TODO */;

   return( fEnableErrorRegObj );
}

/*------------------------------------------------------------------------------
** Callback function to enable/disable the reserved CoE
** Pre-defined Error Field object 0x1003 and Restore Parameters object 0x1011.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Enable objects 0x1003 and 0x1011.
**       False: Disable objects 0x1003 and 0x1011.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEtherCATObjReservedObjEnable_Get( void )
{
   #error "ABCC_CbfEtherCATObjReservedObjEnable_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable reserved objects', and return that.
   **
   ** Object 0xF5, instance 0x0001, attribute 0x20.
   */

   BOOL8 fEnableResObjects;

   fEnableResObjects = /* TODO */;

   return( fEnableResObjects );
}

/*------------------------------------------------------------------------------
** BACnet Host Object (0xEF)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to provide the Object Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfBACnetObjObjectName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfBACnetObjObjectName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Object Name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Changes the Object_Name property of the BACnet Device Object. Maximum 64
   ** bytes. Default: "Anybus CompactCom 40 BACnet/IP".
   **
   ** Object 0xEF, instance 0x0001, attribute 0x01.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Vendor Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfBACnetObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfBACnetObjVendorName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor Name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Changes the Vendor_Name property of the BACnet Device Object. Maximum 64
   ** bytes. Default: "HMS Industrial Networks".
   **
   ** Object 0xEF, instance 0x0001, attribute 0x02.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Vendor Identifier to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Vendor Identifier of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfBACnetObjVendorId_Get( void )
{
   #error "ABCC_CbfBACnetObjVendorId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor Identifier', and return that.
   **
   ** Changes the Vendor_Identifier property of the BACnet Device Object.
   ** Default: 486.
   **
   ** Object 0xEF, instance 0x0001, attribute 0x03.
   */

   UINT16 iVendorId;

   iVendorId = /* TODO */;

   return( iVendorId );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Model Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 64 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfBACnetObjModelName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfBACnetObjModelName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Model Name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Changes the Model_Name property of the BACnet Device Object, and the
   ** product name shown on the web pages and in HICP responses. Maximum 64
   ** bytes. Default: "Anybus CompactCom 40 BACnet/IP".
   **
   ** Object 0xEF, instance 0x0001, attribute 0x04.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Firmware Revision to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 16 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfBACnetObjFwRev_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfBACnetObjFwRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Firmware Revision', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Changes the Firmware_Revision property of the BACnet Device Object.
   ** Maximum 16 bytes. Default: the firmware revision of the module.
   **
   ** Object 0xEF, instance 0x0001, attribute 0x05.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Application Software Version to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 16 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfBACnetObjAppSwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfBACnetObjAppSwVer_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Application_Software_Version', write that
   ** to the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Changes the Application_Software_Version property of the BACnet Device
   ** Object. Maximum 16 bytes. Default: empty string.
   **
   ** Object 0xEF, instance 0x0001, attribute 0x06.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the password to the CompactCom. The password
** is used for the ReinitializeDevice and DeviceCommunicationControl commands.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 20 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfBACnetObjPassword_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfBACnetObjPassword_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Password', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Password used for the ReinitializeDevice and DeviceCommunicationControl
   ** commands. Maximum 20 bytes. Default: "Admin".
   **
   ** Object 0xEF, instance 0x0001, attribute 0x09.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Sync Object (0xEE)
**------------------------------------------------------------------------------
*/

/*
** The Set_Attribute commands of the Sync object hand values from the network to
** the host application. The host application has to evaluate these values.
** An invalid or unsupported value can be rejected in the "_Set" callbacks with
** ABCC_API_SetCbfError(), e.g. ABP_ERR_OUT_OF_RANGE. This requires that
** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
*/

/*------------------------------------------------------------------------------
** Callback function to return the application cycle time in nanoseconds from
** the host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Application cycle time in nanoseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjCycleTime_Get( void )
{
   #error "ABCC_CbfSyncObjCycleTime_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Cycle time', and return that.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x01.
   */

   UINT32 lCycleTime;

   lCycleTime = /* TODO */;

   return( lCycleTime );
}

/*------------------------------------------------------------------------------
** Callback function to set the application cycle time in nanoseconds from
** the network side.
**------------------------------------------------------------------------------
** Arguments:
**       lCycleTime - Cycle time in nanoseconds, coming from the network.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjCycleTime_Set( UINT32 lCycleTime )
{
   #error "ABCC_CbfSyncObjCycleTime_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Cycle time' to local storage.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x01.
   */

   /* TODO */ = lCycleTime;

   return;
}

/*------------------------------------------------------------------------------
** Callback function to return the output valid time in nanoseconds from the
** host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Output valid time in nanoseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjOutputValid_Get( void )
{
   #error "ABCC_CbfSyncObjOutputValid_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Output valid', and return that.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x02.
   */

   UINT32 lOutputValid;

   lOutputValid = /* TODO */;

   return( lOutputValid );
}

/*------------------------------------------------------------------------------
** Callback function to set the output valid time in nanoseconds from the
** network side.
**------------------------------------------------------------------------------
** Arguments:
**       lOutputValid - Output valid time in nanoseconds.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjOutputValid_Set( UINT32 lOutputValid )
{
   #error "ABCC_CbfSyncObjOutputValid_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Output valid' to local storage.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x02.
   */

   /* TODO */ = lOutputValid;

   return;
}

/*------------------------------------------------------------------------------
** Callback function to return the input capture time in nanoseconds from the
** host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Input capture time in nanoseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjInputCapture_Get( void )
{
   #error "ABCC_CbfSyncObjInputCapture_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Input capture', and return that.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x03.
   */

   UINT32 lInputCapture;

   lInputCapture = /* TODO */;

   return( lInputCapture );
}

/*------------------------------------------------------------------------------
** Callback function to set the input capture time in nanoseconds from the
** network side.
**------------------------------------------------------------------------------
** Arguments:
**       lInputCapture - Input capture time in nanoseconds.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjInputCapture_Set( UINT32 lInputCapture )
{
   #error "ABCC_CbfSyncObjInputCapture_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Input capture' to local storage.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x03.
   */

   /* TODO */ = lInputCapture;

   return;
}

/*------------------------------------------------------------------------------
** Callback function to return the output processing time in nanoseconds from
** the host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Output processing time in nanoseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjOutputProcessing_Get( void )
{
   #error "ABCC_CbfSyncObjOutputProcessing_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Output processing', and return that.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x04.
   */

   UINT32 lOutputProcessing;

   lOutputProcessing = /* TODO */;

   return( lOutputProcessing );
}

/*------------------------------------------------------------------------------
** Callback function to return the input processing time in nanoseconds from
** the host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Input processing time in nanoseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjInputProcessing_Get( void )
{
   #error "ABCC_CbfSyncObjInputProcessing_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Input processing', and return that.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x05.
   */

   UINT32 lInputProcessing;

   lInputProcessing = /* TODO */;

   return( lInputProcessing );
}

/*------------------------------------------------------------------------------
** Callback function to return the minimum cycle time in nanoseconds from the
** host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Minimum cycle time in nanoseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjMinCycleTime_Get( void )
{
   #error "ABCC_CbfSyncObjMinCycleTime_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Min cycle time', and return that.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x06.
   */

   UINT32 lMinCycleTime;

   lMinCycleTime = /* TODO */;

   return( lMinCycleTime );
}

/*------------------------------------------------------------------------------
** Callback function to return the synchronization mode from the host
** application side.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       0: Non synchronous operation
**       1: Synchronous operation
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfSyncObjSyncMode_Get( void )
{
   #error "ABCC_CbfSyncObjSyncMode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Sync mode', and return that.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x07.
   */

   UINT16 iSyncMode;

   iSyncMode = /* TODO */;

   return( iSyncMode );
}

/*------------------------------------------------------------------------------
** Callback function to set the synchronization mode from the network side.
**------------------------------------------------------------------------------
** Arguments:
**       iSyncMode - 0: Non synchronous operation
**             1: Synchronous operation
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjSyncMode_Set( UINT16 iSyncMode )
{
   #error "ABCC_CbfSyncObjSyncMode_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Sync mode' to local storage.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x07.
   */

   /* TODO */ = iSyncMode;

   return;
}

/*------------------------------------------------------------------------------
** Callback function to return the supported sync modes as a bit field from
** the host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Bit 0: Non synchronous mode supported
**       Bit 1: Synchronous mode supported
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfSyncObjSupportedSyncModes_Get( void )
{
   #error "ABCC_CbfSyncObjSupportedSyncModes_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Supported sync modes', and return that.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x08.
   */

   UINT16 iSupportedSyncModes;

   iSupportedSyncModes = /* TODO */;

   return( iSupportedSyncModes );
}

/*------------------------------------------------------------------------------
** Callback function to set the control task cycle factor from the network side.
**------------------------------------------------------------------------------
** Arguments:
**       iControlCycleFactor - Control task cycle factor.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjControlCycleFactor_Set( UINT16 iControlCycleFactor )
{
   #error "ABCC_CbfSyncObjControlCycleFactor_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Control task cycle factor' to local storage.
   **
   ** Object 0xEE, instance 0x0001, attribute 0x09.
   */

   /* TODO */ = iControlCycleFactor;

   return;
}

/*------------------------------------------------------------------------------
** POWERLINK Host Object (0xE9)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to retrieve the Vendor ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Vendor ID of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfPowerlinkObjVendorId_Get( void )
{
   #error "ABCC_CbfPowerlinkObjVendorId_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor ID', and return that.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x01.
   */

   UINT32 lVendorId;

   lVendorId = /* TODO */;

   return( lVendorId );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Product Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Product Code of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfPowerlinkObjProductCode_Get( void )
{
   #error "ABCC_CbfPowerlinkObjProductCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product Code', and return that.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x02.
   */

   UINT32 lProductCode;

   lProductCode = /* TODO */;

   return( lProductCode );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Revision High Word to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Revision high word of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjMajorRev_Get( void )
{
   #error "ABCC_CbfPowerlinkObjMajorRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Revision high word', and return that.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x03.
   */

   UINT16 iRevisionHighWord;

   iRevisionHighWord = /* TODO */;

   return( iRevisionHighWord );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Revision Low Word to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Revision low word of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjMinorRev_Get( void )
{
   #error "ABCC_CbfPowerlinkObjMinorRev_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Revision low word', and return that.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x04.
   */

   UINT16 iRevisionLowWord;

   iRevisionLowWord = /* TODO */;

   return( iRevisionLowWord );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Serial Number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Serial Number of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfPowerlinkObjSerialNumber_Get( void )
{
   #error "ABCC_CbfPowerlinkObjSerialNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Serial Number', and return that.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x05.
   */

   UINT32 lSerialNumber;

   lSerialNumber = /* TODO */;

   return( lSerialNumber );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer Device Name.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjManfDevName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfPowerlinkObjManfDevName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer device name', write that to
   ** the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x06.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer Hardware Version.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjManfHwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfPowerlinkObjManfHwVer_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer hardware version', write that
   ** to the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x07.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer Software Version.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjManfSwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfPowerlinkObjManfSwVer_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer software version', write that
   ** to the data buffer given by "pcPackedStrDest", and return the size of the
   ** data.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x08.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Device Type to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Device type of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfPowerlinkObjDeviceType_Get( void )
{
   #error "ABCC_CbfPowerlinkObjDeviceType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device type', and return that.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x0A.
   */

   UINT32 lDeviceType;

   lDeviceType = /* TODO */;

   return( lDeviceType );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer Name.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjManfName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfPowerlinkObjManfName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Manufacturer name', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x0E.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve whether CompactCom will support
** IT Functionality or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True: IT Functionality is enabled.
**       False: IT Functionality is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfPowerlinkObjEnableItFunc_Get( void )
{
   #error "ABCC_CbfPowerlinkObjEnableItFunc_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable IT Functionality', and return that.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x11.
   */

   BOOL8 fEnableItFunctionality;

   fEnableItFunctionality = /* TODO */;

   return( fEnableItFunctionality );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the SDO/IT Frame Ratio to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       SDO/IT frame ratio of the device.
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfPowerlinkObjSdoItFrameRatio_Get( void )
{
   #error "ABCC_CbfPowerlinkObjSdoItFrameRatio_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'SDO/IT frame ratio', and return that.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x13.
   */

   UINT8 bSdoItFrameRatio;

   bSdoItFrameRatio = /* TODO */;

   return( bSdoItFrameRatio );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Application Software Date and Time
** to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data
**                         as a packed array of UINT32.
**       iBuffSizeBytes - Size of the buffer in bytes, 8 bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjAppSwDateTime_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfPowerlinkObjAppSwDateTime_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Application software date and time', write
   ** that to the data buffer given by "pvPackedArrDest", and return the size
   ** of the data.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x15.
   */

   UINT32 lApplSwDate;
   UINT32 lApplSwTime;

   lApplSwDate = /* TODO */;
   lApplSwTime = /* TODO */;

   ABCC_SetData32( pvPackedArrDest, lApplSwDate, 0 );
   ABCC_SetData32( pvPackedArrDest, lApplSwTime, 4 );

   return( ABP_EPL_APP_SW_DATE_AND_TIME_DS );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Application Software Date and Time
** to the host application.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc - Pointer to buffer containing the data
**                        as a packed array of UINT32.
**       iSizeBytes    - Size of the buffer in bytes, 8 bytes.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfPowerlinkObjAppSwDateTime_Set( void* pvPackedArrSrc, UINT16 iSizeBytes )
{
   #error "ABCC_CbfPowerlinkObjAppSwDateTime_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Application software date and time' to local storage.
   **
   ** Object 0xE9, instance 0x0001, attribute 0x15.
   */

   UINT32 lApplSwDate;
   UINT32 lApplSwTime;

   ABCC_GetData32( pvPackedArrSrc, &lApplSwDate, 0 );
   ABCC_GetData32( pvPackedArrSrc, &lApplSwTime, 4 );

   /* TODO */ = lApplSwDate;
   /* TODO */ = lApplSwTime;

   return;
}

/*------------------------------------------------------------------------------
** CC-Link IE Field Network Host Object (0xE6)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to provide the Vendor Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Vendor Code of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIEObjVendorCode_Get( void )
{
   #error "ABCC_CbfCCLinkIEObjVendorCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor Code', and return that.
   **
   ** Default: 0212h (HMS Industrial Networks). For a certified product,
   ** replace it with the vendor code issued by CLPA (digits 5 - 8 of the CLPA
   ** ID number).
   **
   ** Object 0xE6, instance 0x0001, attribute 0x01.
   */

   UINT16 iVendorCode;

   iVendorCode = /* TODO */;

   return( iVendorCode );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Vendor Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 31 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIEObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCCLinkIEObjVendorName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor Name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Maximum 31 bytes. Default: "HMS Industrial Networks".
   **
   ** Object 0xE6, instance 0x0001, attribute 0x02.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Model Type (Device Type) to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Model Type of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIEObjModelType_Get( void )
{
   #error "ABCC_CbfCCLinkIEObjModelType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Model Type/Device Type', and return that.
   **
   ** The model type value corresponds to a profile specified by CLPA. Default:
   ** 007Fh (Generic Device).
   **
   ** Object 0xE6, instance 0x0001, attribute 0x03.
   */

   UINT16 iModelType;

   iModelType = /* TODO */;

   return( iModelType );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Model Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where the string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes, up to 19 bytes.
**
** Returns:
**       Size of the inserted string in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIEObjModelName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCCLinkIEObjModelName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Model Name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Maximum 19 characters. Default: "CompactCom 40 CFN".
   **
   ** Object 0xE6, instance 0x0001, attribute 0x04.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Unit Model Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Unit Model Code of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfCCLinkIEObjModelCode_Get( void )
{
   #error "ABCC_CbfCCLinkIEObjModelCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Unit Model Code', and return that.
   **
   ** Default: 0000 0002h.
   **
   ** Object 0xE6, instance 0x0001, attribute 0x05.
   */

   UINT32 lModelCode;

   lModelCode = /* TODO */;

   return( lModelCode );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Software Version to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Software Version of the device.
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfCCLinkIEObjSwVersion_Get( void )
{
   #error "ABCC_CbfCCLinkIEObjSwVersion_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Version', and return that.
   **
   ** Software version. Increment it each time new or changed CC-Link IE Field
   ** functionality is implemented, e.g. a change of the profile implementation
   ** (buffer memory layout).
   **
   ** Object 0xE6, instance 0x0001, attribute 0x06.
   */

   UINT8 bSoftwareVersion;

   bSoftwareVersion = /* TODO */;

   return( bSoftwareVersion );
}

/*------------------------------------------------------------------------------
** Callback function to provide whether SLMP shall be enabled or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       0 - SLMP disabled.
**       1 - SLMP enabled.
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfCCLinkIEObjEnableSLMP_Get( void )
{
   #error "ABCC_CbfCCLinkIEObjEnableSLMP_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Enable SLMP', and return that.
   **
   ** 00h: SLMP support disabled. The module does not report SLMP support and
   ** ignores all incoming SLMP requests. 01h: SLMP support enabled (default).
   **
   ** Object 0xE6, instance 0x0001, attribute 0x07.
   */

   UINT8 bEnableSlmp;

   bEnableSlmp = /* TODO */;

   return( bEnableSlmp );
}

/*------------------------------------------------------------------------------
** OPC UA Object (0xE3)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to define the OPC UA model to use
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       0: Disabled (default)
**       1: CompactCom 40 model
**       2: Application defined model
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfOPCUAObjModel_Get( void )
{
   #error "ABCC_CbfOPCUAObjModel_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Model', and return that.
   **
   ** OPC UA model to use. 0: disabled (default), 1: CompactCom 40 model,
   ** 2: application defined model.
   **
   ** Object 0xE3, instance 0x0001, attribute 0x01.
   */

   UINT8 bModel;

   bModel = /* TODO */;

   return( bModel );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Application URI/Local server namespace URI
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfOPCUAObjApplURI_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjApplURI_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Application URI', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Application URI, also used as local server namespace URI. Maximum 128
   ** bytes. Default: "urn:<hostname/serialnumber>:anybus:compactcom40".
   **
   ** Object 0xE3, instance 0x0001, attribute 0x02.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Vendor namespace URI
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfOPCUAObjVendorNamespaceURI_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjVendorNamespaceURI_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor namespace URI', write that to the
   ** data buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Vendor namespace URI. Maximum 128 bytes. Default:
   ** "http://hms-networks.com/UA/Anybus/CompactCom40".
   **
   ** Object 0xE3, instance 0x0001, attribute 0x03.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the name of the DeviceType
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfOPCUAObjDeviceTypeName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjDeviceTypeName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device type name', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Name of the DeviceType. Maximum 64 bytes. Default:
   ** "CompactCom40DeviceType".
   **
   ** Object 0xE3, instance 0x0001, attribute 0x04.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the name of the instance of the DeviceType
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfOPCUAObjDeviceInstanceName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjDeviceInstanceName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device instance name', write that to the
   ** data buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Name of the instance of the DeviceType that represents the device in
   ** the local namespace. Maximum 64 bytes. Default: "CompactCom40".
   **
   ** Object 0xE3, instance 0x0001, attribute 0x05.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Product URI
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfOPCUAObjProductURI_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjProductURI_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Product URI', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** URI that identifies the software, part of the BuildInfo structure of
   ** the Server object. Maximum 128 bytes. Default:
   ** "http://hms-networks.com/UA/Anybus/CompactCom40/[networktype]/
   ** [softwareversion]".
   **
   ** Object 0xE3, instance 0x0001, attribute 0x06.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to configure the server limits.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed struct of
**                         1 x UINT16, 3 x UINT32 shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 14 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfOPCUAObjLimits_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjLimits_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Limits', write that to the data buffer
   ** given by "pvPackedArrDest", and return the size of the data.
   **
   ** Elements: maximum number of MonitoredItems (default 8, range 8 - 100),
   ** minimum publishing interval in ms (default 1000, range 1000 - 86400000),
   ** minimum sampling interval in ms (default 1000, range 10 - 86400000),
   ** maximum MonitoredItem queue size (default 1, range 1 - 110). The product
   ** of the maximum number of MonitoredItems and the maximum queue size must
   ** not exceed 2200. If one of the values is out of range, none of the
   ** values is used. Elements 3 and 4 may be omitted (revision 1 behavior:
   ** element 2 is also used as minimum sampling interval); in that case
   ** return only the first 6 bytes. Take care to verify the configuration
   ** together with the other interfaces of the module, as too low or too
   ** high values can prevent the module from publishing all monitored items
   ** in time.
   **
   ** Object 0xE3, instance 0x0001, attribute 0x07.
   */

   UINT16 iMaxMonitoredItems;
   UINT32 lMinPublishingInterval;
   UINT32 lMinSamplingInterval;
   UINT32 lMaxQueueSize;

   iMaxMonitoredItems = /* TODO */;
   lMinPublishingInterval = /* TODO */;
   lMinSamplingInterval = /* TODO */;
   lMaxQueueSize = /* TODO */;

   ABCC_SetData16( pvPackedArrDest, iMaxMonitoredItems, 0 );
   ABCC_SetData32( pvPackedArrDest, lMinPublishingInterval, 2 );
   ABCC_SetData32( pvPackedArrDest, lMinSamplingInterval, 6 );
   ABCC_SetData32( pvPackedArrDest, lMaxQueueSize, 10 );

   return( ABP_OPCUA_IA_LIMITS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to configure one or multiple application models.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where an array of structs of
**                         2 x UINT8, 1 x UINT16 shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfOPCUAObjApplicationModels_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjApplicationModels_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Application models', write that to the data
   ** buffer given by "pvPackedArrDest", and return the size of the data.
   **
   ** Array of application models, each consisting of 2 x UINT8 and 1 x UINT16.
   ** At most ABP_OPCUA_IA_APPLICATIONS_MODELS_MAX (35) entries. The attribute
   ** is only used if the OPC UA Model attribute (0x01) is 2 (application
   ** defined model). If it is not implemented, one application model with
   ** the file name binarynodeset.hiff in the file system root is assumed.
   **
   ** Elements of each entry: application model filename index (resolved with
   ** the command Get_Application_Models_Filename), namespace URI index
   ** (resolved with Get_Application_Models_Namespace, not used for the first
   ** entry), and ADI offset (added to the ADI numbers of this model).
   **
   ** Object 0xE3, instance 0x0001, attribute 0x08.
   */

   UINT16 iOffset;

   iOffset = 0;
   while( /* TODO */ )
   {
      ABCC_SetData8( pvPackedArrDest, /* TODO: file index */, iOffset );
      iOffset += ABP_UINT8_SIZEOF;
      ABCC_SetData8( pvPackedArrDest, /* TODO: URI index */, iOffset );
      iOffset += ABP_UINT8_SIZEOF;
      ABCC_SetData16( pvPackedArrDest, /* TODO: ADI offset */, iOffset );
      iOffset += ABP_UINT16_SIZEOF;
   }

   return( iOffset );
}

/*------------------------------------------------------------------------------
** Callback function to report latest status value.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed struct of
**                         2 x UINT8 shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes, always 2 in this case.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfOPCUAObjStatus_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjStatus_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Status', write that to the data buffer
   ** given by "pvPackedArrDest", and return the size of the data.
   **
   ** Latest status value, 2 x UINT8. The first element is the current state of
   ** the OPC UA server (ABP_OPCUA_STATUS_..., e.g. 0: not started, 2: started,
   ** 3: client connected, 4: stopped, 128 and above: error). The second
   ** element is the current number of connected clients. Both values shall
   ** be 0 on startup and are then set by the module. The attribute can be
   ** read for troubleshooting purposes.
   **
   ** Object 0xE3, instance 0x0001, attribute 0x09.
   */

   UINT8 bState;
   UINT8 bNumClients;

   bState = /* TODO */;
   bNumClients = /* TODO */;

   ABCC_SetData8( pvPackedArrDest, bState, 0 );
   ABCC_SetData8( pvPackedArrDest, bNumClients, 1 );

   return( ABP_OPCUA_IA_STATUS_DS );
}

/*------------------------------------------------------------------------------
** Callback function to set the latest status value.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc - Pointer to buffer containing the data, a packed
**                        struct of 2 x UINT8.
**       iBuffSizeBytes - Size of the buffer in bytes, always 2 in this case.
**
** Returns:
**       None
**------------------------------------------------------------------------------
*/
void ABCC_CbfOPCUAObjStatus_Set( void* pvPackedArrSrc, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfOPCUAObjStatus_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Status' to local storage.
   **
   ** Latest status value, 2 x UINT8. The first element is the current state of
   ** the OPC UA server (ABP_OPCUA_STATUS_..., e.g. 0: not started, 2: started,
   ** 3: client connected, 4: stopped, 128 and above: error). The second
   ** element is the current number of connected clients. Both values shall
   ** be 0 on startup and are then set by the module. The attribute can be
   ** read for troubleshooting purposes.
   **
   ** Object 0xE3, instance 0x0001, attribute 0x09.
   */

   UINT8 bState;
   UINT8 bNumClients;

   ABCC_GetData8( pvPackedArrSrc, &bState, 0 );
   ABCC_GetData8( pvPackedArrSrc, &bNumClients, 1 );

   /* TODO */ = bState;
   /* TODO */ = bNumClients;

   return;
}

/*------------------------------------------------------------------------------
** Callback function to specify the maximum session timeout in milliseconds.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Maximum session timeout in milliseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfOPCUAObjMaxSessionTimeout_Get( void )
{
   #error "ABCC_CbfOPCUAObjMaxSessionTimeout_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Max session timeout', and return that.
   **
   ** Maximum session timeout in milliseconds. Default: 300000 (5 minutes).
   **
   ** Object 0xE3, instance 0x0001, attribute 0x0A.
   */

   UINT32 lMaxSessionTimeout;

   lMaxSessionTimeout = /* TODO */;

   return( lMaxSessionTimeout );
}

/*------------------------------------------------------------------------------
** Callback function to specify the maximum security token lifetime in
** milliseconds.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Maximum security token lifetime in milliseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfOPCUAObjMaxSecurityTokenLifetime_Get( void )
{
   #error "ABCC_CbfOPCUAObjMaxSecurityTokenLifetime_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Max security token lifetime', and return
   ** that.
   **
   ** Maximum security token lifetime in milliseconds. Default: 300000
   ** (5 minutes).
   **
   ** Object 0xE3, instance 0x0001, attribute 0x0B.
   */

   UINT32 lMaxSecTokenLifetime;

   lMaxSecTokenLifetime = /* TODO */;

   return( lMaxSecTokenLifetime );
}

/*------------------------------------------------------------------------------
** CC-Link IE TSN Host Object (0xE1)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to retrieve the Vendor Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Vendor Code of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjVendorCode_Get( void )
{
   #error "ABCC_CbfCCLinkIETObjVendorCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor Code', and return that.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x01.
   */

   UINT16 iVendorCode;

   iVendorCode = /* TODO */;

   return( iVendorCode );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Vendor Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCCLinkIETObjVendorName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Vendor Name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x02.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Model Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Model Code of the device.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfCCLinkIETObjModelCode_Get( void )
{
   #error "ABCC_CbfCCLinkIETObjModelCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Model Code', and return that.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x03.
   */

   UINT32 lModelCode;

   lModelCode = /* TODO */;

   return( lModelCode );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Expansion Model Code to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Expansion Model Code of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjExpansionModelCode_Get( void )
{
   #error "ABCC_CbfCCLinkIETObjExpansionModelCode_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Expansion Model Code', and return that.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x04.
   */

   UINT16 iExpansionModelCode;

   iExpansionModelCode = /* TODO */;

   return( iExpansionModelCode );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Model Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjModelName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCCLinkIETObjModelName_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Model Name', write that to the data buffer
   ** given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x05.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Device Type to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Device Type of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjDeviceType_Get( void )
{
   #error "ABCC_CbfCCLinkIETObjDeviceType_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device Type', and return that.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x06.
   */

   UINT16 iDeviceType;

   iDeviceType = /* TODO */;

   return( iDeviceType );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Device Version to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Device Version of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjDeviceVersion_Get( void )
{
   #error "ABCC_CbfCCLinkIETObjDeviceVersion_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Device Version', and return that.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x07.
   */

   UINT16 iDeviceVersion;

   iDeviceVersion = /* TODO */;

   return( iDeviceVersion );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Firmware Version to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Firmware Version of the device.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjFWVersion_Get( void )
{
   #error "ABCC_CbfCCLinkIETObjFWVersion_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Firmware Version', and return that.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x08.
   */

   UINT16 iFirmwareVersion;

   iFirmwareVersion = /* TODO */;

   return( iFirmwareVersion );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Hardware Version to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Hardware Version of the device.
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfCCLinkIETObjHWVersion_Get( void )
{
   #error "ABCC_CbfCCLinkIETObjHWVersion_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Hardware Version', and return that.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x09.
   */

   UINT8 bHardwareVersion;

   bHardwareVersion = /* TODO */;

   return( bHardwareVersion );
}

/*------------------------------------------------------------------------------
** Callback function to retrieve the Serial Number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes - Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjSerialNumber_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes )
{
   #error "ABCC_CbfCCLinkIETObjSerialNumber_Get()" has not been ported!

   /*
   ** PORTING ALERT!
   **
   ** Fetch/generate the value for 'Serial Number', write that to the data
   ** buffer given by "pcPackedStrDest", and return the size of the data.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x0A.
   */

   /*
   ** NOTE: The returned string must fit into the buffer given by
   ** "iBuffSizeBytes". Keep the message size restrictions in mind, which are
   ** defined by the message size defines of the driver (e.g.
   ** ABCC_CFG_MAX_MSG_SIZE). Do not return more bytes than the buffer can
   ** hold.
   */

   UINT16 iStrLen;

   iStrLen = (UINT16)strlen( /* TODO */ );
   ABCC_SetString( pcPackedStrDest, /* TODO */, iStrLen, 0 );

   return( iStrLen );
}

/*------------------------------------------------------------------------------
** Callback function to provide the Clock Offset to the host application.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc - Pointer to buffer containing a packed struct of
**                        1 x SINT64, 1 x SINT32, 1 x SINT16, 1 x SINT16
**       iSizeBytes - Size of the buffer in bytes, 16 in this case.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfCCLinkIETObjClockOffset_Set( void* pvPackedArrSrc, UINT16 iSizeBytes )
{
   #error "ABCC_CbfCCLinkIETObjClockOffset_Set()" has not been ported!

   /*
   ** NOTE: If the value has to be validated, the command can be answered with
   ** an error response. Call ABCC_API_SetCbfError() before returning, e.g.
   ** ABCC_API_SetCbfError( ABP_ERR_OUT_OF_RANGE, 0 ). This requires that
   ** ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1.
   */

   /*
   ** PORTING ALERT!
   **
   ** Write the value of 'Clock Offset' to local storage.
   **
   ** Object 0xE1, instance 0x0001, attribute 0x0B.
   */

   ABP_CIET_ClockOffsetType sValues;

   /* ABCC_GetData64 requires at least one of these driver options. */
#if( ABCC_CFG_64BIT_ADI_SUPPORT_ENABLED || ABCC_CFG_DOUBLE_ADI_SUPPORT_ENABLED )
   ABCC_GetData64( pvPackedArrSrc, &sValues.llOffsetSec, 0 );
#else
   #error "Enable ABCC_CFG_64BIT_ADI_SUPPORT_ENABLED or ABCC_CFG_DOUBLE_ADI_SUPPORT_ENABLED to use this template."
#endif
   ABCC_GetData32( pvPackedArrSrc, &sValues.lOffsetNanoSec, 8 );
   ABCC_GetData16( pvPackedArrSrc, &sValues.iUtcOffsetMin, 12 );
   ABCC_GetData16( pvPackedArrSrc, &sValues.iSummerTimeOffsetMin, 14 );

   /* TODO */ = sValues;

   return;
}

#endif /* 0 */
