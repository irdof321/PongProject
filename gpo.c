#include "gpo.h"
#include <xc.h>

/******************************************************************************/
/* FUNCTION : GPO_led                                                      */
/* INPUT		: -                */
/* OUTPUT		: -                                                 */
/******************************************************************************/
/* COMMENTS : init the GPIO, but not for tsc and joystick        */
/******************************************************************************/
void GPO_init(){
    // 0 set as output and 1 set as input
    TRISA5 = 0;
    TRISB3 = 0;
    LATA5 = 1 ;
    LATB3 = 1 ;
    GIE = 1;
    INT1IE = 1;
    INTEDG0 = 1;
    
    T0CONbits.T0PS = 0b000;
    TMR0 = 49536;
    T0CONbits.T08BIT = 0;// Set timer to 16 bits
    T0CONbits.T0CS = 0;
    T0CONbits.PSA = 1; //Enable prescaler
    
    /***********************PWM INIT (TIMER 2)****************/
    T2CON = 0XFF;
    PR2 = 0XFF;
    CCPR4L = 0;
    CCP4CON = 0X0F;
    CCPTMRS1 = 0; //SELECT TIMER2
    TRISB0 = 0; //BUZZER OUTPUT
    /*********************************************************/
    
    TMR0IE = 1; //enable timer0 interrupt
    TMR0IF = 0; //set flag timer0 interrupt to 0
    TMR0ON = 1; //start timer 0
    
    LATB3 = 1;  // turn off backlight
    LATA5 = 1;
    
    
}

void setPWMBuzzer(uint8_t duty) //duty 0<duty<100
{
    CCPR4L = (duty*255)/100;
}

void startBuzzer()
{
   TMR2ON = 1; 
}

void stopBuzzer()
{
   TMR2ON = 0; 
}


