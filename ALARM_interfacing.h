/*
 * ALARM_interfacing.h
 *
 *  Created on: Aug 21, 2025
 *      Author: Dell
 */

#ifndef ALARM_INTERFACING_H_
#define ALARM_INTERFACING_H_



#define THRESHOULD    30

#define FLAG_RISE     1
#define FLAG_FALL  0


void ALARM_voidInit(void);
void READ_voidRESTAURANT(void);
void READ_voidHOTEL(void);
void ALARM_UpdateOutputs(void);



#endif /* ALARM_INTERFACING_H_ */
