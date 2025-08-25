/*
 * LCD_config.h
 *
 *  Created on: Sep 16, 2023
 *      Author: Dell
 */

#ifndef LCD_CONFIG_H_
#define LCD_CONFIG_H_

#define LCD_u8_Ctrl_PORT  Group_C
#define LCD_u8_Rs_PIN   DIO_u8_Pin_0
#define LCD_u8_Rw_PIN   DIO_u8_Pin_1
#define LCD_u8_Enble_PIN  DIO_u8_Pin_2

/*#define LCD_u8_Data_PORT   Group_D
#define LCD_u8_Data_Pin_4  DIO_u8_Pin_3
#define LCD_u8_Data_Pin_5  DIO_u8_Pin_4
#define LCD_u8_Data_Pin_6  DIO_u8_Pin_5
#define LCD_u8_Data_Pin_7  DIO_u8_Pin_6
*/

#define LCD_u8_Data_PORT  Group_D
/*#define LCD_u8_Data_Pin_0  DIO_u8_Pin_7
#define LCD_u8_Data_Pin_1  DIO_u8_Pin_6
#define LCD_u8_Data_Pin_2   DIO_u8_Pin_5
#define LCD_u8_Data_Pin_3  DIO_u8_Pin_4*/
#define LCD_u8_Data_Pin_4  DIO_u8_Pin_3
#define LCD_u8_Data_Pin_5  DIO_u8_Pin_2
#define LCD_u8_Data_Pin_6  DIO_u8_Pin_1
#define LCD_u8_Data_Pin_7  DIO_u8_Pin_0



#define Four_Bit_Mode		0x28
#define CLEAR_COMMAND		0x01
#define CURSOR_OFF			0x0C
#define CURSOR_ON			0x0E
#define SET_CURSOR_LOCATION 0x80



#endif /* LCD_CONFIG_H_ */
