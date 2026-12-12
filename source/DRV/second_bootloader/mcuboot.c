#include "mcuboot.h"
#include <string.h>

/* mcuboot instance */
mcuboot_t _my_mcuboot;

int _usb_evt = 0;

int _my_receivedDataLength = 0;
uint8_t _my_payload[MAX_PACKET_LEN] = {0};

#ifdef USB_SECOND_BOOTLOADER
static void _usb_dec_cb(frame_packet_t *rx)
{
    _usb_evt = 1;
}
#else
static int evt_recv = 0;
static void _uart_dec_cb(frame_packet_t *rx)
{
    evt_recv = 1;
}
#endif

#ifdef USB_SECOND_BOOTLOADER
#else
static void handle_cmd(mcuboot_t *ctx, frame_packet_t *pkt)
{
    packet_ack_t ack;
    cmd_packet_t rx_cp;
    uint32_t tx_param[8];
    uint32_t rx_param[8];
    uint8_t tx_param_cnt = 0;
   
    memcpy(&rx_cp, pkt->payload, 4);
    memcpy(rx_param, &pkt->payload[4], rx_cp.param_cnt*sizeof(uint32_t));
    rx_cp.param = rx_param;
    
    /* reply ack */
    kptl_create_ack(&ack);
    ctx->op_send((uint8_t*)&ack, sizeof(ack));
    
    switch(rx_cp.tag)
    {
        case kCommandTag_GetProperty:
            tx_param[0] = 0x00000000;
            tx_param_cnt = 2;
            switch(rx_cp.param[0])
            {
                case 0x01:  /* GetCurrentVersion */
                    tx_param[1] = 0x4b010400;
                    break;
                case 0x02:  /* available periperals */
                    tx_param[1] = 0x00000001;
//                    break;
                case 0x03:  /* start of the flash */
                    tx_param[1] = ctx->cfg_flash_start;
                    break;
                case 0x04:  /* flash size */
                    tx_param[1] = ctx->cfg_flash_size;
                    break;
                case 0x05:  /* flash sector size */
                    tx_param[1] = ctx->cfg_flash_sector_size;
                    break;
//                case 0x07:  /* avaiable command */
//                    tx_param[1] = 0xFFFFFFFF;
//                    tx_param_cnt = 2;
//                    break;
                case 0x0B:  /* MaxPacketSize */
                    tx_param[1] = MAX_PACKET_LEN;
                    break;
                case 0x10:  /* device id */
                    tx_param[1] = ctx->cfg_device_id;
                    break;
                case 0x12:  /* uuid */
                    tx_param[1] = ctx->cfg_uuid;
                    break;
                default:
                    /* not supported */
                    tx_param[0] = 106;//kStatus_FLASH_UnknownProperty;
                    tx_param_cnt = 1;
                    break;
            }
            
            kptl_create_property_resp_packet(&ctx->tx_pkt, tx_param_cnt, tx_param);
            ctx->op_send((uint8_t*)&ctx->tx_pkt,
                    HIGHER( kptl_frame_packet_get_size(&ctx->tx_pkt), kptl_frame_packet_get_size(&ctx->rx_pkt) ));
            break;
        case kCommandTag_FlashEraseRegion:
            ctx->mem_start_addr = rx_cp.param[0];
            ctx->mem_len = rx_cp.param[1];
            ctx->op_mem_erase(ctx->mem_start_addr, ctx->mem_len);
            kptl_create_generic_resp_packet(&ctx->tx_pkt, ctx->op_mem_erase(ctx->mem_start_addr, ctx->mem_len), kCommandTag_FlashEraseRegion);
            ctx->op_send((uint8_t*)&ctx->tx_pkt,
                    HIGHER( kptl_frame_packet_get_size(&ctx->tx_pkt), kptl_frame_packet_get_size(&ctx->rx_pkt) ));
            break;
//        case kCommandTag_FlashEraseAll: /* not support */
//            kptl_create_generic_resp_packet(&ctx->tx_pkt, 0, kCommandTag_FlashEraseAll);
//            ctx->op_send((uint8_t*)&ctx->tx_pkt,
//                    HIGHER( kptl_frame_packet_get_size(&ctx->tx_pkt), kptl_frame_packet_get_size(&ctx->rx_pkt) ));
//            break;
        case kCommandTag_WriteMemory:
            ctx->mem_start_addr = rx_cp.param[0];
            ctx->mem_len = rx_cp.param[1];
            ctx->mem_cur_addr = ctx->mem_start_addr;

            kptl_create_generic_resp_packet(&ctx->tx_pkt, 0x00000000, kCommandTag_WriteMemory);
            ctx->op_send((uint8_t*)&ctx->tx_pkt,
                    HIGHER( kptl_frame_packet_get_size(&ctx->tx_pkt), kptl_frame_packet_get_size(&ctx->rx_pkt) ));
            break;
        case kCommandTag_Reset:
            kptl_create_generic_resp_packet(&ctx->tx_pkt, 0x00000000, kCommandTag_Reset);
            ctx->op_send((uint8_t*)&ctx->tx_pkt,
                    HIGHER( kptl_frame_packet_get_size(&ctx->tx_pkt), kptl_frame_packet_get_size(&ctx->rx_pkt) ));
            ctx->op_reset();
            break;
//        case kCommandTag_Execute:
//            kptl_create_generic_resp_packet(&ctx->tx_pkt, 0x00000000, kCommandTag_Execute);
//            ctx->op_send((uint8_t*)&ctx->tx_pkt,
//                    HIGHER( kptl_frame_packet_get_size(&ctx->tx_pkt), kptl_frame_packet_get_size(&ctx->rx_pkt) ));
//
//            uint32_t addr, arg, sp;
//
//            addr = rx_cp.param[0];
//            arg = rx_cp.param[1];
//            sp = rx_cp.param[2];
//
//            ctx->op_jump(addr, arg, sp, 2);
//            break;
        default:
           // LIB_TRACE("unknown command tag:0x%X\r\n", rx_cp.param[0]);
            break;
    }
}

void mcuboot_proc(mcuboot_t *ctx)
{
    if(evt_recv && _SpiCommunicateType_ == kSpiCommuType_Length)    // kSpiCommuType_Length
    {
        //------ determine the data length to transmit to SPI slave, and do operation in master -----//
        switch(ctx->rx_pkt.hr.packet_type)
        {
            case kFramingPacketType_Ping:
            {
                ping_resp_packet_t pr;
                kptl_create_ping_resp_packet(&pr, 1, 2, 0, 0, 0);
                ctx->op_send((uint8_t*)&pr, sizeof(ping_resp_packet_t));
                break;
            }
            case kFramingPacketType_Command:
            {
                handle_cmd(ctx, &ctx->rx_pkt);
                break;
            }
            case kFramingPacketType_Data:
            {
                packet_ack_t ack;

                int len;
                len = ARRAY2INT16(ctx->rx_pkt.len);

                //------ keep receiving data ------//
                memcpy(&_my_payload[_my_receivedDataLength % 512], ctx->rx_pkt.payload, len);
                _my_receivedDataLength += len;
                if(_my_receivedDataLength < ctx->mem_len)
                {
                    if(_my_receivedDataLength % 512 == 0)
                    {
                        ctx->op_mem_write(ctx->mem_cur_addr, _my_payload, 512);
                        ctx->mem_cur_addr += 512;

                        ctx->dec.fp->len[0] = 0x00;
                        ctx->dec.fp->len[1] = 0x02;
                        memcpy(ctx->dec.fp->payload, _my_payload, 512);
                        memset(_my_payload, 0, 512);
                        kptl_frame_packet_final(ctx->dec.fp);
                        ctx->op_send(NULL, sizeof(frame_packet_t));
                    }
                    else
                    {
                        //------ reply ack to Host -----//
                        my_masterRxData_[0] = 0x5A;
                        my_masterRxData_[1] = 0xA1;
                        my_master_data_Length = 2;
                        ctx->op_return(NULL, 0);
                        _SpiCommunicateType_ = kSpiCommuType_Length;
                    }
                }
                //------ got final data package ------//
                else
                {
                    ctx->op_mem_write(ctx->mem_cur_addr, _my_payload, _my_receivedDataLength % 512);
                    ctx->mem_cur_addr += (_my_receivedDataLength % 512);

                    ctx->dec.fp->len[0] = (_my_receivedDataLength % 512) & 0xFF;
                    ctx->dec.fp->len[1] = (_my_receivedDataLength % 512) >> 8;
                    memcpy(ctx->dec.fp->payload, _my_payload, (_my_receivedDataLength % 512));
                    memset(_my_payload, 0, 512);
                    _my_receivedDataLength = 0;
                    kptl_frame_packet_final(ctx->dec.fp);

                    /* reply ack */
                    kptl_create_ack(&ack);
                    ctx->op_send((uint8_t*)&ack, sizeof(ack));

                    kptl_create_generic_resp_packet(&ctx->tx_pkt, 0x00000000, kCommandTag_WriteMemory);
                    ctx->op_send((uint8_t*)&ctx->tx_pkt,
                            HIGHER( kptl_frame_packet_get_size(&ctx->tx_pkt), kptl_frame_packet_get_size(&ctx->rx_pkt)));
                    _SpiCommunicateType_ = kSpiCommuType_DataEnd_Length;

                    /* callback: complete */
                    ctx->op_complete();
                }
                //------------//

//                ctx->op_mem_write(ctx->mem_cur_addr, ctx->rx_pkt.payload, len);
//                ctx->mem_cur_addr += len;
//
//                /* reply ack */
//                kptl_create_ack(&ack);
//                ctx->op_send((uint8_t*)&ack, sizeof(ack));
//
//                /* send final generic resp packet */
//                if(ctx->mem_cur_addr >= (ctx->mem_start_addr + ctx->mem_len))
//                {
//                    kptl_create_generic_resp_packet(&ctx->tx_pkt, 0x00000000, kCommandTag_WriteMemory);
//                    //ctx->op_send(NULL, kptl_frame_packet_get_size(&ctx->rx_pkt) - sizeof(ack));
//                    ctx->op_send((uint8_t*)&ctx->tx_pkt,
//                            HIGHER( kptl_frame_packet_get_size(&ctx->tx_pkt), kptl_frame_packet_get_size(&ctx->rx_pkt)));
//                    _SpiCommunicateType_ = kSpiCommuType_DataEnd_Length;
//
//                    /* callback: complete */
//                    ctx->op_complete();
//                }
//                //--------- send file data to slave ---------//
//                else
//                {
//                    ctx->op_send(NULL, kptl_frame_packet_get_size(&ctx->rx_pkt) - sizeof(ack));
//                }
                break;
            }
        }
        evt_recv = 0;
    }

    if(evt_recv && (_SpiCommunicateType_ == kSpiCommuType_Resp_S2M || _SpiCommunicateType_ == kSpiCommuType_Data_Resp_S2M))
    {
        //------ return to Host -----//
        ctx->op_return(NULL, 0);
        evt_recv = 0;
        _SpiCommunicateType_ = kSpiCommuType_Length;
    }
}
#endif

void mcuboot_recv(mcuboot_t *ctx, uint8_t *buf, uint32_t len)
{
    int i;
    
    for(i=0; i<len; i++)
    {
        kptl_decode(&ctx->dec, buf[i]);
    }
}

void mcuboot_init(mcuboot_t *ctx)
{
    ctx->dec.fp = &ctx->rx_pkt;

#ifdef USB_SECOND_BOOTLOADER
        ctx->dec.cb = _usb_dec_cb;
#else
        ctx->dec.cb = _uart_dec_cb;
        evt_recv = 0;
#endif

    kptl_decode_init(&ctx->dec);
}

