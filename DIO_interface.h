/*
 * DIO_interface.h
 *
 *  Created on: Sep 15, 2023
 *      Author: Dell
 */

#ifndef DIO_INTERFACE_H_
#define DIO_INTERFACE_H_

#define Group_A 0
#define Group_B 1
#define Group_C 2
#define Group_D 3

#define DIO_u8_Pin_0  0
#define DIO_u8_Pin_1  1
#define DIO_u8_Pin_2  2
#define DIO_u8_Pin_3  3
#define DIO_u8_Pin_4  4
#define DIO_u8_Pin_5  5
#define DIO_u8_Pin_6  6
#define DIO_u8_Pin_7  7

#define ok 4

#define DIO_u8_High 1
#define  DIO_u8_Low 0

#define DIO_u8_output 1
#define DIO_u8_input  0

u8 DIO_u8Set_Pin_Dir(u8 Copy_u8_Port_ID,u8 Copy_u8_Pin_ID,u8 Copy_u8_Pin_Dir);
u8 DIO_u8Set_Port_Dir(u8 Copy_u8_Port_ID,u8 Copy_u8_Port_Dir);
u8 DIO_u8Set_Pin_Val(u8 Copy_u8_Port_ID,u8 Copy_u8_Pin_ID,u8 Copy_u8_Pin_Val);
u8 DIO_u8Set_Port_Val(u8 Copy_u8_Port_ID,u8 Copy_u8_Port_Val);
u8 DIO_u8get_Pin_Val(u8 Copy_u8_Port_ID,u8 Copy_u8_Pin_ID,u8 *Copy_u8_Pin_Val);
u8 DIO_u8get_Port_Val(u8 Copy_u8_Port_ID,u8 Copy_u8_Pin_ID,u8 *Copy_u8_Port_Val);
void DIO_voidTogglePin(u8 Copy_u8_Port_ID , u8 Copy_u8Pin_ID);



#endif /* DIO_INTERFACE_H_ */
