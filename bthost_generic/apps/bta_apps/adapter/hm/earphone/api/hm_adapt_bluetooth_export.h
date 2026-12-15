/*
 * Harman BLE Common Types and Logging Interface
 * 
 * This header combines platform-independent type definitions and 
 * the logging abstraction layer used across lib and adapter layers.
 */

#ifndef __HM_ADAPT_BLUETOOTH_EXPORT_H__
#define __HM_ADAPT_BLUETOOTH_EXPORT_H__

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========== Advertising Parameters ========== */
#define HM_ADV_NAME          "JBL Tour One M4"
#define HM_PRODUCT_ID_JBL_TOUR_ONE_M4       0x2193


typedef struct {
    uint16_t adv_interval_ms;   /* Advertising interval in ms */
    bool     connectable;       /* Connectable advertising */
    bool     scannable;         /* Scannable advertising */
    bool     use_legacy_pdu;    /* Use legacy advertising PDU or extended adv */
    uint8_t  own_addr_type;     /* Own address type (0=public, 1=random) */
} hm_ble_adv_param_t;

#define HM_BLUETOOTH_MANUAL_PAIRING_TIMEOUT   (120)  /* Default manual pairing timeout in seconds */
#define HM_BLUETOOTH_LINK_LOST_RECONN_TIMEOUT (1200) /* Default link lost reconnection timeout in seconds */

#define HM_BLUETOOTH_CONNECTION_TIMEOUT          (0x08) /* Disconnect reason code for connection timeout */
#define HM_BLUETOOTH_REMOTE_USER_TERMINATED_CONNECTION (0x13) /* Disconnect reason code for remote user terminated connection */
#define HM_BLUETOOTH_LOCAL_HOST_TERMINATED_CONNECTION  (0x16) /* Disconnect reason code for local host terminated connection */

#define HM_BLUETOOTH_ADDR_LEN   (6)
#define HM_LINK_TYPE_BT    (0x00)
#define HM_LINK_TYPE_BLE   (0x01)
typedef uint8_t hm_link_type_t;

#define BLUETOOTH_ADDR_PUBLIC          0x00 /**< Public address type. */
#define BLUETOOTH_ADDR_RANDOM          0x01 /**< Random address type. */
typedef uint8_t hm_addr_type_t;      /**< Define the address type. */

/* ========== Bluetooth Status Codes ========== */

typedef enum {
    HM_BLUETOOTH_SUCCESS = 0,
    HM_BLUETOOTH_ERROR_INVALID_PARAM,
    HM_BLUETOOTH_ERROR_NOT_INITIALIZED,
    HM_BLUETOOTH_ERROR_ALREADY_STARTED,
    HM_BLUETOOTH_ERROR_NOT_STARTED,
    HM_BLUETOOTH_ERROR_NO_RESOURCE,
    HM_BLUETOOTH_ERROR_NO_CONNECTION,
    HM_BLUETOOTH_ERROR_FAILED,
} hm_bluetooth_status_t;

typedef struct {
    hm_addr_type_t type;
    uint8_t   remote_addr[6];
    hm_link_type_t link_type;
} hm_adapt_bluetooth_record_t;

// Get local BLE public address
uint8_t hm_adapt_ble_get_local_addr(uint8_t *addr);
// JBL App BLE Advertising APIs, called once on boot, then start/stop
uint8_t hm_adapt_ble_appadv_set(const hm_ble_adv_param_t *param, const uint8_t *adv_data, uint8_t adv_data_len);

// Start/Stop JBL App BLE Advertising. To update adv data, stop first, then set_data, then start
uint8_t hm_adapt_ble_appadv_start(void);
uint8_t hm_adapt_ble_appadv_stop(void);

// default cnt = 2, timeout = 10s per device, reconnect latest two devices for 20 seconds.
// If reconnect timeout, enter pairing mode automatically.
// Called once on boot when no aux/usbc is connected
uint8_t hm_adapt_bluetooth_reconn_pair(uint8_t cnt, uint8_t timeout);

// enable bt pairing mode, BLE enable pair, fastpair enable, switft pair enable
// timeout in seconds, default 120s, 
// if no device is connected in 2 minutes, the headset shall stop pairing.
// when there’s already two devices connected, if user manual into bluetooth Pairing mode, 
// headset should disconnect the inactive one or the first one, maintaining the second connection and then enter pairing mode.
uint8_t hm_adapt_bluetooth_entry_manual_pairing(uint8_t timeout);
uint8_t hm_adapt_bluetooth_exit_manual_pairing(void);

// When USB C or Aux streaming, headset will disable BT connection, harman records the device address before disconnection
uint8_t hm_adapt_bt_disconn(uint8_t *addr);
// When existing USB Audio mode (cable disconnect), headset will enable BT to connect the previous disconnected device
uint8_t hm_adapt_bt_reconn(uint8_t *addr, uint8_t timeout);

// When USB C or Aux streaming, headset will disable LEA connection, harman records the device address before disconnection
uint8_t hm_adapt_ble_disconn(uint8_t *addr); 
// When existing USB Audio mode (cable disconnect), headset will enable LEA to connect the previous disconnected device
uint8_t hm_adapt_ble_reconn(uint8_t *addr, uint8_t timeout); 

// When USB C or Aux streaming, headset will disable BT or BLE connection, harman records the device address before disconnection
uint8_t hm_adapt_bluetooth_disconn(hm_adapt_bluetooth_record_t *record, uint8_t record_cnt);
// When existing USB Audio mode (cable disconnect), headset will enable BT or BLE to connect the previous disconnected device
// timeout in seconds, default 10s per device
uint8_t hm_adapt_bluetooth_reconn(hm_adapt_bluetooth_record_t *record, uint8_t record_cnt, uint8_t timeout); 

/**
 * @brief Force disconnect a BLE device via bta_ble_disconnect.
 * @param addr      Bluetooth address of the device
 * @param addr_type Address type (BLUETOOTH_ADDR_PUBLIC, etc.)
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_ble_force_disconnect(const uint8_t *addr, uint8_t addr_type);

/**
 * @brief Characteristic types
 */
typedef enum {
    HM_GATT_CHAR_RX,
    HM_GATT_CHAR_TX,
    HM_GATT_CHAR_AUXILIARY,
    HM_GATT_CHAR_UPLINK,
    HM_GATT_CHAR_DOWNLINK,

    HM_GATT_CHAR_MAX_NUM,
} hm_gatt_char_e;

/*
 * ============================================================================
 * Harman BLE Service UUIDs (Platform-independent)
 * ============================================================================
 * Base UUID: 65786365-6C70-6F69-6E74-2E636F6D0000
 * This is "excelpoint.com" in ASCII hex (little-endian)
 */

/* UUID base bytes (common suffix for all characteristics) */
#define HM_UUID_BASE_BYTES  \
    0x6d, 0x6f, 0x63, 0x2e, 0x74, 0x6e, \
    0x69, 0x6f, 0x70, 0x6c, 0x65, 0x63, 0x78, 0x65

/* Full 128-bit UUIDs in little-endian byte order (for macro-based declarations) */
#define HM_SERVICE_UUID_128_LE      0x00, 0x00, HM_UUID_BASE_BYTES
#define HM_RX_CHAR_UUID_128_LE      0x01, 0x00, HM_UUID_BASE_BYTES  /* Device -> App, Notify */
#define HM_TX_CHAR_UUID_128_LE      0x02, 0x00, HM_UUID_BASE_BYTES  /* App -> Device, Write */
#define HM_RW_AUXILIARY_CHAR_UUID_128_LE    0x03, 0x00, HM_UUID_BASE_BYTES
#define HM_RW_UPLINK_CHAR_UUID_128_LE       0x04, 0x00, HM_UUID_BASE_BYTES
#define HM_RW_DOWNLINK_CHAR_UUID_128_LE     0x05, 0x00, HM_UUID_BASE_BYTES

/*
 * UUID as byte arrays (for struct-based declarations like Airoha bt_uuid_t)
 * Usage: const uint8_t uuid[] = HM_SERVICE_UUID_ARRAY;
 */
#define HM_SERVICE_UUID_ARRAY       {0x00, 0x00, HM_UUID_BASE_BYTES}
#define HM_RX_CHAR_UUID_ARRAY       {0x01, 0x00, HM_UUID_BASE_BYTES}
#define HM_TX_CHAR_UUID_ARRAY       {0x02, 0x00, HM_UUID_BASE_BYTES}
#define HM_RW_AUXILIARY_UUID_ARRAY  {0x03, 0x00, HM_UUID_BASE_BYTES}
#define HM_RW_UPLINK_UUID_ARRAY     {0x04, 0x00, HM_UUID_BASE_BYTES}
#define HM_RW_DOWNLINK_UUID_ARRAY   {0x05, 0x00, HM_UUID_BASE_BYTES}

/*
 * ============================================================================
 * Harman Characteristic Properties (Platform-independent flags)
 * ============================================================================
 * These are abstract property flags that will be mapped to platform-specific
 * values in the adapter layer.
 */

/* Abstract property flags */
#define HM_CHAR_PROP_READ           (1 << 0)
#define HM_CHAR_PROP_WRITE          (1 << 1)
#define HM_CHAR_PROP_WRITE_NO_RSP   (1 << 2)
#define HM_CHAR_PROP_NOTIFY         (1 << 3)
#define HM_CHAR_PROP_INDICATE       (1 << 4)

/* Security levels */
typedef enum {
    HM_SEC_NONE = 0,
    HM_SEC_ENC,         /* Encryption required (unauthenticated) */
    HM_SEC_AUTH,        /* Authentication required (MITM protection) */
    HM_SEC_AUTHOR,      /* Authorization required */
} hm_security_level_t;

/*
 * ============================================================================
 * Harman Characteristic Definitions
 * ============================================================================
 */

/* RX Characteristic (Device to App): Read + Notify */
#define HM_RX_CHAR_PROPERTIES       (HM_CHAR_PROP_READ | HM_CHAR_PROP_NOTIFY)
#define HM_RX_CHAR_RD_SECURITY      HM_SEC_NONE
#define HM_RX_CHAR_WR_SECURITY      HM_SEC_NONE
#define HM_RX_CHAR_NI_SECURITY      HM_SEC_ENC  /* Notify/Indicate */

/* TX Characteristic (App to Device): Write + Write No Response */
#define HM_TX_CHAR_PROPERTIES       (HM_CHAR_PROP_WRITE | HM_CHAR_PROP_WRITE_NO_RSP)
#define HM_TX_CHAR_RD_SECURITY      HM_SEC_NONE
#define HM_TX_CHAR_WR_SECURITY      HM_SEC_NONE
#define HM_TX_CHAR_NI_SECURITY      HM_SEC_NONE

/* RW Auxiliary Characteristic: Read + Write + Write No Response + Notify */
#define HM_RW_AUXILIARY_CHAR_PROPERTIES \
    (HM_CHAR_PROP_READ | HM_CHAR_PROP_WRITE | HM_CHAR_PROP_WRITE_NO_RSP | HM_CHAR_PROP_NOTIFY)
#define HM_RW_AUXILIARY_CHAR_RD_SECURITY    HM_SEC_NONE
#define HM_RW_AUXILIARY_CHAR_WR_SECURITY    HM_SEC_NONE
#define HM_RW_AUXILIARY_CHAR_NI_SECURITY    HM_SEC_NONE

/* RW Uplink Characteristic: Read + Write + Write No Response + Notify */
#define HM_RW_UPLINK_CHAR_PROPERTIES \
    (HM_CHAR_PROP_READ | HM_CHAR_PROP_WRITE | HM_CHAR_PROP_WRITE_NO_RSP | HM_CHAR_PROP_NOTIFY)
#define HM_RW_UPLINK_CHAR_RD_SECURITY       HM_SEC_NONE
#define HM_RW_UPLINK_CHAR_WR_SECURITY       HM_SEC_NONE
#define HM_RW_UPLINK_CHAR_NI_SECURITY       HM_SEC_NONE

/* RW Downlink Characteristic: Read + Write + Write No Response + Notify */
#define HM_RW_DOWNLINK_CHAR_PROPERTIES \
    (HM_CHAR_PROP_READ | HM_CHAR_PROP_WRITE | HM_CHAR_PROP_WRITE_NO_RSP | HM_CHAR_PROP_NOTIFY)
#define HM_RW_DOWNLINK_CHAR_RD_SECURITY     HM_SEC_NONE
#define HM_RW_DOWNLINK_CHAR_WR_SECURITY     HM_SEC_NONE
#define HM_RW_DOWNLINK_CHAR_NI_SECURITY     HM_SEC_NONE

uint8_t hm_adapt_ble_app_register_service(void);
uint8_t hm_adapt_gatt_send_notification(uint8_t conhdl, hm_gatt_char_e chara, const uint8_t *data, uint16_t len);

/**
 * @brief Callback function type for GATT characteristic write events
 * @param connhdl   Connection handle
 * @param data      Pointer to received data
 * @param len       Data length
 * 
 * Note: The data pointer is only valid during the callback.
 * The callback should copy data if needed for later processing.
 */
typedef void (*hm_adapt_gatt_write_cb_t)(uint16_t connhdl, hm_gatt_char_e chara, const uint8_t *data, uint16_t len);

/**
 * @brief Register callback for TX characteristic write events
 * @param callback  Callback function to handle TX_CHAR writes
 */
void hm_adapt_gatt_register_tx_write_cb(hm_adapt_gatt_write_cb_t callback);

typedef uint16_t (*hm_adapt_gatt_cccd_read_cb_t)(uint16_t connhdl, hm_gatt_char_e chara);
void hm_adapt_gatt_register_cccd_read_cb(hm_adapt_gatt_cccd_read_cb_t callback);

uint8_t hm_adapt_bt_music_play(void);
uint8_t hm_adapt_bt_music_pause(void);
uint8_t hm_adapt_bt_music_forward(void);
uint8_t hm_adapt_bt_music_backward(void);
uint8_t hm_adapt_bt_music_play_by_addr(const uint8_t *addr);
uint8_t hm_adapt_bt_music_pause_by_addr(const uint8_t *addr);
uint8_t hm_adapt_bt_next_track_by_addr(const uint8_t *addr);
uint8_t hm_adapt_bt_prev_track_by_addr(const uint8_t *addr);
uint8_t hm_adapt_bt_volume_up(void);
uint8_t hm_adapt_bt_volume_down(void);
uint8_t hm_adapt_bt_volume_set(uint8_t volume);
uint8_t hm_adapt_bt_volume_up_by_addr(const uint8_t *addr);
uint8_t hm_adapt_bt_volume_down_by_addr(const uint8_t *addr);
uint8_t hm_adapt_bt_volume_set_by_addr(const uint8_t *addr, uint8_t volume);

uint8_t hm_adapt_lea_music_play(void);
uint8_t hm_adapt_lea_music_pause(void);
uint8_t hm_adapt_lea_music_forward(void);
uint8_t hm_adapt_lea_music_backward(void);
uint8_t hm_adapt_lea_music_play_by_addr(const uint8_t *addr);
uint8_t hm_adapt_lea_music_pause_by_addr(const uint8_t *addr);
uint8_t hm_adapt_lea_next_track_by_addr(const uint8_t *addr);
uint8_t hm_adapt_lea_prev_track_by_addr(const uint8_t *addr);
uint8_t hm_adapt_lea_volume_up(void);
uint8_t hm_adapt_lea_volume_down(void);
uint8_t hm_adapt_lea_set_vol(uint8_t le_vol);
uint8_t hm_adapt_lea_volume_up_by_addr(const uint8_t *addr);
uint8_t hm_adapt_lea_volume_down_by_addr(const uint8_t *addr);
uint8_t hm_adapt_lea_set_vol_by_addr(const uint8_t *addr, uint8_t le_vol);

/**
 * @brief Set LEA microphone mute state (MICP).
 * @param mute  1 to mute, 0 to unmute
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_lea_micp_set_mute(uint8_t mute);

/**
 * @brief Get LEA microphone mute status.
 * @param addr      Bluetooth address of the device
 * @param addr_type Address type (BLUETOOTH_ADDR_PUBLIC, etc.)
 * @return 1 if muted, 0 if unmuted
 */
uint8_t hm_adapt_aud_lea_mute_status(const uint8_t *addr, uint8_t addr_type);

uint8_t hm_adapt_bt_get_addr_by_devid(uint8_t device_id, uint8_t *addr);
uint8_t hm_adapt_ble_get_addr_by_devid(uint8_t conidx, uint8_t *addr, uint8_t *addr_type);

uint16_t hm_adapt_bt_get_conhdl_by_devid(uint8_t device_id);
uint16_t hm_adapt_ble_get_conhdl_by_devid(uint8_t conidx);

/**
 * @brief paired device information (platform-independent)
 */
#define HM_BLE_LTK_SIZE             16
#define HM_BT_LINK_KEY_SIZE         16
#define HM_DEVICE_NAME_MAX_LEN  64
#define HM_MAX_PAIRED_DEVICES   8

/*******************************************************************************
 * BT Classic - Type Definitions
 ******************************************************************************/

/**
 * @brief BT Classic paired device information
 */
typedef struct {
    uint8_t     addr[HM_BLUETOOTH_ADDR_LEN];             /**< Device Bluetooth address */
    char        name[HM_DEVICE_NAME_MAX_LEN];    /**< Remote device name */
    uint8_t     link_key[HM_BT_LINK_KEY_SIZE];      /**< Link key for encryption */
    int8_t      a2dp_vol;                           /**< A2DP volume level */
    int8_t      hfp_vol;                            /**< HFP volume level */
} hm_bt_paired_device_t;

/**
 * @brief BT Classic paired device list
 */
typedef struct {
    uint8_t                 count;
    hm_bt_paired_device_t   devices[HM_MAX_PAIRED_DEVICES];
} hm_bt_paired_list_t;


typedef struct {
    uint8_t     addr[HM_BLUETOOTH_ADDR_LEN];             /**< Device BLE address */
    uint8_t     addr_type;                          /**< Address type (0=public, 1=random) */
    char        name[HM_DEVICE_NAME_MAX_LEN];   /**< Remote device name */
    uint8_t     ltk[HM_BLE_LTK_SIZE];               /**< Long Term Key */
    bool        bonded;                             /**< true if bonded (keys persisted to NV) */
} hm_ble_paired_device_t;

/**
 * @brief BLE paired device list
 */
typedef struct {
    uint8_t                     count;                              /**< Number of paired devices */
    hm_ble_paired_device_t devices[HM_MAX_PAIRED_DEVICES]; /**< Paired device array */
} hm_ble_paired_list_t;

uint8_t hm_adapt_ble_pair_load_list(hm_ble_paired_list_t* list);
uint8_t hm_adapt_bt_pair_load_list(hm_bt_paired_list_t* list);

// Add this data in the Inquiry EIR so that a smart TX/dongle can identify the device as a Harman headset and trigger the corresponding logic.
#define HM_EIR_DATA  \
    0x07, /* Length: 7 bytes follow */ \
    0xFF, /* Manufacturer Specific Data AD type */ \
    0xDF, 0xFD, /* Company ID (0xFDDF for Harman International, little-endian) */ \
    0x93, 0x21, /* Product ID (0x2193, little-endian) */ \
    0x00, 0x00  /* Reserved */
#define HM_EIR_DATA_LEN  8

// When the headset detects that the current connection is a dongle,
// it will call this function to notify the adapt layer.
uint8_t hm_adapt_bluetooth_set_dongle(uint16_t conhdl);
// Volume level: A2DP 10, HFP 10, Auracast 10, Aux 10
// Clear Bluetooth device pair list
// Keep Dongle pairing information. 
uint8_t hm_adapt_bluetooth_factory_reset(void);

// HM_BLUETOOTH_BLE_ONLY_MODE and HM_BLUETOOTH_DISABLED_MODE are transient states, not saved to NVRAM.
// Plugging in AUX/USB-C enters HM_BLUETOOTH_BLE_ONLY_MODE.
// Entering Silent Now mode enters HM_BLUETOOTH_DISABLED_MODE.
// Unplugging AUX/USB-C or exiting Silent Now restores HM_BLUETOOTH_DEFAULT_MODE or HM_BLUETOOTH_DUAL_MODE (depending on previously saved mode).
// Therefore, only HM_BLUETOOTH_DEFAULT_MODE and HM_BLUETOOTH_DUAL_MODE need to be persisted in NVRAM.
typedef enum {
    // Default mode (factory default): BT classic + JBL app + TX dongle. Phone LEA disabled.
    HM_BLUETOOTH_DEFAULT_MODE = 0,
    // Dual mode: BT classic + phone LEA + JBL app + TX dongle.
    HM_BLUETOOTH_DUAL_MODE, 
    // BLE only mode: JBL app + TX dongle only. BT classic and phone LEA both disabled.
    HM_BLUETOOTH_BLE_ONLY_MODE,
    // BLE ONLY MODE RESUME TO DEFAULT MODE
    HM_BLUETOOTH_RESUME_DEFAULT_MODE,
    // BLE ONLY MODE RESUME TO DUAL MODE
    HM_BLUETOOTH_RESUME_DUAL_MODE,
    // Bluetooth disabled mode: no BT classic, no phone LEA, no JBL app, no TX dongle.
    HM_BLUETOOTH_DISABLED_MODE,
} hm_bluetooth_mode_e;

/* Dongle extended advertising data — matches BAP Unicast Server advertisement format:
 *   AD[0]: Service Data (0x16) — ASCS UUID + Announcement + Available Contexts + Metadata
 *   AD[1]: Manufacturer Specific (0xFF) — Harman Company ID + Product ID + Reserved
 *   AD[2]: Device Name (0x09) — Complete Local Name
 */
#define HM_DONGLE_ADV_DATA \
    /* Service Data - 16 bit UUID (AD Type 0x16) */                                         \
    0x09,                       /* Length: 9 bytes follow */                                 \
    0x16,                       /* Type: Service Data - 16 bit UUID */                      \
    0x4E, 0x18,                 /* UUID: Audio Stream Control Service (0x184E) */            \
    0x00,                       /* Announcement Type: General */                             \
    0xFF, 0x1F,                 /* Available Sink Contexts: 0x1FFF */                        \
    0xFF, 0x1F,                 /* Available Source Contexts: 0x1FFF */                      \
    0x00,                       /* Metadata Length: 0 */                                     \
    /* Manufacturer Specific Data (AD Type 0xFF) */                                         \
    0x07,                       /* Length: 7 bytes follow */                                 \
    0xFF,                       /* Type: Manufacturer Specific */                            \
    0xDF, 0xFD,                 /* Company ID: Harman International (0xFDDF) */              \
    (HM_PRODUCT_ID_JBL_TOUR_ONE_M4 & 0xFF), ((HM_PRODUCT_ID_JBL_TOUR_ONE_M4 >> 8) & 0xFF), /* Product ID */ \
    0x00, 0x00,                 /* Reserved */                                               \
    /* Device Name (AD Type 0x09) */                                                        \
    0x11,                       /* Length: 17 bytes follow (1 type + 16 name) */             \
    0x09,                       /* Type: Complete Local Name */                              \
    'J','B','L',' ','T','o','u','r',' ','O','n','e',' ','M','4','\0'
#define HM_DONGLE_ADV_DATA_LEN  36

#define HM_DUAL_MODE_ADV_EXTRA_DATA \
    /* Manufacturer Specific Data (AD Type 0xFF) */                                         \
    0x07,                       /* Length: 7 bytes follow */                                 \
    0xFF,                       /* Type: Manufacturer Specific */                            \
    0xDF, 0xFD,                 /* Company ID: Harman International (0xFDDF) */              \
    (HM_PRODUCT_ID_JBL_TOUR_ONE_M4 & 0xFF), ((HM_PRODUCT_ID_JBL_TOUR_ONE_M4 >> 8) & 0xFF), /* Product ID */ \
    0x00, 0x00,                 /* Reserved */                                               \
    /* Device Name (AD Type 0x09) */                                                        \
    0x11,                       /* Length: 17 bytes follow (1 type + 16 name) */             \
    0x09,                       /* Type: Complete Local Name */                              \
    'J','B','L',' ','T','o','u','r',' ','O','n','e',' ','M','4','\0'
#define HM_DUAL_MODE_ADV_EXTRA_DATA_LEN  26

// Set Bluetooth operating mode and apply LEA unicast switching internally.
// The adapt layer shall apply the actual mode switching logic, which may involve rebooting or dynamic switching.
// Called by hm_lib in the following scenarios:
//   DEFAULT_MODE: Adapt layer does not need to advertise LEA; Harman UI will handle JBL APP and dongle ADV
//   DUAL_MODE: Adapt layer shall enable LEA advertising, appending HM_DUAL_MODE_ADV_EXTRA_DATA: Manufacturer Specific + Device Name
//   BLE_ONLY_MODE: Adapt layer shall disable BT classic; no need to advertise LEA; Harman UI will handle JBL APP and dongle ADV
uint8_t hm_adapt_bluetooth_set_mode(hm_bluetooth_mode_e mode);
// uint8_t hm_adapt_bt_add_eir_data(uint8_t *eir_data, uint8_t eir_data_len);
// adv_data uses HM_DONGLE_ADV_DATA, adv_data_len uses HM_DONGLE_ADV_DATA_LEN
uint8_t hm_adapt_ble_dongleadv_set(const hm_ble_adv_param_t *param, const uint8_t *adv_data, uint8_t adv_data_len);
uint8_t hm_adapt_ble_dongleadv_start(void);
uint8_t hm_adapt_ble_dongleadv_stop(void);

// When device link lost, the headband shall try to reconnect latest device for 20 minutes, if failed, then enter idle state, wait for user to trigger manual pairing, or phone reconnection.
// timeout in seconds, default 20*60=1200s
// uint8_t hm_adapt_bluetooth_handle_link_lost(uint8_t *addr, uint16_t timeout);

/*
 * ============================================================================
 * Auracast shared structures (used by adapt layer to fill & send via MSG)
 * ============================================================================
 */
#define HM_AURACAST_GROUP_NAME_MAX      32
#define HM_AURACAST_BCAST_PWD_MAX       16
#define HM_AURACAST_BCAST_NAME_MAX      32
#define HM_AURACAST_PA_SUBGROUP_MAX     4   /**< Max subgroups we cache from PA BASE */

/**
 * @brief   Auracast selected-group update payload (EA scan result).
 *          Adapt layer malloc()'s, fills, and sends via
 *          HM_LIB_MSG_AURACAST_GROUP_INFO_UPDATE.
 *          Harman UI copies & free()'s.
 *
 * @note    Subgroup info (codec/sample_rate) comes from PA BASE,
 *          not from EA. It will be handled separately after PA sync.
 */
typedef struct {
    uint8_t  address[6];        /**< Broadcaster address from EA report */
    uint8_t  address_type;      /**< 0x00=Public, 0x01=Random (from EA report) */
    uint8_t  encrypted;         /**< PBA Features bit0: 0=unencrypted, 1=encrypted */
    uint8_t  standard_quality;  /**< PBA Features bit1: 0=absent, 1=present */
    uint8_t  high_quality;      /**< PBA Features bit2: 0=absent, 1=present */
    uint8_t  name[HM_AURACAST_GROUP_NAME_MAX];
    uint8_t  name_len;
} __attribute__((packed)) hm_auracast_group_info_t;

typedef enum {
    HM_SAMPLE_FREQUENCY_8000_Hz = 0x01,
    HM_SAMPLE_FREQUENCY_11025_Hz,
    HM_SAMPLE_FREQUENCY_16000_Hz,
    HM_SAMPLE_FREQUENCY_22050_Hz,
    HM_SAMPLE_FREQUENCY_24000_Hz,
    HM_SAMPLE_FREQUENCY_32000_Hz,
    HM_SAMPLE_FREQUENCY_44100_Hz,
    HM_SAMPLE_FREQUENCY_48000_Hz,
    HM_SAMPLE_FREQUENCY_88200_Hz,
    HM_SAMPLE_FREQUENCY_96000_Hz,
    HM_SAMPLE_FREQUENCY_176400_Hz,
    HM_SAMPLE_FREQUENCY_192000_Hz,
    HM_SAMPLE_FREQUENCY_384000_Hz,
} __attribute__((packed)) hm_sample_frequency_type_t;

typedef enum {
    HM_FRAME_DURATION_7_dot_5_MS = 0x00,
    HM_FRAME_DURATION_10_MS      = 0x01,
} __attribute__((packed)) hm_frame_duration_type_t;

/**
 * @brief   Single subgroup info extracted from PA BASE Level 2.
 *          Matches protocol 0x0B84 subgroup item (4 bytes each).
 */
typedef struct {
    uint8_t                    subgroup_idx;      /**< Subgroup index (0-based) */
    uint8_t                    codec;             /**< Codec: 0x01=mSBC(0x05), 0x02=LC3(0x06), 0xFF=unknown */
    hm_sample_frequency_type_t sample_rate;       /**< Sampling frequency in Hz (e.g. 16000, 48000) */
    uint8_t                    pro_info[32];      /**< Subgroup program info */
    uint8_t                    language[32];      /**< Subgroup language */
} __attribute__((packed)) hm_auracast_subgroup_info_t;

/**
 * @brief   Auracast PA BASE update payload.
 *          Adapt layer malloc()'s, parses BASE Level 2, fills, and sends via
 *          HM_LIB_MSG_AURACAST_PA_BASE_UPDATE.
 *          Cache layer copies & free()'s.
 */
typedef struct {
    uint8_t                       address[6];        /**< Broadcaster address from EA report */
    uint8_t                       address_type;      /**< 0x00=Public, 0x01=Random (from EA report) */
    uint8_t                       subgroup_count;
    hm_auracast_subgroup_info_t   subgroups[HM_AURACAST_PA_SUBGROUP_MAX];
} __attribute__((packed)) hm_auracast_pa_base_update_t;


// scan_window in seconds, 0xFF ignore this value, harman UI will call pause music API in case there is active media, to avoid audio glitch during scanning. 
uint8_t hm_adapt_auracast_start_scan(uint8_t scan_window);
uint8_t hm_adapt_auracast_stop_scan(void);

/**
 * @brief Select an Auracast broadcast group by address.
 *        For encrypted groups, pass broadcast_code and code_len;
 *        for unencrypted, pass NULL and 0.
 *        if the selected group has sub channels, connect to the first sub channel by default, 
 *        and user can switch sub channel by hm_adapt_auracast_subgroup_play() later.
 *        notify harman UI with HM_LIB_MSG_AURACAST_EXIT_SYNC
 *
 * @param addr_type       Address type (0x00 = public, 0x01 = random)
 * @param addr            Broadcaster address (6 bytes)
 * @param broadcast_code  Broadcast code (NULL if unencrypted)
 * @param code_len        Length of broadcast_code (0 if unencrypted)
 */
uint8_t hm_adapt_auracast_select_group(const uint8_t *addr, uint8_t addr_type, const uint8_t *broadcast_code, uint16_t code_len);

/**
 * @brief Unselect the current Auracast broadcast group and stop BIS.
 */
uint8_t hm_adapt_auracast_unselect_group(void);

/**
 * @brief Play or stop a specific subgroup within the selected Auracast broadcast group.    
 *
 * @param operation   0x00 = Stop the subgroup, 0x01 = Play the subgroup
 * @param subgroup_idx Subgroup index (0~255) within the selected group
 * @param quality     0x00 = Standard Quality, 0x01 = High Quality
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_auracast_subgroup_play(uint8_t operation, uint8_t subgroup_idx, uint8_t quality);

uint8_t hm_adapt_lea_next_track(void);
uint8_t hm_adapt_lea_prev_track(void);
uint8_t hm_adapt_bt_next_track(void);
uint8_t hm_adapt_bt_prev_track(void);

/* Handle pairing request from BT or BLE. Called by hm_lib when receiving HM_LIB_MSG_BT_REQUEST_PAIR.
Harman UI will prompt the user to press vol+. If the user accepts pairing, Harman UI calls hm_adapt_ble_rsp_pairing_request(conhdl, true).
The timeout is 30s. If the user does not respond, Harman UI calls hm_adapt_ble_rsp_pairing_request(conhdl, false). */

uint8_t hm_adapt_ble_rsp_pairing_request(uint16_t conhdl, bool accept);

/* Get the local RSI value.*/
uint8_t hm_adapt_ble_get_local_rsi_value(uint8_t rsi[6]);

void* hm_adapt_malloc(uint16_t size);
void* hm_adapt_calloc(uint16_t n, uint16_t size);
void* hm_adapt_zalloc(uint16_t size);
void hm_adapt_free(void* p);


/**
 * @brief HFP Call Indicator Type
 */
#define HM_BT_CALL_IND_CALL      0x00   /**< call indicator (0=no call, 1=call present) */
#define HM_BT_CALL_IND_CALLSETUP 0x01   /**< callsetup indicator (0=none, 1=incoming, 2=outgoing, 3=alerting) */
#define HM_BT_CALL_IND_CALLHELD  0x02   /**< callheld indicator (0=none, 1=hold+active, 2=hold only) */

void hm_adapt_a2dp_set_codec_param(uint32_t aac_bitrate,uint32_t sbc_boitpool,uint32_t aac_audio_latency,uint32_t sbc_audio_latency);

#define HM_BT_MEDIA_TITLE_MAX_LEN    64
#define HM_BT_MEDIA_ARTIST_MAX_LEN   64
#define HM_BT_MEDIA_ALBUM_MAX_LEN    64


/**
 * @brief Free a previously allocated AVRCP ID3 media info node.
 *        Must be called after HM_LIB_MSG_BT_CONTROL_MEDIA_INFO_UPDATE is consumed.
 * @param data_handle  pointer to hm_bt_media_info_t (cast to uint32_t)
 * @return HM_BLUETOOTH_SUCCESS on success, HM_BLUETOOTH_ERROR_FAILED otherwise
 */
uint8_t hm_adapt_avrcp_id3_free_media_info(uint32_t data_handle);

/**
 * @brief Initialize the AVRCP ID3 alloc list.
 *        Shared by BT (AVRCP) and LE Audio (MCP) media info paths.
 */
void hm_adapt_avrcp_id3_alloc_init(void);

/**
 * @brief Check if the AVRCP ID3 alloc list has reached max capacity.
 * @return true if full, false otherwise.
 */
bool hm_adapt_avrcp_id3_alloc_is_full(void);

/**
 * @brief Add a media info node to the AVRCP ID3 alloc list.
 * @return true on success, false on failure.
 */
bool hm_adapt_avrcp_id3_alloc_add(void *node);

/**
 * @brief Check if a media info node is in the AVRCP ID3 alloc list.
 * @return true if found, false otherwise.
 */
bool hm_adapt_avrcp_id3_alloc_find(void *node);

/**
 * @brief BT media info, delivered via HM_LIB_MSG_BT_CONTROL_MEDIA_INFO_UPDATE.
 *        Heap-allocated by adapter; lib must not free it (adapter frees after send).
 */
typedef struct {
    uint8_t device_id;
    char    title[HM_BT_MEDIA_TITLE_MAX_LEN];
    char    artist[HM_BT_MEDIA_ARTIST_MAX_LEN];
    char    album[HM_BT_MEDIA_ALBUM_MAX_LEN];
} hm_bt_media_info_t;

/**
 * 
 * @brief HFP Call Indicator Type
 */
#define HM_BT_CALL_IND_CALL       0x00    /**< call indicator (0=no call, 1=call present) */
#define HM_BT_CALL_IND_CALLSETUP  0x01    /**< callsetup indicator (0=none, 1=incoming, 2=outgoing, 3=alerting) */
#define HM_BT_CALL_IND_CALLHELD   0x02    /**< callheld indicator (0=none, 1=hold+active, 2=hold only) */

/**
 * @brief BT Classic call control actions
 *
 * Covers HFP standard operations (AT+CHLD based 3-way calling)
 * and multi-point operations (dual HF, cross-device call switching).
 */
typedef enum {
    /* --- Basic call control (HFP standard) --- */
    HM_BT_CALL_ANSWER               = 0,    /**< Answer incoming call (ATA) */
    HM_BT_CALL_HANGUP               = 1,    /**< Hang up current call (AT+CHUP) */
    HM_BT_CALL_3WAY_HANGUP_INCOMING = 2,    /**< Hang up 3way call in incoming state */
    HM_BT_CALL_3WAY_HANGUP_ACTIVE   = 3,    /**< Hang up 3way call in hold state */
    // HM_BT_CALL_REDIAL              = 2,    /**< Redial last number (AT+BLDN) */

    /* --- Audio routing --- */
    // HM_BT_CALL_TRANSFER_TO_PHONE   = 3,    /**< Transfer audio to phone */
    // HM_BT_CALL_TRANSFER_TO_HEADSET = 4,    /**< Transfer audio back to headset */

    /* --- Mic control --- */
    // HM_BT_CALL_MUTE                = 5,    /**< Mute microphone */
    // HM_BT_CALL_UNMUTE              = 6,    /**< Unmute microphone */

    /* --- 3-way calling on same phone (AT+CHLD) --- */
    HM_BT_CALL_3WAY_HOLD_AND_ANSWER    = 7,    /**< Hold active, answer waiting (AT+CHLD=2) */
    HM_BT_CALL_3WAY_HANGUP_AND_ANSWER  = 8,    /**< Hangup active, answer waiting (AT+CHLD=1) */
    HM_BT_CALL_3WAY_RELEASE_WAITING    = 9,    /**< Release waiting/held call (AT+CHLD=0) */
    // HM_BT_CALL_3WAY_MERGE             = 10,    /**< Merge calls into conference (AT+CHLD=3) */

    /* --- Multi-point: dual phone operations --- */
    // HM_BT_CALL_DUAL_HANGUP_OTHER                = 11,   /**< Hangup call on the other phone */
    // HM_BT_CALL_DUAL_HANGUP_CURR_ANSWER_OTHER    = 12,   /**< Hangup current phone, answer other phone */
    // HM_BT_CALL_DUAL_HOLD_CURR_ANSWER_OTHER      = 13,   /**< Hold current phone, answer other phone */
    // HM_BT_CALL_DUAL_TRANSFER_AND_ANSWER_OTHER   = 14,   /**< Transfer current to phone, answer other */
    // HM_BT_CALL_DUAL_TRANSFER_OTHER_ADD_HEADSET  = 15,   /**< Transfer other to phone, add current to headset */
    // HM_BT_CALL_DUAL_HANGUP_OTHER_ADD_HEADSET    = 16,   /**< Hangup other, add current to headset */
    // HM_BT_CALL_DUAL_TRANSFER_AND_ANSWER_CURR    = 17,   /**< Transfer other to phone, answer current */
} hm_bt_call_action_e;

// BT Classic call control — unified API covering all HFP and multi-point operations
uint8_t hm_adapt_bt_call(const uint8_t *addr, hm_bt_call_action_e action);

/**
 * @brief LEA call control actions (CCP/TBS Call Control Point opcodes)
 *
 * Based on Telephone Bearer Service (TBS) v1.0, Section 3.12, Table 3.9.
 * The headset (Call Control Client) writes opcode + Call_Index to the
 * Call Control Point characteristic on the phone (Call Control Server).
 *
 * Accept and Terminate are mandatory opcodes.
 * Local Hold, Local Retrieve, and Join are optional
 * (indicated by Call Control Point Optional Opcodes characteristic, TBS Section 3.13).
 */
typedef enum {
    HM_LEA_CALL_ACCEPT                  = 0x00,    /**< Answer incoming call (TBS opcode Accept) */
    HM_LEA_CALL_TERMINATE               = 0x01,    /**< Terminate call in any state (TBS opcode Terminate) */
    HM_LEA_CALL_LOCAL_HOLD              = 0x02,    /**< Place call on local hold (optional, TBS opcode Local Hold) */
    // HM_LEA_CALL_LOCAL_RETRIEVE = 0x03, /**< Retrieve locally held call (optional, TBS opcode Local Retrieve) */
    // HM_LEA_CALL_ORIGINATE      = 0x04, /**< Initiate outgoing call with URI (TBS opcode Originate) */
    // HM_LEA_CALL_JOIN           = 0x05, /**< Join multiple calls (optional, TBS opcode Join) */
    HM_LEA_CALL_3WAY_TERMINATE_INCOMING = 0x04,    /**< Terminate 3way call in incoming state */
    HM_LEA_CALL_3WAY_TERMINATE_HOLD     = 0x05,    /**< Terminate 3way call in hold state */
} hm_lea_call_action_e;

// Mirrors bts_lea_ccp_call_state_e — kept local to avoid pulling in bts headers
typedef enum {
    HM_LEA_CALL_STATE_INCOMING              = 0,
    HM_LEA_CALL_STATE_DIALING               = 1,
    HM_LEA_CALL_STATE_ALERTING              = 2,
    HM_LEA_CALL_STATE_ACTIVE                = 3,
    HM_LEA_CALL_STATE_LOCAL_HELD            = 4,
    HM_LEA_CALL_STATE_REMOTE_HELD           = 5,
    HM_LEA_CALL_STATE_LOCAL_AND_REMOTE_HELD = 6,
    HM_LEA_CALL_STATE_IDLE                  = 7,
} hm_lea_call_state_e;

// Composite call status returned to the customer — mirrors HFP-side semantics
typedef enum {
    HM_LEA_COM_CALL_STATE_INCOMING                  = 0,
    HM_LEA_COM_CALL_STATE_DIALING                   = 1,
    HM_LEA_COM_CALL_STATE_ALERTING                  = 2,
    HM_LEA_COM_CALL_STATE_ACTIVE                    = 3,
    HM_LEA_COM_CALL_STATE_LOCAL_HELD                = 4,
    HM_LEA_COM_CALL_STATE_REMOTE_HELD               = 5,
    HM_LEA_COM_CALL_STATE_LOCAL_AND_REMOTE_HELD     = 6,
    HM_LEA_COM_CALL_STATE_IDLE                      = 7,
    HM_LEA_COM_CALL_STATE_OUTGOING                  = 8,
    HM_LEA_COM_CALL_STATE_THREE_WAY_INCOMING        = 9,
    HM_LEA_COM_CALL_STATE_TRREE_WAY_HOLD_CALLING    = 10,
} hm_lea_call_combo_state_e;

// LEA call control — uses CCP/TBS protocol
uint8_t hm_adapt_lea_call(const uint8_t *addr, uint8_t addr_type, hm_lea_call_action_e action);

/**
 * @brief Set BT Classic scan mode (discoverable / connectable)
 * @param discoverable  true = device responds to inquiry scan (visible to other devices)
 * @param connectable   true = device responds to page scan (accepts incoming connections)
 *
 * Typical combinations:
 *   (0, 0) — no scan (BT idle, neither discoverable nor connectable)
 *   (0, 1) — connectable only, paired devices can reconnect but not visible to new devices
 *   (1, 1) — discoverable + connectable (visible and connectable, typically used during pairing)
 *
 * @note hm_lib only calls set_bt(0, 0) to shut down BT before disconnecting.
 *       Opening scan mode ((0,1) or (1,1)) is managed internally by the adapt layer
 *       within hm_adapt_bt/ble_reconn(), hm_adapt_bluetooth_reconn_pair(), 
 *       entry_manual_pairing(), and exit_manual_pairing().
 *
 * @return 0 on success
 */
uint8_t hm_adapt_set_bt(bool discoverable, bool connectable);

/**
 * @brief Master switch for BLE radio
 * @param enable  true = enable BLE (adv, scan, connections allowed)
 *                false = disable BLE radio entirely (Silent Now / DISABLED_MODE)
 *
 * When disabled, stop all BLE advertising (LEA, Fast Pair, Swift Pair);
 * app adv and dongle adv are stopped by Harman UI before calling this.
 * No BLE connections can be established or maintained.
 *
 * When exiting DISABLED_MODE, Harman UI calls this API with true to re-enable BLE,
 * then calls hm_adapt_bt_reconn() / hm_adapt_ble_reconn() to reconnect devices
 * that were previously disconnected by Harman UI.
 *
 * @return 0 on success
 */
uint8_t hm_adapt_set_ble(bool enable);

/**
 * @brief Delete a paired device from both BT Classic and BLE paired lists.
 *        Adapt layer shall remove the device from NV paired records (nv_record),
 *        disconnect the device if currently connected, and clean up any bonding info.
 *
 * @param addr  Device Bluetooth address (6 bytes)
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_bluetooth_delete_pair(uint8_t addr[6]);

/**
 * @brief Initialize the PBAP allocator.
 *        This function shall be called once before any other PBAP allocator
 *        functions are called.
 */
void hm_adapt_pbap_alloc_init(void);

/**
 * @brief Check if the PBAP allocator is full.
 *
 * @return true        full
 * @return false       not fill
 */
bool hm_adapt_pbap_alloc_is_full(void);

bool hm_adapt_pbap_alloc_add(void *node);

/**
 * @brief Get PBAP contact name and telephone number from the specified data handle.
 *
 * @param data_handle    PBAP data handle from @see HM_LIB_MSG_BT_PBAP
 * @param p_name_len_ret Pointer to the returned contact name length
 * @param pp_name_ret    Pointer to the returned contact name pointer
 * @param p_tel_len_ret  Pointer to the returned telephone number length
 * @param pp_tel_ret     Pointer to the returned telephone number pointer
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_pbap_get_contact_name_info(uint32_t data_handle,
    uint8_t *p_name_len_ret, uint8_t **pp_name_ret,
    uint8_t *p_tel_len_ret, uint8_t **pp_tel_ret);

/**
 * @brief Free PBAP contact data info.
 *
 * @param data_handle   PBAP data handle from @see HM_LIB_MSG_BT_PBAP
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_pbap_free_contact_name_info(uint32_t data_handle);

/**
 * @brief Get ANCS data from the specified data handle.
 *
 * @param data_handle   ANCS data handle from @see HM_LIB_MSG_BLE_ANCS
 * @param p_len_ret     Pointer to the returned data length
 * @param pp_data_ret   Pointer to the returned data pointer
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_le_ancs_get_data_info(uint32_t data_handle, uint16_t *p_len_ret, uint8_t **pp_data_ret);

/**
 * @brief Free ANCS data info.
 *
 * @param data_handle   ANCS data handle from @see HM_LIB_MSG_BLE_ANCS
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_le_ancs_free_data_info(uint32_t data_handle);

/**
 * @brief Enable/Disable HFP voice assistant (AT+BVRA).
 * @param is_enable  true to enable, false to disable voice assistant
 * @return 0 on success, non-zero on failure
 */
uint8_t hm_adapt_hf_control_voice_assistant(bool is_enable);

// If the adapter receives a PAST request, it sends a message: `HM_LIB_MSG_AURACAST_PAST(Source_ID)`. 
// Upon receiving this message, if Harman agrees to play, 
// it switches to the Auracast source and replies with `hm_adapt_bluetooth_past(true)`. 
// The adapter then syncs the PA/BIS and plays music, sending the following messages: 
// `HM_LIB_MSG_AURACAST_GROUP_INFO_UPDATE`, `HM_LIB_MSG_AURACAST_ENTRY_SYNC`, 
// `HM_LIB_MSG_AURACAST_PA_BASE_UPDATE`, `HM_LIB_MSG_AURACAST_EXIT_SYNC`, and `HM_LIB_MSG_AURACAST_STREAM_STATE_UPDATE`.
void hm_adapt_bluetooth_past(bool agree);

#ifdef __cplusplus
}
#endif

#endif /* __HM_ADAPT_BLUETOOTH_H__ */