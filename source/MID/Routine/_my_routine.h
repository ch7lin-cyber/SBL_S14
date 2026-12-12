/*
 * _my_routine.h
 *
 *  Created on: Dec 16, 2021
 *      Author: JIM.TUNG
 */

#ifndef MY_DUAL_ROUTINE_H_
#define MY_DUAL_ROUTINE_H_

#define SBL_SYSTEM_MODE_PROGRAMMING     0
#define SBL_SYSTEM_MODE_FACTORY         1

#define SBL_ROUTINE_FUNCTION_PERIOD     (10)    // 1ms

void sbl_system_routine(uint16_t _systick);

#endif /* MY_DUAL_ROUTINE_H_ */
