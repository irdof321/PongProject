#include "ADC.h"
#include <xc.h>

#define TIMES_IN_LOOP 2                //power of 2 because divided later and it is quicker (divid by power of 2 = shift otherwise complex calcul)
/******************************************************************************/
/* FUNCTION : ADC_init                                                         */
/* INPUT		: -                                                           */
/* OUTPUT		: -                                                           */
/******************************************************************************/
/* COMMENTS     : Initialise the ADC system                                   */
/******************************************************************************/
void ADC_init()
{
    /*ADC config from p.288 in DataSheet*/
    ADCON0bits.ADON = 1;                            //Switch on Operator
    ADCON2bits.ADFM = 1;                            // Right justified bits
    ADCON2bits.ACQT = 0b010;                        // Acquisition Time select bits , 0b010 =  A NOTER
    ADCON2bits.ADCS = 0b110;                        // Conversion Clock Select bits , 0b100 = fosc/64 because we run 64 MHz
}
/******************************************************************************/
/* FUNCTION : ADC_measure                                                        */
/* INPUT		: channel measurement                                                           */
/* OUTPUT		: mean value of 30 times measurement on the channel                                                         */
/******************************************************************************/
/* COMMENTS     : measure channel and return the value on the range of a 16 bit number                                 */
/******************************************************************************/
uint16_t ADC_measure(uint8_t channel)
{
    uint16_t i = 0;
    uint32_t value = 0;
    ADCON0bits.CHS = channel;                       //Select the right channel
    for(i = 0; i< TIMES_IN_LOOP ; i++){             //16 times loop for have the mean of the measure and icrease accuracy
        ADCON0bits.GODONE = 1;                      //start ADC
        while(ADCON0bits.GODONE==1){}               // wait that the measurement is finished
        value += ADRES;
    }

    value = value/TIMES_IN_LOOP; //divide to have the mean value
      return (uint16_t) value ; ;                         //return the value on 16 bits for less data
}
