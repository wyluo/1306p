#ifdef __AI_VOICE_BLE_ENABLE__
/*
 * INCLUDE FILES
 ****************************************************************************************
 */
#include "rwip_config.h"
#include "gatt.h"
#include "gatt_msg.h"
#include "prf_types.h"
#include "prf.h"
#include "prf_utils.h"
#include "ke_mem.h"
#include "co_utils.h"

#include "ai_thread.h"
#include "ai_control.h"
#include "ai_manager.h"
#include "ai_gatt_server.h"
#include "mma_gatt_server.h"
#include "app_ai_ble.h"

/*
 * MMA CMD PROFILE ATTRIBUTES
 ****************************************************************************************
 */
#define MMA_GATT_UUID_SERVICE       0xAF00
#define MMA_GATT_UUID_WRITE         0xAF05
#define MMA_GATT_UUID_NTF           0xAF06

#define GATT_DECL_PRIMARY_SERVICE_UUID       0x2800
#define GATT_DECL_CHARACTERISTIC_UUID        0x2803
#define GATT_DESC_CLIENT_CHAR_CFG_UUID       0x2902

/// Full MMA SERVER Database Description - Used to add attributes into the database
const struct gatt_att16_desc mma_att_db[MMA_IDX_NB] =
{
    // Service Declaration
    [MMA_IDX_SVC]           =   {GATT_DECL_PRIMARY_SERVICE_UUID, PROP(RD), 0},

    [MMA_IDX_WRITE_CHAR]    =   {GATT_DECL_CHARACTERISTIC_UUID, PROP(RD), 0},
    [MMA_IDX_WRITE_VAL]     =   {MMA_GATT_UUID_WRITE,   PROP(RD) | PROP(WR) | ATT_UUID(16), AI_MAX_LEN},

    [MMA_IDX_NTF_CHAR]      =   {GATT_DECL_CHARACTERISTIC_UUID,    PROP(RD), 0},
    [MMA_IDX_NTF_VAL]       =   {MMA_GATT_UUID_NTF,          PROP(N) | PROP(RD) | ATT_UUID(16),AI_MAX_LEN},
    [MMA_IDX_NTF_CFG]       =   {GATT_DESC_CLIENT_CHAR_CFG_UUID,   PROP(RD) | PROP(WR), 0},
};

__STATIC void mma_gatt_cb_event_sent(uint8_t conidx, uint8_t user_lid, uint16_t dummy, uint16_t status)
{
    // notification or indication has been sent out
    AI_VOICE_TRACE(0, "%s conidx 0x%x", __func__, conidx);

    ai_function_handle(CALLBACK_DATA_SEND_DONE, NULL, 0, AI_SPEC_MMA, SET_BLE_FLAG(conidx));
}

__STATIC void mma_gatt_cb_att_read_get(uint8_t conidx, uint8_t user_lid, uint16_t token, uint16_t hdl, uint16_t offset,
                             uint16_t max_length)
{
    AI_VOICE_TRACE(0, "%s conidx 0x%x", __func__, conidx);
}

__STATIC void mma_gatt_cb_att_event_get(uint8_t conidx, uint8_t user_lid, uint16_t token, uint16_t dummy, uint16_t hdl,
                              uint16_t max_length)
{
    AI_VOICE_TRACE(0, "%s conidx 0x%x", __func__, conidx);
}

__STATIC void mma_gatt_cb_att_info_get(uint8_t conidx, uint8_t user_lid, uint16_t token, uint16_t hdl)
{
    AI_VOICE_TRACE(0, "%s conidx 0x%x", __func__, conidx);
}

__STATIC void mma_gatt_cb_att_set(uint8_t conidx, uint8_t user_lid, uint16_t token, uint16_t hdl,
                                          uint16_t offset, co_buf_t* p_buf)
{
    AI_VOICE_TRACE(0, "%s conidx 0x%x", __func__, conidx);
/*
*/
    // Get the address of the environment
    PRF_ENV_T(ai) *mma_env = PRF_ENV_GET(MMA, ai);

    AI_VOICE_TRACE(4, "%s buds_env 0x%x write handle 0x%x shdl 0x%x conidx 0x%x", 
        __func__, (uint32_t)mma_env, hdl, mma_env->shdl, conidx);

    uint8_t* pData = co_buf_data(p_buf);
    uint16_t dataLen = p_buf->data_len;

    AI_VOICE_DUMP8("%02x ", pData, dataLen);

    if (mma_env == NULL || (hdl != (mma_env->shdl + MMA_IDX_NTF_CFG) && hdl != (mma_env->shdl + MMA_IDX_WRITE_VAL)))
    {
        // Inform GATT about handling
        gatt_srv_att_val_set_cfm(conidx, user_lid, token, PRF_APP_ERROR);
        return;
    }
    else
    {
        // Inform GATT about handling
        gatt_srv_att_val_set_cfm(conidx, user_lid, token, GAP_ERR_NO_ERROR);
        // TX ccc
        if (hdl == (mma_env->shdl + MMA_IDX_NTF_CFG))
        {
            uint16_t value = 0x0000;

            //Extract value before check
            memcpy(&value, pData, sizeof(uint16_t));
            AI_VOICE_TRACE(0, "MMA_IDX_NTF_CFG 0x%x value 0x%x", MMA_IDX_NTF_CFG, value);

            if (value <= (PRF_CLI_START_IND|PRF_CLI_START_NTF))
            {
                if(value == 0)
                {
                    app_ai_disconnected_evt_handler(conidx);
                }
                else
                {
                    if(app_ai_get_connected_num() == AI_CONNECT_NUM_MAX)
                    {
                        AI_VOICE_TRACE(1,"%s, Already connected max num ai !!!", __func__);
                    }
                    else
                    {
                        mma_env->ntfIndEnableFlag[conidx] = value;
                        uint8_t connect_index = app_ai_get_connect_index_from_ai_spec(AI_SPEC_MMA);
                        AI_VOICE_TRACE(1,"%s, Already connected ? idx:%d", __func__, connect_index);
                        if(connect_index == AI_CONNECT_INVALID)
                        {
                            connect_index = app_ai_set_ble_connect_info(AI_TRANSPORT_BLE, AI_SPEC_MMA, conidx);
                        }

                        if (!app_ai_ble_is_connected(connect_index) || (conidx == app_ai_env[connect_index].connectionIndex))
                        {
                            if (BLE_INVALID_CONNECTION_INDEX == app_ai_env[connect_index].connectionIndex)
                            {
                                app_ai_connected_evt_handler(conidx, connect_index);
                                if (app_ai_env[connect_index].mtu[conidx] > 0)
                                {
                                    ai_function_handle(CALLBACK_UPDATE_MTU, NULL, app_ai_env[connect_index].mtu[conidx], AI_SPEC_MMA, SET_BLE_FLAG(conidx));
                                }
                            }
                            ai_function_handle(CALLBACK_AI_CONNECT, NULL, AI_TRANSPORT_BLE, AI_SPEC_MMA, SET_BLE_FLAG(conidx));
                        }
                    }
                }
            }
        }
        // RX data
        else if (hdl == (mma_env->shdl + MMA_IDX_WRITE_VAL))
        {
            AI_VOICE_TRACE(0, "MMA_IDX_WRITE_VAL 0x%x dataLen %d", MMA_IDX_WRITE_VAL, dataLen);
            AI_VOICE_DUMP8("0x%x ", pData, dataLen);
            // handle received data
            ai_function_handle(CALLBACK_CMD_RECEIVE, pData, dataLen, AI_SPEC_MMA, SET_BLE_FLAG(conidx));
        }
        else
        {
        }
    }
}

/// Set of callbacks functions for communication with GATT as a GATT User Server
__STATIC const gatt_srv_cb_t mma_gatt_srv_cb = {
    .cb_event_sent      = mma_gatt_cb_event_sent,
    .cb_att_read_get    = mma_gatt_cb_att_read_get,
    .cb_att_event_get   = mma_gatt_cb_att_event_get,
    .cb_att_info_get    = mma_gatt_cb_att_info_get,
    .cb_att_val_set     = mma_gatt_cb_att_set,
};

/**
 ****************************************************************************************
 * @brief Initialization of the SMARTVOICE module.
 * This function performs all the initializations of the Profile module.
 *  - Creation of database (if it's a service)
 *  - Allocation of profile required memory
 *  - Initialization of task descriptor to register application
 *      - Task State array
 *      - Number of tasks
 *      - Default task handler
 *
 * @param[out]    env        Collector or Service allocated environment data.
 * @param[in|out] start_hdl  Service start handle (0 - dynamically allocated), only applies for services.
 * @param[in]     app_task   Application task number.
 * @param[in]     sec_lvl    Security level (AUTH, EKS and MI field of @see enum attm_value_perm_mask)
 * @param[in]     param      Configuration parameters of profile collector or service (32 bits aligned)
 *
 * @return status code to know if profile initialization succeed or not.
 ****************************************************************************************
 */
static uint16_t mma_init(prf_data_t* env, uint16_t* start_hdl, 
        uint8_t sec_lvl, uint8_t user_prio, const void* params, const void* p_cb)
{
    uint16_t status = GAP_ERR_NO_ERROR;

    AI_VOICE_TRACE(0, "mma_init returns %d start handle is %d sec_lvl 0x%x", status, *start_hdl, sec_lvl);

    // Allocate BUDS required environment variable
    PRF_ENV_T(ai)* mma_env =
            (PRF_ENV_T(ai)* ) ke_malloc(sizeof(PRF_ENV_T(ai)), KE_MEM_ENV);

    memset((uint8_t *)mma_env, 0, sizeof(PRF_ENV_T(ai)));
    // Initialize BUDS environment
    env->p_env = (prf_hdr_t*) mma_env;

    // Register as GATT User Client
    status = gatt_user_srv_register(PREFERRED_BLE_MTU, user_prio, &mma_gatt_srv_cb,
                                    &(mma_env->srv_user_lid));

    AI_VOICE_TRACE(2, "%s user_lid:%d", __func__, mma_env->srv_user_lid);

    //-------------------- allocate memory required for the profile  ---------------------
    if (GAP_ERR_NO_ERROR == status)
    {
        mma_env->shdl     = *start_hdl;
        status = gatt_db_svc16_add(mma_env->srv_user_lid, SVC_SEC_LVL(NOT_ENC) | SVC_UUID(16), MMA_GATT_UUID_SERVICE,
                                   MMA_IDX_NB, NULL, mma_att_db, MMA_IDX_NB,
                                   &mma_env->shdl);

       AI_VOICE_TRACE(1, "%s status %d nb_att %d shdl %d", __func__, status, MMA_IDX_NB, mma_env->shdl);
    }

    return (status);
}

/**
 ****************************************************************************************
 * @brief Destruction of the SMARTVOICE module - due to a reset for instance.
 * This function clean-up allocated memory (attribute database is destroyed by another
 * procedure)
 *
 * @param[in|out]    env        Collector or Service allocated environment data.
 ****************************************************************************************
 */
static uint16_t mma_destroy(prf_data_t* p_env, uint8_t reason)
{
    PRF_ENV_T(ai)* mma_env = (PRF_ENV_T(ai)*) p_env->p_env;

    AI_VOICE_TRACE(0, "%s reason 0x%x", __func__, reason);
    // free profile environment variables
    p_env->p_env = NULL;
    ke_free(mma_env);

    return GAP_ERR_NO_ERROR;
}

/**
 ****************************************************************************************
 * @brief Handles Connection creation
 *
 * @param[in|out]    env        Collector or Service allocated environment data.
 * @param[in]        conidx     Connection index
 ****************************************************************************************
 */
static void mma_create(prf_data_t* env, uint8_t conidx, bool is_le)
{
    AI_VOICE_TRACE(3,"%s env %p conidx %d", __func__, env, conidx);
}

/**
 ****************************************************************************************
 * @brief Handles Disconnection
 *
 * @param[in|out]    env        Collector or Service allocated environment data.
 * @param[in]        conidx     Connection index
 * @param[in]        reason     Detach reason
 ****************************************************************************************
 */
static void mma_cleanup(prf_data_t* env, uint8_t conidx, uint16_t reason)
{
    AI_VOICE_TRACE(4,"%s env %p, conidx %d reason %d", __func__, env, conidx, reason);
    /* Nothing to do */
}

/**
 ****************************************************************************************
 * @brief Indicates update of connection parameters
 *
 * @param[in|out]    env          Collector or Service allocated environment data.
 * @param[in]        conidx       Connection index
 * @param[in]        p_con_param  Pointer to new connection parameters information
 ****************************************************************************************
 */
static void mma_upd(prf_data_t* p_env, uint8_t conidx, const gap_le_con_param_t* p_con_param)
{
    AI_VOICE_TRACE(0, "%s", __func__);
}

/*
 * GLOBAL VARIABLE DEFINITIONS
 ****************************************************************************************
 */

/// MMA Task interface required by profile manager
const ai_ble_prf_task_cbs_t mma_itf =
{
    mma_init,
    mma_destroy,
    mma_create,
    mma_cleanup,
    mma_upd,
};

AI_GATT_SERVER_TO_ADD(AI_SPEC_MMA, &mma_itf);

/*
 * LOCAL FUNCTIONS DEFINITIONS
 ****************************************************************************************
 */
const struct prf_task_cbs* mma_prf_itf_get(void)
{
    AI_GATT_SERVER_INSTANCE_T *pInstance = NULL;

    pInstance = ai_gatt_server_get_entry_pointer_from_ai_code(AI_SPEC_MMA);

    AI_VOICE_TRACE(1, "%s", __func__);

    if(pInstance)
    {
        return pInstance->ai_itf;
    }
    else
    {
        return NULL;
    }
}

 
void app_ai_ble_add_mma(void)
{
#ifdef __AI_VOICE_BLE_ENABLE__
    AI_VOICE_TRACE(0, "%s %d", __func__, TASK_ID_MMA);

    struct gapm_profile_task_add_cmd *req = KE_MSG_ALLOC_DYN(GAPM_PROFILE_TASK_ADD_CMD,
                                                             TASK_GAPM,
                                                             TASK_APP,
                                                             gapm_profile_task_add_cmd,
                                                             0);

    // Fill message
    req->operation = GAPM_PROFILE_TASK_ADD;
    req->sec_lvl = SVC_SEC_LVL(NOT_ENC); //!< todo: Add UUID type flag
    req->user_prio = 0;
    req->start_hdl = 0;
    req->prf_api_id = TASK_ID_MMA;
    // Send the message
    ke_msg_send(req);

#endif // __AI_VOICE_BLE_ENABLE__
}


static bool mma_send_ind_ntf_generic(bool isNotification, uint8_t conidx, const uint8_t* ptrData, uint32_t length)
{
    enum gatt_evt_type evtType = isNotification?GATT_NOTIFY:GATT_INDICATE;

    PRF_ENV_T(ai) *mma_env = PRF_ENV_GET(MMA, ai);

    AI_VOICE_TRACE(1, "ntfIndEnableFlag %d, %d", mma_env->ntfIndEnableFlag[conidx],
        1 << (uint8_t)evtType);

    if ((mma_env->ntfIndEnableFlag[conidx]) & (1 << (uint8_t)evtType))
    {
        co_buf_t* p_buf = NULL;
        prf_buf_alloc(&p_buf, length);

        uint8_t* p_data = co_buf_data(p_buf);
        if(p_data == NULL)
        {
            AI_VOICE_TRACE(1, "%s no mem!!!", __func__);
            return false;
        }
        memcpy(p_data, ptrData, length);

        // Dummy parameter provided to GATT
        uint16_t dummy = 0;

        // Inform the GATT that notification must be sent
        uint16_t ret = gatt_srv_event_send(conidx, mma_env->srv_user_lid, dummy, evtType,
                            mma_env->shdl + MMA_IDX_NTF_VAL, p_buf);

        // Release the buffer
        co_buf_release(p_buf);

        return (GAP_ERR_NO_ERROR == ret);
    }
    else
    {
        return false;
    }
}

bool app_mma_send_via_notification(uint8_t* ptrData, uint32_t length, uint8_t ai_index, uint8_t conidx)
{
    AI_VOICE_TRACE(2,"%s len %d", __func__, length);
    uint8_t connect_index = app_ai_get_connect_index_from_ble_conidx(conidx, AI_SPEC_MMA);
    bool ret = mma_send_ind_ntf_generic(true, app_ai_env[connect_index].connectionIndex, ptrData, length);
    return ret;
}

void app_mma_send_via_indication(uint8_t* ptrData, uint32_t length, uint8_t ai_index, uint8_t conidx)
{
    uint8_t connect_index = app_ai_get_connect_index_from_ble_conidx(conidx, AI_SPEC_MMA);
    bool ret = mma_send_ind_ntf_generic(false, app_ai_env[connect_index].connectionIndex, ptrData, length);
    AI_VOICE_TRACE(3,"%s len= %d ret:%d", __func__, length, ret);
}

#endif //__AI_VOICE_BLE_ENABLE__

