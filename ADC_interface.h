/*
 * ADC_interface.h
 *
 *  Created on: Oct 20, 2023
 *      Author: Dell
 */

#ifndef ADC_INTERFACE_H_
#define ADC_INTERFACE_H_

#define channel_0 DIO_u8_Pin_0
#define channel_1 DIO_u8_Pin_1
#define channel_2 DIO_u8_Pin_2
#define channel_3 DIO_u8_Pin_3
#define channel_4 DIO_u8_Pin_4
#define channel_5 DIO_u8_Pin_5
#define channel_6 DIO_u8_Pin_6
#define channel_7 DIO_u8_Pin_7







void ADC_void_Init(void);
void ADC_StartConversion(u8 channel);
u16 ADC_ReadDataUsingPolling (void) ;
u16 ADC_ReadDataUsingInterrupt(void);

void ADC_voidCallback(void(*Func)(u16));
void ADC_voidCallback_2(void(*Func)(u16));
void __vector_16(void);

#endif /* ADC_INTERFACE_H_ */
