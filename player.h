/* 
 * File:   player.h
 * Author: david.forgione
 *
 * Created on 1. septembre 2020, 16:03
 */

#ifndef PLAYER_H
#define	PLAYER_H

#define PLAYER_WIDTH 15
#define PLAYER_LENGTH 57
#define STEP_MOVE 10
#define STEP 1

typedef enum direction {Left,Right,Up,Down,No};

#include <stdint.h>
#include <stdbool.h>

typedef struct{
    uint8_t posX;
    uint8_t posY;
    bool moveLeft;     // 1 = moveRight, -1 = moveLeft
}PlayerPong;

PlayerPong player;
PlayerPong IA;

void Player_Init();
void Player_Update();
bool Player_Collision_Wall_Left();
bool Player_Collision_Wall_Right();
void Player_Draw();
void Player_IA_Draw();

#endif	/* PLAYER_H */

