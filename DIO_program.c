/*
 * DIO_program.c
 *
 *  Created on: Sep 15, 2023
 *      Author: Dell
 */
#include "STD_TYPES.h"
#include "btt_calc.h"
#include "DIO_config.h"
#include "DIO_private.h"
#include "DIO_interface.h"
#include <avr/delay.h>

u8 DIO_u8Set_Pin_Dir(u8 Copy_u8_Port_ID,u8 Copy_u8_Pin_ID,u8 Copy_u8_Pin_Dir)
{
	if((Copy_u8_Port_ID>= DIO_Min_u8_Port_ID)&&(Copy_u8_Port_ID<=DIO_Mox_u8_Port_ID)){


		if((Copy_u8_Pin_ID>=DIO_Min_u8_Port_ID)&&(Copy_u8_Pin_ID<=DIO_Mox_u8_Pin_ID)){

			if((Copy_u8_Pin_Dir==DIO_Min_u8_Port_ID)||(Copy_u8_Pin_Dir==1)){

				switch(Copy_u8_Port_ID){
				case Group_A :
					assign_bit(DIO_u8_DDRA,Copy_u8_Pin_ID,Copy_u8_Pin_Dir);
					break;
				case Group_B :
					assign_bit(DIO_u8_DDRB,Copy_u8_Pin_ID,Copy_u8_Pin_Dir);
					break;
				case Group_C :
					assign_bit(DIO_u8_DDRC,Copy_u8_Pin_ID,Copy_u8_Pin_Dir);
					break;
				case Group_D :
					assign_bit(DIO_u8_DDRD,Copy_u8_Pin_ID,Copy_u8_Pin_Dir);
					break;

				}
			}else{return 1;}

		}else{return 2;}
	}else{return 3;}
	return ok;
}

u8 DIO_u8Set_Port_Dir(u8 Copy_u8_Port_ID,u8 Copy_u8_Port_Dir)
{
	if((Copy_u8_Port_ID>=DIO_Min_u8_Port_ID)&&(Copy_u8_Port_ID<=DIO_Mox_u8_Port_ID)){
		switch(Copy_u8_Port_ID){
		case Group_A :
			assign_bit(DIO_u8_DDRA,Copy_u8_Port_ID,Copy_u8_Port_Dir);
			break;
		case Group_B :
			assign_bit(DIO_u8_DDRB,Copy_u8_Port_ID,Copy_u8_Port_Dir);
			break;
		case Group_C :
			assign_bit(DIO_u8_DDRC,Copy_u8_Port_ID,Copy_u8_Port_Dir);
			break;
		case Group_D :
			assign_bit(DIO_u8_DDRD,Copy_u8_Port_ID,Copy_u8_Port_Dir);
			break;

		}

	}else{return 3;}
	return ok;
}


u8 DIO_u8Set_Pin_Val(u8 Copy_u8_Port_ID,u8 Copy_u8_Pin_ID,u8 Copy_u8_Pin_Val)
{
	if((Copy_u8_Port_ID>=DIO_Min_u8_Port_ID)&&(Copy_u8_Port_ID<=DIO_Mox_u8_Port_ID)){


		if((Copy_u8_Pin_ID>=DIO_Min_u8_Pin_ID )&&(Copy_u8_Pin_ID<=DIO_Mox_u8_Pin_ID )){

			if((Copy_u8_Pin_Val==DIO_u8_Low)||(Copy_u8_Pin_Val==DIO_u8_High)){

				switch(Copy_u8_Port_ID){
				case Group_A :
					assign_bit(DIO_u8_PORTA,Copy_u8_Pin_ID,Copy_u8_Pin_Val);
					break;
				case Group_B :
					assign_bit(DIO_u8_PORTB,Copy_u8_Pin_ID,Copy_u8_Pin_Val);
					break;
				case Group_C :
					assign_bit(DIO_u8_PORTC,Copy_u8_Pin_ID,Copy_u8_Pin_Val);
					break;
				case Group_D :
					assign_bit(DIO_u8_PORTD,Copy_u8_Pin_ID,Copy_u8_Pin_Val);
					break;

				}
			}else{return 1;}

		}else{return 2;}
	}else{return 3;}
	return ok;
}

u8 DIO_u8Set_Port_Val(u8 Copy_u8_Port_ID,u8 Copy_u8_Port_Val)
{
	if((Copy_u8_Port_ID>=DIO_Min_u8_Port_ID)&&(Copy_u8_Port_ID<=DIO_Mox_u8_Port_ID)){

		switch(Copy_u8_Port_ID){
		case Group_A :
			assign_bit(DIO_u8_PORTA,Copy_u8_Port_ID,Copy_u8_Port_Val);
			break;
		case Group_B :
			assign_bit(DIO_u8_PORTB,Copy_u8_Port_ID,Copy_u8_Port_Val);
			break;
		case Group_C :
			assign_bit(DIO_u8_PORTC,Copy_u8_Port_ID,Copy_u8_Port_Val);
			break;
		case Group_D :
			assign_bit(DIO_u8_PORTD,Copy_u8_Port_ID,Copy_u8_Port_Val);
			break;

		}
	}else{return 1;}


	return ok;
}


u8 DIO_u8get_Pin_Val(u8 Copy_u8_Port_ID,u8 Copy_u8_Pin_ID,u8 *Copy_u8_Pin_Val)
{
	if((Copy_u8_Port_ID>=DIO_Min_u8_Port_ID)&&(Copy_u8_Port_ID<=DIO_Mox_u8_Port_ID)){
		switch(Copy_u8_Port_ID){
		case Group_A :
			*Copy_u8_Pin_Val=get_bit(DIO_u8_DDRA,Copy_u8_Pin_ID);
			break;
		case Group_B :
			*Copy_u8_Pin_Val=get_bit(DIO_u8_DDRB,Copy_u8_Pin_ID);
			break;
		case Group_C :
			*Copy_u8_Pin_Val=get_bit(DIO_u8_DDRC,Copy_u8_Pin_ID);
			break;
		case Group_D :
			*Copy_u8_Pin_Val=get_bit(DIO_u8_DDRC,Copy_u8_Pin_ID);
			break;

		}

	}else{return 3;}
	return ok;
}

u8 DIO_u8get_Port_Val(u8 Copy_u8_Port_ID,u8 Copy_u8_Pin_ID,u8 *Copy_u8_Port_Val)
{
	if((Copy_u8_Port_ID>=DIO_Min_u8_Port_ID)&&(Copy_u8_Port_ID<=DIO_Mox_u8_Port_ID)){
		switch(Copy_u8_Port_ID){
		case Group_A :
			*Copy_u8_Port_Val=get_bit(DIO_u8_PORTA,Copy_u8_Pin_ID);
			break;
		case Group_B :
			*Copy_u8_Port_Val=get_bit(DIO_u8_PORTB,Copy_u8_Pin_ID);
			break;
		case Group_C :
			*Copy_u8_Port_Val=get_bit(DIO_u8_PORTC,Copy_u8_Pin_ID);
			break;
		case Group_D :
			*Copy_u8_Port_Val=get_bit(DIO_u8_PORTD,Copy_u8_Pin_ID);
			break;

		}

	}else{return 3;}
	return ok;
}

void DIO_voidTogglePin(u8 Copy_u8_Port_ID , u8 Copy_u8Pin_ID)
{
	switch(Copy_u8_Port_ID)
	{
	case Group_A:
		toggle_bit(DIO_u8_PORTA,Copy_u8Pin_ID);
		break;
	case Group_B:
		toggle_bit(DIO_u8_PORTB,Copy_u8Pin_ID);
		break;

	case Group_C:
			toggle_bit(DIO_u8_PORTC,Copy_u8Pin_ID);
			break;

	case Group_D:
			toggle_bit(DIO_u8_PORTD,Copy_u8Pin_ID);
			break;
	}
}

