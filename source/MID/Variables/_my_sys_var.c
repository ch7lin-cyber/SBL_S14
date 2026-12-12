/*
 * _my_sys_var.c
 *
 *  Created on: Dec 16, 2021
 *      Author: JIM.TUNG
 */

#include "_my_sys_header.h"

#include "_my_main_header.h"
#include "_my_sbl_header.h"
#include "_my_usb_header.h"

volatile uint16_t g_sblSystem_parameter[SYSTEM_PARAMETER_EACH_SECTOR_SIZE] = {0};
volatile uint16_t g_sblSystem_parameter_Attribute[SYSTEM_PARAMETER_EACH_SECTOR_SIZE] = {(kWriteToRam|kReadFromRam)};
volatile uint16_t g_sblSystem_parameter_LimitTop[SYSTEM_PARAMETER_EACH_SECTOR_SIZE] = {0xFFFF};
volatile uint16_t g_sblSystem_parameter_LimitBottom[SYSTEM_PARAMETER_EACH_SECTOR_SIZE] = {0x0000};

volatile uint16_t * pt_Sbl_systemStatus     = g_sblSystem_parameter + MY_SBL_VAR_SYSTEM_STATUS;

//---------------------------------------------------//

void _my_Attribute_Limit_init(void)
{
    //---- Attribute ----//

    //---- Top ----//
    g_sblSystem_parameter_LimitTop[MY_SBL_VAR_SYSTEM_STATUS] = SBL_SYSTEM_MODE_FACTORY;

    //---- Bottom ----//
}
