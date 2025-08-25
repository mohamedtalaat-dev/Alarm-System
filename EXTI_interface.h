/*
 * EXTI_interface.h
 *
 *  Created on: Oct 6, 2023
 *      Author: Dell
 */

#ifndef EXTI_INTERFACE_H_
#define EXTI_INTERFACE_H_

#define EXTI_u8_INT0  0
#define EXTI_u8_INT1  1
#define EXTI_u8_INT2  2


#define EXTI_u8_INT0_EN_Dis_Bit  6
#define EXTI_u8_INT1_EN_Dis_Bit  7
#define EXTI_u8_INT2_EN_Dis_Bit  5

#define EXTI_u8_INT_low_level     0
#define EXTI_u8_INT_falling_edge  2
#define EXTI_u8_INT_rising_edge   3
#define EXTI_u8_INT_ioc           1



void EXTI_void_Enable(u8 Copy_u8INT_Index);
void EXTI_void_Disable(u8 Copy_u8INT_Index);
void EXTI_void_set_level(u8 Copy_u8INT_index,u8 Copy_u8INT_level);
void EXTI_voidGlobal_En_Dis(u8 Copy_u8_En_Dis);
void EXTI_voidSet_Call_Back(u8  Copy_u8_INT_index, void(*powercallback)(void));






#endif /* EXTI_INTERFACE_H_ */
