#include <stdio.h>
#include <string.h>
#include "cmsis_os.h"
#include "hal_trace.h"
#include "cqueue.h"
#include "spp_api.h"
#include "sdp_api.h"

#include "ai_spp.h"
#include "ai_manager.h"
#include "ai_thread.h"
#include "app_dip.h"

/****************************************************************************
 * SPP SDP Entries
 ****************************************************************************/

/*---------------------------------------------------------------------------
 *
 * ServiceClassIDList 
 */
static const uint32_t MMA_SPP_UUID_16 = 0xFD2D;


/* Extend UUID */
/*---------------------------------------------------------------------------
 *
 * ServiceClassIDList
 */

static const U8 MMA_SPP_ClassId[] = {
    SDP_ATTRIB_HEADER_8BIT(3),        /* Data Element Sequence, 6 bytes */ 
    SDP_UUID_16BIT(MMA_SPP_UUID_16),     /* Hands-Free UUID in Big Endian */ 
};

static const U8 MMA_SPP_ProtoDescList[] = {
    SDP_ATTRIB_HEADER_8BIT(12),  /* Data element sequence, 12 bytes */ 

    /* Each element of the list is a Protocol descriptor which is a 
     * data element sequence. The first element is L2CAP which only 
     * has a UUID element.  
     */ 
    SDP_ATTRIB_HEADER_8BIT(3),   /* Data element sequence for L2CAP, 3 
                                  * bytes 
                                  */ 

    SDP_UUID_16BIT(PROT_L2CAP),  /* Uuid16 L2CAP */ 

    /* Next protocol descriptor in the list is RFCOMM. It contains two 
     * elements which are the UUID and the channel. Ultimately this 
     * channel will need to filled in with value returned by RFCOMM.  
     */ 

    /* Data element sequence for RFCOMM, 5 bytes */
    SDP_ATTRIB_HEADER_8BIT(5),

    SDP_UUID_16BIT(PROT_RFCOMM), /* Uuid16 RFCOMM */

    /* Uint8 RFCOMM channel number - value can vary */
    SDP_UINT_8BIT(RFCOMM_CHANNEL_MMA)
};

/*
 * BluetoothProfileDescriptorList
 */
static const U8 MMA_SPP_ProfileDescList[] = {
    SDP_ATTRIB_HEADER_8BIT(8),        /* Data element sequence, 8 bytes */

    /* Data element sequence for ProfileDescriptor, 6 bytes */
    SDP_ATTRIB_HEADER_8BIT(6),

    SDP_UUID_16BIT(MMA_SPP_UUID_16),   /* Uuid16 XIAOMI */
    SDP_UINT_16BIT(0x0102)            /* As per errata 2239 */ 
};

/*
 * * OPTIONAL *  ServiceName
 */
static const U8 MMA_SPP_ServiceName[] = {
    SDP_TEXT_8BIT(7),          /* Null terminated text string */ 
    'S', 'P', 'P', '_', 'X', 'M', '\0'
};

/* SPP attributes.
 *
 * This is a ROM template for the RAM structure used to register the
 * SPP SDP record.
 */
static sdp_attribute_t MMA_SPP_SdpAttributes[] = {

    SDP_ATTRIBUTE(AID_SERVICE_CLASS_ID_LIST, MMA_SPP_ClassId),

    SDP_ATTRIBUTE(AID_PROTOCOL_DESC_LIST, MMA_SPP_ProtoDescList),

    SDP_ATTRIBUTE(AID_BT_PROFILE_DESC_LIST, MMA_SPP_ProfileDescList),

    /* SPP service name*/
    SDP_ATTRIBUTE((AID_SERVICE_NAME + 0x0100), MMA_SPP_ServiceName),
};


void MMA_SPP_Register128UuidSdpServices(uint8_t *service_id, btif_sdp_record_param_t *param)
{
    /* Register 16bit UUID SDP Attributes */
    *service_id = RFCOMM_CHANNEL_MMA;

    param->attrs = (sdp_attribute_t*)&MMA_SPP_SdpAttributes[0];
    param->attr_count = ARRAY_SIZE(MMA_SPP_SdpAttributes);
    param->COD = BTIF_COD_MAJOR_PERIPHERAL;
    
    AI_VOICE_TRACE(2,"%s serviceId %d", __func__, *service_id);
}

AI_SPP_TO_ADD(AI_SPEC_MMA, MMA_SPP_Register128UuidSdpServices);

