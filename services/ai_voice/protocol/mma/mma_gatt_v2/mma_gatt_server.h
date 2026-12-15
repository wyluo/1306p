#ifndef _MMA_GATT_SERVER_H_
#define _MMA_GATT_SERVER_H_

#ifdef __AI_VOICE_BLE_ENABLE__

/**
 ****************************************************************************************
 * @addtogroup MMA Datapath Profile Server
 * @ingroup MMA
 * @brief mma Profile Server
 *
 * Datapath Profile Server provides functionalities to upper layer module
 * application. The device using this profile takes the role of Datapath Server.
 *
 * The interface of this role to the Application is:
 *  - Enable the profile role (from APP)
 *  - Disable the profile role (from APP)
 *  - Send data to peer device via notifications  (from APP)
 *  - Receive data from peer device via write no response (from APP)
 *
 *
 * @{
 ****************************************************************************************
 */


/*
 * INCLUDE FILES
 ****************************************************************************************
 */



#include "ke_task.h"



///Attributes State Machine
enum
{
    MMA_IDX_SVC,

    MMA_IDX_WRITE_CHAR,
    MMA_IDX_WRITE_VAL,
    MMA_IDX_NTF_CHAR,
    MMA_IDX_NTF_VAL,
    MMA_IDX_NTF_CFG,

    MMA_IDX_NB,
};


/// Messages for Smart Voice Profile 
enum mma_msg_id
{
    MMA_CCC_CHANGED = TASK_FIRST_MSG(TASK_ID_AI),
    MMA_TX_DATA_SENT,
    MMA_RECEIVED,
    MMA_SEND_VIA_NOTIFICATION,
    MMA_SEND_VIA_INDICATION,
};


/**
 ****************************************************************************************
 * Initialize task handler
 *
 * @param task_desc Task descriptor to fill
 ****************************************************************************************
 */
void mma_task_init(struct ke_task_desc *task_desc);

void app_ai_ble_add_mma(void);

#endif //__AI_VOICE_BLE_ENABLE__
#endif //_MMA_GATT_SERVER_H_

