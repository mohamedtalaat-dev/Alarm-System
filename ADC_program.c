/*DCDCDC_DC_
 * ADC_program.c
 *
 *  Created on: Oct 20, 2023
 *      Author: Dell
 */
#include "btt_calc.h"
#include "STD_TYPES.h"

#include "DIO_interface.h"
#include "ADC_interface.h"
#include "ADC_config.h"
#include "ADC_private.h"


void(*ADC_Callback)(u16)=0;
void(*ADC_Callback_2)(u16)=0;

u8 Current_Channel=0;


void ADC_void_Init(void){
#if Voltage_Reference_Selection == AVCC_WithExternalCap

	set_bit(ADC_u8_ADMUX,REFS0_ADMUX);
	clear_bit(ADC_u8_ADMUX,REFS1_ADMUX);
	//Enable ADC
	set_bit(ADC_u8_ADCSRA,ADEN_ADCSRA);

	clear_bit(ADC_u8_ADCSRA,ADPS0_ADCSRA);
	set_bit(ADC_u8_ADCSRA,ADPS1_ADCSRA);
	set_bit(ADC_u8_ADCSRA,ADPS2_ADCSRA);
	//CLEAR INTERRUPT FLAG
	set_bit(ADC_u8_ADCSRA,ADIF_ADCSRA);
	//DISABLE INTERRUPT
	clear_bit(ADC_u8_ADCSRA,ADIE_ADCSRA);




#elif Voltage_Reference_Selection == AREF_InternalVrefturnedoff

	clear_bit(ADC_u8_ADMUX,REFS0_ADMUX);
	clear_bit(ADC_u8_ADMUX,REFS1_ADMUX);

	set_bit(ADC_u8_ADCSRA,ADEN_ADCSRA);
	clear_bit(ADC_u8_ADCSRA,ADPS0_ADCSRA);
	set_bit(ADC_u8_ADCSRA,ADPS1_ADCSRA);
	set_bit(ADC_u8_ADCSRA,ADPS2_ADCSRA);
	//CLEAR INTERRUPT FLAG
	set_bit(ADC_u8_ADCSRA,ADIF_ADCSRA);
	//DISABLE INTERRUPT
	clear_bit(ADC_u8_ADCSRA,ADIE_ADCSRA);


#elif Voltage_Reference_Selection == Reserved

	clear_bit(ADC_u8_ADMUX,REFS0_ADMUX);
	set_bit(ADC_u8_ADMUX,REFS1_ADMUX);
	//Enable ADC
	set_bit(ADC_u8_ADCSRA,ADEN_ADCSRA);
	clear_bit(ADC_u8_ADCSRA,ADPS0_ADCSRA);
	set_bit(ADC_u8_ADCSRA,ADPS1_ADCSRA);
	set_bit(ADC_u8_ADCSRA,ADPS2_ADCSRA);
	//CLEAR INTERRUPT FLAG
	set_bit(ADC_u8_ADCSRA,ADIF_ADCSRA);
	//DISABLE INTERRUPT
	clear_bit(ADC_u8_ADCSRA,ADIE_ADCSRA);



#elif Voltage_Reference_Selection ==  Internal_VoltageRef

	set_bit(ADC_u8_ADMUX,REFS0_ADMUX);
	set_bit(ADC_u8_ADMUX,REFS1_ADMUX);
	//Enable ADC
	set_bit(ADC_u8_ADCSRA,ADEN_ADCSRA);
	clear_bit(ADC_u8_ADCSRA,ADPS0_ADCSRA);
	set_bit(ADC_u8_ADCSRA,ADPS1_ADCSRA);
	set_bit(ADC_u8_ADCSRA,ADPS2_ADCSRA);
	//CLEAR INTERRUPT FLAG
	set_bit(ADC_u8_ADCSRA,ADIF_ADCSRA);
	//DISABLE INTERRUPT
	clear_bit(ADC_u8_ADCSRA,ADIE_ADCSRA);



#endif

}

void ADC_StartConversion(u8 channel) {
	if(channel < channel_7) {
		// Clear previous channel selection
		ADC_u8_ADMUX &= ADC_CHANNEL_MASK;
		// Select channel
		ADC_u8_ADMUX |= channel;

		// Start conversion
		set_bit(ADC_u8_ADCSRA, ADSC_ADCSRA);


	}

}


u16 ADC_ReadDataUsingPolling (void)
{
	while(get_bit(ADC_u8_ADCSRA, ADIF_ADCSRA) == 0);

	/* Clear flag */
	set_bit(ADC_u8_ADCSRA, ADIF_ADCSRA);

	/* Return result */
	return ADC_u16_ADC;

}

u16 ADC_ReadDataUsingInterrupt(void)
{
	/* Enable ADC interrupt */
	set_bit(ADC_u8_ADCSRA, ADIE_ADCSRA);

	/* Conversion result will be read inside ISR via callback */
	return ADC_u16_ADC; // optional: return last result
}


void ADC_voidCallback(void(*Func)(u16))
{
	ADC_Callback=Func;

}
void ADC_voidCallback_2(void(*Func)(u16))
{
	ADC_Callback_2=Func;

}


void __vector_16(void) __attribute__((signal, used, externally_visible));

void __vector_16(void)
{
	  u16 result = ADC_ReadDataUsingInterrupt();  // get conversion result

    if(Current_Channel == 0) // HOTEL
    {
        if(ADC_Callback) ADC_Callback(result);
        Current_Channel = 1;
    }
    else // REST
    {
        if(ADC_Callback_2) ADC_Callback_2(result);
        Current_Channel = 0;
    }

    // Start next conversion automatically
    ADC_StartConversion(Current_Channel);
}

