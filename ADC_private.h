/*
 * ADC_private.h
 *
 *  Created on: Oct 20, 2023
 *      Author: Dell
 */

#ifndef ADC_PRIVATE_H_
#define ADC_PRIVATE_H_

#define ADC_u8_ADMUX *((volatile u8*)0x27)
#define ADC_u8_ADCSRA *((volatile u8*)0x26)
#define ADC_u16_ADC   *((volatile u16*)0x24)
#define ADC_u8_SFIOR *((volatile u8*)0x50)



#define REFS0_ADMUX    			6
#define REFS1_ADMUX    			7
/*--------------------------------------------*/
#define ADEN_ADCSRA             7
#define ADSC_ADCSRA   		 	6
#define ADIF_ADCSRA             4
#define ADIE_ADCSRA 			3
#define ADPS0_ADCSRA            0
#define ADPS1_ADCSRA            1
#define ADPS2_ADCSRA            2


#define   AREF_InternalVrefturnedoff  		0
#define   AVCC_WithExternalCap  			1
#define   Reserved    						2
#define   Internal_VoltageRef				3


#endif /* ADC_PRIVATE_H_ */
