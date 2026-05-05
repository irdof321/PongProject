/* 
 * File:   pong.h
 * Author: david.forgione
 *
 * Created on 1. septembre 2020, 15:31
 */
#include <stdint.h>

#ifndef PONG_H
#define	PONG_H



#define EV_TIMEOUT 20
#define EV_IA_UPDATE 50
#define EV_SCORE 51



#define TIME_UPDATE 20
#define TIME_UPDATE_IA 20

uint8_t PongStartID ;
uint8_t ScorePlayer = 0;
uint8_t ScoreIA = 0;
uint8_t level = 1;
uint8_t TimerIdIA ;

#include "ball.h"
#include "player.h"
#include "lcd_highlevel.h"
#include "xf.h"








void pong();
void pongUpdate();
void startTimer();
void UpdateIA();
void DrawScore();
void Score();
void GameOver();
void Win();

#endif	/* PONG_H */

