/* 
 * File:   joystick.h
 * Author: david
 *
 * Created on August 28, 2020, 9:53 AM
 */

#include <xf.h>        // usage of standard types 

#ifndef JOYSTICK_H
#define	JOYSTICK_H

typedef struct {
    uint8_t xValue;
    int8_t yValue;
    
}Joystick;


/**
 *  * init the joystick to the correct pin
 */
void Joystick_init();

#endif	/* JOYSTICK_H */

