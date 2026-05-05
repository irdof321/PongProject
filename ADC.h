/* 
 * File:   ADC.h
 * Author: david.forgione
 *
 * Created on 31. août 2020, 13:10
 */

#ifndef ADC_H
#define	ADC_H


#include <stdint.h>
/******************************************************************************/
/* FUNCTION : ADC_init                                                         */
/* INPUT		: -                                                           */
/* OUTPUT		: -                                                           */
/******************************************************************************/
/* COMMENTS     : Initialise the ADC system                                   */
/******************************************************************************/
void ADC_init();
/******************************************************************************/
/* FUNCTION : ADC_measure                                                      */
/* INPUT		: channel measurement                                          */
/* OUTPUT		: mean value of 30 times measurement on the channel            */
/******************************************************************************/
/* COMMENTS     : measure channel and return the value on the range of a 16 bit number*/
/******************************************************************************/

uint16_t ADC_measure(uint8_t channel);

#endif	/* ADC_H */

