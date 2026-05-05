/******************************************************************************/
/* FILENAME	: stmpe811.c                                                      */
/*----------------------------------------------------------------------------*/
/* GOAL		: Offers the high level function for the touch control            */
/******************************************************************************/
#include <pic18.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "tsc.h"
#include "lcd_highlevel.h"
#include "lcd_lowlevel.h"
#include "xf.h"

//define the calibration value for touch display

#define MIN_X 110
#define MIN_Y 130
#define MAX_X 720
#define MAX_Y 760
#define NB_X_PIXEL 240
#define NB_Y_PIXEL 320




tsc_t tsc;                  // global structure for tsc status
volatile uint8_t dummy;

/******************************************************************************/
/* FUNCTION : tscInit                                                         */
/* INPUT		: -                                                           */
/* OUTPUT		: -                                                           */
/******************************************************************************/
/* COMMENTS     : Initialise the TSC controller                               */
/******************************************************************************/
void TscInit(void)
{
    //SET PIN CONFIG
    /************************************
     The pins are configured to allow to detect if the screen is touched or not,
     * XR generated an interrupt 
     * A2 = YD
     * A4 = YU
     * A3=XR
     * B1=XL
     */
    TRISA3 = 1; //A3 INPUT , XL ON TOUCHSCREEN
    TRISA2 = 0; // A2 SET AS AN OUPUT , YD
    TRISA4 = 0; // A4 SET AS AN OUPUT , YU
    TRISB1 = 1; // B1 SET AS AN INPUT, XR
    
    LATA2 = 0;//SET GND
    LATA4 = 0;// SET GND
    INTCON2bits.RBPU = 0;
    WPUB1 = 1; //PULL UP ON PIN B1
    
    
}

/******************************************************************************/
/* FUNCTION     : TscUpdate                                                   */
/* INPUT        : -                                                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : After an interrupt, update the current tsc values           */
/******************************************************************************/
void TscUpdate(void)
{
    TscInit();
    
    if (PORTBbits.RB1 != 1){
        

        tsc.pressed = 1;
        // take measure 
        // first measure x position, it means set x with gnd and vdd and take measure on y
        
        
        /***START X POSITION CALCUL********************************************/
        TRISA3 = 0;                                                             //A3 AS AN OUTPUT
        TRISB1 = 0;                                                             //B1 AS an Output
        WPUB1 = 0;                                                              //Disable pull up on port B1
        TRISA2 = 1;                                                             // YD as an input
        TRISA4= 1;                                                              // YU  as an input
        LATA3 = 0;
        LATB1 = 1; 
        ANSELAbits.ANSA2 = 1;

        
        /**********************************************************************
         if the finger is more right than the ball then send evRight
         * otherwise send evLeft
         * same mind for y         
         */
        uint16_t xMeasure = ADC_measure(CHANNEL_YD);
        uint32_t inXmeasure = xMeasure - MIN_X;
        inXmeasure = (inXmeasure * 100) / 610;
        
        tsc.posX =  (uint16_t) (NB_X_PIXEL * inXmeasure);
        tsc.posX = tsc.posX/100;
        
        
        /***START Y POSITION CALCUL********************************************/
        TRISA3 = 1;
        TRISB1 = 1;
        TRISA2 = 0;
        TRISA4 = 0;
        LATA2 = 0;
        LATA4 = 1;
        ANSELBbits.ANSB1 = 1;
        
        uint16_t yMeasure = ADC_measure(CHANNEL_XR);
        uint32_t inYmeasure = yMeasure - MIN_Y;
        inYmeasure = (inYmeasure * 100) / 610;
        
        inYmeasure =  (NB_Y_PIXEL * inYmeasure);
        inYmeasure = inYmeasure/100;
        if(inYmeasure >350){        
             tsc.posY = 320;
        }else{
            tsc.posY = 320 -( (uint16_t) inYmeasure);
        }
          
        //XF_pushEvent(evTSC_PRESSED,false);
    }else{
        
     
        tsc.released = 1;
        
        tsc.pressed = 0;        
    }
    
    ANSELAbits.ANSA2 = 0;
    ANSELBbits.ANSB1 = 0;
    TscInit();
}

/******************************************************************************/
/* FUNCTION     : TscOnSleep                                                  */
/* INPUT        : -                                                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : After an interrupt, update the current tsc values           */
/******************************************************************************/


/******************************************************************************/
/* FUNCTION     : TSC_ButtonExecute                                           */
/* INPUT        : button descriptor                                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : Update the button style and execute functions if any        */
/******************************************************************************/
void TSC_ButtonExecute(btn_t * button, uint8_t index)
{
      if(tsc.pressed == 1)
      {
        if(LCD_InButton(button,tsc.posX,tsc.posY) == 1)
        // EVENT BUTTON PRESSED
        {
          if(button->fpPress != NULL)
            button->fpPress(button->index);
        }
        if(button->pressed == 0)
        {
          if(LCD_InButton(button,tsc.posX,tsc.posY) == 1)
          {
            button->pressed = 1;
            LCD_ButtonUpdate(button);

          }
        }
        else
        {
          if(LCD_InButton(button,tsc.posX,tsc.posY) == 0)
          {
            if(button->fpOut != NULL)
                button->fpOut(button->index);
            button->pressed = 0;
            LCD_ButtonUpdate(button);
          }
        }
      }
      if(tsc.released == 1)
      {
        if(LCD_InButton(button,tsc.posX,tsc.posY) == 1)
        {
          tsc.released = 0;
          button->pressed = 0;
          LCD_ButtonUpdate(button);
          if(button->fpReleased != NULL)
            button->fpReleased(button->index);
          // EVENT BUTTON RELEASED

        }
      }
}

/******************************************************************************/
/* FUNCTION     : TSC_SliderExecute                                           */
/* INPUT        : slider descriptor                                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : Update the slider and execute functions if any              */
/******************************************************************************/
void TSC_SliderExecute(sld_t * slider)
{
  if(tsc.pressed == 1)
  {
    if(LCD_InSlider(slider,tsc.posX,tsc.posY) == 1)
    // EVENT BUTTON PRESSED
    {
      slider->value = ((tsc.posX - slider->posX) * slider->steps)/ slider->width;
      LCD_SliderUpdate(slider);
      if(slider->fpPress != NULL)
        slider->fpPress();
    }
  }
}


void Tsc_interrupt_mode()
{
    ANSELBbits.ANSB1 = 0;
    TRISB1 = 1;
    TRISB3 = 0;
    TRISA2 = 0;
    TRISA4 = 0;
    WPUB1 = 1;
    __delay_ms(50);
}