
#ifndef __APP_MMA_CMD_HANDLE_H__
#define __APP_MMA_CMD_HANDLE_H__

#ifdef __cplusplus
extern "C" {
#endif
#include "plat_types.h"
#include "app_mma_handle.h"
#include "app_mma_opcode.h"

// opcode:0x02-MMA_OP_GET_DEV_INFO
#define MMA_ATTR_LEN_VERSION                        0x05
#define MMA_ATTR_LEN_BATTERY                        0x02
#define MMA_ATTR_LEN_VID_AND_PID                    0x05
#define MMA_ATTR_LEN_EDR_CONNECTION_ON_STAT         0x02
#define MMA_ATTR_LEN_FW_RUN_TYPE                    0x02
#define MMA_ATTR_LEN_UBOOT_VERSION                  0x03
#define MMA_ATTR_LEN_MULT_BATTERY                   0x04
#define MMA_ATTR_LEN_CODEC_TYPE                     0x02
#define MMA_ATTR_LEN_POWER_SAVE                     0x02
#define MMA_ATTR_LEN_FUNC_KEY                       0x02
#define MMA_ATTR_LEN_HOTWORD                        0x02
#define MMA_ATTR_LEN_CHARSET_TYPE                   0x02
#define MMA_ATTR_LEN_COLOR                          0x02

#define MMA_ATTR_VALUE_FW_RUN_TYPE                  0x00  // 00 Normal  01 1:uboot system
#define MMA_ATTR_VALUE_CODEC_TYPE                   0x02  //0:speex(default), 1:opus  2; none
#define MMA_ATTR_VALUE_POWER_SAVE                   0x00  //0:not support power save mode(default), 1:support
#define MMA_ATTR_VALUE_HOTWORD                      0x01  //0:not support hot word config(default), 1:support
#define MMA_ATTR_VALUE_CHARSET_TYPE                 0x00  //0:UTF-8(default), 1:UTF-16, 2:Unicode, 3:GBK2312. only support UTF-8 now
#define MMA_ATTR_VALUE_COLOR                        0x00  //only one color

// opcode:0x09-MMA_OP_GET_DEVICE_RUN_INFO
#define MMA_RUN_ATTR_LEN_BT_MAC                          0x07
#define MMA_RUN_ATTR_LEN_BLE_MAC                         0x07
#define MMA_RUN_ATTR_LEN_MAX_MTU                         0x03
#define MMA_RUN_ATTR_LEN_BT_STAT                         0x02
#define MMA_RUN_ATTR_LEN_POWER_MODE                      0x02
#define MMA_RUN_ATTR_LEN_VENDOR_DATA                     0x02
#define MMA_RUN_ATTR_LEN_TWS_STATUS                      0x02
#define MMA_RUN_ATTR_LEN_DEVICE_VIRTUAL_ADDRESS          0x05
#define MMA_RUN_ATTR_LEN_DONGLE_STATUS                   0x02
#define MMA_RUN_ATTR_LEN_TYPE_GET_ANC_STATUS             0x02
#define MMA_RUN_ATTR_LEN_DEVICE_AUTO_PLAY                0x02
#define MMA_RUN_ATTR_LEN_DEVICE_GAME_MODE                0x02

#define MMA_RUN_ATTR_VALUE_POWER_MODE                    0x00
#define MMA_RUN_ATTR_VALUE_VENDOR_DATA                   0x02

#define MMA_CFG_LEN_AUDIO_MODE                        0x03
#define MMA_CFG_LEN_USER_KEYEVENT                     0x0B
#define MMA_CFG_LEN_AUTO_ANSWER                       0x03
#define MMA_CFG_LEN_MULTIPOINT_CONNECTION             0x03
#define MMA_CFG_LEN_FIT_DETECTION                     0x03
#define MMA_CFG_LEN_HEADSET_DETECTION                 0x04
#define MMA_CFG_LEN_EQ_MODE                           0x03
#define MMA_CFG_LEN_DEVICE_NAME                       (NAME_MAX_LEN + 2)
#define MMA_CFG_LEN_FIND_HEADSET                      0x04
#define MMA_CFG_LEN_ANC_SWITCH                        0x04
#define MMA_CFG_LEN_ANC_LEVEL                         0x04
#define MMA_CFG_LEN_ANTI_LOST                         0x03
#define MMA_CFG_LEN_SMOOTH_MODE                       0x04
#define MMA_CFG_LEN_APP_NAME                          (NAME_MAX_LEN + 2)
#define MMA_CFG_LEN_ANTI_WIND_NOISE                   0x03

#define MMA_USER_KEYEVENT_DOUBLE                            0x01
#define MMA_USER_KEYEVENT_TRIPLE                            0x02
#define MMA_USER_KEYEVENT_LONGPRESS                         0x03

typedef enum{
    MMA_ATTR_TYPE_NAME,
    MMA_ATTR_TYPE_VERSION,
    MMA_ATTR_TYPE_BATTERY,
    MMA_ATTR_TYPE_VID_AND_PID,
    MMA_ATTR_TYPE_EDR_CONNECTION_ON_STAT,
    MMA_ATTR_TYPE_FW_RUN_TYPE,
    MMA_ATTR_TYPE_UBOOT_VERSION,
    MMA_ATTR_TYPE_MULT_BATTERY,
    MMA_ATTR_TYPE_CODEC_TYPE,
    MMA_ATTR_TYPE_POWER_SAVE,
    MMA_ATTR_TYPE_FUNC_KEY,
    MMA_ATTR_TYPE_HOTWORD,
    MMA_ATTR_TYPE_CHARSET_TYPE,
    MMA_ATTR_TYPE_COLOR,
}MMA_ATTR_TYPE_E;

typedef enum{
    MMA_RUN_ATTR_TYPE_BT_MAC,
    MMA_RUN_ATTR_TYPE_BLE_MAC,
    MMA_RUN_ATTR_TYPE_MAX_MTU,
    MMA_RUN_ATTR_TYPE_BT_STAT,
    MMA_RUN_ATTR_TYPE_POWER_MODE,
    MMA_RUN_ATTR_TYPE_VENDOR_DATA,
    MMA_RUN_ATTR_TYPE_TWS_STATUS,
    MMA_RUN_ATTR_TYPE_DEVICE_VIRTUAL_ADDRESS,
    MMA_RUN_ATTR_TYPE_DONGLE_STATUS,
    MMA_RUN_ATTR_TYPE_TYPE_GET_ANC_STATUS,
    MMA_RUN_ATTR_TYPE_DEVICE_AUTO_PLAY,
    MMA_RUN_ATTR_TYPE_DEVICE_GAME_MODE,
}MMA_RUN_ATTR_TYPE_E;

typedef enum {
    MMA_CFG_TYPE_AUDIO_MODE = 0x0001,
    MMA_CFG_TYPE_USER_KEYEVENT = 0x0002,
    MMA_CFG_TYPE_AUTO_ANSWER = 0x0003,
    MMA_CFG_TYPE_MULTIPOINT_CONNECTION = 0x0004,
    MMA_CFG_TYPE_FIT_DETECTION = 0x0005,
    MMA_CFG_TYPE_HEADSET_DETECTION = 0x0006,
    MMA_CFG_TYPE_EQ_MODE = 0x0007,
    MMA_CFG_TYPE_DEVICE_NAME = 0x0008,
    MMA_CFG_TYPE_FIND_HEADSET = 0x0009,
    MMA_CFG_TYPE_ANC_SWITCH = 0x000A,
    MMA_CFG_TYPE_ANC_LEVEL = 0x000B,
    MMA_CFG_TYPE_ANTI_LOST = 0x000C,
    MMA_CFG_TYPE_SMOOTH_MODE = 0x000D,
    MMA_CFG_TYPE_APP_NAME = 0x000E,
    MMA_CFG_TYPE_ANTI_WIND_NOISE = 0x000F,
} MMA_DEVICE_CONFIG_E;


#ifdef __cplusplus
}
#endif
#endif
