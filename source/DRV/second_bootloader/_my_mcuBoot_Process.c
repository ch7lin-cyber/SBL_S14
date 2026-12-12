/*
 * _myProcess.c
 *
 *  Created on: Apr 9, 2021
 *      Author: JIM.TUNG
 */

#include "_my_sys_header.h"

#include "_my_main_header.h"
#include "_my_sbl_header.h"
#include "_my_usb_header.h"

void JumpToImage(uint32_t addr)
{
    uint32_t *vectorTable = (uint32_t*)addr;
    uint32_t sp = vectorTable[0];
    uint32_t pc = vectorTable[1];

    typedef void(*app_entry_t)(void);

    static uint32_t s_stackPointer = 0;
    static uint32_t s_applicationEntry = 0;
    static app_entry_t s_application = 0;

    s_stackPointer = sp;
    s_applicationEntry = pc;
    s_application = (app_entry_t)s_applicationEntry;

    // Change MSP and PSP
    __set_MSP(s_stackPointer);
    __set_PSP(s_stackPointer);

    SCB->VTOR = addr;

    // Jump to application
    s_application();

    // Should never reach here.
    __NOP();
}

#ifdef USB_SECOND_BOOTLOADER
#else
static int mcuboot_uart_send(uint8_t *buf, uint32_t len)
{
    buf = &my_masterRxData_[0];
    len = my_master_data_Length;

    USART1_RTS_(TRANS_);
    USART_WriteBlocking(USART1, buf, len);
    USART1_RTS_(LISTEN);

    return 0;
}
#endif

static void mcuboot_reset(void)
{
    /* delay for a while to wait mcuboot send respond packet */
    NVIC_SystemReset();
}

static void mcuboot_jump(uint32_t addr, uint32_t arg, uint32_t sp)
{
    /* clean up */
    USART_DisableInterrupts(USART1, kUSART_RxLevelInterruptEnable | kUSART_RxErrorInterruptEnable);

//    USART1_RTS_(TRANS_);
    DIMAGE_TRACE("dsbl: boot @ 0x%08X\r\n", addr);
//    USART1_RTS_(LISTEN);

    JumpToImage(addr);
}

static void mcuboot_complete(void)
{
    sbl_nvm_t sbl_nvm;
    sbl_nvm.marker = BL_DATA_MARKER;
    sbl_nvm.update_flag = 0;
    sbl_nvm.update_retry_cnt = 0;
    sbl_nvm_write(&sbl_nvm);
}

/* do dual image policy and boot application if everything ok */
int image_check_and_boot(void)
{
    /*
        gaddr: golden image addr
        baddr: backup image addr
        gimage_cnt: how many golden image in golden area
        bimage_cnt: how many backup image in backup area
    */

    int gimage_cnt;
    uint32_t gaddr;
    ihdr_t ghdr;
    bool _IsReadyToJump = false;

#ifdef    DUAL_SECOND_BOOTLOADER
    int bimage_cnt, len;
    uint32_t baddr;
    ihdr_t bhdr;
#endif

//    if(_id_ == 1)
//        USART1_RTS_(TRANS_);
    /* scan a image in golden region */
    DIMAGE_TRACE("scan golden region...\r\n");
    gimage_cnt = image_scan(GOLDEN_REGION_START, GOLDEN_REGION_START, 512, &gaddr, 1);
    if(gimage_cnt)
    {
        DIMAGE_TRACE("image found: 0x%08X\r\n", gaddr);
        image_get_hdr(gaddr, GOLDEN_REGION_START, &ghdr);
        dump_hdr(&ghdr);
    }

#ifdef    DUAL_SECOND_BOOTLOADER
    /* scan a image in backup region */
    DIMAGE_TRACE("scan backup region...\r\n");
    bimage_cnt = image_scan(BACKUP_REGION_START, GOLDEN_REGION_START, 512, &baddr, 1);
    if(bimage_cnt)
    {
        DIMAGE_TRACE("image found: 0x%08X\r\n", baddr);
        image_get_hdr(baddr, GOLDEN_REGION_START, &bhdr);
        dump_hdr(&bhdr);
    }

    if((!gimage_cnt) && (bimage_cnt))
    {
        DIMAGE_TRACE("golden image bad, backup ok\r\n");

        /* copy to golden image and boot */
        (bhdr.img_type == 0x00000001)?(len = BACKUP_REGION_LEN):(len = bhdr.img_len + 4);
        memory_copy(GOLDEN_REGION_START, baddr, len);

        _IsReadyToJump = true;
        //mcuboot_jump(GOLDEN_REGION_START, 0, 0, _id_);
    }
#endif

#ifdef    DUAL_SECOND_BOOTLOADER
    if(gimage_cnt && (!bimage_cnt))
    {
        DIMAGE_TRACE("golden image ok, no backup image, boot\r\n");
#else
    if(gimage_cnt)
    {
        DIMAGE_TRACE("golden image ok, boot\r\n");
#endif
        _IsReadyToJump = true;
        //mcuboot_jump(GOLDEN_REGION_START, 0, 0, _id_);
    }

#ifdef    DUAL_SECOND_BOOTLOADER
    if(gimage_cnt && bimage_cnt)
    {
        if(ghdr.version < bhdr.version)
        {
            DIMAGE_TRACE("backup image version higher, copy to golden area\r\n");

            /* copy backup into golden */
            (bhdr.img_type == 0x00000001)?(len = BACKUP_REGION_LEN):(len = bhdr.img_len + 4);
            memory_copy(GOLDEN_REGION_START, baddr, len);
        }

        DIMAGE_TRACE("golden image has same or higher version then backup, boot golden image\r\n");

        _IsReadyToJump = true;
        //mcuboot_jump(GOLDEN_REGION_START, 0, 0, _id_);
    }
#endif

    //---------- Watchdog reset occurred, boot --------//
    if(_IsReadyToJump)
    {
        /* Check if reset is due to Watchdog */
        if (WWDT_GetStatusFlags(WWDT) & kWWDT_TimeoutFlag)
        {
            DIMAGE_TRACE("Watchdog reset occurred\r\n");
            DIMAGE_TRACE("Boot directly-----\r\n");
        }
        mcuboot_jump(GOLDEN_REGION_START, 0, 0);
    }
    //-------------------------------------------------//

//    if(_id_ == 1)
//        USART1_RTS_(LISTEN);
    return 1;
}

void _my_mcuboot_init(void)
{
    /* config and init the mcuboot */
#ifdef USB_SECOND_BOOTLOADER
    _my_mcuboot.op_send = NULL;//mcuboot_spiMaster_send;
#else
    _my_mcuboot.op_send = mcuboot_uart_send;
#endif
    _my_mcuboot.op_reset = mcuboot_reset;
    _my_mcuboot.op_jump = mcuboot_jump;
    _my_mcuboot.op_complete = mcuboot_complete;

    _my_mcuboot.op_mem_erase = memory_erase;
    _my_mcuboot.op_mem_write = memory_write;
    _my_mcuboot.op_mem_read = memory_read;

#ifdef    DUAL_SECOND_BOOTLOADER
    _my_mcuboot.cfg_flash_start = BACKUP_REGION_START;
    _my_mcuboot.cfg_flash_size = BACKUP_REGION_LEN;
#else
    _my_mcuboot.cfg_flash_start = GOLDEN_REGION_START;
    _my_mcuboot.cfg_flash_size = GOLDEN_REGION_LEN;
#endif
    _my_mcuboot.cfg_ram_start = SBL_RAM_START;
    _my_mcuboot.cfg_ram_size = SBL_RAM_LEN;
    _my_mcuboot.cfg_device_id = 0x12345678;
    _my_mcuboot.cfg_uuid = 0x87654321;

    mcuboot_init(&_my_mcuboot);
}

void _my_mcuboot_process(void)
{
#ifdef USB_SECOND_BOOTLOADER
#else
    mcuboot_proc(&_my_mcuboot);
#endif
}
