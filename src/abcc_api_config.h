/*******************************************************************************
** Copyright 2025-present HMS Industrial Networks AB.
** Licensed under the MIT License.
********************************************************************************
** File Description:
** Configuration options for the ABCC API
********************************************************************************
*/

#ifndef ABCC_API_CONFIG_H_
#define ABCC_API_CONFIG_H_

#include "abcc_driver_config.h"

/*------------------------------------------------------------------------------
** Maximum start up time when the module is upgrading its firmware
**------------------------------------------------------------------------------
*/
#ifndef ABCC_API_FW_UPGRADE_STARTUP_TIME_MS
#define ABCC_API_FW_UPGRADE_STARTUP_TIME_MS     ( 3 * 60 * (UINT32)1000 )
#endif

/*------------------------------------------------------------------------------
** Default IP configuration when using HW switches
**------------------------------------------------------------------------------
*/
#ifndef ABCC_API_DEFAULT_IP_NETWORK_ADDRESS
#define ABCC_API_DEFAULT_IP_NETWORK_ADDRESS         { 192, 168, 0, 0 }
#endif

#ifndef ABCC_API_DEFAULT_NETMASK
#define ABCC_API_DEFAULT_NETMASK                    { 255, 255, 255, 0 }
#endif

#ifndef ABCC_API_DEFAULT_GATEWAY
#define ABCC_API_DEFAULT_GATEWAY                    { 0, 0, 0, 0 }
#endif

#ifndef ABCC_API_DEFAULT_DHCP_ENABLE
#define ABCC_API_DEFAULT_DHCP_ENABLE                { FALSE }
#endif

/*------------------------------------------------------------------------------
** #define ABCC_API_IP_BY_SWITCH_ENABLED   1 - Enable / 0 - Disable
**
** Enables setting the IP address in SETUP state based on the value provided by
** ABCC_API_SetAddress() (HW address switch emulation). Disabled by default.
**
** If enabled, the last octet of the IP address (see the ABCC_API_DEFAULT_IP_*
** values below) is set to the switch value, if the value is in the range
** ABCC_API_IP_SWITCH_VALUE_MIN..ABCC_API_IP_SWITCH_VALUE_MAX. The values 0 and
** 255 are accepted but do not change the IP settings, so that they can be used
** for software configured IP addresses (DHCP / TCP/IP object / other methods)
** and for resetting to factory default.
**
** Setting the IP address by switches requires, that the Application object
** attribute #6 "Hardware configurable address" is reported as TRUE, even if the
** address is currently configured by software. Therefore,
** ABCC_CbfApplicationObjHWConfAddress_Get() shall return
** ABCC_API_IP_BY_SWITCH_ENABLED.
**
** Fully free configurable IP addresses are not set in SETUP state by the API.
**------------------------------------------------------------------------------
*/
#ifndef ABCC_API_IP_BY_SWITCH_ENABLED
#define ABCC_API_IP_BY_SWITCH_ENABLED           0
#endif

#ifndef ABCC_API_IP_SWITCH_VALUE_MIN
#define ABCC_API_IP_SWITCH_VALUE_MIN                1
#endif

#ifndef ABCC_API_IP_SWITCH_VALUE_MAX
#define ABCC_API_IP_SWITCH_VALUE_MAX                254
#endif

/*------------------------------------------------------------------------------
** Comm settings values
**------------------------------------------------------------------------------
*/
#ifndef ABCC_API_DEFAULT_COMM_SETTING
#define ABCC_API_DEFAULT_COMM_SETTING               ABCC_API_COMM_SETTING_AUTO
#endif

/*------------------------------------------------------------------------------
** ABCC_API_COMMAND_MESSAGE_HOOK_ENABLED   1 - Enable / 0 - Disable
**
** Allows the application to intercept commands received from the ABCC
** before the default command handler processes them. Use this to implement
** custom handling of commands to any object or instance. The callback may
** also pass a command on to the default handler by returning FALSE.
**
** ABCC_API_CbfCommandMessageHook() must be implemented if this is enabled.
**------------------------------------------------------------------------------
*/
#ifndef ABCC_API_COMMAND_MESSAGE_HOOK_ENABLED
    #define ABCC_API_COMMAND_MESSAGE_HOOK_ENABLED 0
#endif

/*------------------------------------------------------------------------------
** ABCC_API_CBF_ERROR_REPORTING_ENABLED               1 - Enable / 0 - Disable
**
** Allows the following callback functions of the command handler lookup table
** (ABCC_API_COMMAND_RESPONSE_LIST) to report an error to the ABCC:
**    - Get_Attribute callbacks (_GET_CBFUNC)
**    - Set_Attribute callbacks (_SET_CBFUNC)
**    - Get_Enum_String callbacks (_GET_ENUM_STR_CBFUNC)
**
** A callback reports an error by calling ABCC_API_SetCbfError() (see
** abcc_api_command_handler_lookup.h) before it returns. The API then sends an
** error response with the reported ABP error code, and with the object
** specific error code if the error code is ABP_ERR_OBJ_SPECIFIC, instead of
** the normal response. The prototypes of the callbacks are not changed.
**
** If disabled (default), the callbacks cannot report errors and the behavior
** is the same as in earlier versions of the driver API. The function
** ABCC_API_SetCbfError() is only available if enabled.
**------------------------------------------------------------------------------
*/
#ifndef ABCC_API_CBF_ERROR_REPORTING_ENABLED
   #define ABCC_API_CBF_ERROR_REPORTING_ENABLED 0
#endif

/*------------------------------------------------------------------------------
** Define this in abcc_driver_config.h to be notified about error events
** reported by the driver.
**
** If the severity is ABCC_LOG_SEVERITY_FATAL, the driver will trap in an
** infinite loop once the notification function returns. The notification is
** therefore the last chance to log, save state, or trigger a system reset.
**
** Example:
** #define ABCC_API_CONFIG_ERROR_EVENT_NOTIFY(eSeverity, iErrorCode, lAddInfo) \
** Example_AbccErrorEventNotify( eSeverity, iErrorCode, lAddInfo )
**
** Example_AbccErrorEventNotify is then implemented by the user.
**------------------------------------------------------------------------------
*/

/*------------------------------------------------------------------------------
** Define this in abcc_driver_config.h to be notified about Anybus state
** changes.
**
** Example:
** #define ABCC_API_CONFIG_ANYBUS_STATE_CHANGE_NOTIFY( eNewAnbState ) \
** Example_AnybusStateChangeNotify( eNewAnbState )
**
** The Example_AnybusStateChangeNotify function definition is then implemented
** by the user. As an alternative to this notification, the Anybus state can be
** polled with ABCC_API_AnbState().
**------------------------------------------------------------------------------
*/

/*******************************************************************************
** Object configuration macros
********************************************************************************
*/
/*------------------------------------------------------------------------------
** Host-side network object support.
**
** Define to 1 in abcc_driver_config.h to enable the object, 0 to disable.
**------------------------------------------------------------------------------
*/
#ifndef CIET_OBJ_ENABLE
   #define CIET_OBJ_ENABLE                         0
#endif
#ifndef CFN_OBJ_ENABLE
   #define CFN_OBJ_ENABLE                          0
#endif
#ifndef EPL_OBJ_ENABLE
   #define EPL_OBJ_ENABLE                          0
#endif
#ifndef BAC_OBJ_ENABLE
   #define BAC_OBJ_ENABLE                          0
#endif
#ifndef ECT_OBJ_ENABLE
   #define ECT_OBJ_ENABLE                          0
#endif
#ifndef PRT_OBJ_ENABLE
   #define PRT_OBJ_ENABLE                          0
#endif
#ifndef CCL_OBJ_ENABLE
   #define CCL_OBJ_ENABLE                          0
#endif
#ifndef EIP_OBJ_ENABLE
   #define EIP_OBJ_ENABLE                          0
#endif
#ifndef MOD_OBJ_ENABLE
   #define MOD_OBJ_ENABLE                          0
#endif
#ifndef COP_OBJ_ENABLE
   #define COP_OBJ_ENABLE                          0
#endif
#ifndef DEV_OBJ_ENABLE
   #define DEV_OBJ_ENABLE                          0
#endif
#ifndef DPV1_OBJ_ENABLE
   #define DPV1_OBJ_ENABLE                         0
#endif

/*------------------------------------------------------------------------------
** Host-side object support.
**
** Define to 1 in abcc_driver_config.h to enable the object, 0 to disable.
**------------------------------------------------------------------------------
*/
#ifndef APP_OBJ_ENABLE
   #define APP_OBJ_ENABLE                          1
#endif
#ifndef SAFE_OBJ_ENABLE
   #define SAFE_OBJ_ENABLE                         0
#endif
#ifndef SYNC_OBJ_ENABLE
   #define SYNC_OBJ_ENABLE                         ABCC_CFG_SYNC_ENABLED
#endif
#ifndef ETN_OBJ_ENABLE
   #define ETN_OBJ_ENABLE                          0
#endif
#ifndef OPCUA_OBJ_ENABLE
   #define OPCUA_OBJ_ENABLE                        0
#endif
#ifndef MQTT_OBJ_ENABLE
   #define MQTT_OBJ_ENABLE                         0
#endif
#ifndef ASM_OBJ_ENABLE
   #define ASM_OBJ_ENABLE                          0
#endif

/*------------------------------------------------------------------------------
** Anybus module-side object support.
**
** Define to 1 in abcc_driver_config.h to enable the object, 0 to disable.
**------------------------------------------------------------------------------
*/
#ifndef ANB_FSI_OBJ_ENABLE
   #define ANB_FSI_OBJ_ENABLE                      0
#endif
#ifndef DI_OBJ_ENABLE
   #define DI_OBJ_ENABLE                           0
#endif
/*------------------------------------------------------------------------------
** Maximum number of concurrent FSI operations tracked by the FSI object.
** Affects static memory consumption inside the FSI object.
**
** NOTE: This is *not* the same as the maximum number of existing FSI
** instances or the maximum number of open files/directories.
**------------------------------------------------------------------------------
*/
#ifndef ANB_FSI_MAX_CONCURRENT_OPERATIONS
   #define ANB_FSI_MAX_CONCURRENT_OPERATIONS       ( 4 )
#endif

/*------------------------------------------------------------------------------
** #define ANB_FSI_WRITE_FILE_ENABLED   1 - Enable / 0 - Disable
**
** Enables writing of a complete file (for example a module firmware file) to
** the file system of the module with a single call. The function creates an FSI
** instance, checks if the file exists, opens the file, writes the data in
** blocks, closes the file and deletes the instance. The result is reported
** asynchronously through a completion callback. ANB_FSI_WriteFileAbort()
** cancels a running transfer. The data source (memory buffer or read callback)
** is selected with ANB_FSI_WRITE_FILE_CBF_ENABLED below.
**
** The code also serves as an example of how to use the ANB FSI functions for
** own use cases.
**
** With ABCC_CFG_SPI_DYNAMIC_MSG_FRAG_LEN enabled, the SPI message fragment size
** is raised to ABCC_CFG_SPI_MAX_MSG_FRAG_LEN during the transfer and set back
** afterwards, unless this is suppressed with a flag in the call.
**
** Requires ANB_FSI_OBJ_ENABLE. Disabled by default.
**
** NOTE: With a memory buffer as data source, the data is copied directly into
** the command messages and no additional buffer is needed. With a read
** callback as data source, a static block buffer of ABCC_CFG_MAX_MSG_SIZE
** octets is used.
**------------------------------------------------------------------------------
*/
#ifndef ANB_FSI_WRITE_FILE_ENABLED
   #define ANB_FSI_WRITE_FILE_ENABLED              0
#endif

#if ANB_FSI_WRITE_FILE_ENABLED && !ANB_FSI_OBJ_ENABLE
   #error "ANB_FSI_WRITE_FILE_ENABLED requires ANB_FSI_OBJ_ENABLE"
#endif

/*------------------------------------------------------------------------------
** #define ANB_FSI_WRITE_FILE_CBF_ENABLED   1 - Enable / 0 - Disable
**
** Selects the data source of ANB_FSI_WriteFile(). The parameters of the
** function depend on this setting, only the selected source is compiled.
**
** 0 - The data to write is a memory buffer, given by a pointer and a size.
**     This is the default.
** 1 - The data to write is provided block by block by a read callback
**     function. The data does not need to be available in memory as a whole.
**------------------------------------------------------------------------------
*/
#ifndef ANB_FSI_WRITE_FILE_CBF_ENABLED
   #define ANB_FSI_WRITE_FILE_CBF_ENABLED          0
#endif

/*------------------------------------------------------------------------------
** #define ANB_FSI_WRITE_FILE_SEND_RETRIES   ( 0 - 255 )
**
** Number of times ANB_FSI_WriteFile() tries to send a command again, if it
** could not be sent because message buffers or other resources were missing.
** The next try is made at the next call of ABCC_API_Run(). The counter is
** restored after each command that was sent. If the command still cannot be
** sent, the transfer ends with ANB_FSI_WRITE_FILE_NO_RESOURCES, and the clean
** up (closing and deleting the file, deleting the FSI instance) is done in the
** same way, with the same number of retries for each command.
**
** This includes the first command, which is also sent by ABCC_API_Run().
**
** Default is 0, no retries.
**------------------------------------------------------------------------------
*/
#ifndef ANB_FSI_WRITE_FILE_SEND_RETRIES
   #define ANB_FSI_WRITE_FILE_SEND_RETRIES         ( 0 )
#endif
#if ( ANB_FSI_WRITE_FILE_SEND_RETRIES < 0 ) || ( ANB_FSI_WRITE_FILE_SEND_RETRIES > 255 )
   #error "ANB_FSI_WRITE_FILE_SEND_RETRIES must be in the range 0 to 255"
#endif

/*------------------------------------------------------------------------------
** Application data Object (0xFE)
** This object is required and always enabled.
**------------------------------------------------------------------------------
*/
/*
** These defines shall be set to the maximum number of process data mapping
** entries required by the implementation.
**
** NOTE: Each mapping entry represents a contiguous 'range' of elements from
** one ADI. Mapping only some elements of a multi-element ADI therefore
** requires one mapping entry per separate, non-contiguous range of
** elements.
**
** Do not forget to consider remap scenarios if ABCC_CFG_REMAP_SUPPORT_ENABLED
** is enabled in abcc_driver_config.h.
*/
#ifndef AD_MAX_NUM_WRITE_MAP_ENTRIES
   #define AD_MAX_NUM_WRITE_MAP_ENTRIES             ( 64 )
#endif
#ifndef AD_MAX_NUM_READ_MAP_ENTRIES
   #define AD_MAX_NUM_READ_MAP_ENTRIES              ( 64 )
#endif

/*
** Attributes 5, 6, 7: Min, max and default attributes
**
** Enabling this also enables functions that perform runtime min/max range
** checks for SetAttribute operations targeting ADI elements, increasing
** ROM consumption.
**
** If disabled, no range checks are performed and the min/max range will be
** the full range of each data type.
*/
#ifndef AD_IA_MIN_MAX_DEFAULT_ENABLE
   #define AD_IA_MIN_MAX_DEFAULT_ENABLE            0
#endif

/*
** ADI Data Value Swapping
**
** By default, ADI values are byte-swapped between application and network byte
** order by the application data object handler. However, some use cases require
** swapping to be configurable.
**
** The defines below allow disabling the swap for specific access channels.
** When disabled, values are copied as-is (no endian conversion); stored ADI
** values must then already match the desired on-wire byte order. The default
** byte order can be determined using ABCC_NetFormat().
**
** AD_CFG_DISABLE_ADI_BYTE_SWAP_PD
**   Disables swapping for mapped process data blocks.
** 
** AD_CFG_DISABLE_ADI_BYTE_SWAP_MESSAGE
**    Disables swapping for message-based ADI access (typically triggered by
**    an acyclic command from the supervising PLC). Also covers the min, max,
**    and default values of the ADIs.
** 
** AD_CFG_DISABLE_ADI_BYTE_SWAP_TOTAL
**    Disables swapping for both channels at once. When set, it takes
**    precedence over the other two defines (which are then forced to 0),
**    simplifying configuration and reducing code size.
**
** Note: Disabling swapping for message-based access will also disable min/max
**       range checks for Set operations targeting ADI elements, since the
**       application data object handler will no longer be able to determine the
**       correct min/max values for the ADI elements (their byte order may
**       differ from application byte order).
**       To perform the range check in the application instead, use the
**       transparent set callbacks (enabled by
**       ABCC_CFG_ADI_TRANS_SET_CALLBACK_ENABLED). This conflict is reported
**       as a compiler error, which can be suppressed by defining
**       AD_CFG_OVERRIDE_WARNING_RANGE_CHECK.
** 
*/
#ifndef AD_CFG_DISABLE_ADI_BYTE_SWAP_PD
   #define AD_CFG_DISABLE_ADI_BYTE_SWAP_PD         0
#endif

#ifndef AD_CFG_DISABLE_ADI_BYTE_SWAP_MESSAGE
   #define AD_CFG_DISABLE_ADI_BYTE_SWAP_MESSAGE    0
#endif

#ifndef AD_CFG_DISABLE_ADI_BYTE_SWAP_TOTAL
   #define AD_CFG_DISABLE_ADI_BYTE_SWAP_TOTAL      0
#endif

#if AD_CFG_DISABLE_ADI_BYTE_SWAP_TOTAL
   #undef AD_CFG_DISABLE_ADI_BYTE_SWAP_PD
   #define AD_CFG_DISABLE_ADI_BYTE_SWAP_PD         0
   #undef AD_CFG_DISABLE_ADI_BYTE_SWAP_MESSAGE
   #define AD_CFG_DISABLE_ADI_BYTE_SWAP_MESSAGE    0
#endif

#ifndef AD_CFG_OVERRIDE_WARNING_RANGE_CHECK
   #define AD_CFG_OVERRIDE_WARNING_RANGE_CHECK 0
#endif

#if( AD_CFG_DISABLE_ADI_BYTE_SWAP_MESSAGE || AD_CFG_DISABLE_ADI_BYTE_SWAP_TOTAL )
   #if AD_IA_MIN_MAX_DEFAULT_ENABLE
      #if !ABCC_CFG_ADI_TRANS_SET_CALLBACK_ENABLED
         #if !AD_CFG_OVERRIDE_WARNING_RANGE_CHECK
         
            #error "WARNING: Range check (for message-based set accesses) does not work if ADI byte swap is disabled for message-based access. This warning can be overridden using the `AD_CFG_OVERRIDE_WARNING_RANGE_CHECK` define."
         
         #endif // !AD_CFG_OVERRIDE_WARNING_RANGE_CHECK
      #endif // !ABCC_CFG_ADI_TRANS_SET_CALLBACK_ENABLED
   #endif // AD_IA_MIN_MAX_DEFAULT_ENABLE
#endif

#endif
