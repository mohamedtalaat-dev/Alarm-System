/*
 * LCD-program.c
 *
 *  Created on: Sep 16, 2023
 *      Author: Dell
 */
#include "STD_TYPES.h"
#include "btt_calc.h"
#include <avr/delay.h>
#include "DIO_interface.h"
#include "LCD_config.h"
#include "LCD_private.h"
#include "LCD_interface.h"

void LCD_void_Init(void){
    // Control pins
    DIO_u8Set_Pin_Dir(LCD_u8_Ctrl_PORT,LCD_u8_Rs_PIN,DIO_u8_output);
    DIO_u8Set_Pin_Dir(LCD_u8_Ctrl_PORT,LCD_u8_Rw_PIN,DIO_u8_output);
    DIO_u8Set_Pin_Dir(LCD_u8_Ctrl_PORT,LCD_u8_Enble_PIN,DIO_u8_output);

    // Data pins (D4-D7)
    DIO_u8Set_Pin_Dir(LCD_u8_Data_PORT,LCD_u8_Data_Pin_4,DIO_u8_output);
    DIO_u8Set_Pin_Dir(LCD_u8_Data_PORT,LCD_u8_Data_Pin_5,DIO_u8_output);
    DIO_u8Set_Pin_Dir(LCD_u8_Data_PORT,LCD_u8_Data_Pin_6,DIO_u8_output);
    DIO_u8Set_Pin_Dir(LCD_u8_Data_PORT,LCD_u8_Data_Pin_7,DIO_u8_output);

    _delay_ms(50); // Wait >40ms after VCC rises to 2.7V

    // Wake up sequence for 4-bit mode
    LCD_void_Send_Nibble(0x03); // Function set (8-bit)
    _delay_ms(5);
    LCD_void_Send_Nibble(0x03); // Repeat
    _delay_us(150);
    LCD_void_Send_Nibble(0x03); // Repeat again
    _delay_us(150);

    LCD_void_Send_Nibble(0x02); // Set to 4-bit mode
    _delay_us(150);

    // Now normal commands in 4-bit mode
    LCD_void_Write_Cmd(0x28); // 4-bit, 2 lines, 5x8 font
    LCD_void_Write_Cmd(0x0C); // Display ON, cursor OFF
    LCD_void_Write_Cmd(0x01); // Clear display
    _delay_ms(2);
    LCD_void_Write_Cmd(0x06); // Entry mode set
}


static void LCD_void_Send_Nibble(u8 nibble) {
	DIO_u8Set_Pin_Val(LCD_u8_Data_PORT,LCD_u8_Data_Pin_4,(nibble>>0)&1);
	DIO_u8Set_Pin_Val(LCD_u8_Data_PORT,LCD_u8_Data_Pin_5,(nibble>>1)&1);
	DIO_u8Set_Pin_Val(LCD_u8_Data_PORT,LCD_u8_Data_Pin_6,(nibble>>2)&1);
	DIO_u8Set_Pin_Val(LCD_u8_Data_PORT,LCD_u8_Data_Pin_7,(nibble>>3)&1);

	DIO_u8Set_Pin_Val(LCD_u8_Ctrl_PORT,LCD_u8_Enble_PIN,DIO_u8_High);
	_delay_us(1);
	DIO_u8Set_Pin_Val(LCD_u8_Ctrl_PORT,LCD_u8_Enble_PIN,DIO_u8_Low);
	_delay_us(100);
}

void LCD_void_Write_Cmd(u8 Copy_u8Cmd){
	DIO_u8Set_Pin_Val(LCD_u8_Ctrl_PORT,LCD_u8_Rs_PIN,DIO_u8_Low);
	DIO_u8Set_Pin_Val(LCD_u8_Ctrl_PORT,LCD_u8_Rw_PIN,DIO_u8_Low);

	// Send high nibble then low nibble
	LCD_void_Send_Nibble(Copy_u8Cmd >> 4);
	LCD_void_Send_Nibble(Copy_u8Cmd & 0x0F);

	_delay_ms(2);
}

void LCD_void_Write_Data(u8 Copy_u8Data){
	DIO_u8Set_Pin_Val(LCD_u8_Ctrl_PORT,LCD_u8_Rs_PIN,DIO_u8_High);
	DIO_u8Set_Pin_Val(LCD_u8_Ctrl_PORT,LCD_u8_Rw_PIN,DIO_u8_Low);

	// Send high nibble then low nibble
	LCD_void_Send_Nibble(Copy_u8Data >> 4);
	LCD_void_Send_Nibble(Copy_u8Data & 0x0F);

	_delay_ms(2);
}

void LCD_void_set_DDRAM_Address(u8 x_pos,u8 y_pos){
	u8 DDRAM_Address;
	if(y_pos == 0)
		DDRAM_Address = 0x00 + x_pos;
	else
		DDRAM_Address = 0x40 + x_pos;

	LCD_void_Write_Cmd(DDRAM_Address | 0x80);
}

void LCD_void_Write_String(u8 *ptr_string, u8 x_pos, u8 y_pos){
	LCD_void_set_DDRAM_Address(x_pos,y_pos);
	while(*ptr_string != '\0'){
		if(x_pos==16 && y_pos==0){
			x_pos=0;
			y_pos=1;
			LCD_void_set_DDRAM_Address(0,1);
		}
		if(x_pos==16 && y_pos==1){
			x_pos=0;
			y_pos=0;
			LCD_void_set_DDRAM_Address(0,0);
		}
		LCD_void_Write_Data(*ptr_string);
		ptr_string++;
		x_pos++;
	}
}

void LCD_void_CGRAM_Address(u8 Copy_u8_Address){
	u8 CGRAM_Address = (0b0100000 | Copy_u8_Address );
	LCD_void_Write_Cmd(CGRAM_Address);
}

void LCD_void_clear(void){
	LCD_void_Write_Cmd(CLEAR_COMMAND);
}

void LCD_void_Write_Num(u32 Num , u8 x_pos ,u8 y_pos){
	u8 Rem , index = 0;
	u8 arr[20];

	if(Num == 0){
		LCD_void_Write_Data('0');
		return;
	}

	while (Num != 0){
		Rem = Num % 10;
		arr[index] = Rem + '0';
		index++;
		Num /= 10;
	}

	LCD_void_set_DDRAM_Address(x_pos,y_pos);

	while(index > 0){
		index--;
		LCD_void_Write_Data(arr[index]);
	}
}
