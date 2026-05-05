/* 
 * File:   ball.h
 * Author: david.forgione
 *
 * Created on 1. septembre 2020, 15:53
 */

#ifndef BALL_H
#define	BALL_H

#define BALL_COLOR BLACK
#define BALL_WIDTH 10


#define EV_UPDATE_BALL_Y 21
#define EV_UPDATE_BALL_X 22
#include <stdint.h>
#include <stdbool.h>


typedef struct {
    uint16_t posX;
    uint16_t posY;
    bool moveLeft;
    bool moveDown;
}ballPong;
ballPong ball;

uint8_t BallTimeIDX ;
uint8_t BallTimeIDY ;

uint8_t updateBallX = 100;
uint8_t updateBallY = 100;

/******************************************************************************/
/* FUNCTION     : BALL_init                                         */
/* INPUT        : The ball                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : init a ball                 */
/******************************************************************************/
void BALL_init();


/******************************************************************************/
/* FUNCTION     : BALL_draw                                       */
/* INPUT        : a ball                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : draw the ball   self              */
/******************************************************************************/
void BALL_draw();
/******************************************************************************/
/* FUNCTION     : BALL_update                                     */
/* INPUT        : the ball, the new position x and y                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : update the position of the ball and redraw           */
/******************************************************************************/
void BALL_updateX(uint16_t DX);

void BALL_updateY(uint16_t DY);

void ballTimerX();
void ballTimerY();

void CollOnPlayers(uint16_t posX);

#endif	/* BALL_H */

