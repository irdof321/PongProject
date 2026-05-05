/* 
 * File:   gpo.h
 * Author: david.forgione
 *
 * Created on 31. août 2020, 14:59
 */

#ifndef GPO_H
#define	GPO_H
#include <stdint.h>


/******************************************************************************/
/* FUNCTION : GPO_led                                                      */
/* INPUT		: -                */
/* OUTPUT		: -                                                 */
/******************************************************************************/
/* COMMENTS : init the GPIO, but not for tsc and joystick        */
/******************************************************************************/
void GPO_init();

void startBuzzer();
void stopBuzzer();
void setPWMBuzzer(uint8_t duty);


#endif	/* GPO_H */

