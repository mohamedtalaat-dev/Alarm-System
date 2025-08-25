/*
 * ALARM_program.c
 *
 *  Created on: Aug 21, 2025
 *      Author: Dell
 */
#include "STD_TYPES.h"
#include "btt_calc.h"

#include "DIO_interface.h"
#include "ADC_interface.h"
#include "LCD_interface.h"
#include "EXTI_interface.h"
#include "EXTI_config.h"

#include "ALARM_interfacing.h"

static u16 ADC_Value_r;
static u16 ADC_Value_h;
static u16 Temperature;
static u8 alarmState_r= FLAG_FALL;
static u8 alarmState_h= FLAG_FALL;


void ALARM_voidInit(void)
{
	ADC_void_Init();
	LCD_void_Init();
	EXTI_voidGlobal_En_Dis(Global_Enable);

	DIO_u8Set_Pin_Dir(Group_B,DIO_u8_Pin_0,DIO_u8_output);
	DIO_u8Set_Pin_Dir(Group_B,DIO_u8_Pin_1,DIO_u8_output);
	DIO_u8Set_Pin_Dir(Group_B,DIO_u8_Pin_2,DIO_u8_output);

	ADC_voidCallback_2(READ_voidHOTEL);
	ADC_voidCallback(READ_voidRESTAURANT);



	ADC_StartConversion(channel_0);
	ADC_StartConversion(channel_1);

	for(;;)
	{
		ADC_Value_r=ADC_ReadDataUsingInterrupt();

		ADC_Value_h=ADC_ReadDataUsingInterrupt();

	}

}


void READ_voidRESTAURANT(void)
{
	Temperature = (ADC_Value_r * 4.88) / 10;


	if(Temperature >= THRESHOULD && alarmState_r == FLAG_RISE)
	{
		LCD_void_clear();
		LCD_void_Write_String("FIRE ALARM",0,0);
		LCD_void_Write_String("RESTAURANT",0,2);

		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_0,DIO_u8_High);
		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_1,DIO_u8_High);
		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_2,DIO_u8_High);

		alarmState_r = FLAG_FALL;
	}
	else if((Temperature < THRESHOULD) && (alarmState_r == FLAG_FALL))
	{
		LCD_void_clear();
		LCD_void_Write_String("SAFE",0,0);

		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_0,DIO_u8_Low);
		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_1,DIO_u8_Low);
		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_2,DIO_u8_Low);

		alarmState_r = FLAG_RISE;
	}

	ADC_StartConversion(channel_1);
}

void READ_voidHOTEL(void)
{
	Temperature = (ADC_Value_h * 4.88) / 10;

	if(Temperature >= THRESHOULD && alarmState_h == FLAG_RISE)
	{
		LCD_void_clear();
		LCD_void_Write_String("FIRE ALARM",0,0);
		LCD_void_Write_String("HOTEL",0,2);

		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_0,DIO_u8_High);
		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_1,DIO_u8_High);
		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_2,DIO_u8_High);

		alarmState_h = FLAG_FALL;
	}
	else if(Temperature < THRESHOULD && alarmState_h == FLAG_FALL)
	{
		LCD_void_clear();
		LCD_void_Write_String("SAFE",0,0);

		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_0,DIO_u8_Low);
		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_1,DIO_u8_Low);
		DIO_u8Set_Pin_Val(Group_B,DIO_u8_Pin_2,DIO_u8_Low);

		alarmState_h = FLAG_RISE;
	}
	ADC_StartConversion(channel_0);
}
