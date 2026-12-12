/*
 * _my_sys_var.h
 *
 *  Created on: Dec 16, 2021
 *      Author: JIM.TUNG
 */

#ifndef MY_FUNCTION__MY_DUAL_SYS_VAR_H_
#define MY_FUNCTION__MY_DUAL_SYS_VAR_H_

#define SYSTEM_PARAMETER_EACH_SECTOR_SIZE   16 // [each sector]

#define MY_SBL_VAR_SYSTEM_STATUS        0

typedef enum myPar
{
    kReadFromRam      = 0x01U, // read from ram
//    kReadFromROM      = 0x02U, // read from external memory
    kWriteToRam       = 0x04U,
//    kWriteToROM       = 0x08U,
    kNone_Re_Writable = 0x80U, // none
}_myParmeter_Attribute ;

extern volatile uint16_t g_sblSystem_parameter[SYSTEM_PARAMETER_EACH_SECTOR_SIZE];
extern volatile uint16_t g_sblSystem_parameter_Attribute[SYSTEM_PARAMETER_EACH_SECTOR_SIZE];
extern volatile uint16_t g_sblSystem_parameter_LimitTop[SYSTEM_PARAMETER_EACH_SECTOR_SIZE];
extern volatile uint16_t g_sblSystem_parameter_LimitBottom[SYSTEM_PARAMETER_EACH_SECTOR_SIZE];

extern volatile uint16_t * pt_Sbl_systemStatus;

//---------------------------------------------------//

extern void _my_Attribute_Limit_init(void);

#endif /* MY_FUNCTION__MY_DUAL_SYS_VAR_H_ */
