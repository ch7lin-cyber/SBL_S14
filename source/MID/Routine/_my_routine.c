/*
 * _my_routine.c
 *
 *  Created on: Dec 16, 2021
 *      Author: JIM.TUNG
 */

#include "_my_sys_header.h"

#include "_my_main_header.h"
#include "_my_sbl_header.h"
#include "_my_usb_header.h"

static uint16_t tick_div_num;
static uint16_t systemStatus_last;

void sbl_system_routine(uint16_t _systick)
{
    switch(*pt_Sbl_systemStatus)
    {
    case SBL_SYSTEM_MODE_PROGRAMMING:
#ifdef USB_SECOND_BOOTLOADER
        USB_DeviceTasks();
#else
        _my_mcuboot_process();
#endif
        break;

    case SBL_SYSTEM_MODE_FACTORY:
        break;
    }
    systemStatus_last = (*pt_Sbl_systemStatus);

    tick_div_num = _systick % SBL_ROUTINE_FUNCTION_PERIOD;
    switch(tick_div_num)
    {
    case 5:
        //------ uart communication ------//
        uartNullCharTimeOutChecknProcess(USART1, &_my_uart);
        //--------------------------------//
        break;
    }
}
