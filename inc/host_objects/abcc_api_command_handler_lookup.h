/*******************************************************************************
** Copyright 2018-present HMS Industrial Networks AB.
** Licensed under the MIT License.
********************************************************************************
** File Description:
** Command handler lookup macros and callback function definitions.
********************************************************************************
*/

#ifndef ABCC_HOST_ATTR_LOOKUP_H_
#define ABCC_HOST_ATTR_LOOKUP_H_

#include "../../src/abcc_api_config.h"
#include "abp.h"
#include "abp_bac.h"
#include "abp_cop.h"
#include "abp_ccl.h"
#include "abp_cfn.h"
#include "abp_ciet.h"
#include "abp_ect.h"
#include "abp_eip.h"
#include "abp_pnio.h"
#include "abp_mod.h"
#include "abp_etn.h"
#include "abp_dpv1.h"
#include "abp_dev.h"
#include "abp_epl.h"
#include "abp_sync.h"
#include "abp_opcua.h"
#include "abcc_types.h"

/*******************************************************************************
** Predefined macros to be registered into the user defined list
** ABCC_API_COMMAND_RESPONSE_LIST to select what commands to be responded to and
** how (callback function or constant value).
**
** To use constant value:
**    The macros ending with _VALUE(x) shall be registered with x replaced by the
**    value of the datatype specified in .uData.
**
** To use callback function:
**    The macros ending with _CBFUNC shall be registred and the function pointed
**    to by .uCbx shall be implemented.
**
** While both constant values and callback functions can be mixed in
** ABCC_API_COMMAND_RESPONSE_LIST, both types for a specific command cannot be
** registered simultaneously.
********************************************************************************
*/

/*------------------------------------------------------------------------------
** Error reporting for the Get_Attribute, Set_Attribute and Get_Enum_String
** callback functions (_GET_CBFUNC, _SET_CBFUNC and _GET_ENUM_STR_CBFUNC
** macros).
**
** Available if ABCC_API_CBF_ERROR_REPORTING_ENABLED is set to 1
** (abcc_api_config.h). The prototypes of the callback functions are not
** affected.
**
** A callback calls ABCC_API_SetCbfError() before it returns to make the API
** answer the command with an error response instead of the normal response.
** The value returned by the callback (Get, Get_Enum_String) is then discarded.
** Without a call, the command is answered normally.
**
** Get_Enum_String: Without error reporting, the callback can only return FALSE,
** which the API answers with ABP_ERR_INV_CMD_EXT_1 (unknown enum value). With
** error reporting, the callback can report other errors as well and the
** reported error replaces ABP_ERR_INV_CMD_EXT_1.
**
** Variable data size attributes (strings and buffers):
**    Get: The callback returns the size of the data it has written. If the
**         data does not fit into the buffer given by the API, report
**         ABP_ERR_MSG_CHANNEL_TOO_SMALL (or another suitable error) instead.
**    Set: The callback receives the size of the data and can reject it with
**         e.g. ABP_ERR_NOT_ENOUGH_DATA, ABP_ERR_TOO_MUCH_DATA or
**         ABP_ERR_OUT_OF_RANGE.
**------------------------------------------------------------------------------
** Arguments:
**       bErrorCode         - ABP error code (ABP_MsgErrorCodeType). If it is
**                            ABP_ERR_NO_ERROR, a previously reported error in
**                            the same callback is cleared. If the last call
**                            reports an error code, that is the one sent.
**       bObjSpecificError  - Object specific error code. Only sent if
**                            bErrorCode is ABP_ERR_OBJ_SPECIFIC, otherwise
**                            it is ignored.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
#if ABCC_API_CBF_ERROR_REPORTING_ENABLED
void ABCC_API_SetCbfError( UINT8 bErrorCode, UINT8 bObjSpecificError );
#endif

/*------------------------------------------------------------------------------
** Application Object (0xFF)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if APP_OBJ_ENABLE
#define APP_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_APP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "Application" }, \
                               { .bObject = ABP_OBJ_NUM_APP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x02 }, \
                               { .bObject = ABP_OBJ_NUM_APP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_APP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define APP_OBJ_OBJ_ATTRIBUTES
#endif

#if APP_OBJ_ENABLE
/* Reset (object command) */
#define ABCC_APPLICATION_OBJ_OA_RESET_CBFUNC              { .bObject = ABP_OBJ_NUM_APP, .bInstance = ABP_INST_OBJ,                                           .bCommand = ABP_CMD_RESET,                                                                                                   .uCbx.pnResetObj       = ABCC_CbfApplicationObj_Reset }

/* Reset request (object command) */
#define ABCC_APPLICATION_OBJ_OA_RESET_REQUEST_CBFUNC      { .bObject = ABP_OBJ_NUM_APP, .bInstance = ABP_INST_OBJ,                                           .bCommand = ABP_APP_CMD_RESET_REQUEST,                                                                                       .uCbx.pnResetReqObj    = ABCC_CbfApplicationObj_ResetRequest }

/* Attribute 1: Configured */
#define ABCC_APPLICATION_OBJ_CONFIGURED_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_CONFIGURED,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr   = ABCC_CbfApplicationObjConfigured_Get }

/* Attribute 2: Supported languages */
#define ABCC_APPLICATION_OBJ_SUP_LANG_GET_VALUE(x, y)     { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_SUP_LANG,     .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer    = (x),                                                                                                 .uAttrLength.iDataSize = (y) }
#define ABCC_APPLICATION_OBJ_SUP_LANG_GET_CBFUNC          { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_SUP_LANG,     .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BUFFER,                                                             .uCbx.pnGetArrAttr     = ABCC_CbfApplicationObjSupportedLang_Get }
#define ABCC_APPLICATION_OBJ_SUP_LANG_GET_ENUM_STR_CBFUNC { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_SUP_LANG,     .bCommand = ABP_CMD_GET_ENUM_STR,                                                                                            .uCbx.pnGetEnumStrAttr = ABCC_CbfApplicationObjSupportedLang_GetEnumString }

/* Attribute 3: Serial number */
#define ABCC_APPLICATION_OBJ_SERIAL_NR_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_SER_NUM,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_APPLICATION_OBJ_SERIAL_NR_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_SER_NUM,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32,                                                             .uCbx.pnGetUint32Attr  = ABCC_CbfApplicationObjSerialNum_Get }

/* Attribute 4: Parameter control sum */
#define ABCC_APPLICATION_OBJ_PARAM_CTRL_SUM_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_PAR_CRTL_SUM, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_APP_IA_PAR_CRTL_SUM_DS,     .uCbx.pnGetArrAttr     = ABCC_CbfApplicationObjParamControlSum_Get }

/* Attribute 5: Candidate firmware available flag */
#define ABCC_APPLICATION_OBJ_FW_AVAILABLE_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_FW_AVAILABLE, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr   = ABCC_CbfApplicationObjFirmwareAvailable_Get }
#define ABCC_APPLICATION_OBJ_FW_AVAILABLE_SET_CBFUNC      { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_FW_AVAILABLE, .bCommand = ABP_CMD_SET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnSetBool8Attr   = ABCC_CbfApplicationObjFirmwareAvailable_Set }

/* Attribute 6: Hardware configurable address */
#define ABCC_APPLICATION_OBJ_HW_CONF_ADDR_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_HW_CONF_ADDR, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_APPLICATION_OBJ_HW_CONF_ADDR_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_HW_CONF_ADDR, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr    = ABCC_CbfApplicationObjHWConfAddress_Get }

/* Attribute 8: Vendor name */
#define ABCC_APPLICATION_OBJ_VENDOR_NAME_GET_VALUE(x)     { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_VENDOR_NAME,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString          = (x) }
#define ABCC_APPLICATION_OBJ_VENDOR_NAME_GET_CBFUNC       { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_VENDOR_NAME,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize = ABP_APP_IA_VENDOR_NAME_MAX_DS,  .uCbx.pnGetStrAttr     = ABCC_CbfApplicationObjVendorName_Get }

/* Attribute 9: Product name */
#define ABCC_APPLICATION_OBJ_PRODUCT_NAME_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_PRODUCT_NAME, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString          = (x) }
#define ABCC_APPLICATION_OBJ_PRODUCT_NAME_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_PRODUCT_NAME, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize = ABP_APP_IA_PRODUCT_NAME_MAX_DS, .uCbx.pnGetStrAttr     = ABCC_CbfApplicationObjProductName_Get }

/* Attribute 10: Firmware version */
#define ABCC_APPLICATION_OBJ_FW_VERSION_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_FW_VERSION,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer    = (x),                                                                                                 .uAttrLength.iDataSize = ABP_APP_IA_FW_VERSION_DS }
#define ABCC_APPLICATION_OBJ_FW_VERSION_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_FW_VERSION,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_APP_IA_FW_VERSION_DS,       .uCbx.pnGetArrAttr     = ABCC_CbfApplicationObjFWVersion_Get }

/* Attribute 11: Hardware version */
#define ABCC_APPLICATION_OBJ_HW_VERSION_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_HW_VERSION,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16        = (x) }
#define ABCC_APPLICATION_OBJ_HW_VERSION_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_APP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_APP_IA_HW_VERSION,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16,                                                             .uCbx.pnGetUint16Attr  = ABCC_CbfApplicationObjHWVersion_Get }
#endif

/*------------------------------------------------------------------------------
** BACnet Host Object (0xEF)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if BAC_OBJ_ENABLE
#define BAC_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_BAC, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "BACnet" }, \
                               { .bObject = ABP_OBJ_NUM_BAC, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                               { .bObject = ABP_OBJ_NUM_BAC, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_BAC, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define BAC_OBJ_OBJ_ATTRIBUTES
#endif

#if BAC_OBJ_ENABLE
/* Attribute 1: Object name (max. length: 64 bytes) */
#define ABCC_BACNET_OBJ_OBJECT_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_OBJECT_NAME,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_BACNET_OBJ_OBJECT_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_OBJECT_NAME,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_BAC_IA_OBJECT_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfBACnetObjObjectName_Get }

/* Attribute 2: Vendor name (max. length: 64 bytes) */
#define ABCC_BACNET_OBJ_VENDOR_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_VENDOR_NAME,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_BACNET_OBJ_VENDOR_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_VENDOR_NAME,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_BAC_IA_VENDOR_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfBACnetObjVendorName_Get }

/* Attribute 3: Vendor identifier (default = 486) */
#define ABCC_BACNET_OBJ_VENDOR_ID_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_VENDOR_IDENTIFIER,    .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16    = (x) }
#define ABCC_BACNET_OBJ_VENDOR_ID_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_VENDOR_IDENTIFIER,    .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfBACnetObjVendorId_Get }

/* Attribute 4: Model name (max length: 64 bytes) */
#define ABCC_BACNET_OBJ_MODEL_NAME_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_MODEL_NAME,           .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_BACNET_OBJ_MODEL_NAME_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_MODEL_NAME,           .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_BAC_IA_MODEL_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfBACnetObjModelName_Get }

/* Attribute 5: Firmware revision (max. length: 16 bytes) */
#define ABCC_BACNET_OBJ_FW_REV_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_FIRMWARE_REVISION,    .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_BACNET_OBJ_FW_REV_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_FIRMWARE_REVISION,    .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_BAC_IA_FIRMWARE_REVISION_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfBACnetObjFwRev_Get }

/* Attribute 6: Application software version (max. length: 16 bytes) */
#define ABCC_BACNET_OBJ_APP_SW_VER_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_APP_SOFTWARE_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_BACNET_OBJ_APP_SW_VER_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_APP_SOFTWARE_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_BAC_IA_APP_SOFTWARE_VERSION_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfBACnetObjAppSwVer_Get }

/* Attribute 9: Password (max. length: 20 bytes) */
#define ABCC_BACNET_OBJ_PASSWORD_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_PASSWORD,             .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_BACNET_OBJ_PASSWORD_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_BAC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_BAC_IA_PASSWORD,             .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_BAC_IA_PASSWORD_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfBACnetObjPassword_Get }
#endif

/*------------------------------------------------------------------------------
** CANopen Object (0xFB)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if COP_OBJ_ENABLE
#define COP_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_COP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "CANopen" }, \
                               { .bObject = ABP_OBJ_NUM_COP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                               { .bObject = ABP_OBJ_NUM_COP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_COP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define COP_OBJ_OBJ_ATTRIBUTES
#endif

#if COP_OBJ_ENABLE
/* Attribute 1: Vendor ID (default = 0x0000001B) */
#define ABCC_CANOPEN_OBJ_VENDOR_ID_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_VENDOR_ID,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_CANOPEN_OBJ_VENDOR_ID_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_VENDOR_ID,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfCANopenObjVendorId_Get }

/* Attribute 2: Product code (default = 0x0000000D) */
#define ABCC_CANOPEN_OBJ_PRODUCT_CODE_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_PRODUCT_CODE,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_CANOPEN_OBJ_PRODUCT_CODE_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_PRODUCT_CODE,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfCANopenObjProductCode_Get }

/* Attribute 3: Major revision */
#define ABCC_CANOPEN_OBJ_MAJOR_REV_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MAJOR_REV,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16        = (x) }
#define ABCC_CANOPEN_OBJ_MAJOR_REV_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MAJOR_REV,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCANopenObjMajorRev_Get }

/* Attribute 4: Minor revision */
#define ABCC_CANOPEN_OBJ_MINOR_REV_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MINOR_REV,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16        = (x) }
#define ABCC_CANOPEN_OBJ_MINOR_REV_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MINOR_REV,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCANopenObjMinorRev_Get }

/* Attribute 5: Serial number */
#define ABCC_CANOPEN_OBJ_SERIAL_NUM_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_SERIAL_NUMBER,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_CANOPEN_OBJ_SERIAL_NUM_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_SERIAL_NUMBER,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfCANopenObjSerialNumber_Get }

/* Attribute 6: Manufacturer device name (max. length: 64 bytes) */
#define ABCC_CANOPEN_OBJ_MANF_DEV_NAME_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MANF_DEV_NAME,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_CANOPEN_OBJ_MANF_DEV_NAME_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MANF_DEV_NAME,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_COP_IA_MANF_DEV_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfCANopenObjManfDevName_Get }

/* Attribute 7: Manufacturer hardware version (max. length: 64 bytes) */
#define ABCC_CANOPEN_OBJ_MANF_HW_VER_GET_VALUE(x)     { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MANF_HW_VER,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_CANOPEN_OBJ_MANF_HW_VER_GET_CBFUNC       { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MANF_HW_VER,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_COP_IA_MANF_HW_VER_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfCANopenObjManfHwVer_Get }

/* Attribute 8: Manufacturer software version (max. length: 64 bytes) */
#define ABCC_CANOPEN_OBJ_MANF_SW_VER_GET_VALUE(x)     { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MANF_SW_VER,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_CANOPEN_OBJ_MANF_SW_VER_GET_CBFUNC       { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_MANF_SW_VER,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_COP_IA_MANF_SW_VER_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfCANopenObjManfSwVer_Get }

/* Attribute 10: Device type (default = 0x00000000) */
#define ABCC_CANOPEN_OBJ_DEVICE_TYPE_GET_VALUE(x)     { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_DEVICE_TYPE,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_CANOPEN_OBJ_DEVICE_TYPE_GET_CBFUNC       { .bObject = ABP_OBJ_NUM_COP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_COP_IA_DEVICE_TYPE,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfCANopenObjDeviceType_Get }
#endif

/*------------------------------------------------------------------------------
** CC-Link Host Object (0xF7)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registered into the list automatically when the object is enabled.) */
#if CCL_OBJ_ENABLE
#define CCL_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_CCL, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "CC-Link" }, \
                               { .bObject = ABP_OBJ_NUM_CCL, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                               { .bObject = ABP_OBJ_NUM_CCL, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_CCL, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define CCL_OBJ_OBJ_ATTRIBUTES
#endif

#if CCL_OBJ_ENABLE
/* Attribute 1: Vendor Code (default = 0x0212) */
#define ABCC_CCLINK_OBJ_VENDOR_ID_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_VENDOR_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_CCLINK_OBJ_VENDOR_ID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_VENDOR_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCCLinkObjVendorCode_Get } 

/* Attribute 2: SW Version */
#define ABCC_CCLINK_OBJ_SW_VERSION_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_SOFTWARE_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8 = (x) }
#define ABCC_CCLINK_OBJ_SW_VERSION_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_SOFTWARE_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfCCLinkObjSwVersion_Get } 

/* Attribute 3: Model Code (default = 0x7F) */
#define ABCC_CCLINK_OBJ_MODEL_CODE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_MODEL_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8 = (x) }
#define ABCC_CCLINK_OBJ_MODEL_CODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_MODEL_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfCCLinkObjModelCode_Get } 

/* Attribute 4: Network Settings (format: "CC-Link Version"(UINT8) "Number of occupied stations"(UINT8) "Number of extension cycles"(UINT8)) */
#define ABCC_CCLINK_OBJ_NETWORK_SETTINGS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_NETWORK_SETTINGS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_CCL_IA_NETWORK_SETTINGS_DS, .uData.pacStringBuffer = (x), }
#define ABCC_CCLINK_OBJ_NETWORK_SETTINGS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_NETWORK_SETTINGS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_CCL_IA_NETWORK_SETTINGS_DS, .uCbx.pnGetArrAttr = ABCC_CbfCCLinkObjNetworkSettings_Get }

/* Attribute 5: System Area Handler */
#define ABCC_CCLINK_OBJ_SYS_AREA_HANDLER_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_SYS_AREA_HANDLER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_INT16, .uData.iSigned16 = (x) }
#define ABCC_CCLINK_OBJ_SYS_AREA_HANDLER_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_SYS_AREA_HANDLER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_INT16, .uCbx.pnGetInt16Attr = ABCC_CbfCCLinkObjSysAreaHandler_Get } 

/* Attribute 6: Output Hold/Clear */
#define ABCC_CCLINK_OBJ_HOLD_CLEAR_SETTING_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_HOLD_CLEAR_SETTING, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8 = (x) }
#define ABCC_CCLINK_OBJ_HOLD_CLEAR_SETTING_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CCL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CCL_IA_HOLD_CLEAR_SETTING, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfCCLinkObjOutputHoldClear_Get } 
#endif

/*------------------------------------------------------------------------------
** CC-Link IE Field Network Host Object (0xE6)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if CFN_OBJ_ENABLE
#define CFN_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_CFN, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "CC-Link IE Field Network" }, \
                               { .bObject = ABP_OBJ_NUM_CFN, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                               { .bObject = ABP_OBJ_NUM_CFN, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_CFN, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define CFN_OBJ_OBJ_ATTRIBUTES
#endif

#if CFN_OBJ_ENABLE
/* Attribute 1: Vendor code (default = 0x0212) */
#define ABCC_CCLINKIE_OBJ_VENDOR_CODE_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_VENDOR_CODE,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16        = (x) }
#define ABCC_CCLINKIE_OBJ_VENDOR_CODE_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_VENDOR_CODE,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCCLinkIEObjVendorCode_Get } 

/* Attribute 2: Vendor name (max. length: 31 bytes) */
#define ABCC_CCLINKIE_OBJ_VENDOR_NAME_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_VENDOR_NAME,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_CCLINKIE_OBJ_VENDOR_NAME_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_VENDOR_NAME,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_CFN_IA_VENDOR_NAME_DS, .uCbx.pnGetStrAttr = ABCC_CbfCCLinkIEObjVendorName_Get }

/* Attribute 3: Model/Device type (default = 0x007F) */
#define ABCC_CCLINKIE_OBJ_MODEL_TYPE_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_MODEL_TYPE,       .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16        = (x) }
#define ABCC_CCLINKIE_OBJ_MODEL_TYPE_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_MODEL_TYPE,       .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCCLinkIEObjModelType_Get } 

/* Attribute 4: Model name (max. length: 19 bytes)*/
#define ABCC_CCLINKIE_OBJ_MODEL_NAME_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_MODEL_NAME,       .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_CCLINKIE_OBJ_MODEL_NAME_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_MODEL_NAME,       .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_CFN_IA_MODEL_NAME_DS, .uCbx.pnGetStrAttr = ABCC_CbfCCLinkIEObjModelName_Get }

/* Attribute 5: Model code (default = 0x00000002) */
#define ABCC_CCLINKIE_OBJ_MODEL_CODE_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_MODEL_CODE,       .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_CCLINKIE_OBJ_MODEL_CODE_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_MODEL_CODE,       .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfCCLinkIEObjModelCode_Get } 

/* Attribute 6: Software version */
#define ABCC_CCLINKIE_OBJ_SW_VERSION_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_SW_VERSION,       .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8        = (x) }
#define ABCC_CCLINKIE_OBJ_SW_VERSION_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_SW_VERSION,       .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfCCLinkIEObjSwVersion_Get } 

/* Attribute 7: Enable SLMP (default = 0x01) */
#define ABCC_CCLINKIE_OBJ_ENABLE_SLMP_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_ENABLE_SLMP,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8        = (x) }
#define ABCC_CCLINKIE_OBJ_ENABLE_SLMP_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_CFN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CFN_IA_ENABLE_SLMP,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfCCLinkIEObjEnableSLMP_Get }

/* Attribute 8: Enable SLMP Request Forwarding (default = 0x00) */
/* Not supported: the Anybus forwards SLMP requests to the application
** via the Slmp_Server_Request command (0x11), which is not implemented
** in the driver API. Forwarding therefore stays disabled, and the
** CompactCom answers SLMP requests itself. */
#endif

/*------------------------------------------------------------------------------
** CC-Link IE TSN Host Object (0xE1)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registered into the list automatically when the object is enabled.) */
#if CIET_OBJ_ENABLE
#define CIET_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_CIET, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "CC-Link IE TSN" }, \
                                { .bObject = ABP_OBJ_NUM_CIET, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                                { .bObject = ABP_OBJ_NUM_CIET, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                                { .bObject = ABP_OBJ_NUM_CIET, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define CIET_OBJ_OBJ_ATTRIBUTES
#endif

#if CIET_OBJ_ENABLE
/* Attribute 1: Vendor Code (default = 0x0212) */
#define ABCC_CIET_OBJ_VENDOR_CODE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_VENDOR_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_CIET_OBJ_VENDOR_CODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_VENDOR_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCCLinkIETObjVendorCode_Get }

/* Attribute 2: Vendor Name */
#define ABCC_CIET_OBJ_VENDOR_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_VENDOR_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_CIET_OBJ_VENDOR_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_VENDOR_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_CIET_IA_VENDOR_NAME_DS, .uCbx.pnGetStrAttr = ABCC_CbfCCLinkIETObjVendorName_Get }

/* Attribute 3: Model Code (default = 0x0000 0003) */
#define ABCC_CIET_OBJ_MODEL_CODE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_MODEL_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_CIET_OBJ_MODEL_CODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_MODEL_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfCCLinkIETObjModelCode_Get }

/* Attribute 4: Expansion Model Code (default = 0x0000) */
#define ABCC_CIET_OBJ_EXPANSION_MODEL_CODE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_EXPANSION_MODEL_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x), }
#define ABCC_CIET_OBJ_EXPANSION_MODEL_CODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_EXPANSION_MODEL_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCCLinkIETObjExpansionModelCode_Get }

/* Attribute 5: Model Name (max. length: 19 characters) */
#define ABCC_CIET_OBJ_MODEL_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_MODEL_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_CIET_OBJ_MODEL_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_MODEL_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_CIET_IA_MODEL_NAME_DS, .uCbx.pnGetStrAttr = ABCC_CbfCCLinkIETObjModelName_Get }

/* Attribute 6: Device Type (default = 0x007F) */
#define ABCC_CIET_OBJ_DEVICE_TYPE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_DEVICE_TYPE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_CIET_OBJ_DEVICE_TYPE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_DEVICE_TYPE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCCLinkIETObjDeviceType_Get }

/* Attribute 7: Device Version (default = 0x0000) */
#define ABCC_CIET_OBJ_DEVICE_VERSION_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_DEVICE_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_CIET_OBJ_DEVICE_VERSION_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_DEVICE_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCCLinkIETObjDeviceVersion_Get }

/* Attribute 8: Firmware Version (default = 0x0000) */
#define ABCC_CIET_OBJ_FW_VERSION_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_FW_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_CIET_OBJ_FW_VERSION_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_FW_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfCCLinkIETObjFWVersion_Get }

/* Attribute 9: Hardware Version (default = 0x00) */
#define ABCC_CIET_OBJ_HW_VERSION_CODE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_HW_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8 = (x), }
#define ABCC_CIET_OBJ_HW_VERSION_CODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_HW_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfCCLinkIETObjHWVersion_Get }

/* Attribute 10: Serial Number (max. length: 32 bytes) */
#define ABCC_CIET_OBJ_SERIAL_NUMBER_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_SERIAL_NUMBER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_CIET_OBJ_SERIAL_NUMBER_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_SERIAL_NUMBER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_CIET_IA_SERIAL_NUMBER_DS, .uCbx.pnGetStrAttr = ABCC_CbfCCLinkIETObjSerialNumber_Get }

/* Attribute 11: Clock Offset */
#define ABCC_CIET_OBJ_CLOCK_OFFSET_SET_CBFUNC   { .bObject = ABP_OBJ_NUM_CIET, .bInstance = 0x01, .uCmdExt.bAttr = ABP_CIET_IA_CLOCK_OFFSET, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_CIET_IA_CLOCK_OFFSET_DS, .uCbx.pnSetArrAttr = ABCC_CbfCCLinkIETObjClockOffset_Set }
#endif

/*------------------------------------------------------------------------------
** EtherCAT Object (0xF5)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if ECT_OBJ_ENABLE
#define ECT_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_ECT, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "EtherCAT" }, \
                               { .bObject = ABP_OBJ_NUM_ECT, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                               { .bObject = ABP_OBJ_NUM_ECT, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_ECT, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define ECT_OBJ_OBJ_ATTRIBUTES
#endif

#if ECT_OBJ_ENABLE
/* Attribute 1: Vendor ID (default = 0xE000001B) */
#define ABCC_ETHERCAT_OBJ_VENDOR_ID_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_VENDOR_ID,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_ETHERCAT_OBJ_VENDOR_ID_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_VENDOR_ID,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfEtherCATObjVendorId_Get }

/* Attribute 2: Product code (default = 0x00000036) */
#define ABCC_ETHERCAT_OBJ_PRODUCT_CODE_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_PRODUCT_CODE,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_ETHERCAT_OBJ_PRODUCT_CODE_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_PRODUCT_CODE,   .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfEtherCATObjProductCode_Get }

/* Attribute 3: Major revision */
#define ABCC_ETHERCAT_OBJ_MAJOR_REV_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MAJOR_REV,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16        = (x) }
#define ABCC_ETHERCAT_OBJ_MAJOR_REV_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MAJOR_REV,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfEtherCATObjMajorRev_Get }

/* Attribute 4: Minor revision */
#define ABCC_ETHERCAT_OBJ_MINOR_REV_GET_VALUE(x)       { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MINOR_REV,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16        = (x) }
#define ABCC_ETHERCAT_OBJ_MINOR_REV_GET_CBFUNC         { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MINOR_REV,      .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfEtherCATObjMinorRev_Get }

/* Attribute 5: Serial number */
#define ABCC_ETHERCAT_OBJ_SERIAL_NUM_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_SERIAL_NUMBER,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_ETHERCAT_OBJ_SERIAL_NUM_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_SERIAL_NUMBER,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfEtherCATObjSerialNumber_Get }

/* Attribute 6: Manufacturer Device Name (max. length: 64 bytes) */
#define ABCC_ETHERCAT_OBJ_DEVICE_NAME_GET_VALUE(x)     { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MANF_DEV_NAME,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_ETHERCAT_OBJ_DEVICE_NAME_GET_CBFUNC       { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MANF_DEV_NAME,  .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_ECT_IA_MANF_DEV_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfEtherCATObjManfDevName_Get }

/* Attribute 7: Manufacturer Hardware Version ("X.YY")  (max. length: 64 bytes) */
#define ABCC_ETHERCAT_OBJ_HW_VER_GET_VALUE(x)          { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MANF_HW_VER,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_ETHERCAT_OBJ_HW_VER_GET_CBFUNC            { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MANF_HW_VER,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_ECT_IA_MANF_HW_VER_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfEtherCATObjManfHwVer_Get }

/* Attribute 8: Manufacturer Software Version ("X.YY.ZZ") (max. length: 64 bytes) */
#define ABCC_ETHERCAT_OBJ_SW_VER_GET_VALUE(x)          { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MANF_SW_VER,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_ETHERCAT_OBJ_SW_VER_GET_CBFUNC            { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_MANF_SW_VER,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_ECT_IA_MANF_SW_VER_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfEtherCATObjManfSwVer_Get }

/* Attribute 10: Device type (default = 0x00000000) */
#define ABCC_ETHERCAT_OBJ_DEVICE_TYPE_GET_VALUE(x)     { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_DEVICE_TYPE,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32        = (x) }
#define ABCC_ETHERCAT_OBJ_DEVICE_TYPE_GET_CBFUNC       { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_DEVICE_TYPE,    .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfEtherCATObjDeviceType_Get }

/* Attribute 16: Enable FoE (default = True) */
#define ABCC_ETHERCAT_OBJ_FOE_GET_VALUE(x)             { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_ENABLE_FOE,     .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERCAT_OBJ_FOE_GET_CBFUNC               { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_ENABLE_FOE,     .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uCbx.pnGetBool8Attr    = ABCC_CbfEtherCATObjEnableFoE_Get }

/* Attribute 17: Enable EoE (default = True) */
#define ABCC_ETHERCAT_OBJ_EOE_GET_VALUE(x)             { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_ENABLE_EOE,     .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERCAT_OBJ_EOE_GET_CBFUNC               { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_ENABLE_EOE,     .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uCbx.pnGetBool8Attr    = ABCC_CbfEtherCATObjEnableEoE_Get }

/* Attribute 19: Set Device ID as configured station alias (default = False) */
#define ABCC_ETHERCAT_OBJ_DEV_ID_AS_CSA_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_SET_DEV_ID_AS_CSA, .bCommand = ABP_CMD_GET_ATTR,  .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERCAT_OBJ_DEV_ID_AS_CSA_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_SET_DEV_ID_AS_CSA, .bCommand = ABP_CMD_GET_ATTR,  .eServiceTag = SERVICE_BOOL8,  .uCbx.pnGetBool8Attr    = ABCC_CbfEtherCATObjDeviceIDAsAlias_Get }

/* Attribute 31: Enable error register object 0x1001 */
#define ABCC_ETHERCAT_OBJ_ERR_REG_OBJ_ENABLE_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_ERR_REG_OBJ_ENABLE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uData.fBool8 = (x) }
#define ABCC_ETHERCAT_OBJ_ERR_REG_OBJ_ENABLE_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_ERR_REG_OBJ_ENABLE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uCbx.pnGetBool8Attr = ABCC_CbfEtherCATObjErrRegObjEnable_Get }

/* Attribute 32: Enable reserved objects 0x1003 and 0x1011 */
#define ABCC_ETHERCAT_OBJ_RESERVED_OBJ_ENABLE_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_RESERVED_OBJ_ENABLE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uData.fBool8 = (x) }
#define ABCC_ETHERCAT_OBJ_RESERVED_OBJ_ENABLE_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_ECT, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ECT_IA_RESERVED_OBJ_ENABLE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uCbx.pnGetBool8Attr = ABCC_CbfEtherCATObjReservedObjEnable_Get }
#endif

/*------------------------------------------------------------------------------
** EtherNet/IP Host Object (0xF8)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if EIP_OBJ_ENABLE
#define EIP_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_EIP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,            .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "EtherNet/IP" }, \
                               { .bObject = ABP_OBJ_NUM_EIP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,             .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x02 }, \
                               { .bObject = ABP_OBJ_NUM_EIP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,        .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_EIP, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST,    .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define EIP_OBJ_OBJ_ATTRIBUTES
#endif

#if EIP_OBJ_ENABLE
/* Attribute 1: Vendor ID (default = 0x005A) */
#define ABCC_ETHERNETIP_OBJ_VENDOR_ID_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_VENDOR_ID,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16   = (x) }
#define ABCC_ETHERNETIP_OBJ_VENDOR_ID_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_VENDOR_ID,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfEthernetIpObjVendorId_Get }

/* Attribute 2: Device type (default = 0x002B) */
#define ABCC_ETHERNETIP_OBJ_DEVICE_TYPE_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_DEVICE_TYPE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16   = (x) }
#define ABCC_ETHERNETIP_OBJ_DEVICE_TYPE_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_DEVICE_TYPE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfEthernetIpObjDeviceType_Get }

/* Attribute 3: Product code (default = 0x0037) */
#define ABCC_ETHERNETIP_OBJ_PRODUCT_CODE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_PRODUCT_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_ETHERNETIP_OBJ_PRODUCT_CODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_PRODUCT_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfEthernetIpObjProductCode_Get }

/* Attribute 4: Revision */
#define ABCC_ETHERNETIP_OBJ_REVISION_GET_VALUE(x)     { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_REVISION,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer = (x), .uAttrLength.iDataSize = ABP_EIP_IA_REVISION_DS }
#define ABCC_ETHERNETIP_OBJ_REVISION_GET_CBFUNC       { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_REVISION,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_EIP_IA_REVISION_DS, .uCbx.pnGetArrAttr = ABCC_CbfEthernetIpObjRevision_Get }

/* Attribute 5: Serial number */
#define ABCC_ETHERNETIP_OBJ_SERIAL_NUM_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_SERIAL_NUMBER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32   = (x) }
#define ABCC_ETHERNETIP_OBJ_SERIAL_NUM_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_SERIAL_NUMBER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfEthernetIpObjSerialNumber_Get }

/* Attribute 6: Product name (max. length: 32 characters) */
#define ABCC_ETHERNETIP_OBJ_PRODUCT_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_PRODUCT_NAME,  .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_ETHERNETIP_OBJ_PRODUCT_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_PRODUCT_NAME,  .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize =  ABP_EIP_IA_PRODUCT_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfEthernetIpObjProductName_Get }

/* Attribute 9: Enable communication settings from network (default = True) */
#define ABCC_ETHERNETIP_OBJ_COMM_SETTINGS_FROM_NET_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_COMM_SETTINGS_FROM_NET, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNETIP_OBJ_COMM_SETTINGS_FROM_NET_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_COMM_SETTINGS_FROM_NET, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uCbx.pnGetBool8Attr = ABCC_CbfEthernetIpObjCommSettingsFromNet_Get }

/* Attribute 11: CIP Request forwarding (default = False) */
#define ABCC_ETHERNETIP_OBJ_CIP_FORWARDING_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_ENABLE_APP_CIP_OBJECTS, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNETIP_OBJ_CIP_FORWARDING_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_ENABLE_APP_CIP_OBJECTS, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uCbx.pnGetBool8Attr = ABCC_CbfEthernetIpObjCipForwarding_Get }

/* Attribute 16: Disable strict IO match (default = False) */
#define ABCC_ETHERNETIP_OBJ_STRICT_IO_MATCH_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_DISABLE_STRICT_IO_MATCH, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNETIP_OBJ_STRICT_IO_MATCH_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_DISABLE_STRICT_IO_MATCH, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8, .uCbx.pnGetBool8Attr = ABCC_CbfEthernetIpObjDisableStrictIoMatch_Get }

/* Attribute 26: Enable EtherNet/IP QuickConnect (default = False) */
#define ABCC_ETHERNETIP_OBJ_QUICK_CONNECT_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_ENABLE_EIP_QC, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNETIP_OBJ_QUICK_CONNECT_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_ENABLE_EIP_QC, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uCbx.pnGetBool8Attr = ABCC_CbfEthernetIpObjEnableQuickConnect_Get }

/* Attribute 30: ABCC ADI Object Number (default = 0x00A2) */
#define ABCC_ETHERNETIP_OBJ_ADI_OBJECT_NR_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_ABCC_ADI_OBJECT, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16   = (x) }
#define ABCC_ETHERNETIP_OBJ_ADI_OBJECT_NR_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_ABCC_ADI_OBJECT, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfEthernetIpObjAdiObjectNumber_Get }

/* Attribute 31: Enable DLR (default = True) */
#define ABCC_ETHERNETIP_OBJ_DLR_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_ABCC_ENABLE_DLR, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8, .uData.fBool8              = (x) }
#define ABCC_ETHERNETIP_OBJ_DLR_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_EIP, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EIP_IA_ABCC_ENABLE_DLR, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8, .uCbx.pnGetBool8Attr = ABCC_CbfEthernetIpObjEnableDLR_Get }
#endif

/*------------------------------------------------------------------------------
** PROFINET IO Object (0xF6)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if PRT_OBJ_ENABLE
#define PRT_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "PROFINET IO" }, \
                               { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x02 }, \
                               { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define PRT_OBJ_OBJ_ATTRIBUTES
#endif

#if PRT_OBJ_ENABLE
/* Attribute 1: Device ID (default = 0x0010) */
#define ABCC_PROFINET_OBJ_DEVICE_ID_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_DEVICE_ID,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16  = (x) }
#define ABCC_PROFINET_OBJ_DEVICE_ID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_DEVICE_ID,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfinetIoObjDeviceId_Get }

/* Attribute 2: Vendor ID (default = 0x010C) */
#define ABCC_PROFINET_OBJ_VENDOR_ID_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_VENDOR_ID,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFINET_OBJ_VENDOR_ID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_VENDOR_ID,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfinetIoObjVendorId_Get }

/* Attribute 3: Station Type (max. length: 25 bytes) */
#define ABCC_PROFINET_OBJ_STATION_TYPE_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_STATION_TYPE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_PROFINET_OBJ_STATION_TYPE_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_STATION_TYPE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_PNIO_IA_STATION_TYPE_DS, .uCbx.pnGetStrAttr = ABCC_CbfProfinetIoObjStationType_Get }

/* Attribute 4: Max. no. of simultaneous application relationships (ARs) (valid range: 1-4) */
#define ABCC_PROFINET_OBJ_MAX_AR_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_MAX_AR,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_PROFINET_OBJ_MAX_AR_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_MAX_AR,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfProfinetIoObjMaxAr_Get }

/* Attribute 8: Order ID (max. length: 20 bytes) */
#define ABCC_PROFINET_OBJ_ORDER_ID_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_ORDER_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_PROFINET_OBJ_ORDER_ID_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_ORDER_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_PNIO_IA_IM_ORDER_ID_DS, .uCbx.pnGetStrAttr = ABCC_CbfProfinetIoObjOrderId_Get }

/* Attribute 9: Serial Number (max. length: 16 bytes) */
#define ABCC_PROFINET_OBJ_SERIAL_NUM_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_SERIAL_NBR, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_PROFINET_OBJ_SERIAL_NUM_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_SERIAL_NBR, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_PNIO_IA_IM_SERIAL_NBR_DS, .uCbx.pnGetStrAttr = ABCC_CbfProfinetIoObjSerialNumber_Get }

/* Attribute 10: Hardware revision */
#define ABCC_PROFINET_OBJ_HW_REV_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_HW_REV,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFINET_OBJ_HW_REV_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_HW_REV,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfinetIoObjHwRevision_Get }

/* Attribute 11: Software Revision (format: Type(CHAR) Major(UINT8) Minor(UINT8) Build(UINT8)) Example V03.04.01 = ("\x56\x03\x04\x01") */
#define ABCC_PROFINET_OBJ_SW_REVISION_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_SW_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer = (x), .uAttrLength.iDataSize = ABP_PNIO_IA_IM_SW_REV_DS }
#define ABCC_PROFINET_OBJ_SW_REVISION_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_SW_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_PNIO_IA_IM_SW_REV_DS, .uCbx.pnGetArrAttr = ABCC_CbfProfinetIoObjSwRevision_Get }

/* Attribute 12: Revision counter (default = 0x0000) */
#define ABCC_PROFINET_OBJ_REV_COUNTER_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_REV_CNT,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFINET_OBJ_REV_COUNTER_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_REV_CNT,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfinetIoObjRevisionCounter_Get }

/* Attribute 17: PROFINET Port 1 MAC Address (length: 6 bytes) */
#define ABCC_PROFINET_OBJ_PORT1_MAC_ADDRESS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_PORT1_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_PNIO_IA_PORT1_MAC_ADDRESS_DS, .uData.pacStringBuffer = (x) }
#define ABCC_PROFINET_OBJ_PORT1_MAC_ADDRESS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_PORT1_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_PNIO_IA_PORT1_MAC_ADDRESS_DS, .uCbx.pnGetArrAttr = ABCC_CbfProfinetIoObjPort1MacAddress_Get }

/* Attribute 18: PROFINET Port 2 MAC Address (length: 6 bytes) */
#define ABCC_PROFINET_OBJ_PORT2_MAC_ADDRESS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_PORT2_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_PNIO_IA_PORT2_MAC_ADDRESS_DS, .uData.pacStringBuffer = (x) }
#define ABCC_PROFINET_OBJ_PORT2_MAC_ADDRESS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_PORT2_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_PNIO_IA_PORT2_MAC_ADDRESS_DS, .uCbx.pnGetArrAttr = ABCC_CbfProfinetIoObjPort2MacAddress_Get }

/* Attribute 25: I&M5 Module order ID (max. length: 64 bytes) */
#define ABCC_PROFINET_OBJ_MODULE_ORDER_ID_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_MODULE_ORDER_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString  = (x) }
#define ABCC_PROFINET_OBJ_MODULE_ORDER_ID_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_MODULE_ORDER_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_PNIO_IA_IM_MODULE_ORDER_ID_DS, .uCbx.pnGetStrAttr = ABCC_CbfProfinetIoObjModuleOrderId_Get }

/* Attribute 26: I&M5 Annotation (max. length: 64 bytes) */
#define ABCC_PROFINET_OBJ_ANNOTATION_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_ANNOTATION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString  = (x) }
#define ABCC_PROFINET_OBJ_ANNOTATION_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM_ANNOTATION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_PNIO_IA_IM_ANNOTATION_ID_DS, .uCbx.pnGetStrAttr = ABCC_CbfProfinetIoObjAnnotation_Get }

/* Attribute 27: Enable I&M5 (default = True) */
#define ABCC_PROFINET_OBJ_IM5_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM5_ENABLED, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uData.fBool8 = (x) }
#define ABCC_PROFINET_OBJ_IM5_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_IM5_ENABLED, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uCbx.pnGetBool8Attr = ABCC_CbfProfinetIoObjIM5Enabled_Get }

/* Attribute 28: Enable S2 redundancy protocol (default = False) */
#define ABCC_PROFINET_OBJ_S2_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_S2_ENABLED, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8  = (x) }
#define ABCC_PROFINET_OBJ_S2_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_S2_ENABLED, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uCbx.pnGetBool8Attr = ABCC_CbfProfinetIoObjS2Enabled_Get }

/* Attribute 29: S2 Primary AR handle */
#define ABCC_PROFINET_OBJ_S2_ENABLED_SET_CBFUNC    { .bObject = ABP_OBJ_NUM_PNIO, .bInstance = 0x01, .uCmdExt.bAttr = ABP_PNIO_IA_S2_PRIMARY_AR_HANDLE,   .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnSetUint16Attr = ABCC_CbfProfinetIoObjS2PrimaryArHandle_Set }
#endif

/*------------------------------------------------------------------------------
** Modbus Host Object (0xFA)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if MOD_OBJ_ENABLE
#define MOD_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_MOD, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "Modbus" }, \
                               { .bObject = ABP_OBJ_NUM_MOD, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                               { .bObject = ABP_OBJ_NUM_MOD, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_MOD, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define MOD_OBJ_OBJ_ATTRIBUTES
#endif

#if MOD_OBJ_ENABLE
/* Attribute 1: Vendor name (max. length: 244 bytes) */
#define ABCC_MODBUS_OBJ_VENDOR_NAME_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_VENDOR_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString      = (x) }
#define ABCC_MODBUS_OBJ_VENDOR_NAME_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_VENDOR_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = 244, .uCbx.pnGetStrAttr = ABCC_CbfModbusObjVendorName_Get }

/* Attribute 2: Product code (max. length: 244 bytes) */
#define ABCC_MODBUS_OBJ_PRODUCT_CODE_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_PRODUCT_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString      = (x) }
#define ABCC_MODBUS_OBJ_PRODUCT_CODE_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_PRODUCT_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = 244, .uCbx.pnGetStrAttr = ABCC_CbfModbusObjProductCode_Get }

/* Attribute 3: Revision (max. length: 244 bytes) */
#define ABCC_MODBUS_OBJ_REVISION_GET_VALUE(x)      { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_REVISION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString      = (x) }
#define ABCC_MODBUS_OBJ_REVISION_GET_CBFUNC        { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_REVISION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = 244, .uCbx.pnGetStrAttr = ABCC_CbfModbusObjRevision_Get }

/* Attribute 4: Vendor URL (max. length: 244 bytes) */
#define ABCC_MODBUS_OBJ_VENDOR_URL_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_VENDOR_URL, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString      = (x) }
#define ABCC_MODBUS_OBJ_VENDOR_URL_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_VENDOR_URL, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = 244, .uCbx.pnGetStrAttr = ABCC_CbfModbusObjVendorUrl_Get }

/* Attribute 5: Product name (max. length: 244 bytes) */
#define ABCC_MODBUS_OBJ_PRODUCT_NAME_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_PRODUCT_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString      = (x) }
#define ABCC_MODBUS_OBJ_PRODUCT_NAME_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_PRODUCT_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = 244, .uCbx.pnGetStrAttr = ABCC_CbfModbusObjProductName_Get }

/* Attribute 6: Model name (max. length: 244 bytes) */
#define ABCC_MODBUS_OBJ_MODEL_NAME_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_MODEL_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString      = (x) }
#define ABCC_MODBUS_OBJ_MODEL_NAME_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_MODEL_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = 244, .uCbx.pnGetStrAttr = ABCC_CbfModbusObjModelName_Get }

/* Attribute 7: User application name (max. length: 244 bytes) */
#define ABCC_MODBUS_OBJ_USER_APP_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_USER_APP_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString      = (x) }
#define ABCC_MODBUS_OBJ_USER_APP_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_USER_APP_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = 244, .uCbx.pnGetStrAttr = ABCC_CbfModbusObjUserAppName_Get }

/* Attribute 8: Not used */

/* Attribute 9: No. of ADI indexing bits (default = 0x04) */
#define ABCC_MODBUS_OBJ_ADI_INDEXING_BITS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_ADI_INDEXING_BITS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8 = (x) }
#define ABCC_MODBUS_OBJ_ADI_INDEXING_BITS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_ADI_INDEXING_BITS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfModbusObjAdiIndexingBits_Get }

/* Attribute 10: Enable Modbus message forwarding (default = False) */
#define ABCC_MODBUS_OBJ_MESSAGE_FORWARDING_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_MESSAGE_FORWARDING, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uData.fBool8              = (x) }
#define ABCC_MODBUS_OBJ_MESSAGE_FORWARDING_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_MESSAGE_FORWARDING, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uCbx.pnGetBool8Attr = ABCC_CbfModbusObjEnaMsgFwd_Get }

/* Attribute 11: Modbus read/write offset, value format: _VALUE("\xRD\xWR") */
#define ABCC_MODBUS_OBJ_RW_OFFSET_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_RW_OFFSET, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer = (x), .uAttrLength.iDataSize = ABP_MOD_IA_RW_OFFSET_DS }
#define ABCC_MODBUS_OBJ_RW_OFFSET_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_MOD, .bInstance = 0x01, .uCmdExt.bAttr = ABP_MOD_IA_RW_OFFSET, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_MOD_IA_RW_OFFSET_DS, .uCbx.pnGetArrAttr = ABCC_CbfModbusObjReadWriteOffset_Get }
#endif

/*------------------------------------------------------------------------------
** Ethernet Host Object (F9h)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if ETN_OBJ_ENABLE
#define ETN_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_ETN, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "Ethernet" }, \
                               { .bObject = ABP_OBJ_NUM_ETN, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x02 }, \
                               { .bObject = ABP_OBJ_NUM_ETN, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_ETN, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define ETN_OBJ_OBJ_ATTRIBUTES
#endif

#if ETN_OBJ_ENABLE
/* Attribute 1: MAC Address (length: 6 bytes) */
#define ABCC_ETHERNET_OBJ_MAC_ADDRESS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_ETN_IA_MAC_ADDRESS_DS, .uData.pacStringBuffer = (x) }
#define ABCC_ETHERNET_OBJ_MAC_ADDRESS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_ETN_IA_MAC_ADDRESS_DS, .uCbx.pnGetArrAttr = ABCC_CbfEthernetObjMacAddress_Get }

/* Attribute 2: Enable HICP */
#define ABCC_ETHERNET_OBJ_HICP_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_HICP, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNET_OBJ_HICP_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_HICP, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,                                                                .uCbx.pnGetBool8Attr = ABCC_CbfEthernetObjHicpEnabled_Get }

/* Attribute 3: Enable Web server */
#define ABCC_ETHERNET_OBJ_WEB_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_WEB, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNET_OBJ_WEB_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_WEB, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,                                                                .uCbx.pnGetBool8Attr = ABCC_CbfEthernetObjWebEnabled_Get }

/* Attribute 5: Enable Web server ADI access */
#define ABCC_ETHERNET_OBJ_WEB_ADI_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_WEB_ADI_ACCESS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNET_OBJ_WEB_ADI_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_WEB_ADI_ACCESS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,                                                                .uCbx.pnGetBool8Attr = ABCC_CbfEthernetObjWebAdiEnabled_Get }

/* Attribute 6: Enable FTP server */
#define ABCC_ETHERNET_OBJ_FTP_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_FTP, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNET_OBJ_FTP_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_FTP, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,                                                                .uCbx.pnGetBool8Attr = ABCC_CbfEthernetObjFtpEnabled_Get }

/* Attribute 7: Enable Admin mode */
#define ABCC_ETHERNET_OBJ_ADMIN_MODE_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_ADMIN_MODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNET_OBJ_ADMIN_MODE_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_ADMIN_MODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,                                                                .uCbx.pnGetBool8Attr = ABCC_CbfEthernetObjAdminMode_Get }

/* Attribute 8: Network status bitfield */
#define ABCC_ETHERNET_OBJ_NW_STATUS_SET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_NETWORK_STATUS, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_UINT16,                                                                .uCbx.pnSetUint16Attr = ABCC_CbfEthernetObjNetworkStatus_Set }

/* Attribute 9: Port 1 MAC Address (length: 6 bytes) */
#define ABCC_ETHERNET_OBJ_PORT1_MAC_ADDRESS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_PORT1_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_ETN_IA_PORT1_MAC_ADDRESS_DS, .uData.pacStringBuffer = (x) }
#define ABCC_ETHERNET_OBJ_PORT1_MAC_ADDRESS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_PORT1_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_ETN_IA_PORT1_MAC_ADDRESS_DS, .uCbx.pnGetArrAttr = ABCC_CbfEthernetObjPort1MacAddress_Get }

/* Attribute 10: Port 2 MAC Address (length: 6 bytes) */
#define ABCC_ETHERNET_OBJ_PORT2_MAC_ADDRESS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_PORT2_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_ETN_IA_PORT2_MAC_ADDRESS_DS, .uData.pacStringBuffer = (x) }
#define ABCC_ETHERNET_OBJ_PORT2_MAC_ADDRESS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_PORT2_MAC_ADDRESS,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_ETN_IA_PORT2_MAC_ADDRESS_DS, .uCbx.pnGetArrAttr = ABCC_CbfEthernetObjPort2MacAddress_Get }

/* Attribute 11: Enable Address Conflict Detection (ACD) */
#define ABCC_ETHERNET_OBJ_ACD_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_ACD, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNET_OBJ_ACD_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_ACD, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,                                                                .uCbx.pnGetBool8Attr = ABCC_CbfEthernetObjAcdEnabled_Get }

/* Attribute 15: Enable Reset from HICP */
#define ABCC_ETHERNET_OBJ_HICP_RESET_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_HICP_RESET, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNET_OBJ_HICP_RESET_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_HICP_RESET, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,                                                                .uCbx.pnGetBool8Attr = ABCC_CbfEthernetObjHicpResetEnabled_Get }

/* Attribute 16: IP configuration */
#define ABCC_ETHERNET_OBJ_IP_CONFIGURATION_SET_CBFUNC   { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_IP_CONFIGURATION, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_ETN_IA_IP_CONFIGURATION_DS, .uCbx.pnSetArrAttr = ABCC_CbfEthernetObjIpConfiguration_Set }

/* Attribute 20: SNMP read-only community string */
#define ABCC_ETHERNET_OBJ_SNMP_READ_ONLY_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_SNMP_READ_ONLY, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString        = (x) }
#define ABCC_ETHERNET_OBJ_SNMP_READ_ONLY_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_SNMP_READ_ONLY, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize = ABP_ETN_IA_SNMP_READ_ONLY_DS, .uCbx.pnGetStrAttr    = ABCC_CbfEthernetObjSnmpReadOnlyString_Get }

/* Attribute 21: SNMP read-write community string */
#define ABCC_ETHERNET_OBJ_SNMP_READ_WRITE_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_SNMP_READ_WRITE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString        = (x) }
#define ABCC_ETHERNET_OBJ_SNMP_READ_WRITE_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_SNMP_READ_WRITE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize = ABP_ETN_IA_SNMP_READ_WRITE_DS, .uCbx.pnGetStrAttr    = ABCC_CbfEthernetObjSnmpReadWriteString_Get }

/* Attribute 24: Enable DHCP Client */
#define ABCC_ETHERNET_OBJ_DHCP_CLIENT_ENABLED_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_DHCP_CLIENT, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_ETHERNET_OBJ_DHCP_CLIENT_ENABLED_GET_CBFUNC    { .bObject = ABP_OBJ_NUM_ETN, .bInstance = 0x01, .uCmdExt.bAttr = ABP_ETN_IA_ENABLE_DHCP_CLIENT, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8,                                                                .uCbx.pnGetBool8Attr = ABCC_CbfEthernetObjDhcpClientEnabled_Get }
#endif

/*------------------------------------------------------------------------------
** PROFIBUS DP-V1 Host Object (0xFD)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if DPV1_OBJ_ENABLE
#define DPV1_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "PROFIBUS DP-V1" }, \
                                { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x04 }, \
                                { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                                { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define DPV1_OBJ_OBJ_ATTRIBUTES
#endif

#if DPV1_OBJ_ENABLE
/* Attribute 1: PNO Ident Number (default = 1815h) */
#define ABCC_PROFIBUS_OBJ_PNO_IDENT_NR_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_IDENT_NUMBER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFIBUS_OBJ_PNO_IDENT_NR_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_IDENT_NUMBER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfibusObjPNOIdentNumber_Get }

/* Attribute 2: Parametrization Data (max. length: 244 bytes) */
#define ABCC_PROFIBUS_OBJ_PRM_DATA_SET_CBFUNC { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_PRM_DATA, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_DPV1_IA_PRM_DATA_MAX_DS, .uCbx.pnSetArrAttr = ABCC_CbfProfibusObjPrmData_Set }

/* Attribute 3: Expected Configuration (max. length: 244 bytes) */
#define ABCC_PROFIBUS_OBJ_EXPECTED_CFG_DATA_GET_CBFUNC  { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_EXPECTED_CFG_DATA, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_DPV1_IA_CFG_DATA_MAX_DS, .uCbx.pnGetArrAttr = ABCC_CbfProfibusObjExpectedCfgData_Get }
#define ABCC_PROFIBUS_OBJ_EXPECTED_CFG_DATA_SET_CBFUNC  { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_EXPECTED_CFG_DATA, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_DPV1_IA_CFG_DATA_MAX_DS, .uCbx.pnSetArrAttr = ABCC_CbfProfibusObjExpectedCfgData_Set }

/* Attribute 4: SSA Enabled */
#define ABCC_PROFIBUS_OBJ_SSA_ENABLED_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_SSA_ENABLED, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uData.fBool8      = (x) }
#define ABCC_PROFIBUS_OBJ_SSA_ENABLED_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_SSA_ENABLED, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uCbx.pnGetBool8Attr = ABCC_CbfProfibusObjSsaEnabled_Get }

/* Attribute 7: Alarm Settings (format: Supported alarm types(UINT8) Required alarm types(UINT8) Sequence mode enabled(BOOL8)) */
#define ABCC_PROFIBUS_OBJ_ALARM_SETTINGS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_ALARM_SETTINGS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_DPV1_IA_ALARM_SETTINGS_DS, .uData.pacStringBuffer = (x), }
#define ABCC_PROFIBUS_OBJ_ALARM_SETTINGS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_ALARM_SETTINGS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_DPV1_IA_ALARM_SETTINGS_DS, .uCbx.pnGetArrAttr = ABCC_CbfProfibusObjAlarmSettings_Get }

/* Attribute 8: Manufacturer ID */
#define ABCC_PROFIBUS_OBJ_MANUFACTURER_ID_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_MANUFACTURER_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFIBUS_OBJ_MANUFACTURER_ID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_MANUFACTURER_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfibusObjManufacturerId_Get }

/* Attribute 9: Order ID (max. length: 20 bytes) */
#define ABCC_PROFIBUS_OBJ_ORDER_ID_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_ORDER_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_PROFIBUS_OBJ_ORDER_ID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_ORDER_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_DPV1_IA_ORDER_ID_DS, .uCbx.pnGetStrAttr = ABCC_CbfProfibusObjOrderId_Get }

/* Attribute 10: Serial Number (max. length: 16 bytes) */
#define ABCC_PROFIBUS_OBJ_SERIAL_NO_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_SERIAL_NO, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_PROFIBUS_OBJ_SERIAL_NO_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_SERIAL_NO, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_DPV1_IA_SERIAL_NO_DS, .uCbx.pnGetStrAttr = ABCC_CbfProfibusObjSerialNo_Get }

/* Attribute 11: Hardware Revision */
#define ABCC_PROFIBUS_OBJ_HW_REV_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_HW_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFIBUS_OBJ_HW_REV_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_HW_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfibusObjHardwareRev_Get }

/* Attribute 12: Software Revision (format: Type(CHAR) Major(UINT8) Minor(UINT8) Build(UINT8)) Example V03.04.01 = ("\x56\x03\x04\x01") */
#define ABCC_PROFIBUS_OBJ_SW_REVISION_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_SW_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer = (x), .uAttrLength.iDataSize = ABP_DPV1_IA_SW_REV_DS }
#define ABCC_PROFIBUS_OBJ_SW_REVISION_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_SW_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_DPV1_IA_SW_REV_DS, .uCbx.pnGetArrAttr = ABCC_CbfProfibusObjSoftwareRev_Get }

/* Attribute 13: Revision Counter */
#define ABCC_PROFIBUS_OBJ_REV_COUNTER_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_REV_COUNTER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFIBUS_OBJ_REV_COUNTER_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_REV_COUNTER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfibusObjRevCounter_Get }

/* Attribute 14: Profile ID */
#define ABCC_PROFIBUS_OBJ_PROFILE_ID_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_PROFILE_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFIBUS_OBJ_PROFILE_ID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_PROFILE_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfibusObjProfileID_Get }

/* Attribute 15: Profile Specific Type */
#define ABCC_PROFIBUS_OBJ_PROFILE_SPEC_TYPE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_PROFILE_SPEC_TYPE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFIBUS_OBJ_PROFILE_SPEC_TYPE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_PROFILE_SPEC_TYPE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfibusObjProfileSpecType_Get }

/* Attribute 16: IM Version (format: Major(UINT8) Minor(UINT8)) */
#define ABCC_PROFIBUS_OBJ_IM_VERSION_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_IM_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_DPV1_IA_IM_VERSION_DS, .uData.pacStringBuffer = (x),  }
#define ABCC_PROFIBUS_OBJ_IM_VERSION_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_IM_VERSION, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_DPV1_IA_IM_VERSION_DS, .uCbx.pnGetArrAttr = ABCC_CbfProfibusObjImVersion_Get }

/* Attribute 17: IM Supported */
#define ABCC_PROFIBUS_OBJ_IM_SUPPORTED_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_IM_SUPPORTED, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_PROFIBUS_OBJ_IM_SUPPORTED_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_IM_SUPPORTED, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfProfibusObjImSupported_Get }

/* Attribute 18: IM Header (max. length: 10 bytes) */
#define ABCC_PROFIBUS_OBJ_IM_HEADER_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_IM_HEADER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_DPV1_IA_CFG_DATA_MAX_DS, .uData.pacStringBuffer = (x) }
#define ABCC_PROFIBUS_OBJ_IM_HEADER_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DPV1, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DPV1_IA_IM_HEADER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_DPV1_IA_CFG_DATA_MAX_DS, .uCbx.pnGetArrAttr = ABCC_CbfProfibusObjImHeader_Get }
#endif

/*------------------------------------------------------------------------------
** DeviceNet Host Object (0xFC)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if DEV_OBJ_ENABLE
#define DEV_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_DEV, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "DeviceNet" }, \
                               { .bObject = ABP_OBJ_NUM_DEV, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                               { .bObject = ABP_OBJ_NUM_DEV, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_DEV, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define DEV_OBJ_OBJ_ATTRIBUTES
#endif

#if DEV_OBJ_ENABLE
/* Attribute 1: Vendor ID */
#define ABCC_DEVICENET_OBJ_VENDOR_ID_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_VENDOR_ID,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16      = (x) }
#define ABCC_DEVICENET_OBJ_VENDOR_ID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_VENDOR_ID,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16,                                                       .uCbx.pnGetUint16Attr = ABCC_CbfDeviceNetObjVendorID_Get }

/* Attribute 2: Device Type */
#define ABCC_DEVICENET_OBJ_DEVICE_TYPE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_DEVICE_TYPE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16      = (x) }
#define ABCC_DEVICENET_OBJ_DEVICE_TYPE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_DEVICE_TYPE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16,                                                   .uCbx.pnGetUint16Attr = ABCC_CbfDeviceNetObjDeviceType_Get }

/* Attribute 3: Product Code */
#define ABCC_DEVICENET_OBJ_PRODUCT_CODE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_PRODUCT_CODE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16      = (x) }
#define ABCC_DEVICENET_OBJ_PRODUCT_CODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_PRODUCT_CODE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16,                                                 .uCbx.pnGetUint16Attr = ABCC_CbfDeviceNetObjProductCode_Get }

/* Attribute 4: Revision */
#define ABCC_DEVICENET_OBJ_REVISION_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_REVISION,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer = (x),                      .uAttrLength.iDataSize = ABP_DEV_IA_REVISION_DS }
#define ABCC_DEVICENET_OBJ_REVISION_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_REVISION,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_DEV_IA_REVISION_DS,  .uCbx.pnGetArrAttr = ABCC_CbfDeviceNetObjRevision_Get }

/* Attribute 5: Serial Number */
#define ABCC_DEVICENET_OBJ_SERIAL_NUM_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_SERIAL_NUMBER,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32   = (x) }
#define ABCC_DEVICENET_OBJ_SERIAL_NUM_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_SERIAL_NUMBER,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32,                             .uCbx.pnGetUint32Attr = ABCC_CbfDeviceNetObjSerialNumber_Get }

/* Attribute 6: Product Name */
#define ABCC_DEVICENET_OBJ_PRODUCT_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_PRODUCT_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString      = (x) }
#define ABCC_DEVICENET_OBJ_PRODUCT_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_PRODUCT_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uAttrLength.iMaxDataSize = 32, .uCbx.pnGetStrAttr     = ABCC_CbfDeviceNetObjProductName_Get }

/* Attribute 7: Producing Instance Number */
#define ABCC_DEVICENET_OBJ_PRODUCING_INSTANCE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_PROD_INSTANCE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16      = (x) }
#define ABCC_DEVICENET_OBJ_PRODUCING_INSTANCE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_PROD_INSTANCE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16,                                                 .uCbx.pnGetUint16Attr = ABCC_CbfDeviceNetObjProducingInstance_Get }

/* Attribute 8: Consuming Instance Number */
#define ABCC_DEVICENET_OBJ_CONSUMING_INSTANCE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_CONS_INSTANCE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16      = (x) }
#define ABCC_DEVICENET_OBJ_CONSUMING_INSTANCE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_CONS_INSTANCE,   .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16,                                                 .uCbx.pnGetUint16Attr = ABCC_CbfDeviceNetObjConsumingInstance_Get }

/* Attribute 9: Enable Address from Network */
#define ABCC_DEVICENET_OBJ_ADDRESS_FROM_NET_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ADDRESS_FROM_NET, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_DEVICENET_OBJ_ADDRESS_FROM_NET_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ADDRESS_FROM_NET, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr    = ABCC_CbfDeviceNetObjAddressFromNet_Get }

/* Attribute 10: Enable Baud Rate from Network */
#define ABCC_DEVICENET_OBJ_BAUD_RATE_FROM_NET_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_BAUD_RATE_FROM_NET, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_DEVICENET_OBJ_BAUD_RATE_FROM_NET_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_BAUD_RATE_FROM_NET, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr    = ABCC_CbfDeviceNetObjBaudRateFromNet_Get }

/* Attribute 11: Enable CIP Forwarding */
#define ABCC_DEVICENET_OBJ_CIP_FORWARDING_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ENABLE_APP_CIP_OBJECTS, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_DEVICENET_OBJ_CIP_FORWARDING_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ENABLE_APP_CIP_OBJECTS, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr    = ABCC_CbfDeviceNetObjCipForwarding_Get }

/* Attribute 12: Enable Parameter Object */
#define ABCC_DEVICENET_OBJ_PARAMETER_OBJECT_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ENABLE_PARAM_OBJECT, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_DEVICENET_OBJ_PARAMETER_OBJECT_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ENABLE_PARAM_OBJECT, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr    = ABCC_CbfDeviceNetObjParamObject_Get }

/* Attribute 13: Enable Quick Connect */
#define ABCC_DEVICENET_OBJ_QUICK_CONNECT_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ENABLE_QUICK_CONNECT, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_DEVICENET_OBJ_QUICK_CONNECT_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ENABLE_QUICK_CONNECT, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr    = ABCC_CbfDeviceNetObjEnableQuickConnect_Get }

/* Attribute 20: Anybus CompactCom ADI Object Number */
#define ABCC_DEVICENET_OBJ_ADI_OBJECT_NR_GET_VALUE(x)   { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ABCC_ADI_OBJECT,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16   = (x) }
#define ABCC_DEVICENET_OBJ_ADI_OBJECT_NR_GET_CBFUNC     { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_ABCC_ADI_OBJECT,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16,                             .uCbx.pnGetUint16Attr = ABCC_CbfDeviceNetObjAdiObjectNumber_Get }

/* Attribute 21: Producing instance number list */
/* Not implemented */

/* Attribute 22: Consuming instance number list */
/* Not implemented */

/* Attribute 23: Enable Group 2 Only mode */
#define ABCC_DEVICENET_OBJ_GROUP_2_ONLY_GET_VALUE(x)    { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_GROUP_2_ONLY_MODE, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,  .uData.fBool8              = (x) }
#define ABCC_DEVICENET_OBJ_GROUP_2_ONLY_GET_CBFUNC      { .bObject = ABP_OBJ_NUM_DEV, .bInstance = 0x01, .uCmdExt.bAttr = ABP_DEV_IA_GROUP_2_ONLY_MODE, .bCommand = ABP_CMD_GET_ATTR,     .eServiceTag = SERVICE_BOOL8,                                                              .uCbx.pnGetBool8Attr    = ABCC_CbfDeviceNetObjGroup2Only_Get }

#endif


/*------------------------------------------------------------------------------
** POWERLINK Host Object (0xE9)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registred into the list automatically when the object is enabled.) */
#if EPL_OBJ_ENABLE
#define EPL_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_EPL, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "POWERLINK" }, \
                               { .bObject = ABP_OBJ_NUM_EPL, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                               { .bObject = ABP_OBJ_NUM_EPL, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                               { .bObject = ABP_OBJ_NUM_EPL, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define EPL_OBJ_OBJ_ATTRIBUTES
#endif

#if EPL_OBJ_ENABLE
/* Attribute 1: Vendor ID (default = 0x0000001B) */
#define ABCC_POWERLINK_OBJ_VENDOR_ID_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_VENDOR_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_POWERLINK_OBJ_VENDOR_ID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_VENDOR_ID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfPowerlinkObjVendorId_Get } 

/* Attribute 2: Product Code (default = 0x00000028) */
#define ABCC_POWERLINK_OBJ_PRODUCT_CODE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_PRODUCT_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_POWERLINK_OBJ_PRODUCT_CODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_PRODUCT_CODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfPowerlinkObjProductCode_Get }  

/* Attribute 3: Revision High Word (default = 0x0000) */
#define ABCC_POWERLINK_OBJ_MAJOR_REV_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MAJOR_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_POWERLINK_OBJ_MAJOR_REV_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MAJOR_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfPowerlinkObjMajorRev_Get } 

/* Attribute 4: Revision Low Word */
#define ABCC_POWERLINK_OBJ_MINOR_REV_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MINOR_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_POWERLINK_OBJ_MINOR_REV_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MINOR_REV, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfPowerlinkObjMinorRev_Get } 

/* Attribute 5: Serial Number */
#define ABCC_POWERLINK_OBJ_SERIAL_NUMBER_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_SERIAL_NUMBER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_POWERLINK_OBJ_SERIAL_NUMBER_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_SERIAL_NUMBER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfPowerlinkObjSerialNumber_Get }  

/* Attribute 6: Manufacturer Device Name (max. length: 64 bytes) */
#define ABCC_POWERLINK_OBJ_MANF_DEV_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MANF_DEV_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_POWERLINK_OBJ_MANF_DEV_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MANF_DEV_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_EPL_IA_MANF_DEV_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfPowerlinkObjManfDevName_Get }

/* Attribute 7: Manufacturer Hardware Version (max. length: 64 bytes) */
#define ABCC_POWERLINK_OBJ_MANF_HW_VER_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MANF_HW_VER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_POWERLINK_OBJ_MANF_HW_VER_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MANF_HW_VER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_EPL_IA_MANF_HW_VER_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfPowerlinkObjManfHwVer_Get }

/* Attribute 8: Manufacturer Software Version (max. length: 64 bytes) */
#define ABCC_POWERLINK_OBJ_MANF_SW_VER_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MANF_SW_VER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_POWERLINK_OBJ_MANF_SW_VER_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MANF_SW_VER, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_EPL_IA_MANF_SW_VER_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfPowerlinkObjManfSwVer_Get }

/* Attribute 10: Device Type (default = 0x00000000) */
#define ABCC_POWERLINK_OBJ_DEVICE_TYPE_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_DEVICE_TYPE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_POWERLINK_OBJ_DEVICE_TYPE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_DEVICE_TYPE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfPowerlinkObjDeviceType_Get }

/* Attribute 14: Manufacturer name (max. length: 64 bytes) */
#define ABCC_POWERLINK_OBJ_MANF_NAME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MANF_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uData.pacString = (x) }
#define ABCC_POWERLINK_OBJ_MANF_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_IA_MANF_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_EPL_IA_MANF_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfPowerlinkObjManfName_Get }

/* Attribute 17: Enable IT Functionality (default = True) */
#define ABCC_POWERLINK_OBJ_ENABLE_IT_FUNC_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_ENABLE_IT_FUNC, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uData.fBool8 = (x) }
#define ABCC_POWERLINK_OBJ_ENABLE_IT_FUNC_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_ENABLE_IT_FUNC, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BOOL8, .uCbx.pnGetBool8Attr = ABCC_CbfPowerlinkObjEnableItFunc_Get }

/* Attribute 19: SDO/IT Frame Ratio (default = 3) */
#define ABCC_POWERLINK_OBJ_SDO_IT_FRAME_RATIO_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_SDO_IT_FRAME_RATIO, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8 = (x) }
#define ABCC_POWERLINK_OBJ_SDO_IT_FRAME_RATIO_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_SDO_IT_FRAME_RATIO, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfPowerlinkObjSdoItFrameRatio_Get }

/* Attribute 21: Application Software Date and Time */
#define ABCC_POWERLINK_OBJ_APP_SW_DATE_AND_TIME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_APP_SW_DATE_AND_TIME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer = (x), .uAttrLength.iDataSize = ABP_EPL_APP_SW_DATE_AND_TIME_DS }
#define ABCC_POWERLINK_OBJ_APP_SW_DATE_AND_TIME_GET_CBFUNC  { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_APP_SW_DATE_AND_TIME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_EPL_APP_SW_DATE_AND_TIME_DS, .uCbx.pnGetArrAttr = ABCC_CbfPowerlinkObjAppSwDateTime_Get }
#define ABCC_POWERLINK_OBJ_APP_SW_DATE_AND_TIME_SET_CBFUNC  { .bObject = ABP_OBJ_NUM_EPL, .bInstance = 0x01, .uCmdExt.bAttr = ABP_EPL_APP_SW_DATE_AND_TIME, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_EPL_APP_SW_DATE_AND_TIME_DS, .uCbx.pnSetArrAttr = ABCC_CbfPowerlinkObjAppSwDateTime_Set }
#endif

/*------------------------------------------------------------------------------
** Sync Object (0xEE)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registered into the list automatically when the object is enabled.) */
#if SYNC_OBJ_ENABLE
#define SYNC_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "Sync" }, \
                                { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x01 }, \
                                { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                                { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define SYNC_OBJ_OBJ_ATTRIBUTES
#endif

#if SYNC_OBJ_ENABLE
/* Attribute 1: Cycle time */
#define ABCC_SYNC_OBJ_CYCLE_TIME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_CYCLE_TIME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfSyncObjCycleTime_Get }
#define ABCC_SYNC_OBJ_CYCLE_TIME_SET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_CYCLE_TIME, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnSetUint32Attr = ABCC_CbfSyncObjCycleTime_Set }

/* Attribute 2: Output valid */
#define ABCC_SYNC_OBJ_OUTPUT_VALID_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_OUTPUT_VALID, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfSyncObjOutputValid_Get }
#define ABCC_SYNC_OBJ_OUTPUT_VALID_SET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_OUTPUT_VALID, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnSetUint32Attr = ABCC_CbfSyncObjOutputValid_Set }

/* Attribute 3: Input capture */
#define ABCC_SYNC_OBJ_INPUT_CAPTURE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_INPUT_CAPTURE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfSyncObjInputCapture_Get }
#define ABCC_SYNC_OBJ_INPUT_CAPTURE_SET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_INPUT_CAPTURE, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnSetUint32Attr = ABCC_CbfSyncObjInputCapture_Set }

/* Attribute 4: Output processing */
#define ABCC_SYNC_OBJ_OUTPUT_PROCESSING_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_OUTPUT_PROCESSING, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_SYNC_OBJ_OUTPUT_PROCESSING_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_OUTPUT_PROCESSING, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfSyncObjOutputProcessing_Get }

/* Attribute 5: Input processing */
#define ABCC_SYNC_OBJ_INPUT_PROCESSING_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_INPUT_PROCESSING, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_SYNC_OBJ_INPUT_PROCESSING_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_INPUT_PROCESSING, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfSyncObjInputProcessing_Get }

/* Attribute 6: Min cycle time */
#define ABCC_SYNC_OBJ_MIN_CYCLE_TIME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_MIN_CYCLE_TIME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_SYNC_OBJ_MIN_CYCLE_TIME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_MIN_CYCLE_TIME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfSyncObjMinCycleTime_Get }

/* Attribute 7: Sync mode */
#define ABCC_SYNC_OBJ_SYNC_MODE_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_SYNC_MODE, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfSyncObjSyncMode_Get }
#define ABCC_SYNC_OBJ_SYNC_MODE_SET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_SYNC_MODE, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnSetUint16Attr = ABCC_CbfSyncObjSyncMode_Set }

/* Attribute 8: Supported sync modes */
#define ABCC_SYNC_OBJ_SUP_SYNC_MODES_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_SUPPORTED_SYNC_MODES, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = (x) }
#define ABCC_SYNC_OBJ_SUP_SYNC_MODES_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_SUPPORTED_SYNC_MODES, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnGetUint16Attr = ABCC_CbfSyncObjSupportedSyncModes_Get }

/* Attribute 9: Control task cycle factor */
#define ABCC_SYNC_OBJ_CTRL_CYCLE_FACTOR_SET_CBFUNC   { .bObject = ABP_OBJ_NUM_SYNC, .bInstance = 0x01, .uCmdExt.bAttr = ABP_SYNC_IA_CONTROL_CYCLE_FACTOR, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_UINT16, .uCbx.pnSetUint16Attr = ABCC_CbfSyncObjControlCycleFactor_Set }

#endif

/*------------------------------------------------------------------------------
** OPC UA Object (0xE3)
**------------------------------------------------------------------------------
*/
/* Object attributes (These are registered into the list automatically when the object is enabled.) */
#if OPCUA_OBJ_ENABLE
#define OPCUA_OBJ_OBJ_ATTRIBUTES { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NAME,         .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString   = "OPC UA" }, \
                                 { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_REV,          .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8,  .uData.bUnsigned8  = 0x02 }, \
                                 { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_NUM_INST,     .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 }, \
                                 { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = ABP_INST_OBJ, .uCmdExt.bAttr = ABP_OA_HIGHEST_INST, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT16, .uData.iUnsigned16 = 0x0001 },
#else
#define OPCUA_OBJ_OBJ_ATTRIBUTES
#endif

#if OPCUA_OBJ_ENABLE
/* Attribute 1: OPC UA Model */
#define ABCC_OPCUA_OBJ_MODEL_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_MODEL, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uData.bUnsigned8 = (x) }
#define ABCC_OPCUA_OBJ_MODEL_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_MODEL, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT8, .uCbx.pnGetUint8Attr = ABCC_CbfOPCUAObjModel_Get }

/* Attribute 2: Application/Local namespace URI (max. length: 128 bytes). Dynamic value: callback only, _GET_VALUE(x) intentionally omitted.*/
#define ABCC_OPCUA_OBJ_APPL_URI_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_APPLICATION_URI, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_OPCUA_IA_APPLICATION_URI_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfOPCUAObjApplURI_Get }

/* Attribute 3: Vendor namespace URI (max. length: 128 bytes) */
#define ABCC_OPCUA_OBJ_VENDOR_NAMESPACE_URI_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_VENDOR_NAMESPACE_URI, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString        = (x) }
#define ABCC_OPCUA_OBJ_VENDOR_NAMESPACE_URI_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_VENDOR_NAMESPACE_URI, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_OPCUA_IA_VENDOR_NAMESPACE_URI_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfOPCUAObjVendorNamespaceURI_Get }

/* Attribute 4: DeviceType Name (max. length: 64 bytes) */
#define ABCC_OPCUA_OBJ_DEVICE_TYPE_NAME_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_DEVICE_TYPE_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString        = (x) }
#define ABCC_OPCUA_OBJ_DEVICE_TYPE_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_DEVICE_TYPE_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_OPCUA_IA_DEVICE_TYPE_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfOPCUAObjDeviceTypeName_Get }

/* Attribute 5: Device instance name (max. length: 64 bytes) */
#define ABCC_OPCUA_OBJ_DEVICE_INSTANCE_NAME_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_DEVICE_INST_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString        = (x) }
#define ABCC_OPCUA_OBJ_DEVICE_INSTANCE_NAME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_DEVICE_INST_NAME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_OPCUA_IA_DEVICE_INST_NAME_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfOPCUAObjDeviceInstanceName_Get }

/* Attribute 6: Product URI (max. length: 128 bytes) */
#define ABCC_OPCUA_OBJ_PRODUCT_URI_GET_VALUE(x)  { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_PRODUCT_URI, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR,    .uData.pacString        = (x) }
#define ABCC_OPCUA_OBJ_PRODUCT_URI_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_PRODUCT_URI, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_STR, .uAttrLength.iMaxDataSize = ABP_OPCUA_IA_PRODUCT_URI_MAX_DS, .uCbx.pnGetStrAttr = ABCC_CbfOPCUAObjProductURI_Get }

/* Attribute 7: Limits (format: (UINT16) (UINT32) (UINT32) (UINT32)) */
#define ABCC_OPCUA_OBJ_LIMITS_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_LIMITS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uData.pacStringBuffer = (x), .uAttrLength.iDataSize = ABP_OPCUA_IA_LIMITS_DS }
#define ABCC_OPCUA_OBJ_LIMITS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_LIMITS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_OPCUA_IA_LIMITS_DS, .uCbx.pnGetArrAttr = ABCC_CbfOPCUAObjLimits_Get }

/* Attribute 8: Application models. Dynamic value: callback only, _GET_VALUE(x) intentionally omitted. */
#define ABCC_OPCUA_OBJ_APPLICATION_MODELS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_APPLICATION_MODELS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iMaxDataSize = ABP_OPCUA_IA_APPLICATION_MODELS_MAX_DS, .uCbx.pnGetArrAttr = ABCC_CbfOPCUAObjApplicationModels_Get }

/* Attribute 9: Status. Dynamic value: callback only, _GET_VALUE(x) intentionally omitted. */
#define ABCC_OPCUA_OBJ_STATUS_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_STATUS, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_OPCUA_IA_STATUS_DS, .uCbx.pnGetArrAttr = ABCC_CbfOPCUAObjStatus_Get }
#define ABCC_OPCUA_OBJ_STATUS_SET_CBFUNC  { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_STATUS, .bCommand = ABP_CMD_SET_ATTR, .eServiceTag = SERVICE_BUFFER, .uAttrLength.iDataSize = ABP_OPCUA_IA_STATUS_DS, .uCbx.pnSetArrAttr = ABCC_CbfOPCUAObjStatus_Set }

/* Attribute 10: Max Session Timeout */
#define ABCC_OPCUA_OBJ_MAX_SESSION_TIMEOUT_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_MAX_SESSION_TIMEOUT, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_OPCUA_OBJ_MAX_SESSION_TIMEOUT_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_MAX_SESSION_TIMEOUT, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfOPCUAObjMaxSessionTimeout_Get }

/* Attribute 11: Max Security Token Lifetime */
#define ABCC_OPCUA_OBJ_MAX_SECURITY_TOKEN_LIFETIME_GET_VALUE(x) { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_MAX_SEC_TOKEN_LIFETIME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uData.lUnsigned32 = (x) }
#define ABCC_OPCUA_OBJ_MAX_SECURITY_TOKEN_LIFETIME_GET_CBFUNC   { .bObject = ABP_OBJ_NUM_OPCUA, .bInstance = 0x01, .uCmdExt.bAttr = ABP_OPCUA_IA_MAX_SEC_TOKEN_LIFETIME, .bCommand = ABP_CMD_GET_ATTR, .eServiceTag = SERVICE_UINT32, .uCbx.pnGetUint32Attr = ABCC_CbfOPCUAObjMaxSecurityTokenLifetime_Get }

#endif

/*------------------------------------------------------------------------------
** List that will automatically register enabled object attributes.
**------------------------------------------------------------------------------
*/
#define ABCC_API_OBJ_ATTRIBUTE_RESPONSE_LIST \
        APP_OBJ_OBJ_ATTRIBUTES \
        BAC_OBJ_OBJ_ATTRIBUTES \
        COP_OBJ_OBJ_ATTRIBUTES \
        CCL_OBJ_OBJ_ATTRIBUTES \
        CFN_OBJ_OBJ_ATTRIBUTES \
        CIET_OBJ_OBJ_ATTRIBUTES \
        ECT_OBJ_OBJ_ATTRIBUTES \
        EIP_OBJ_OBJ_ATTRIBUTES \
        PRT_OBJ_OBJ_ATTRIBUTES \
        MOD_OBJ_OBJ_ATTRIBUTES \
        ETN_OBJ_OBJ_ATTRIBUTES \
        DPV1_OBJ_OBJ_ATTRIBUTES \
        DEV_OBJ_OBJ_ATTRIBUTES \
        EPL_OBJ_OBJ_ATTRIBUTES \
        SYNC_OBJ_OBJ_ATTRIBUTES \
        OPCUA_OBJ_OBJ_ATTRIBUTES

/*******************************************************************************
** Predefined callback function prototypes used by command_handler_lookup_table.
********************************************************************************
*/

/*------------------------------------------------------------------------------
** Application Object (0xFF)
**------------------------------------------------------------------------------
*/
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
void ABCC_CbfApplicationObj_Reset( ABP_ResetType eResetType );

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
BOOL8 ABCC_CbfApplicationObj_ResetRequest( ABP_ResetType eResetType );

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
BOOL8 ABCC_CbfApplicationObjConfigured_Get( void );

/*------------------------------------------------------------------------------
** Callback function to provide the supported languages of the device to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed ENUM array with
**                         little-endian byte order shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjSupportedLang_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to provide the language strings supported by the device.
**------------------------------------------------------------------------------
** Arguments:
**       bEnumValue      - The enum value of the requested string.
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes  - Size of the buffer in bytes.
**
** Returns:
**       True:  Enumeration value is in range (supported).
**       False: Enumeration value is out of range (not supported).
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfApplicationObjSupportedLang_GetEnumString( UINT8 bEnumValue, char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfApplicationObjSerialNum_Get( void );

/*------------------------------------------------------------------------------
** Callback function to provide the parameter control sum. The parameter control
** sum can help improving startup time on some network protocols.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed UINT8 array of
**                         maximum length 16 (size 16 in bytes) and little-endian
**                         byte order shallbe written.
**       iBuffSizeBytes -  Size of the buffer in bytes. Expect this to be 16.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjParamControlSum_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfApplicationObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to provide the network-independent product name to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjProductName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
BOOL8 ABCC_CbfApplicationObjFirmwareAvailable_Get( void );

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
void ABCC_CbfApplicationObjFirmwareAvailable_Set( BOOL8 fValue );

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
BOOL8 ABCC_CbfApplicationObjHWConfAddress_Get( void );

/*------------------------------------------------------------------------------
** Callback function to provide the firmware version of the device.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed UINT8 array of length
**                         3 (size 3 in bytes) and little-endian byte order shall
**                         be written. The most significant byte is the major
**                         version, the middle is the minor version, and the
**                         least significant is the build version. Use
**                         APPL_FwVersionType as assistance.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the array in bytes, always 3 in this case. Needed for internal
**       logic of the driver.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfApplicationObjFWVersion_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfApplicationObjHWVersion_Get( void );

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
UINT16 ABCC_CbfBACnetObjObjectName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfBACnetObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfBACnetObjVendorId_Get( void );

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
UINT16 ABCC_CbfBACnetObjModelName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfBACnetObjFwRev_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfBACnetObjAppSwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfBACnetObjPassword_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfCANopenObjVendorId_Get( void );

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
UINT32 ABCC_CbfCANopenObjProductCode_Get( void );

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
UINT16 ABCC_CbfCANopenObjMajorRev_Get( void );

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
UINT16 ABCC_CbfCANopenObjMinorRev_Get( void );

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
UINT32 ABCC_CbfCANopenObjSerialNumber_Get( void );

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
UINT16 ABCC_CbfCANopenObjManfDevName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfCANopenObjManfHwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfCANopenObjManfSwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfCANopenObjDeviceType_Get( void );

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
UINT16 ABCC_CbfCCLinkObjVendorCode_Get( void );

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
UINT8 ABCC_CbfCCLinkObjSwVersion_Get( void );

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
UINT8 ABCC_CbfCCLinkObjModelCode_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Network Settings to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing a packed struct of
**                         3 x UINT8.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 3 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkObjNetworkSettings_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
INT16 ABCC_CbfCCLinkObjSysAreaHandler_Get( void );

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
UINT8 ABCC_CbfCCLinkObjOutputHoldClear_Get( void );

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
UINT16 ABCC_CbfCCLinkIEObjVendorCode_Get( void );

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
UINT16 ABCC_CbfCCLinkIEObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfCCLinkIEObjModelType_Get( void );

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
UINT16 ABCC_CbfCCLinkIEObjModelName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfCCLinkIEObjModelCode_Get( void );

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
UINT8 ABCC_CbfCCLinkIEObjSwVersion_Get( void );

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
UINT8 ABCC_CbfCCLinkIEObjEnableSLMP_Get( void );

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
UINT16 ABCC_CbfCCLinkIETObjVendorCode_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Vendor Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfCCLinkIETObjModelCode_Get( void );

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
UINT16 ABCC_CbfCCLinkIETObjExpansionModelCode_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Model Name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjModelName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfCCLinkIETObjDeviceType_Get( void );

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
UINT16 ABCC_CbfCCLinkIETObjDeviceVersion_Get( void );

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
UINT16 ABCC_CbfCCLinkIETObjFWVersion_Get( void );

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
UINT8 ABCC_CbfCCLinkIETObjHWVersion_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Serial Number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfCCLinkIETObjSerialNumber_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to provide the Clock Offset to the host application.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc  - Pointer to buffer containing a packed struct of
**                         1 x SINT64, 1 x SINT32, 1 x SINT16, 1 x SINT16
**       iSizeBytes - Size of the buffer in bytes, 16 in this case.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfCCLinkIETObjClockOffset_Set( void* pvPackedArrSrc, UINT16 iSizeBytes );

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
UINT32 ABCC_CbfEtherCATObjVendorId_Get( void );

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
UINT32 ABCC_CbfEtherCATObjProductCode_Get( void );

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
UINT16 ABCC_CbfEtherCATObjMajorRev_Get( void );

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
UINT16 ABCC_CbfEtherCATObjMinorRev_Get( void );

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
UINT32 ABCC_CbfEtherCATObjSerialNumber_Get( void );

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
UINT16 ABCC_CbfEtherCATObjManfDevName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfEtherCATObjManfHwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfEtherCATObjManfSwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfEtherCATObjDeviceType_Get( void );

/*------------------------------------------------------------------------------
** Callback function to state whether the File over EtherCAT (FoE) is enabled or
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
BOOL8 ABCC_CbfEtherCATObjEnableFoE_Get( void );

/*------------------------------------------------------------------------------
** Callback function to state whether the Ethernet over EtherCAT (EoE) is enabled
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
BOOL8 ABCC_CbfEtherCATObjEnableEoE_Get( void );

/*------------------------------------------------------------------------------
** Callback function to state whether to use the device ID as configured alias.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Device ID is used as alias.
**       False: Device ID is not used as alias.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEtherCATObjDeviceIDAsAlias_Get( void );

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
BOOL8 ABCC_CbfEtherCATObjErrRegObjEnable_Get( void );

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
BOOL8 ABCC_CbfEtherCATObjReservedObjEnable_Get( void );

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
UINT16 ABCC_CbfEthernetIpObjVendorId_Get( void );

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
UINT16 ABCC_CbfEthernetIpObjDeviceType_Get( void );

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
UINT16 ABCC_CbfEthernetIpObjProductCode_Get( void );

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
UINT16 ABCC_CbfEthernetIpObjRevision_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfEthernetIpObjSerialNumber_Get( void );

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
UINT16 ABCC_CbfEthernetIpObjProductName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
BOOL8 ABCC_CbfEthernetIpObjCommSettingsFromNet_Get( void );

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
BOOL8 ABCC_CbfEthernetIpObjCipForwarding_Get( void );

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
BOOL8 ABCC_CbfEthernetIpObjDisableStrictIoMatch_Get( void );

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
BOOL8 ABCC_CbfEthernetIpObjEnableQuickConnect_Get( void );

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
UINT16 ABCC_CbfEthernetIpObjAdiObjectNumber_Get( void );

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
BOOL8 ABCC_CbfEthernetIpObjEnableDLR_Get( void );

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
UINT16 ABCC_CbfProfinetIoObjDeviceId_Get( void );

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
UINT16 ABCC_CbfProfinetIoObjVendorId_Get( void );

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
UINT16 ABCC_CbfProfinetIoObjStationType_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfProfinetIoObjMaxAr_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Order ID to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjOrderId_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Serial Number to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjSerialNumber_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfProfinetIoObjHwRevision_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET software revision.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed struct of
**                         1 x CHAR, 3 x UINT8 shall be written.
**                         Example V03.04.01 = ("\x56\x03\x04\x01").
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 4 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjSwRevision_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfProfinetIoObjRevisionCounter_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Port 1 MAC address 
** to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data 
**                         as a packed array of UINT8.
**       iBuffSizeBytes -  Size of the buffer in bytes (6 bytes).
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjPort1MacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to retrieve the PROFINET Port 2 MAC address 
** to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data 
**                         as a packed array of UINT8.
**       iBuffSizeBytes -  Size of the buffer in bytes (6 bytes).
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfinetIoObjPort2MacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );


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
UINT16 ABCC_CbfProfinetIoObjModuleOrderId_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );
 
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
UINT16 ABCC_CbfProfinetIoObjAnnotation_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );
 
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
BOOL8 ABCC_CbfProfinetIoObjIM5Enabled_Get( void );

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
BOOL8 ABCC_CbfProfinetIoObjS2Enabled_Get( void );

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
void ABCC_CbfProfinetIoObjS2PrimaryArHandle_Set( UINT16 iPrimaryAR );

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
UINT16 ABCC_CbfModbusObjVendorName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfModbusObjProductCode_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfModbusObjRevision_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfModbusObjVendorUrl_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfModbusObjProductName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfModbusObjModelName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfModbusObjUserAppName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT8 ABCC_CbfModbusObjAdiIndexingBits_Get( void );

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
BOOL8 ABCC_CbfModbusObjEnaMsgFwd_Get( void );

/*------------------------------------------------------------------------------
** Callback function to provide the offsets for the various Modbus read/write
** holding register commands.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed SINT16 array of
**                         length 2 (size 4 in bytes) and little-endian byte
**                         order shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the array in bytes, always 4 in this case. Needed for internal
**       logic of the driver.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfModbusObjReadWriteOffset_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
**       iBuffSizeBytes -  Size of the buffer in bytes (6 bytes).
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjMacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
BOOL8 ABCC_CbfEthernetObjHicpEnabled_Get( void );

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
BOOL8 ABCC_CbfEthernetObjWebEnabled_Get( void );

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
BOOL8 ABCC_CbfEthernetObjWebAdiEnabled_Get( void );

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
BOOL8 ABCC_CbfEthernetObjFtpEnabled_Get( void );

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
BOOL8 ABCC_CbfEthernetObjAdminMode_Get( void );

/*------------------------------------------------------------------------------
** Callback function to set the network status bitfield.
**------------------------------------------------------------------------------
** Arguments:
**       iNwStatus - Netork status bitfield.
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
void ABCC_CbfEthernetObjNetworkStatus_Set( UINT16 iNwStatus );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Port 1 MAC address to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data 
**                         as a packed array of UINT8.
**       iBuffSizeBytes -  Size of the buffer in bytes (6 bytes).
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjPort1MacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Port 2 MAC address to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data 
**                         as a packed array of UINT8.
**       iBuffSizeBytes -  Size of the buffer in bytes (6 bytes).
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjPort2MacAddress_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
BOOL8 ABCC_CbfEthernetObjAcdEnabled_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve whether reset via HICP shall be possible or not.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       True:  Reset via HICP is enabled.
**       False: Reset via HICP is disabled.
**------------------------------------------------------------------------------
*/
BOOL8 ABCC_CbfEthernetObjHicpResetEnabled_Get( void );

/*------------------------------------------------------------------------------
** Callback function to provide the current IP address configuration to the
** host application.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc  - Pointer to buffer where a packed UINT32 array of
**                         length 3 (size 12 in bytes) is available.
**                            Element 1 (IP address)
**                            Element 2 (Subnet mask)
**                            Element 3 (Default gateway)
**       iSizeBytes     -  Size of the buffer in bytes, 12 in this case.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfEthernetObjIpConfiguration_Set( void* pvPackedArrSrc, UINT16 iSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to retrieve the SNMP read-only community string.
** Note: consider storing the string in non-volatile memory.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the written SNMP read-only community string
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjSnmpReadOnlyString_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to retrieve the SNMP read-write community string.
** Note: consider storing the string in non-volatile memory.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the written SNMP read-write community string
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfEthernetObjSnmpReadWriteString_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
BOOL8 ABCC_CbfEthernetObjDhcpClientEnabled_Get( void );

/*------------------------------------------------------------------------------
** PROFIBUS DP-V1 IO Object (0xFD)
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
UINT16 ABCC_CbfProfibusObjPNOIdentNumber_Get( void );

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
void ABCC_CbfProfibusObjPrmData_Set( void* pvPackedArrSrc, UINT16 iSizeBytes );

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
UINT16 ABCC_CbfProfibusObjExpectedCfgData_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
void ABCC_CbfProfibusObjExpectedCfgData_Set( void* pvPackedArrSrc, UINT16 iSizeBytes );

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
BOOL8 ABCC_CbfProfibusObjSsaEnabled_Get( void );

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
UINT16 ABCC_CbfProfibusObjAlarmSettings_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfProfibusObjManufacturerId_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Order ID.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjOrderId_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Serial Number.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjSerialNo_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfProfibusObjHardwareRev_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Software Revision.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed struct of
**                         1 x CHAR, 3 x UINT8 shall be written.
**                         Example V03.04.01 = ("\x56\x03\x04\x01").
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 4 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjSoftwareRev_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfProfibusObjRevCounter_Get( void );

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
UINT16 ABCC_CbfProfibusObjProfileID_Get( void );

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
UINT16 ABCC_CbfProfibusObjProfileSpecType_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the IM Version to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing a packed struct of
**                         2 x UINT8.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes, always 2 in this case.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjImVersion_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfProfibusObjImSupported_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the IM Header Data to the
** CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data 
**                         as an array of UINT8.
**       iBuffSizeBytes -  Size of the buffer in bytes, up to 10 bytes.
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfProfibusObjImHeader_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfDeviceNetObjVendorID_Get( void );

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
UINT16 ABCC_CbfDeviceNetObjDeviceType_Get( void );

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
UINT16 ABCC_CbfDeviceNetObjProductCode_Get( void );

/*------------------------------------------------------------------------------
** Callback function to provide the software revision of the device.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer where a packed UINT8 array of length
**                         2 (size 2 in bytes) and little-endian byte order shall
**                         be written. The most significant byte is the major
**                         version and the least significant is the minor
**                         version.
**       iBuffSizeBytes -  Size of the buffer in bytes. Always 2 in this case.
**
** Returns:
**       Size of the array in bytes, always 2 in this case. Needed for internal
**       logic of the driver.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjRevision_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes);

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
UINT32 ABCC_CbfDeviceNetObjSerialNumber_Get( void );

/*------------------------------------------------------------------------------
** Callback function to provide the product name to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
**
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfDeviceNetObjProductName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfDeviceNetObjProducingInstance_Get( void );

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
UINT16 ABCC_CbfDeviceNetObjConsumingInstance_Get( void );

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
BOOL8 ABCC_CbfDeviceNetObjAddressFromNet_Get( void );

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
BOOL8 ABCC_CbfDeviceNetObjBaudRateFromNet_Get( void );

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
BOOL8 ABCC_CbfDeviceNetObjCipForwarding_Get( void );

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
BOOL8 ABCC_CbfDeviceNetObjParamObject_Get( void );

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
BOOL8 ABCC_CbfDeviceNetObjEnableQuickConnect_Get( void );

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
UINT16 ABCC_CbfDeviceNetObjAdiObjectNumber_Get( void );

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
BOOL8 ABCC_CbfDeviceNetObjGroup2Only_Get( void );

/*------------------------------------------------------------------------------
** POWERLINK Object (0xE9)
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
UINT32 ABCC_CbfPowerlinkObjVendorId_Get( void );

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
UINT32 ABCC_CbfPowerlinkObjProductCode_Get( void );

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
UINT16 ABCC_CbfPowerlinkObjMajorRev_Get( void );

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
UINT16 ABCC_CbfPowerlinkObjMinorRev_Get( void );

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
UINT32 ABCC_CbfPowerlinkObjSerialNumber_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer Device Name.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjManfDevName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer Hardware Version.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjManfHwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer Software Version.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjManfSwVer_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfPowerlinkObjDeviceType_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Manufacturer Name.
**------------------------------------------------------------------------------
** Arguments:
**       pcPackedStrDest - Pointer to buffer where string shall be written.
**       iBuffSizeBytes -  Size of the buffer in bytes.
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjManfName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
BOOL8 ABCC_CbfPowerlinkObjEnableItFunc_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the SDO/IT Frame Ratio to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       None.
**
** Returns:
**       Device type of the device.
**------------------------------------------------------------------------------
*/
UINT8 ABCC_CbfPowerlinkObjSdoItFrameRatio_Get( void );

/*------------------------------------------------------------------------------
** Callback function to retrieve the Application Software Date and Time
** to the CompactCom.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrDest - Pointer to buffer containing the data 
**                         as a packed array of UINT32.
**       iBuffSizeBytes -  Size of the buffer in bytes, 8 bytes.
** 
** Returns:
**       Size of the inserted array in bytes.
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfPowerlinkObjAppSwDateTime_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

/*------------------------------------------------------------------------------
** Callback function to provide the Application Software Date and Time
** to the host application.
**------------------------------------------------------------------------------
** Arguments:
**       pvPackedArrSrc - Pointer to buffer containing the data
**                       as a packed array of UINT32.
**       iSizeBytes    - Size of the buffer in bytes, 8 bytes.
**
** Returns:
**       None.
**------------------------------------------------------------------------------
*/
void ABCC_CbfPowerlinkObjAppSwDateTime_Set( void* pvPackedArrSrc, UINT16 iSizeBytes );

/*------------------------------------------------------------------------------
** Sync Object (0xEE)
**------------------------------------------------------------------------------
*/
/*------------------------------------------------------------------------------
** Callback function to return the application cycle time in nanoseconds from
** the host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Application cycle time in nanoseconds.
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjCycleTime_Get( void );

/*------------------------------------------------------------------------------
** Callback function to set the application cycle time in nanoseconds from the
** network side.
**------------------------------------------------------------------------------
** Arguments:
**       lCycleTime - Cycle time coming from the network.
**
** Returns:
**       None
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjCycleTime_Set( UINT32 lCycleTime );

/*------------------------------------------------------------------------------
** Callback function to return the output valid time in nanoseconds from the
** host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Output valid time (ns)
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjOutputValid_Get( void );

/*------------------------------------------------------------------------------
** Callback function to set the output valid time in nanoseconds from the
** network side.
**------------------------------------------------------------------------------
** Arguments:
**       lOutputValid - Output valid time (ns)
**
** Returns:
**       None
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjOutputValid_Set( UINT32 lOutputValid );

/*------------------------------------------------------------------------------
** Callback function to return the input capture time in nanoseconds from the
** host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Input capture time (ns)
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjInputCapture_Get( void );

/*------------------------------------------------------------------------------
** Callback function to set the input capture time in nanoseconds from the
** network side.
**------------------------------------------------------------------------------
** Arguments:
**       lInputCapture - Input capture time (ns)
**
** Returns:
**       None
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjInputCapture_Set( UINT32 lInputCapture );

/*------------------------------------------------------------------------------
** Callback function to return the output processing time in nanoseconds from
** the host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Output processing time (ns)
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjOutputProcessing_Get( void );

/*------------------------------------------------------------------------------
** Callback function to return the input processing time in nanoseconds from
** the host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Input processing time (ns)
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjInputProcessing_Get( void );

/*------------------------------------------------------------------------------
** Callback function to return the minimum cycle time in nanoseconds from
** the host application side.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Minimum cycle time (ns)
**------------------------------------------------------------------------------
*/
UINT32 ABCC_CbfSyncObjMinCycleTime_Get( void );

/*------------------------------------------------------------------------------
** Callback function to return the synchronization mode from the host
** application side.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       0: Non synchronous operation
**       1: Synchronous operation
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfSyncObjSyncMode_Get( void );

/*------------------------------------------------------------------------------
** Callback function to set the synchronization mode from the network side.
**------------------------------------------------------------------------------
** Arguments:
**       iSyncMode - 0: Non synchronous operation
**                   1: Synchronous operation
**
** Returns:
**       None
**------------------------------------------------------------------------------
*/
void ABCC_CbfSyncObjSyncMode_Set( UINT16 iSyncMode );

/*------------------------------------------------------------------------------
** Callback function to return the supported sync modes from the host
** application side as a bit field.
**------------------------------------------------------------------------------
** Arguments:
**       None
**
** Returns:
**       Bit 0: Non synchronous mode supported
**       Bit 1: Synchronous mode supported
**------------------------------------------------------------------------------
*/
UINT16 ABCC_CbfSyncObjSupportedSyncModes_Get( void );

/*------------------------------------------------------------------------------
** Callback function to set the control task cycle factor from the network side.
**------------------------------------------------------------------------------
** Arguments:
**       iControlCycleFactor - Control task cycle factor
**
** Returns:
**       None
**------------------------------------------------------------------------------
*/

void ABCC_CbfSyncObjControlCycleFactor_Set( UINT16 iControlCycleFactor );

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
UINT8 ABCC_CbfOPCUAObjModel_Get( void );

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
UINT16 ABCC_CbfOPCUAObjApplURI_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfOPCUAObjVendorNamespaceURI_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfOPCUAObjDeviceTypeName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfOPCUAObjDeviceInstanceName_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfOPCUAObjProductURI_Get( char* pcPackedStrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfOPCUAObjLimits_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfOPCUAObjApplicationModels_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
UINT16 ABCC_CbfOPCUAObjStatus_Get( void* pvPackedArrDest, UINT16 iBuffSizeBytes );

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
void ABCC_CbfOPCUAObjStatus_Set( void* pvPackedArrSrc, UINT16 iBuffSizeBytes );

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
UINT32 ABCC_CbfOPCUAObjMaxSessionTimeout_Get( void );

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
UINT32 ABCC_CbfOPCUAObjMaxSecurityTokenLifetime_Get( void );

#endif
