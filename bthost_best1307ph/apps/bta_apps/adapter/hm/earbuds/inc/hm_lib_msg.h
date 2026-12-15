#ifndef __HM_LIB_MSG_H__
#define __HM_LIB_MSG_H__

/**
 * @file hm_lib_msg.h
 * @brief Harman Library Message Definitions
 * @version 1.0
 * @date 2025-12-16
 */

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Harman Library Message Structure
 */
typedef struct
{
    uint16_t    id;         /**< Message ID */
    uint16_t    reserved;   /**< Reserved */

    uint32_t    param0;     /**< Parameter 0 */
    uint32_t    param1;     /**< Parameter 1 */
    uint32_t    param2;     /**< Parameter 2 */
    uint32_t    param3;     /**< Parameter 3 */
} __attribute__((packed)) hm_lib_message_t;

/**
 * @brief Harman Library Message IDs
 */
typedef enum
{
    /**
     * @brief System probe done
     *
     * @details Sent when Harman Library and Harman Adapter initialization is complete,
     * indicating that all instances have been successfully created.
     * Upon receiving this message, the Harman Library will start its internal timer.
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_SYS_PROBE_DONE               = 0x0000,

    /**
     * @brief System startup done
     *
     * @details Sent when the SDK initialization is complete, indicating that
     * the system starts running.
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_SYS_STARTUP_DONE             = 0x0001,

    /**
     * @brief System heartbeat 1s
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_SYS_HEARTBEAT_1S             = 0x0002,

    /**
     * @brief Battery charger in/out
     *
     * @param param0 [bit7:bit0] Charger in/out status
     *                   - HM_LIB_BATTERY_CHARGER_PLUG_OUT: Charger unplugged
     *                   - HM_LIB_BATTERY_CHARGER_PLUG_IN:  Charger plugged in
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BATTERY_CHARGER_IN_OUT       = 0x0100,

    /**
     * @brief Battery charger state update
     *
     * @param param0 [bit7:bit0] Charger state
     *                   - HM_LIB_BATTERY_CHARGER_STATE_OFF:  Charger off
     *                   - HM_LIB_BATTERY_CHARGER_STATE_ON:   Charger on
     *                   - HM_LIB_BATTERY_CHARGER_STATE_FULL: Charger full
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BATTERY_CHARGER_STATE_UPDATE = 0x0101,

    /**
     * @brief Battery percent update
     *
     * @param param0 [bit7:bit0] Battery percentage, value range: 0 to 100
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BATTERY_PERCENT_UPDATE       = 0x0102,

    /**
     * @brief Battery low alarm
     *
     * @param param0 [bit7:bit0] Alarm type
     *                   - HM_LIB_BATTERY_LOW_VOLTAGE_ALARM:      Low voltage alarm
     *                   - HM_LIB_BATTERY_CRITICAL_VOLTAGE_ALARM: Critical voltage alarm
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BATTERY_REPORT_ALARM         = 0x0103,

    /**
     * @brief Wear state update
     *
     * @param param0 [bit7:bit0] Wear state
     *                   - HM_LIB_WEAR_STATE_DOWN: Wear down
     *                   - HM_LIB_WEAR_STATE_UP:   Wear up
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_WEAR_STATE_UPDATE            = 0x0200,

    /**
     * @brief Key event
     *
     * @param param0 [bit15:bit0]  Key ID (refer to hm_lib_key_id_e).
     *                             Bit flags, supports combination keys.
     *               [bit31:bit16] Key event (refer to hm_lib_key_event_e).
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_KEY_EVENT                    = 0x0300,

    /**
     * @brief Key function
     *
     * @param param0 [bit15:bit0]  Key ID (refer to hm_lib_key_id_e).
     *                             Bit flags, supports combination keys.
     *               [bit31:bit16] Key function (refer to hm_lib_key_func_e).
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_KEY_FUNC                     = 0x0301,

    /**
     * @brief BT enabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_ENABLED                    = 0x0400,

    /**
     * @brief BT disabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_DISABLED                   = 0x0401,

    /**
     * @brief BT entry pairing
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_ENTRY_PAIRING             = 0x0402,

    /**
     * @brief BT exit pairing
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_EXIT_PAIRING              = 0x0403,

    /**
     * @brief BT entry reconnecting
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_ENTRY_RECONNECTING        = 0x0404,

    /**
     * @brief BT exit reconnecting
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_EXIT_RECONNECTING         = 0x0405,

    /**
     * @brief BT connected
     *
     * @details Sent when A2DP or HFP profile is connected.
     *
     * @param param0 [bit7:bit0] Device ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_CONNECTED                 = 0x0406,

    /**
     * @brief BT disconnected
     *
     * @details Sent when both A2DP and HFP profiles are disconnected.
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_DISCONNECTED              = 0x0407,

    /**
     * @brief BT media connected
     *
     * @details Sent when A2DP Profile is connected.
     *
     * @param param0 [bit7:bit0] Device ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_MEDIA_CONNECTED           = 0x0410,

    /**
     * @brief BT media disconnected
     *
     * @details Sent when A2DP Profile is disconnected.
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_MEDIA_DISCONNECTED        = 0x0411,

    /**
     * @brief BT media state update
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Media state
     *                  - HM_LIB_BT_MEDIA_STATE_START_STREAMING:   Start streaming
     *                  - HM_LIB_BT_MEDIA_STATE_SUSPEND_STREAMING: Suspend streaming
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_MEDIA_STATE_UPDATE        = 0x0412,

    /**
     * @brief BT call connected
     *
     * @details Sent when HFP Profile is connected.
     *
     * @param param0 [bit7:bit0] Device ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_CALL_CONNECTED            = 0x0420,

    /**
     * @brief BT call disconnected
     *
     * @details Sent when HFP Profile is disconnected.
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_CALL_DISCONNECTED         = 0x0421,

    /**
     * @brief BT call state update
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Call state
     *                  - HM_LIB_BT_CALL_STATE_START_STREAMING:   Start streaming
     *                  - HM_LIB_BT_CALL_STATE_SUSPEND_STREAMING: Suspend streaming
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_CALL_STATE_UPDATE         = 0x0422,

    /**
     * @brief BT control connected
     *
     * @details Sent when AVRCP Profile is connected.
     *
     * @param param0 [bit7:bit0] Device ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_CONTROL_CONNECTED         = 0x0430,

    /**
     * @brief BT control disconnected
     *
     * @details Sent when AVRCP Profile is disconnected.
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_CONTROL_DISCONNECTED      = 0x0431,

    /**
     * @brief BT control volume update
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Volume level
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_CONTROL_VOLUME_UPDATE    = 0x0432,

    /**
     * @brief BT control playback state update
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Playback state
     *                  - HM_LIB_BT_PLAYBACK_STATE_STOPPED: Stopped
     *                  - HM_LIB_BT_PLAYBACK_STATE_PLAYING: Playing
     *                  - HM_LIB_BT_PLAYBACK_STATE_PAUSED:  Paused
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_BT_CONTROL_PLAYBACK_STATE_UPDATE     = 0x0433,

    /**
     * @brief LEA enabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_ENABLED                  = 0x0440,

    /**
     * @brief LEA disabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_DISABLED                 = 0x0441,

    /**
     * @brief LEA entry pairing
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_ENTRY_PAIRING            = 0x0442,

    /**
     * @brief LEA exit pairing
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_EXIT_PAIRING             = 0x0443,

    /**
     * @brief LEA entry reconnecting
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_ENTRY_RECONNECTING       = 0x0444,

    /**
     * @brief LEA exit reconnecting
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_EXIT_RECONNECTING        = 0x0445,

    /**
     * @brief LEA connected
     *
     * @param param0 [bit7:bit0] Device ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_CONNECTED                = 0x0446,

    /**
     * @brief LEA disconnected
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_DISCONNECTED             = 0x0447,

    /**
     * @brief LEA media connected
     *
     * @details Sent when LEA Media Control Profile (MCP) is connected.
     *
     * @param param0 [bit7:bit0] Device ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_MEDIA_CONNECTED          = 0x0450,

    /**
     * @brief LEA media disconnected
     *
     * @details Sent when LEA Media Control Profile (MCP) is disconnected.
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_MEDIA_DISCONNECTED       = 0x0451,

    /**
     * @brief LEA media state update
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Media state
     *                  - HM_LIB_LEA_MEDIA_STATE_INACTIVE: Inactive
     *                  - HM_LIB_LEA_MEDIA_STATE_PLAYING:  Playing
     *                  - HM_LIB_LEA_MEDIA_STATE_PAUSED:   Paused
     *                  - HM_LIB_LEA_MEDIA_STATE_SEEKING:  Seeking
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_MEDIA_STATE_UPDATE       = 0x0452,

    /**
     * @brief LEA call connected
     *
     * @details Sent when LEA Call Control Profile (CCP) is connected.
     *
     * @param param0 [bit7:bit0] Device ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_CALL_CONNECTED           = 0x0460,

    /**
     * @brief LEA call disconnected
     *
     * @details Sent when LEA Call Control Profile (CCP) is disconnected.
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_CALL_DISCONNECTED        = 0x0461,

    /**
     * @brief LEA call state update
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Call state
     *                  - HM_LIB_LEA_CALL_STATE_INCOMING: Incoming
     *                  - HM_LIB_LEA_CALL_STATE_DIALING:  Dialing
     *                  - HM_LIB_LEA_CALL_STATE_ALERTING: Alerting
     *                  - HM_LIB_LEA_CALL_STATE_ACTIVE:   Active
     *                  - HM_LIB_LEA_CALL_STATE_LOCALLY_HELD: Locally held
     *                  - HM_LIB_LEA_CALL_STATE_REMOTELY_HELD: Remotely held
     *                  - HM_LIB_LEA_CALL_STATE_LOCALLY_AND_REMOTELY_HELD: Locally and remotely held
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_CALL_STATE_UPDATE        = 0x0462,

    /**
     * @brief LEA control connected
     *
     * @details Sent when LEA Media Control Profile (MCP) and Volume Control Profile (VCP) is connected.
     *
     * @param param0 [bit7:bit0] Device ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_CONTROL_CONNECTED        = 0x0470,

    /**
     * @brief LEA control disconnected
     *
     * @details Sent when LEA Media Control Profile (MCP) or Volume Control Profile (VCP) is disconnected.
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_CONTROL_DISCONNECTED     = 0x0471,

    /**
     * @brief LEA control volume update
     *
     * @param param0 [bit7:bit0] Device ID
     *               [bit15:bit8] Volume level
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_LEA_CONTROL_VOLUME_UPDATE    = 0x0472,

    /**
     * @brief Auracast enabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_AURACAST_ENABLED             = 0x0500,

    /**
     * @brief Auracast disabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_AURACAST_DISABLED            = 0x0501,

    /**
     * @brief Auracast entry scan
     *
     * @details Entry scanning for Auracast broadcast sources.
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_AURACAST_ENTRY_SCAN          = 0x0502,

    /**
     * @brief Auracast exit scan
     *
     * @details Exit scanning for Auracast broadcast sources.
     *
     * @param param0 [bit15:bit0] scan result
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_AURACAST_EXIT_SCAN           = 0x0503,

    /**
     * @brief Auracast entry sync
     *
     * @details Sync to an Auracast broadcast source.
     *
     * @param param0 [bit15:bit0] Source ID
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_AURACAST_ENTRY_SYNC          = 0x0504,

    /**
     * @brief Auracast exit sync
     *
     * @details Stop syncing to an Auracast broadcast source.
     *
     * @param param0 [bit15:bit0] Source ID
     *               [bit31:bit16] Exit result
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_AURACAST_EXIT_SYNC           = 0x0505,

    /**
     * @brief Auracast stream state update
     *
     * @param param0 [uintptr_t] source address
     * @param param1 [bit7:bit0] Stream state
     *                  - HM_LIB_AURACAST_STREAM_STATE_START: Start streaming
     *                  - HM_LIB_AURACAST_STREAM_STATE_STOP:  Stop streaming
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_AURACAST_STREAM_STATE_UPDATE = 0x0506,

    /**
     * @brief USB enabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_ENABLED                  = 0x0600,

    /**
     * @brief USB disabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_DISABLED                 = 0x0601,

    /**
     * @brief USB plugged in
     *
     * @details Sent when the USB cable is plugged in.
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_PLUGGED_IN               = 0x0602,

    /**
     * @brief USB plugged out
     *
     * @details Sent when the USB cable is plugged out.
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_PLUGGED_OUT               = 0x0603,

    /**
     * @brief USB media connected
     *
     * @details Sent when the USB sound card is switched to media sound card.
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_MEDIA_CONNECTED          = 0x0610,

    /**
     * @brief USB media disconnected
     *
     * @details Sent when the USB sound card is no longer a media sound card.
     *
     * @param param0 [bit7:bit0] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_MEDIA_DISCONNECTED       = 0x0611,

    /**
     * @brief USB media state update
     *
     * @param param0 [bit7:bit0] Media state
     *                  - HM_LIB_USB_MEDIA_STATE_START_STREAMING:   Start streaming
     *                  - HM_LIB_USB_MEDIA_STATE_SUSPEND_STREAMING: Suspend streaming
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_MEDIA_STATE_UPDATE       = 0x0612,

    /**
     * @brief USB call connected
     *
     * @details Sent when the USB sound card is switched to voice sound card.
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_CALL_CONNECTED           = 0x0620,

    /**
     * @brief USB call disconnected
     *
     * @details Sent when the USB sound card is no longer a voice sound card.
     *
     * @param param0 [bit7:bit0] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_CALL_DISCONNECTED        = 0x0621,

    /**
     * @brief USB call state update
     *
     * @param param0 [bit7:bit0] Call state
     *                  - HM_LIB_USB_CALL_STATE_START_STREAMING:   Start streaming
     *                  - HM_LIB_USB_CALL_STATE_SUSPEND_STREAMING: Suspend streaming
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_CALL_STATE_UPDATE        = 0x0622,

    /**
     * @brief USB control connected
     *
     * @details Sent when USB HID Control is connected.
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_CONTROL_CONNECTED         = 0x0630,

    /**
     * @brief USB control disconnected
     *
     * @details Sent when USB HID Control is disconnected.
     *
     * @param param0 [bit7:bit0] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_CONTROL_DISCONNECTED      = 0x0631,

    /**
     * @brief USB control volume update
     *
     * @param param0 [bit7:bit0] Volume level
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_USB_CONTROL_VOLUME_UPDATE    = 0x0632,

    /**
     * @brief Gemini enabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_GEMINI_ENABLED               = 0x0700,

    /**
     * @brief Gemini disabled
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_GEMINI_DISABLED              = 0x0701,

    /**
     * @brief Gemini connected
     *
     * @param param0 Reserved
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_GEMINI_CONNECTED             = 0x0702,

    /**
     * @brief Gemini disconnected
     *
     * @param param0 [bit7:bit0] Disconnect reason
     * @param param1 Reserved
     * @param param2 Reserved
     * @param param3 Reserved
     */
    HM_LIB_MSG_GEMINI_DISCONNECTED          = 0x0703,

    /**
     * @brief Message ID boundary
     */
    HM_LIB_MSG_BUTT                         = 0xFFFF,
} hm_lib_msg_id_e;

/**
 * @brief Battery plug status
 */
#define HM_LIB_BATTERY_CHARGER_PLUG_OUT         0   /**< Charger unplugged */
#define HM_LIB_BATTERY_CHARGER_PLUG_IN          1   /**< Charger plugged in */

/**
 * @brief Battery charger state
 */
#define HM_LIB_BATTERY_CHARGER_STATE_OFF        0   /**< Charger off */
#define HM_LIB_BATTERY_CHARGER_STATE_ON         1   /**< Charger on */
#define HM_LIB_BATTERY_CHARGER_STATE_FULL       2   /**< Charger full */

/**
 * @brief Battery alarm type
 */
#define HM_LIB_BATTERY_LOW_VOLTAGE_ALARM        1   /**< Low voltage alarm */
#define HM_LIB_BATTERY_CRITICAL_VOLTAGE_ALARM   2   /**< Critical voltage alarm */

/**
 * @brief Wear state
 */
#define HM_LIB_WEAR_STATE_DOWN                  0   /**< Wear down */
#define HM_LIB_WEAR_STATE_UP                    1   /**< Wear up */

/**
 * @brief Key ID definition
 */
typedef enum
{
    HM_LIB_KEY_ID_PWR                           = (1 << 0),     /**< Power key */
    HM_LIB_KEY_ID_VOLUME_UP                     = (1 << 1),     /**< Volume up key */
    HM_LIB_KEY_ID_VOLUME_DOWN                   = (1 << 2),     /**< Volume down key */
    HM_LIB_KEY_ID_PAIR                          = (1 << 3),     /**< Pairing key */
    HM_LIB_KEY_ID_MFB                           = (1 << 4),     /**< Master key */
    HM_LIB_KEY_ID_TOUCH                         = (1 << 5),     /**< Touch */

    HM_LIB_KEY_ID_BUTT                          = 0xFFFF,       /**< Key ID boundary */
} hm_lib_key_id_e;

/**
 * @brief Key event definition
 */
typedef enum
{
    HM_LIB_KEY_EVENT_NONE                       = 0,    /**< No event */
    HM_LIB_KEY_EVENT_DOWN                       = 1,    /**< Down */
    HM_LIB_KEY_EVENT_FIRST_DOWN                 = 2,    /**< First down */
    HM_LIB_KEY_EVENT_CONTINUED_DOWN             = 3,    /**< Continued down */
    HM_LIB_KEY_EVENT_UP                         = 4,    /**< Up */
    HM_LIB_KEY_EVENT_UP_AFTER_LONGPRESS         = 5,    /**< Up after long press */
    HM_LIB_KEY_EVENT_PRELONGPRESS               = 6,    /**< Pre-long press */
    HM_LIB_KEY_EVENT_LONGPRESS                  = 7,    /**< Long press */
    HM_LIB_KEY_EVENT_LONGLONGPRESS              = 8,    /**< Long long press */
    HM_LIB_KEY_EVENT_CLICK                      = 9,    /**< Click */
    HM_LIB_KEY_EVENT_DOUBLECLICK                = 10,   /**< Double click */
    HM_LIB_KEY_EVENT_TRIPLECLICK                = 11,   /**< Triple click */
    HM_LIB_KEY_EVENT_ULTRACLICK                 = 12,   /**< Ultra click */
    HM_LIB_KEY_EVENT_RAMPAGECLICK               = 13,   /**< Rampage click */
    HM_LIB_KEY_EVENT_CLICK_LONGPRESS            = 14,   /**< Click long press */
    HM_LIB_KEY_EVENT_CLICK_LONGLONGPRESS        = 15,   /**< Click long long press */
    HM_LIB_KEY_EVENT_DOUBLECLICK_LONGPRESS      = 16,   /**< Double click long press */
    HM_LIB_KEY_EVENT_DOUBLECLICK_LONGLONGPRESS  = 17,   /**< Double click long long press */

    HM_LIB_KEY_EVENT_SWIPE_UP                   = 50,   /**< Swipe up */
    HM_LIB_KEY_EVENT_SWIPE_DOWN                 = 51,   /**< Swipe down */

    HM_LIB_KEY_EVENT_BUTT                       = 0xFFFF, /**< Key event boundary */
} hm_lib_key_event_e;

/**
 * @brief Key function definition
 */
typedef enum
{
    HM_LIB_KEY_FUNC_NONE,                           /**< None */
    HM_LIB_KEY_FUNC_PLAY,                           /**< Play */
    HM_LIB_KEY_FUNC_PAUSE,                          /**< Pause */
    HM_LIB_KEY_FUNC_NEXT_TRACK,                     /**< Next track */
    HM_LIB_KEY_FUNC_PREVIOUS_TRACK,                 /**< Previous track */
    HM_LIB_KEY_FUNC_VOLUME_UP,                      /**< Volume up */
    HM_LIB_KEY_FUNC_VOLUME_DOWN,                    /**< Volume down */
    HM_LIB_KEY_FUNC_ANC_ON,                         /**< ANC on */
    HM_LIB_KEY_FUNC_ANC_OFF,                        /**< ANC off */
    HM_LIB_KEY_FUNC_AA_ON,                          /**< AA on */
    HM_LIB_KEY_FUNC_AA_OFF,                         /**< AA off */
    HM_LIB_KEY_FUNC_TALK_THRU_ON,                   /**< TT on */
    HM_LIB_KEY_FUNC_TALK_THRU_OFF,                  /**< TT off */
    HM_LIB_KEY_FUNC_ANC_AA_SWITCH,                  /**< ANC AA switch */
    HM_LIB_KEY_FUNC_CALL_ANSWER,                    /**< Answer call */
    HM_LIB_KEY_FUNC_CALL_HANGUP,                    /**< Hangup call */
    HM_LIB_KEY_FUNC_CALL_ANSWER_ANOTHER,            /**< Answer another call */
    HM_LIB_KEY_FUNC_THIRD_CALL_HANGUP_AND_ANSWER,   /**< Hangup current and switch to another */
    HM_LIB_KEY_FUNC_THIRD_CALL_HOLD_AND_ANSWER,     /**< Hold current and switch to another */
    HM_LIB_KEY_FUNC_THIRD_CALL_KEEP_AND_REJECT,     /**< Keep current and reject another */
    HM_LIB_KEY_FUNC_MIC_MUTE_ON,                    /**< Unmute mic */
    HM_LIB_KEY_FUNC_MIC_MUTE_OFF,                   /**< Mute mic */
    HM_LIB_KEY_FUNC_BT_PAIRING,                     /**< BT pairing */
    HM_LIB_KEY_FUNC_BT_DISCONNECT_AND_PAIRING,      /**< BT disconnect and pairing */
    HM_LIB_KEY_FUNC_FACTORY_RESET,                  /**< Factory reset */
    HM_LIB_KEY_FUNC_SILENT_NOW_ENTRY,               /**< Entry silent now */
    HM_LIB_KEY_FUNC_SILENT_NOW_EXIT,                /**< Exit silent now */
    HM_LIB_KEY_FUNC_SHUTDOWN,                       /**< Shut down */
    HM_LIB_KEY_FUNC_DUT_MODE,                       /**< Entry DUT mode */
    HM_LIB_KEY_FUNC_USB_UPGRADE,                    /**< Entry USB upgrade mode (DFU) */
    HM_LIB_KEY_FUNC_VERSION_CHECK,                  /**< Version check */

    HM_LIB_KEY_FUNC_BUTT = 0xFFFF,                  /**< Key function boundary */
} hm_lib_key_func_e;

/**
 * @brief BT media state
 */
#define HM_LIB_BT_MEDIA_STATE_START_STREAMING   0x01    /**< Start streaming */
#define HM_LIB_BT_MEDIA_STATE_SUSPEND_STREAMING 0x00    /**< Suspend streaming */

/**
 * @brief BT call state
 */
#define HM_LIB_BT_CALL_STATE_START_STREAMING    0x01    /**< Start streaming */
#define HM_LIB_BT_CALL_STATE_SUSPEND_STREAMING  0x00    /**< Suspend streaming */

/**
 * @brief BT playback state
 */
#define HM_LIB_BT_PLAYBACK_STATE_STOPPED    0x00    /**< Stopped */
#define HM_LIB_BT_PLAYBACK_STATE_PLAYING    0x01    /**< Playing */
#define HM_LIB_BT_PLAYBACK_STATE_PAUSED     0x02    /**< Paused */

/**
 * @brief LEA Media State
 *
 * @details The Media State characteristic is used to represent the current state of the media player.
 *          Refer to the Media Control Service (MCS) specification.
 */
#define HM_LIB_LEA_MEDIA_STATE_INACTIVE         0x00    /**< The media player is inactive */
#define HM_LIB_LEA_MEDIA_STATE_PLAYING          0x01    /**< The media player is playing */
#define HM_LIB_LEA_MEDIA_STATE_PAUSED           0x02    /**< The media player is paused */
#define HM_LIB_LEA_MEDIA_STATE_SEEKING          0x03    /**< The media player is seeking */

/**
 * @brief LEA Call State
 *
 * @details The Call State characteristic is used to represent the current state of the call.
 *          Refer to the Telephone Bearer Service (TBS) specification.
 */
#define HM_LIB_LEA_CALL_STATE_INCOMING                  0x00    /**< The call is in the incoming state */
#define HM_LIB_LEA_CALL_STATE_DIALING                   0x01    /**< The call is in the dialing state */
#define HM_LIB_LEA_CALL_STATE_ALERTING                  0x02    /**< The call is in the alerting state */
#define HM_LIB_LEA_CALL_STATE_ACTIVE                    0x03    /**< The call is in the active state */
#define HM_LIB_LEA_CALL_STATE_LOCALLY_HELD              0x04    /**< The call is in the locally held state */
#define HM_LIB_LEA_CALL_STATE_REMOTELY_HELD             0x05    /**< The call is in the remotely held state */
#define HM_LIB_LEA_CALL_STATE_LOCALLY_AND_REMOTELY_HELD 0x06    /**< The call is in the locally and remotely held state */

/**
 * @brief Auracast stream state
 */
#define HM_LIB_AURACAST_STREAM_STATE_START      0x01    /**< Start streaming */
#define HM_LIB_AURACAST_STREAM_STATE_STOP       0x00    /**< Stop streaming */

/**
 * @brief USB media state
 */
#define HM_LIB_USB_MEDIA_STATE_START_STREAMING   0x01    /**< Start streaming */
#define HM_LIB_USB_MEDIA_STATE_SUSPEND_STREAMING 0x00    /**< Suspend streaming */

/**
 * @brief USB call state
 */
#define HM_LIB_USB_CALL_STATE_START_STREAMING    0x01    /**< Start streaming */
#define HM_LIB_USB_CALL_STATE_SUSPEND_STREAMING  0x00    /**< Suspend streaming */

#ifdef __cplusplus
}
#endif

#endif /* __HM_LIB_MSG_H__ */
