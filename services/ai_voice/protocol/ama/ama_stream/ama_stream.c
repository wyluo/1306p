#include <stdio.h>
#include "cmsis.h"
#include "cmsis_os.h"
#include "string.h"
#include "hal_trace.h"
#include "nvrecord_bt.h"
#include "accessories.pb.h"
#include "protobuf-c_0_4_6.h"
#include <time.h>
#include "app_ama_handle.h"
#include "ama_stream.h"
#include "app_ai_voice.h"
#include "ai_transport.h"
#include "ai_manager.h"
#include "ai_thread.h"
#include "ai_spp.h"
#include "app_ai_ble.h"
#include "app_ai_tws.h"
#include "app_ai_if_thirdparty.h"
#include "voice_compression.h"
#include "pb_decode_0_4_6.h"
#include "pb_encode_0_4_6.h"

extern void app_bt_suspend_current_a2dp_streaming(void);

#ifdef MAI_TYPE_REBOOT_WITHOUT_OEM_APP
#define AMA_INDICATION_RSP_TIMEOUT (3000)
extern osTimerId ama_ind_rsp_timeout_timer;
#endif

uint8_t alexa_service_avaliable_state = 0;
#define GET_ALEXA_STATE_TIMEOUT_VALUE   (1500)
static void get_alexa_service_state_timeout_handler(void const *n);
osTimerDef (GET_ALEXA_SERVICE_STATE_TIMEOUT_TIMER, get_alexa_service_state_timeout_handler);
osTimerId   get_alexa_service_state_timer = NULL;
static void get_alexa_service_state_timeout_handler(void const *n)
{
    AI_VOICE_TRACE(1, "%s", __func__);
    alexa_service_avaliable_state = 0;
#if 0
    AI_connect_info *ai_info = app_ai_get_connect_info(ai_manager_get_foreground_ai_conidx());
    if(NULL != ai_info) {
        app_ai_disconnect_ble(ai_info->conidx);
    }
#endif
}

bool get_alexa_service_enable_state()
{
    AI_VOICE_TRACE(2, "%s status:%d", __func__, alexa_service_avaliable_state);
    return alexa_service_avaliable_state;
}

void set_alexa_service_enable_state(bool enable)
{
    alexa_service_avaliable_state = enable;
    AI_VOICE_TRACE(2, "%s status:%d", __func__, alexa_service_avaliable_state);
}

ProtobufCAllocator ama_stack;

typedef struct ama_stack_buffer {
    uint16_t poolSize;
    uint8_t *pool;
} ama_stack_buffer_t;

void * ama_stack_alloc(void *allocator_data, size_t size) {
#if 0
    ama_stack_buffer_t * stack_buffer = (ama_stack_buffer_t *)allocator_data;
    ASSERT(stack_buffer->poolSize >= size,"AMA MEMORY ALLOC ERROR!!");
    return stack_buffer->pool;
#endif
    ama_stack_buffer_t * stack_buffer = (ama_stack_buffer_t *)allocator_data;
    AI_VOICE_TRACE(2,"buffer poolsize :%d , alloc size : %d", stack_buffer->poolSize, size);
    assert(stack_buffer->poolSize >= size);
    stack_buffer->poolSize -= size;
    uint8_t * ptr = stack_buffer->pool;
    stack_buffer->pool += size;
    return ptr;

}

void  ama_stack_free(void *allocator_data, void *pointer) {
    //ama_stack_buffer_t * stack_buffer = (ama_stack_buffer_t *)allocator_data;
    AI_VOICE_TRACE(3,"%s allocator_data %p %p", __func__, allocator_data, pointer);
    //AI_VOICE_TRACE(4,"%s len %d buf %p %p", __func__, stack_buffer->poolSize, stack_buffer->pool, pointer);
    //nothing to do
}

void  ama_stack_allocator_init(){
    ama_stack.alloc = ama_stack_alloc;
    ama_stack.free = ama_stack_free;
    ama_stack.allocator_data = NULL;
}

#define AMA_STACK_ALLOC_INIT_POOL(a,b)   \
    memset(a, 0, b); \
    ama_stack_buffer_t  *allocator_data = (ama_stack_buffer_t  *)(a); \
    allocator_data->poolSize = ((b)-sizeof(ama_stack_buffer_t));  \
    allocator_data->pool = (((uint8_t *)(a))+ sizeof(ama_stack_buffer_t)); \
    ama_stack.alloc = ama_stack_alloc; \
    ama_stack.free = ama_stack_free;\
    ama_stack.allocator_data  = allocator_data;

#define CASE_S(s) case s:return "["#s"]";
#define CASE_D()  default:return "[INVALID]";
const char *ama_payload_case2str(pb_size_t payload_case)
{
    switch(payload_case) {
        CASE_S(ControlEnvelope_command_tag)
        CASE_S(ControlEnvelope_response_tag)
        CASE_S(ControlEnvelope_provide_speech_tag)
        CASE_S(ControlEnvelope_start_speech_tag)
        CASE_S(ControlEnvelope_stop_speech_tag )
        CASE_S(ControlEnvelope_endpoint_speech_tag)
        CASE_S(ControlEnvelope_notify_speech_state_tag)
        CASE_S(ControlEnvelope_get_device_information_tag)
        CASE_S(ControlEnvelope_get_device_configuration_tag)
        CASE_S(ControlEnvelope_override_assistant_tag)
        CASE_S(ControlEnvelope_start_setup_tag)
        CASE_S(ControlEnvelope_complete_setup_tag)
        CASE_S(ControlEnvelope_notify_device_configuration_tag)
        CASE_S(ControlEnvelope_update_device_information_tag)
        CASE_S(ControlEnvelope_notify_device_information_tag)
        CASE_S(ControlEnvelope_get_device_features_tag)
        CASE_S(ControlEnvelope_upgrade_transport_tag)
        CASE_S(ControlEnvelope_switch_transport_tag)
        CASE_S(ControlEnvelope_forward_at_command_tag)
        CASE_S(ControlEnvelope_incoming_call_tag)
        CASE_S(ControlEnvelope_synchronize_settings_tag)
        CASE_S(ControlEnvelope_reset_connection_tag)
        CASE_S(ControlEnvelope_keep_alive_tag)
        CASE_S(ControlEnvelope_remove_device_tag)
        CASE_S(ControlEnvelope_get_locales_tag)
        CASE_S(ControlEnvelope_set_locale_tag)
        CASE_S(ControlEnvelope_launch_app_tag)
        CASE_S(ControlEnvelope_issue_media_control_tag)
        CASE_S(ControlEnvelope_get_state_tag)
        CASE_S(ControlEnvelope_set_state_tag)
        CASE_S(ControlEnvelope_synchronize_state_tag)
        CASE_S(ControlEnvelope_get_central_information_tag)
        CASE_D()
        break;
    }
}

const char *ama_command2str(Command command)
{
    switch(command) {
        CASE_S(Command_NONE)
        CASE_S(Command_RESET_CONNECTION)
        CASE_S(Command_SYNCHRONIZE_SETTINGS)
        CASE_S(Command_KEEP_ALIVE)
        CASE_S(Command_REMOVE_DEVICE)
        CASE_S(Command_GET_LOCALES)
        CASE_S(Command_SET_LOCALE)
        CASE_S(Command_LAUNCH_APP)
        CASE_S(Command_UPGRADE_TRANSPORT)
        CASE_S(Command_SWITCH_TRANSPORT)
        CASE_S(Command_START_SPEECH)
        CASE_S(Command_PROVIDE_SPEECH)
        CASE_S(Command_STOP_SPEECH)
        CASE_S(Command_ENDPOINT_SPEECH)
        CASE_S(Command_NOTIFY_SPEECH_STATE)
        CASE_S(Command_FORWARD_AT_COMMAND)
        CASE_S(Command_INCOMING_CALL)
        CASE_S(Command_GET_CENTRAL_INFORMATION)
        CASE_S(Command_GET_DEVICE_INFORMATION)
        CASE_S(Command_GET_DEVICE_CONFIGURATION)
        CASE_S(Command_OVERRIDE_ASSISTANT)
        CASE_S(Command_START_SETUP)
        CASE_S(Command_COMPLETE_SETUP)
        CASE_S(Command_NOTIFY_DEVICE_CONFIGURATION)
        CASE_S(Command_UPDATE_DEVICE_INFORMATION)
        CASE_S(Command_NOTIFY_DEVICE_INFORMATION)
        CASE_S(Command_ISSUE_MEDIA_CONTROL)
        CASE_S(Command_GET_STATE)
        CASE_S(Command_SET_STATE)
        CASE_S(Command_SYNCHRONIZE_STATE)
        CASE_S(Command_GET_DEVICE_FEATURES)
        CASE_D()
        break;
    }
}

const char *ama_streamID2str(STREAM_ID_E stream_id)
{
    switch(stream_id) {
        CASE_S(AMA_CONTROL_STREAM_ID)
        CASE_S(AMA_VOICE_STREAM_ID)
        CASE_D()
    }
}

bool ama_stream_header_parse(uint8_t *buffer, ama_stream_header_t *header)
{
    *(uint16_t *)header = ((uint16_t)buffer[0]<<8) | (uint16_t)buffer[1];

    header->length = buffer[2];
    if(header->use16BitLength == 1)
    {
        header->length = (header->length << 8) | buffer[3];
    }

    if(header->streamId != AMA_CONTROL_STREAM_ID && header->streamId != AMA_VOICE_STREAM_ID)
    {
        AI_VOICE_TRACE(2,"%s stream ID is error %d", __func__, header->streamId);
        return false;
    }

    //AI_VOICE_TRACE(6,"version=%d stream_id=%d%s flags=%d payload_length_flag=%d length=%d",
                //header->version,
                //header->streamId,
                //ama_streamID2str((STREAM_ID_E)header->streamId),
                //header->flags,
                //header->use16BitLength,
                //header->length);
    return true;
}


#define AMA_RESTART_TIMEOUT_INTERVEL 5000

static void ama_restart_mic_timeout_timer_cb(void const *n);
osTimerDef (AMA_STATE_MONITOR_TIMEOUT, ama_restart_mic_timeout_timer_cb);
osTimerId    ama_restart_timeout_timer_id = NULL;

SpeechState ama_gloable_state;

static void ama_restart_mic_timeout_timer_cb(void const *n)
{
    AI_VOICE_TRACE(0,"TIME OUT====================================================================================>");
    if(ama_gloable_state != SpeechState_IDLE){
        AI_VOICE_TRACE(0,"timeout restart ama stream!!!!");
        app_ai_voice_upstream_control(true, AIV_USER_AMA, 0);
    }
}


volatile unsigned int ama_each_stream_len;
extern void a2dp_handleKey(uint8_t a2dp_key);

uint32_t app_ama_audio_stream_handle(void *param1, uint32_t param2, uint8_t param3)
{
    uint8_t audio_stream_buf[BT_SPP_MAX_TX_MTU];
    uint8_t *audio_stream_buf_p = NULL;
    uint8_t count = 0;
    uint32_t send_len = 0;
    ama_stream_header_t audio_header = AMA_AUDIO_STREAM_HEADER__INIT;
    size_t offset=0;
    size_t frame_len = ama_each_stream_len-3;
    size_t size = 0;

    AI_VOICE_TRACE(3,"%s len %d mtu %d", __func__, param2, app_ai_get_mtu(AI_SPEC_AMA));

    if (NULL == param1)
    {
        AI_VOICE_TRACE(1,"%s the buff is NULL", __func__);
        return false;
    }

    for (count=0; count<(param2/frame_len); count++)
    {
        audio_stream_buf_p = &audio_stream_buf[send_len];
        size = frame_len;
        audio_stream_buf_p[0] = ((uint8_t *)&audio_header)[1];
        audio_stream_buf_p[1] = ((uint8_t *)&audio_header)[0];

        if (size < 256)
        {
            audio_stream_buf_p[2] = (uint8_t)frame_len;
            memcpy(audio_stream_buf_p+3, param1+offset, frame_len);
            size += 3;
        }
        else
        {
            ((ama_stream_header_t *)audio_stream_buf_p)->use16BitLength = 1;
            audio_stream_buf_p[2] = (uint8_t)((frame_len&0xff00)>>8);
            audio_stream_buf_p[3] = (uint8_t)frame_len;
            memcpy(audio_stream_buf_p+4, param1+offset, frame_len);
            size += 4;
        }

        offset+=frame_len;
        send_len += size;
    }

    memcpy(param1, audio_stream_buf, send_len);
    return send_len;
}

typedef struct
{
    uint16_t protocolId;
    uint8_t majorversion;
    uint8_t minorversion;
    uint16_t transport_packet_size;
    uint16_t max_trans_data_size;
    uint8_t reserve[12];
} TRANSPORT_VER_EXCHANGE_INFO_T;

void ama_control_send_transport_ver_exchange(uint8_t dest_id)
{
    AI_VOICE_TRACE(1,"%s", __func__);

    uint8_t send_buf[22] = {0};
    uint16_t *output_size_p = NULL;
    uint8_t *output_buf_p = NULL;

    output_size_p = (uint16_t *)send_buf;
    output_buf_p = &send_buf[AI_CMD_CODE_SIZE];

    output_buf_p[0]=0xFE;
    output_buf_p[1]=0X03;
    output_buf_p[2]=0X01;
    output_buf_p[3]=0X04;

    *output_size_p = 20;
    ai_transport_cmd_put(send_buf, (20+AI_CMD_CODE_SIZE));
    ai_mailbox_put(SIGN_AI_TRANSPORT, 20, AI_SPEC_AMA, dest_id);
}

static bool ama_control_stream_send(const ControlEnvelope *message, uint8_t dest_id)
{
    uint8_t status = 0;
    uint8_t headerLen = 0;
    uint8_t out_put_buf[128];
    uint16_t *output_size_p = NULL;
    uint8_t *output_buf_p = NULL;
    uint32_t totalLen = 0;
    uint32_t size = 0;
    ama_stream_header_t cmd_header = AMA_CTRL_STREAM_HEADER__INIT;

    if(!pb_get_encoded_size_0_4_6(&size, ControlEnvelope_fields, message))
    {
        AI_VOICE_TRACE(1, "%s get encode size error!", __func__);
        return false;
    }

    output_size_p = (uint16_t *)out_put_buf;  //first two byte represent the cmd length
    output_buf_p = &out_put_buf[AI_CMD_CODE_SIZE];
    output_buf_p[0] = ((uint8_t *)&cmd_header)[1];
    output_buf_p[1] = ((uint8_t *)&cmd_header)[0];

    if(size < 256)
    {
        output_buf_p[2] = (uint8_t)size;
        headerLen = 3; 
    }
    else
    {
        ((ama_stream_header_t *)output_buf_p)->use16BitLength = 1;
        output_buf_p[2] = (uint8_t)((size&0xff00)>>8);
        output_buf_p[3] = (uint8_t)size;
        headerLen = 4;
    }
    pb_ostream_t stream = pb_ostream_from_buffer_0_4_6(output_buf_p + headerLen, 128 - headerLen - AI_CMD_CODE_SIZE);
    status = pb_encode_0_4_6(&stream, ControlEnvelope_fields, message);

    if (!status)
    {
        AI_VOICE_TRACE(1,"%s encode error!", __func__);
        return false;
    }
    totalLen = headerLen + stream.bytes_written;
    *output_size_p = totalLen;
    ai_transport_cmd_put(out_put_buf, (totalLen + AI_CMD_CODE_SIZE));
    ai_mailbox_put(SIGN_AI_TRANSPORT, totalLen, AI_SPEC_AMA, dest_id);

    return true;
}

uint32_t dialog_id = 0;

void dialog_id_set(uint32_t id)
{
    AI_VOICE_TRACE(1,"set dialog id to %d",id);
    dialog_id = id;
}

uint32_t dialog_id_get(void)
{
    AI_VOICE_TRACE(1,"get dialog id: %d",dialog_id);
    return dialog_id;
}

uint32_t start_dialog_id_get(void){
    static uint32_t start_dialog_id = 0;
    ++start_dialog_id;
    if(start_dialog_id>0x7fffffff)
        start_dialog_id= 0;
    AI_VOICE_TRACE(1,"start dialog id :%d ",start_dialog_id);
    return start_dialog_id;
}

void dialog_id_reset()
{
    //start_dialog_id=0;
}



int implement_ama_media_control(IssueMediaControl *media_control)
{
    AI_VOICE_TRACE(1,"implement_ama_media_control : %d ",media_control->control);
    switch(media_control->control){
        case MediaControl_PLAY:
            a2dp_handleKey(2);
            break;
        case MediaControl_PAUSE:
            //app_bt_suspend_current_a2dp_streaming();
            a2dp_handleKey(3);
            break;
        case MediaControl_NEXT:
            a2dp_handleKey(4);
            break;
        case MediaControl_PREVIOUS:
            a2dp_handleKey(5);
            break;
        default:
            break;
    }
    return 0;
}

DeviceBattery_Status switchBatteryStatus(AI_BATTERY_STATUS_T aiBattery)
{
    DeviceBattery_Status status;
    switch (aiBattery)
    {
        case AI_BATTERY_CHARGING:
            status = DeviceBattery_Status_CHARGING;
            break;

        case AI_BATTERY_DISCHARGING:
            status = DeviceBattery_Status_DISCHARGING;
            break;

        case AI_BATTERY_FULL:
            status = DeviceBattery_Status_FULL;
            break;

        case AI_BATTERY_UNKNOWN:
        default:
            status = DeviceBattery_Status_UNKNOWN;
            break;
    }
    return status;
}

extern uint8_t is_a2dp_mode(void);

extern osTimerId app_ama_speech_state_timeout_timer_id;
static void ama_cmd_handler(ControlEnvelope* msg, uint8_t* parameter, uint8_t dest_id)
{
    char dev_bt_addr[6];
    bool isToResponse = true;
    uint8_t index = 0;

    pb_size_t payloadCase = msg->which_payload;
    Command command = msg->command;

    ControlEnvelope controlMessage = ControlEnvelope_init_default;
    Response *responseMessage = &(controlMessage.payload.response);

    AI_VOICE_TRACE(2,"----->payload case %d%s",payloadCase, ama_payload_case2str(payloadCase));
    AI_VOICE_TRACE(2,"----->command %d%s", msg->command, ama_command2str(msg->command));

#if defined(BT_SVC_MODULE_IBRT_ENABLED) && !defined(FREEMAN_ENABLED_STERO)
    if (app_ai_is_in_tws_mode(0))
    {
        if (app_ai_tws_link_connected() && (app_ai_tws_get_local_role() != APP_AI_TWS_MASTER))
        {
            AI_VOICE_TRACE(2,"%s role %d isn't MASTER", __func__, app_ai_tws_get_local_role());

            if(command == Command_ENDPOINT_SPEECH)
            {
                AI_VOICE_TRACE(0, "tws slave resume a2dp right now.");
                app_ai_voice_resume_blocked_a2dp();
            }
            return;
        }
    }
#endif

    if (payloadCase == ControlEnvelope_response_tag){
        AI_VOICE_TRACE(1,"rsp err code %d",msg->payload.response.error_code);
        isToResponse = false;
        switch (command)
        {
            case Command_START_SPEECH:
            {
                AI_VOICE_TRACE(2,"Command_START_SPEECH dialog: %d error_code %d",
                    msg->payload.response.payload.dialog.id, msg->payload.response.error_code);
                dialog_id_set(msg->payload.response.payload.dialog.id);
                if(msg->payload.response.error_code == ErrorCode_SUCCESS) {
                    ai_audio_stream_allowed_to_send_set(true, AI_SPEC_AMA);
                    AI_VOICE_TRACE(0,"COMMAND__START_SPEECH success");
                } else {
                    if(app_ai_is_use_thirdparty(AI_SPEC_AMA))
                    {
                        app_ai_voice_upstream_control(false, AIV_USER_AMA, 0);
                    }
                    else
                    {
                        app_ai_voice_stream_control(false, AIV_USER_AMA);
                    }
                    AI_VOICE_TRACE(0,"XXXXXXX---COMMAND__START_SPEECH----xxxxxxFAIL");
                }
                break;
            }

            case Command_STOP_SPEECH:
            {
                AI_VOICE_TRACE(0,"Command_STOP_SPEECH ---response");
                break;
            }

            case Command_INCOMING_CALL:
            {
                AI_VOICE_TRACE(0,"Command_INCOMING_CALL ---response");
                break;
            }

            case Command_SYNCHRONIZE_STATE:
            {
                AI_VOICE_TRACE(0,"Command_SYNCHRONIZE_STATE ---response");
                break;
            }

            case Command_ENDPOINT_SPEECH:
            {
                AI_VOICE_TRACE(0,"Command_ENDPOINT_SPEECH ---response");
                break;
            }
            case Command_GET_CENTRAL_INFORMATION:
            {
                AI_VOICE_TRACE(0,"Command_GET_CENTRAL_INFORMATION ---response");
                break;
            }
            case Command_RESET_CONNECTION:
            {
                AI_VOICE_TRACE(0,"Command_RESET_CONNECTION ---response");
                break;
            }
            case Command_KEEP_ALIVE:
            {
                AI_VOICE_TRACE(0,"Command_KEEP_ALIVE ---response");
                break;
            }
            case Command_NOTIFY_DEVICE_CONFIGURATION:
            {
                AI_VOICE_TRACE(0,"Command_NOTIFY_DEVICE_CONFIGURATION ---response");

                if (app_ai_is_in_multi_ai_mode())
                {
#ifdef MAI_TYPE_REBOOT_WITHOUT_OEM_APP
                    if (AI_SPEC_AMA & ai_manager_get_spec_update_flag())
                    {
                        osTimerStop(ama_ind_rsp_timeout_timer);
                        ai_manager_spec_update_start_reboot();
                    }
#endif
                }
                break;
            }
            case Command_GET_STATE:
            {
                AI_VOICE_TRACE(0, "Command_GET_STATE ---response");
                if (msg->payload.response.payload.state.feature == 0x0203)
                {
                    if (get_alexa_service_state_timer)
                    {
                        osTimerStop(get_alexa_service_state_timer);
                    }

                    if (msg->payload.response.payload.state.value.integer == 2)
                    {
                        set_alexa_service_enable_state(0);
                    }
                    else
                    {
                        set_alexa_service_enable_state(1);
                    }
                }
                break;
            }
            default:
                break;
        }
    }else{

        switch (command)
        {
            case Command_GET_DEVICE_INFORMATION:
            {
                uint8_t name_len = strlen((char *)nvrec_dev_get_bt_name());
                uint8_t nameMax_len = (name_len >= AMA_INFO_CHAR_MAX_LEN) ? (AMA_INFO_CHAR_MAX_LEN - 1) : name_len;
                uint8_t wakeup_type = app_ai_get_wake_up_type(AI_SPEC_AMA);
                AI_BATTERY_INFO_T ama_battery;

                controlMessage.command =  command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_device_information_tag;

                memcpy(responseMessage->payload.device_information.serial_number, AMA_SERIAL_NUM, strlen(AMA_SERIAL_NUM));
                responseMessage->payload.device_information.serial_number[AMA_INFO_CHAR_MAX_LEN-1] = '\0';                

                memcpy(responseMessage->payload.device_information.name, (uint8_t *)nvrec_dev_get_bt_name(), nameMax_len);
                responseMessage->payload.device_information.name[nameMax_len] = '\0';

                responseMessage->payload.device_information.supported_transports_count = 2;
                responseMessage->payload.device_information.supported_transports[0] = Transport_BLUETOOTH_RFCOMM;
                responseMessage->payload.device_information.supported_transports[1] = Transport_BLUETOOTH_LOW_ENERGY;

                memcpy(responseMessage->payload.device_information.device_type, AMA_DEVICE_TYPE, strlen(AMA_DEVICE_TYPE));
                responseMessage->payload.device_information.device_type[strlen(AMA_DEVICE_TYPE)] = '\0';

                responseMessage->payload.device_information.has_battery = true;
                ai_manager_get_battery_info(&ama_battery);
                responseMessage->payload.device_information.battery.status = switchBatteryStatus(ama_battery.status);
                responseMessage->payload.device_information.battery.scale = ama_battery.scale;
                responseMessage->payload.device_information.battery.level = ama_battery.level;

                responseMessage->payload.device_information.has_status = true;
                responseMessage->payload.device_information.status.link = ConnectionStatus_CONNECTION_STATUS_CONNECTED;
                responseMessage->payload.device_information.status.nfmi = ConnectionStatus_CONNECTION_STATUS_DISCONNECTED;
                responseMessage->payload.device_information.status.presence = DevicePresence_DEVICE_PRESENCE_ACTIVE;

                responseMessage->payload.device_information.supported_speech_initiations_count  = 2;
                responseMessage->payload.device_information.supported_wakewords_count = 1;

                responseMessage->payload.device_information.supported_speech_initiations[0] = SpeechInitiationType_WAKEWORD;
                if (wakeup_type == AIV_WAKEUP_TRIGGER_PRESS_AND_HOLD) {
                    responseMessage->payload.device_information.supported_speech_initiations[1] = SpeechInitiationType_PRESS_AND_HOLD;
                } else if (wakeup_type == AIV_WAKEUP_TRIGGER_TAP) {
                    responseMessage->payload.device_information.supported_speech_initiations[1] = SpeechInitiationType_TAP;
                } else {
                    responseMessage->payload.device_information.supported_speech_initiations_count  = 1;
                }
                break;
            }

            case Command_GET_DEVICE_CONFIGURATION:
            {
                controlMessage.command =  msg->command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_device_configuration_tag;
                responseMessage->payload.device_configuration.needs_assistant_override = 0;
                responseMessage->payload.device_configuration.needs_setup = 0;

                if (app_ai_is_in_multi_ai_mode())
                {
                    if (ai_manager_get_ama_assistant_enable_status() == 0)
                    {
                        AI_VOICE_TRACE(0,"current ai status not in ama");
                        responseMessage->payload.device_configuration.needs_assistant_override = 1;
                        set_alexa_service_enable_state(0);
                    }
                    else
                    {
                        AI_VOICE_TRACE(0, "current ai status in ama");
                        set_alexa_service_enable_state(1);
                    }
                }
                else
                {
                    responseMessage->payload.device_configuration.needs_setup = 1;
                    set_alexa_service_enable_state(1);
                }
                break;
            }

            case Command_UPGRADE_TRANSPORT:
            {
                if (Transport_BLUETOOTH_RFCOMM == msg->payload.upgrade_transport.transport)
                {
                    uint8_t tem_buf[6];
                    nvrec_dev_get_btaddr(dev_bt_addr);
                    memcpy(tem_buf,dev_bt_addr,6);
                    for(index=0; index<6; index++){
                        dev_bt_addr[index]=tem_buf[5-index];
                    }
                    AI_VOICE_DUMP8("%02x ",dev_bt_addr,BT_ADDR_OUTPUT_PRINT_NUM);

                    controlMessage.command =command;
                    controlMessage.which_payload = ControlEnvelope_response_tag;

                    responseMessage->error_code = ErrorCode_SUCCESS;
                    responseMessage->which_payload = Response_error_code_tag;
                }
                break;
            }

            case Command_SWITCH_TRANSPORT:
            {
                controlMessage.command =command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }

            case Command_START_SETUP:
            {
                controlMessage.command =command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }

            case Command_COMPLETE_SETUP:
            {
                controlMessage.command =command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;

                if (app_ai_is_in_multi_ai_mode())
                {
                    if (ai_manager_get_ama_assistant_enable_status() == 0)
                    {
                        AI_VOICE_TRACE(0,"current ama assistant has been overided");
                        break;
                    }
                }
                ai_manager_set_current_spec(AI_SPEC_AMA);
                app_ai_setup_complete_handle(AI_SPEC_AMA);
                set_alexa_service_enable_state(1);
                break;
            }

            case Command_NOTIFY_SPEECH_STATE:
            {
                /*
                IDLE=0;
                LISTENING=1;
                PROCESSING=2;
                SPEAKING=3;
                */
                app_ai_set_speech_state((APP_AI_SPEECH_STATE_E)msg->payload.notify_speech_state.state, AI_SPEC_AMA);
                if(msg->payload.notify_speech_state.state &&
                    (app_ai_get_speech_type(AI_SPEC_AMA) != TYPE__PROVIDE_SPEECH && \
                    msg->payload.notify_speech_state.state != SpeechState_SPEAKING)) {
                    osTimerStop(app_ama_speech_state_timeout_timer_id);
                    osTimerStart(app_ama_speech_state_timeout_timer_id, APP_AMA_SPEECH_STATE_TIMEOUT_INTERVEL);
                } else {
                    osTimerStop(app_ama_speech_state_timeout_timer_id);
                }

                controlMessage.command =command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }

            case Command_KEEP_ALIVE:
            {
                controlMessage.command =command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }

            case Command_PROVIDE_SPEECH:
            {
                SpeechProvider *speech_provider = NULL;

                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->which_payload = Response_speech_provider_tag;
                speech_provider = &(responseMessage->payload.speech_provider);
                speech_provider->has_speech_settings = true;
                speech_provider->speech_settings.audio_profile = AudioProfile_NEAR_FIELD;

                if (0)
                {
                }
#ifdef VOC_ENCODE_OPUS
                if (app_ai_get_encode_type(AI_SPEC_AMA) == VOC_ENCODE_OPUS)
                {
                    if (app_ai_is_use_ai_32kbps_voice(AI_SPEC_AMA))
                    {
                        // 16KHZ : sample rate     32KBPS: opus encode bitrate
                        speech_provider->speech_settings.audio_format = AudioFormat_OPUS_16KHZ_32KBPS_CBR_0_20MS;
                    }
                    else
                    {
                        speech_provider->speech_settings.audio_format = AudioFormat_OPUS_16KHZ_16KBPS_CBR_0_20MS;
                    }
                }
#endif
#ifdef VOC_ENCODE_SBC
                else if (app_ai_get_encode_type(AI_SPEC_AMA) == VOC_ENCODE_SBC)
                {
                    speech_provider->speech_settings.audio_format = AudioFormat_MSBC;
                }
#endif
                else
                {
                    speech_provider->speech_settings.audio_format = AudioFormat_PCM_L16_16KHZ_MONO;
                }
                speech_provider->speech_settings.audio_source = AudioSource_STREAM;

                dialog_id_set(msg->payload.provide_speech.dialog.id);
                speech_provider->dialog.id = msg->payload.provide_speech.dialog.id;
                //fix the "set a reminder" reply is interrupted by a new conversation 
                {
                    static uint8_t delay_cnt = 0;
                    AI_VOICE_TRACE(1, "Wait for ama's reply to complete...");
                    while(is_a2dp_mode() && delay_cnt++ < 5){
                        osDelay(100);
                    }
                    AI_VOICE_TRACE(1, "Wait done..");
                    delay_cnt = 0;
                }

                if (app_ai_is_role_switching(AI_SPEC_AMA))
                {
                    responseMessage->error_code = ErrorCode_USER_CANCELLED;
                }
                else
                {
                    responseMessage->error_code = ErrorCode_SUCCESS;
                    app_ai_set_stream_opened(true, AI_SPEC_AMA);
                    ai_set_can_wake_up(false, AI_SPEC_AMA);
                    app_ai_set_speech_type(TYPE__PROVIDE_SPEECH, AI_SPEC_AMA);

                    app_ai_voice_upstream_control(true, AIV_USER_AMA, 0);//REOPEN MIC

                    app_ai_spp_deinit_tx_buf();
                    ai_audio_stream_allowed_to_send_set(true, AI_SPEC_AMA);
                    ai_mailbox_put(SIGN_AI_WAKEUP, 0, AI_SPEC_AMA, dest_id);
                }
                break;
            }

            /// conversation finish successfully
            case Command_ENDPOINT_SPEECH:
            {
                if(app_ai_is_use_thirdparty(AI_SPEC_AMA))
                {
                    app_ai_voice_upstream_control(false, AIV_USER_AMA, 0);
                }
                else
                {
                    app_ai_voice_stream_control(false, AIV_USER_AMA);
                }

                controlMessage.command =command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }

            /// conversation finish because of receive speech timeout
            case Command_STOP_SPEECH:
            {
                if(app_ai_is_use_thirdparty(AI_SPEC_AMA))
                {
                    app_ai_voice_upstream_control(false, AIV_USER_AMA, 0);
                }
                else
                {
                    app_ai_voice_stream_control(false, AIV_USER_AMA);
                }

                controlMessage.command =command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }

            case Command_OVERRIDE_ASSISTANT:
            {
                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;  

                ama_control_stream_send(&controlMessage, dest_id);

                //notify alexa app to revert back to ama again
                //if (app_ai_is_in_multi_ai_mode())
                {
                    if (msg->payload.override_assistant.error_code == ErrorCode_SUCCESS)
                    {
                        AI_VOICE_TRACE(0,"enable switch back to alexa");
                        set_alexa_service_enable_state(1);
                        ama_notify_device_configuration(0, dest_id);
                        ai_manager_set_current_spec(AI_SPEC_AMA);
                        app_ai_tws_sync_ai_manager_info();
 #ifdef __THIRDPARTY
                        if (app_ai_is_use_thirdparty(AI_SPEC_AMA))
                        {
                            app_ai_if_thirdparty_event_handle(THIRDPARTY_FUNC_KWS, THIRDPARTY_AI_CONNECT, AI_SPEC_AMA);
                        }
#endif
                    }
                    else
                    {
                        AI_VOICE_TRACE(0,"cancel switch back to alexa");
                    }
                }

                isToResponse = false;
                break;
            }

            case Command_SYNCHRONIZE_SETTINGS:
            {
                if (AI_SPEC_INIT == ai_manager_get_current_spec())
                {
                    //ai_manager_set_current_spec(AI_SPEC_AMA);
                }
                app_ai_set_role_switching(false, AI_SPEC_AMA);
                app_ai_setup_complete_handle(AI_SPEC_AMA);

                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }

            case Command_GET_STATE:
            {
                AI_DEVICE_ACTION_PARAM_T param;
                controlMessage.command =command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                AI_VOICE_TRACE(1, "Command_GET_STATE feature 0x%0x", msg->payload.get_state.feature);
                responseMessage->which_payload = Response_state_tag;

                param.event = msg->payload.get_state.feature;
                if(ai_manager_get_device_status(AI_SPEC_AMA, &param)) {
                    responseMessage->payload.state.feature = param.event;
                    if(param.value_type == AI_VALUE_BOOL) {
                        responseMessage->payload.state.which_value = State_boolean_tag;
                        responseMessage->payload.state.value.boolean = param.p.booler;
                    }else {
                        responseMessage->payload.state.which_value = State_integer_tag;
                        responseMessage->payload.state.value.boolean = param.p.inter;
                    }
                    responseMessage->error_code = ErrorCode_SUCCESS;
                }else {
                    responseMessage->error_code = ErrorCode_UNKNOWN;
                }
                break;
            }

            case Command_SET_STATE:
            {
                AI_VOICE_TRACE(1, "Command_SET_STATE state 0x%0x", msg->payload.set_state.state.feature);
                AI_DEVICE_ACTION_PARAM_T param;
                SetState *setstate = &(msg->payload.set_state);

                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                param.event = setstate->state.feature;
                if(setstate->state.which_value == State_boolean_tag){
                    param.value_type = AI_VALUE_BOOL;
                    param.p.booler = setstate->state.value.boolean;
                }else {
                    param.value_type = AI_VALUE_INT;
                    param.p.booler = setstate->state.value.integer;
                }

                if(ai_manager_set_device_status(AI_SPEC_AMA, &param)) {
                    responseMessage->error_code = ErrorCode_SUCCESS;
                }else {
                    responseMessage->error_code = ErrorCode_UNSUPPORTED;
                }
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }
            case Command_GET_DEVICE_FEATURES:
            {
                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_device_features_tag;
                responseMessage->payload.device_features.features = ama_features;
                break;
            }
            case Command_ISSUE_MEDIA_CONTROL:
            {
                AI_VOICE_TRACE(1, "Command_ISSUE_MEDIA_CONTROL control %d", msg->payload.issue_media_control.control);

                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;

                implement_ama_media_control(&(msg->payload.issue_media_control));
                osDelay(100);
                break;
            }

            case Command_FORWARD_AT_COMMAND:
            {
                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;

                break;
            }
            case Command_SYNCHRONIZE_STATE:
            {
                /*
                STATE__VALUE__NOT_SET = 0,
                STATE__VALUE_BOOLEAN = 2,
                State_integer_tag = 3
                */
                AI_VOICE_TRACE(1, "synchronize_state %d", msg->payload.synchronize_state.state.value.integer);
                //ama_control_send_transport_ver_exchange();
                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = Response_error_code_tag;
                break;
            }

            case Command_GET_LOCALES:
            {
                /*
                de-DE, en-AU, en-CA, en-GB, en-In, en-US, es-ES, es-MX, fr-CA, fr-FR, it-IT, ja-JP
                */
                AI_VOICE_TRACE(1, "synchronize_state %d", msg->payload.synchronize_state.state.value.integer);
                //ama_control_send_transport_ver_exchange();
                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                responseMessage->error_code = ErrorCode_SUCCESS;
                responseMessage->which_payload = ControlEnvelope_get_locales_tag;
                responseMessage->payload.locales.supported_locales_count = 1;
                memcpy(responseMessage->payload.locales.supported_locales[0].name, AMA_LOCALE, strlen(AMA_LOCALE));
                responseMessage->payload.locales.has_current_locale = true;
                memcpy(responseMessage->payload.locales.current_locale.name, AMA_LOCALE, strlen(AMA_LOCALE));
                break;
            }

            default:
            {
                AI_VOICE_TRACE(0,"AMA NOT SUPPORT CMD!!!");
                responseMessage->error_code = ErrorCode_UNSUPPORTED;
                responseMessage->which_payload = Response_error_code_tag;

                controlMessage.command = command;
                controlMessage.which_payload = ControlEnvelope_response_tag;

                isToResponse = true;
                break;
            }
        }
    }

    if (isToResponse) {
        ama_control_stream_send(&controlMessage, dest_id);
    }
}


void ama_control_stream_handler(uint8_t* ptr, uint32_t len, uint8_t dest_id)
{
    uint8_t status;
    ControlEnvelope msg = ControlEnvelope_init_default;
    pb_istream_t stream = pb_istream_from_buffer_0_4_6(ptr, len);

    status = pb_decode_0_4_6(&stream, ControlEnvelope_fields, &msg);
    if (!status)
    {
        AI_VOICE_TRACE(1, "%s, decode error!", __func__);
    }
    ama_cmd_handler(&msg, NULL, dest_id);
}

//reset the connection, the earphone will disconnect with APP. APP
//will reconnect earphone after timeout.
//timeout -- A timeout in seconds. A value of 0 indicates an indefinite timeout
void ama_reset_connection (uint32_t timeout, uint8_t dest_id)
{
    ControlEnvelope controlMessage = ControlEnvelope_init_default;
    controlMessage.command = Command_RESET_CONNECTION;
    controlMessage.which_payload = ControlEnvelope_reset_connection_tag;
    controlMessage.payload.reset_connection.timeout = timeout;
    controlMessage.payload.reset_connection.force_disconnect = true;

    ama_control_stream_send(&controlMessage, dest_id);
}

void ama_notify_device_configuration (uint8_t is_assistant_override, uint8_t dest_id)
{
    bool need_send_control_strem = true;

    if (app_ai_is_in_multi_ai_mode() &&
            ai_manager_get_spec_connected_status(AI_SPEC_AMA) != 1)
    {
        need_send_control_strem = false;
    }

    if (need_send_control_strem)
    {
        ControlEnvelope controlMessage = ControlEnvelope_init_default;
        controlMessage.command = Command_NOTIFY_DEVICE_CONFIGURATION;
        controlMessage.which_payload = ControlEnvelope_notify_device_configuration_tag;
        controlMessage.payload.notify_device_configuration.has_device_configuration = true;

        DeviceConfiguration *devicecfg = &(controlMessage.payload.notify_device_configuration.device_configuration);
        devicecfg->needs_assistant_override = is_assistant_override;
        devicecfg->needs_setup = 0;

        ama_control_stream_send(&controlMessage, dest_id);
    }

    if (app_ai_is_in_multi_ai_mode())
    {
#ifdef MAI_TYPE_REBOOT_WITHOUT_OEM_APP
        if (is_assistant_override)
        {
            ai_manager_set_ama_assistant_enable_status(0);
            ai_manager_set_spec_update_flag(AI_SPEC_AMA, true);
            osTimerStart(ama_ind_rsp_timeout_timer, AMA_INDICATION_RSP_TIMEOUT);
        }
        else
        {
            ai_manager_set_ama_assistant_enable_status(1);
            ai_manager_set_spec_update_flag(AI_SPEC_AMA, false);
        }
#endif
    }
}

void ama_notify_device_action(AI_DEVICE_ACTION_PARAM_T *param)
{
#ifdef IS_MULTI_AI_ENABLED
    if (ai_manager_get_spec_connected_status(AI_SPEC_AMA) == 1)
#endif
    {
        uint8_t ai_spec = ai_manager_get_current_spec();
        uint8_t dest_id = app_ai_get_dest_id_by_ai_spec(ai_spec);
        if (dest_id == 0xFF)
        {
            AI_VOICE_TRACE(1, "%s invaild dest id", __func__);
            return;
        }
        ControlEnvelope controlMessage = ControlEnvelope_init_default;
        SynchronizeState *state = NULL;

        controlMessage.command = Command_SYNCHRONIZE_STATE;
        controlMessage.which_payload = SynchronizeState_state_tag;
        controlMessage.payload.synchronize_state.has_state = true;
        state = &(controlMessage.payload.synchronize_state);
        state->state.feature = param->event;
        if(param->value_type == AI_VALUE_BOOL)
        {
            state->state.which_value = State_boolean_tag;
            state->state.value.boolean = param->p.booler;
        }
        else
        {
            state->state.which_value = State_integer_tag;
            state->state.value.boolean = param->p.inter;
        }

        ama_control_stream_send(&controlMessage, dest_id);
    }
}

void ama_query_alexa_state(uint16_t feature)
{
#ifdef IS_MULTI_AI_ENABLED
    if (ai_manager_get_spec_connected_status(AI_SPEC_AMA) == 1)
#endif
    {
        uint8_t ai_spec = ai_manager_get_current_spec();
        uint8_t dest_id = app_ai_get_dest_id_by_ai_spec(ai_spec);
        if (dest_id == 0xFF)
        {
            AI_VOICE_TRACE(1, "%s invaild dest id", __func__);
            return;
        }

        ControlEnvelope controlMessage = ControlEnvelope_init_default;
        controlMessage.command = Command_GET_STATE;
        controlMessage.which_payload = ControlEnvelope_get_state_tag;
        controlMessage.payload.get_state.feature = feature;

        ama_control_stream_send(&controlMessage, dest_id);

        if (get_alexa_service_state_timer == NULL)
            get_alexa_service_state_timer = osTimerCreate(osTimer(GET_ALEXA_SERVICE_STATE_TIMEOUT_TIMER), osTimerOnce, NULL);

        osTimerStop(get_alexa_service_state_timer);
        osTimerStart(get_alexa_service_state_timer, GET_ALEXA_STATE_TIMEOUT_VALUE);
    }
}

extern uint32_t kw_start_index;
extern uint32_t kw_end_index;
//devices request speech
void ama_start_speech_request(uint8_t dest_id)
{
    uint8_t wake_up_type = app_ai_get_wake_up_type(AI_SPEC_AMA);
    SpeechSettings *setting;
    SpeechInitiator *initiator;
    ControlEnvelope controlMessage =  ControlEnvelope_init_default;
    controlMessage.command = Command_START_SPEECH;
    controlMessage.which_payload = ControlEnvelope_start_speech_tag;

    controlMessage.payload.start_speech.has_settings = true;
    setting = &(controlMessage.payload.start_speech.settings);
    AI_VOICE_TRACE(5,"%s wake_up_type %d start %d end %d", __func__, \
                                wake_up_type, \
                                ai_struct[AI_SPEC_AMA].wake_word_start_index, \
                                ai_struct[AI_SPEC_AMA].wake_word_end_index);
    app_ai_set_speech_type(TYPE__NORMAL_SPEECH, AI_SPEC_AMA);

    if(wake_up_type == AIV_WAKEUP_TRIGGER_KEYWORD) {
        setting->audio_profile = AudioProfile_FAR_FIELD;
    } else if(wake_up_type == AIV_WAKEUP_TRIGGER_PRESS_AND_HOLD) {
        setting->audio_profile = AudioProfile_CLOSE_TALK;
    } else {
        setting->audio_profile = AudioProfile_NEAR_FIELD;
    }

    if (0)
    {
    }
#ifdef VOC_ENCODE_OPUS
    if(app_ai_get_encode_type(AI_SPEC_AMA) == VOC_ENCODE_OPUS)
    {
        if (app_ai_is_use_ai_32kbps_voice(AI_SPEC_AMA))
        {
            setting->audio_format = AudioFormat_OPUS_16KHZ_32KBPS_CBR_0_20MS;
        }
        else
        {
            setting->audio_format = AudioFormat_OPUS_16KHZ_16KBPS_CBR_0_20MS;
        }
    }
#endif
#ifdef VOC_ENCODE_SBC
    else if(app_ai_get_encode_type(AI_SPEC_AMA) == VOC_ENCODE_SBC)
    {
        setting->audio_format = AudioFormat_MSBC;
    }
#endif
    else
    {
        setting->audio_format = AudioFormat_PCM_L16_16KHZ_MONO;
    }

    setting->audio_source = AudioSource_STREAM;

    if (setting->audio_format == AudioFormat_OPUS_16KHZ_16KBPS_CBR_0_20MS) {
        ama_each_stream_len=43;
    } else if (setting->audio_format == AudioFormat_OPUS_16KHZ_32KBPS_CBR_0_20MS) {
        ama_each_stream_len=83;
    } else if (setting->audio_format == AudioFormat_MSBC) {
        ama_each_stream_len=60;
    } else {
        ama_each_stream_len=171;
    }

    controlMessage.payload.start_speech.has_initiator = true;
    initiator = &(controlMessage.payload.start_speech.initiator);
    initiator->has_wake_word = true;
    if(wake_up_type == AIV_WAKEUP_TRIGGER_KEYWORD) {
        if(setting->audio_format==AudioFormat_OPUS_16KHZ_16KBPS_CBR_0_20MS) {
#ifdef __KNOWLES
            initiator->wake_word.start_index_in_samples = kw_start_index;
            initiator->wake_word.end_index_in_samples = kw_end_index;
#else
            initiator->wake_word.start_index_in_samples = ai_struct[AI_SPEC_AMA].wake_word_start_index;
            initiator->wake_word.end_index_in_samples = ai_struct[AI_SPEC_AMA].wake_word_end_index;
#endif
        } else {
            initiator->wake_word.start_index_in_samples = ai_struct[AI_SPEC_AMA].wake_word_start_index;
            initiator->wake_word.end_index_in_samples = ai_struct[AI_SPEC_AMA].wake_word_end_index;
        }
    } else {
        initiator->wake_word.start_index_in_samples = 0;
        initiator->wake_word.end_index_in_samples = 0;
    }

    if(wake_up_type == AIV_WAKEUP_TRIGGER_KEYWORD) {
        initiator->type = SpeechInitiator_Type_WAKEWORD;
    } else if(wake_up_type == AIV_WAKEUP_TRIGGER_PRESS_AND_HOLD) {
        initiator->type = SpeechInitiator_Type_PRESS_AND_HOLD;
    } else if(wake_up_type == AIV_WAKEUP_TRIGGER_TAP) {
        initiator->type = SpeechInitiator_Type_TAP;
    }

    controlMessage.payload.start_speech.has_dialog = true;
    controlMessage.payload.start_speech.dialog.id = start_dialog_id_get();
    controlMessage.payload.start_speech.suppressEndpointEarcon = true;
    controlMessage.payload.start_speech.suppressStartEarcon = true;

    AI_VOICE_TRACE(1,"<------>dialog = %d", controlMessage.payload.start_speech.dialog.id);
    ama_control_stream_send(&controlMessage, dest_id);
    //ai_audio_stream_allowed_to_send_set(true, AI_SPEC_AMA);
}

void ama_stop_speech_request (ama_stop_reason_e stop_reason, uint8_t dest_id)
{
    ControlEnvelope controlMessage = ControlEnvelope_init_default;
    controlMessage.command = Command_STOP_SPEECH;
    controlMessage.which_payload = ControlEnvelope_stop_speech_tag;

    controlMessage.payload.stop_speech.has_dialog = true;
    controlMessage.payload.stop_speech.dialog.id = dialog_id_get();
    AI_VOICE_TRACE(2,"%s dialog: %d", __func__, controlMessage.payload.stop_speech.dialog.id);

    if(stop_reason == USER_CANCEL){
        controlMessage.payload.stop_speech.error_code = ErrorCode_USER_CANCELLED;
    }else if(stop_reason == TIME_OUT){
        controlMessage.payload.stop_speech.error_code = ErrorCode_INTERNAL;
    }else{
        controlMessage.payload.stop_speech.error_code = ErrorCode_UNKNOWN;
    }

    ama_control_stream_send(&controlMessage, dest_id);
}

void ama_endpoint_speech_request(uint32_t dialog_id, uint8_t dest_id)
{
    ControlEnvelope controlMessage = ControlEnvelope_init_default;
    controlMessage.command = Command_ENDPOINT_SPEECH;
    controlMessage.which_payload = ControlEnvelope_endpoint_speech_tag;
    controlMessage.payload.endpoint_speech.has_dialog = true;
    controlMessage.payload.endpoint_speech.dialog.id = dialog_id_get();
    AI_VOICE_TRACE(2,"%s dialog: %d", __func__, controlMessage.payload.endpoint_speech.dialog.id);

    ama_control_stream_send(&controlMessage, dest_id);
}

