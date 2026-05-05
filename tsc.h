//*****************************************************************************
//                                                                             
//*****************************************************************************
#ifndef __TSC_H__                                                         
#define __TSC_H__                                                         
#include <stdint.h>
#include "lcd_highlevel.h"
#include "lcd_lowlevel.h"
#include "ADC.h"

// event define
#define evTSC_PRESSED 10


#define DISPLAY_NHD NHD_24_CF

//*****************************************************************************
// touch ports definitions
//*****************************************************************************

/*CALIBRATION MEASUREMENT*/

#define ZERO_PORT_XR 0


// define Channel for ADC P.295
//YU no ANALOG
#define CHANNEL_XR 0b01010
#define CHANNEL_XL 0b00011
#define CHANNEL_YD 0b00010
//*****************************************************************************
// TSC measures resluts
// The measures on max and min values have to be here.
// These are used to convert from TSC coordiantes to LCD pixel coordinates
//*****************************************************************************
#if (DISPLAY_NHD == NHD_24_SF)
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef VERTICAL_NORMAL
  #define MIN_Y_MEAS  280L
  #define MAX_Y_MEAS  3800L
  #define MIN_X_MEAS  3800L
  #define MAX_X_MEAS  480L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef VERTICAL_INVERTED
  #define MIN_Y_MEAS  3800L
  #define MAX_Y_MEAS  280L
  #define MIN_X_MEAS  380L
  #define MAX_X_MEAS  3800L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef HORIZONTAL_NORMAL
  #define MIN_Y_MEAS  3800L
  #define MAX_Y_MEAS  280L
  #define MIN_X_MEAS  3800L
  #define MAX_X_MEAS  380L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef HORIZONTAL_INVERTED
  #define MIN_Y_MEAS  300L
  #define MAX_Y_MEAS  3800L
  #define MIN_X_MEAS  380L
  #define MAX_X_MEAS  3800L
#endif

//------------------------------------------------------------------------------
#elif (DISPLAY_NHD == NHD_24_CF)
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef VERTICAL_NORMAL
  #define MIN_Y_MEAS  280L
  #define MAX_Y_MEAS  3800L
  #define MIN_X_MEAS  3800L
  #define MAX_X_MEAS  480L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef VERTICAL_INVERTED
  #define MIN_Y_MEAS  3800L
  #define MAX_Y_MEAS  280L
  #define MIN_X_MEAS  380L
  #define MAX_X_MEAS  3800L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef HORIZONTAL_NORMAL
  #define MIN_Y_MEAS  3800L
  #define MAX_Y_MEAS  280L
  #define MIN_X_MEAS  3800L
  #define MAX_X_MEAS  380L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef HORIZONTAL_INVERTED
  #define MIN_Y_MEAS  300L
  #define MAX_Y_MEAS  3800L
  #define MIN_X_MEAS  380L
  #define MAX_X_MEAS  3800L
#endif

//------------------------------------------------------------------------------
#elif (DISPLAY_NHD == NHD_18)
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef VERTICAL_NORMAL
  #define MIN_Y_MEAS  280L
  #define MAX_Y_MEAS  3800L
  #define MIN_X_MEAS  3800L
  #define MAX_X_MEAS  480L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef VERTICAL_INVERTED
  #define MIN_Y_MEAS  3800L
  #define MAX_Y_MEAS  280L
  #define MIN_X_MEAS  380L
  #define MAX_X_MEAS  3800L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef HORIZONTAL_NORMAL
  #define MIN_Y_MEAS  280L
  #define MAX_Y_MEAS  3800L
  #define MIN_X_MEAS  380L
  #define MAX_X_MEAS  3800L
#endif
// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
#ifdef HORIZONTAL_INVERTED
  #define MIN_Y_MEAS  3800L
  #define MAX_Y_MEAS  300L
  #define MIN_X_MEAS  3800L
  #define MAX_X_MEAS  280L
#endif
#endif


/******************************************************************************/
// TSC structure definition
/******************************************************************************/
typedef struct
{
    uint8_t pressed;          // is currently pressed
    uint8_t released;         // has been released
    uint16_t posX;            // current pos X
    uint16_t posY;            // current pos Y
}tsc_t;

extern tsc_t tsc;             // global current tsc status

/******************************************************************************/
/* FUNCTION : tscInit                                                         */
/* INPUT		: -                                                           */
/* OUTPUT		: -                                                           */
/******************************************************************************/
/* COMMENTS     : Initialise the TSC system                                   */
/******************************************************************************/
void TscInit(void);

/******************************************************************************/
/* FUNCTION     : TscUpdate                                                   */
/* INPUT        : -                                                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : After an interrupt, update the current tsc values           */
/******************************************************************************/
void TscUpdate(void);

/******************************************************************************/
/* FUNCTION     : TSC_ButtonExecute                                           */
/* INPUT        : button descriptor                                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : Update the button style and execute functions if any        */
/******************************************************************************/
void TSC_ButtonExecute(btn_t * button, uint8_t index);

/******************************************************************************/
/* FUNCTION     : TSC_SliderExecute                                           */
/* INPUT        : slider descriptor                                           */
/* OUTPUT       : return the current slider value                             */
/* COMMENTS     : Update the slider and execute functions if any              */
/******************************************************************************/
void TSC_SliderExecute(sld_t * slider);

void Tsc_interrupt_mode();

#endif //__TSC_H__