/*
 * EXTI_program.c
 *
 *  Created on: Oct 6, 2023
 *      Author: Dell
 */
#include "btt_calc.h"
#include "STD_TYPES.H"
#include "DIO_interface.h"
#include "EXTI_config.h"
#include "EXTI_private.h"
#include "EXTI_interface.h"
#include "avr/interrupt.h"


#define NULL 0

void (*EXTI0_Callback) (void) = NULL;
void (*EXTI1_Callback) (void) = NULL;
void (*EXTI2_Callback) (void) = NULL;


void EXTI_void_Enable(u8 Copy_u8INT_Index){
	switch(Copy_u8INT_Index){
	case EXTI_u8_INT0: set_bit(EXTI_u8_GICR,EXTI_u8_INT0_EN_Dis_Bit);
	break;
	case EXTI_u8_INT1: set_bit(EXTI_u8_GICR,EXTI_u8_INT1_EN_Dis_Bit);
	break;
	case EXTI_u8_INT2: set_bit(EXTI_u8_GICR,EXTI_u8_INT2_EN_Dis_Bit);
	break;


	}
}

void EXTI_void_Disable(u8 Copy_u8INT_Index){
	switch(Copy_u8INT_Index){
	case EXTI_u8_INT0: clear_bit(EXTI_u8_GICR,EXTI_u8_INT0_EN_Dis_Bit);
	break;
	case EXTI_u8_INT1: clear_bit(EXTI_u8_GICR,EXTI_u8_INT1_EN_Dis_Bit);
	break;
	case EXTI_u8_INT2: clear_bit(EXTI_u8_GICR,EXTI_u8_INT2_EN_Dis_Bit);
	break;


	}
}
void EXTI_void_set_level(u8 Copy_u8INT_index,u8 Copy_u8INT_level){
	switch(Copy_u8INT_index){
	case EXTI_u8_INT0:assign_bit(EXTI_u8_MCUCR,0,get_bit(Copy_u8INT_level,0));
	assign_bit(EXTI_u8_MCUCR,1,get_bit(Copy_u8INT_level,1));
	break;
	case EXTI_u8_INT1:assign_bit(EXTI_u8_MCUCR,2,get_bit(Copy_u8INT_level,2));
	assign_bit(EXTI_u8_MCUCR,3,get_bit(Copy_u8INT_level,3));
	break;
	case EXTI_u8_INT2: assign_bit(EXTI_u8_MCUCSR,6,Copy_u8INT_level);
	break;
	}
}

void EXTI_voidGlobal_En_Dis(u8 Copy_u8_En_Dis){
	assign_bit(EXTI_u8_SREG,7,Copy_u8_En_Dis);


}

void EXTI_voidClearFlag (u8 Copy_u8INT_Index )
{
	if((Copy_u8INT_Index <= EXTI_u8_INT2))
	{
		switch (Copy_u8INT_Index)
		{
		case EXTI_u8_INT0:
			set_bit(EXTI_u8_GIFR,EXTI_u8_INT0_EN_Dis_Bit);
			break;
		case EXTI_u8_INT1:
			set_bit(EXTI_u8_GIFR,EXTI_u8_INT1_EN_Dis_Bit);
			break;
		case EXTI_u8_INT2:
			set_bit(EXTI_u8_GIFR,EXTI_u8_INT2_EN_Dis_Bit);
			break;
		}
	}
}
void EXTI_voidSet_Call_Back(u8  Copy_u8_INT_index, void(*powercallback)(void)){
	if((Copy_u8_INT_index <= EXTI_u8_INT2) && (powercallback != NULL))
		{
			switch (Copy_u8_INT_index)
			{
			case EXTI_u8_INT0:
				EXTI0_Callback = powercallback;
				break;
			case EXTI_u8_INT1:
				EXTI1_Callback = powercallback;
				break;
			case EXTI_u8_INT2:
				EXTI2_Callback = powercallback;
				break;
			}
		}


}

/*void __vector_1(void)__attribute__((signal));
void __vector_1(void){
if (EXTI0_Callback != NULL)
{
	EXTI0_Callback();
}
}
void __vector_2(void)__attribute__((signal));
void __vector_2(void){
	if (EXTI2_Callback != NULL)
	{
		EXTI2_Callback();
	}
}

void __vector_3(void)__attribute__((signal));
void __vector_3(void){
	if (EXTI2_Callback != NULL)
	{
		EXTI2_Callback();
	}
}*/


