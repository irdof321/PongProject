/* 
 * File:   wall.h
 * Author: david.forgione
 *
 * Created on 1. septembre 2020, 15:31
 */


#ifndef WALL_H
#define	WALL_H

#define WALL_COLOR 0b0110001100001100 //Wall is Gray

#include <stdint.h>


/****************************************************************************
 ****************************WALL********************************************
 * (x1,y1)
 * ----------
 * |        |           (x1,y1) is the top left coordinates
 * |        |
 * |        |
 * |        |
 * |        |
 * |        |           (x2,y2) is the below right coordinate
 * ---------  (x2,y2)
 ***************************************************************************/

typedef struct {
    uint16_t x1;
    uint16_t y1;
    uint16_t x2;
    uint16_t y2;
}wall;

wall wallLeft;
wall wallRight;
wall wallBelowLeft;
wall wallBelowRight;
wall wallTopLeft;
wall wallTopRight;




/******************************************************************************/
/* FUNCTION     : Draw the wall                                            */
/* INPUT        : The wall                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : Draw a wall                 */
/******************************************************************************/
void Draw_Wall(wall*self);

uint16_t Wall_Get_x1(wall w);

#endif	/* WALL_H */

