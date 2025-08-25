/*
 * LCD_interface.h
 *
 *  Created on: Sep 16, 2023
 *      Author: Dell
 */

#ifndef LCD_INTERFACE_H_
#define LCD_INTERFACE_H_

void LCD_void_Init(void);
static void LCD_void_Send_Nibble(u8 nibble);
void LCD_void_Write_Cmd(u8  Copy_u8Cmd);
void LCD_void_Write_Data(u8 Copy_u8Data);
void LCD_void_Write(u8 Copy_u8_Val);
void LCD_void_Write_String(u8 *ptr_string, u8 x_pos, u8 y_pos);
void LCD_void_set_DDRAM_Address(u8 x_pos,u8 y_pos);
void LCD_void_CGRAM_Address(u8 Copy_u8_Address);
void LCD_void_Write_Num(u32 Num , u8 x_pos ,u8 y_pos);

#endif /* LCD_INTERFACE_H_ */
