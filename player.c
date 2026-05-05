#include "player.h"
#include "lcd_highlevel.h"
#include "wall.h"
#include "pong.h"


#define PLAYER_COLOR BLUE
#define IA_COLOR RED
#define Y_MIDDLE_GAME 110
#define Y_MIN_GAME 30

void Player_Init(){
    player.posX = 80;
    player.posY = 20;
    IA.posX = 80;
    IA.posY = 220;
    LCD_DrawRect(player.posX,player.posY,player.posX + PLAYER_LENGTH,player.posY + PLAYER_WIDTH,1,PLAYER_COLOR);
    LCD_DrawRect(IA.posX,IA.posY,IA.posX + PLAYER_LENGTH,IA.posY + PLAYER_WIDTH,1,IA_COLOR);
}
void Player_Update()
{
}

bool Player_Collision_Wall_Left()
{
    if(player.posX>=wallLeft.x2)
    {
        return true;
    }
    return false;
}
bool Player_Collision_Wall_Right()
{
    if(player.posX<=wallRight.x1)
    {
        return true;
    }
    return false;
}

void Player_Draw()
{
    
    if(!player.moveLeft){
        LCD_DrawRect(player.posX-1,player.posY,player.posX ,player.posY + PLAYER_WIDTH,1,WHITE);
        LCD_DrawRect(player.posX,player.posY,player.posX + PLAYER_LENGTH,player.posY + PLAYER_WIDTH,1,PLAYER_COLOR);
    }
    else{
        LCD_DrawRect(player.posX + PLAYER_LENGTH,player.posY,player.posX + PLAYER_LENGTH + 1,player.posY + PLAYER_WIDTH,1,WHITE);
        LCD_DrawRect(player.posX,player.posY,player.posX +PLAYER_LENGTH ,player.posY + PLAYER_WIDTH,1,PLAYER_COLOR);
    }
    

}

void Player_IA_Draw()
{
    if(!IA.moveLeft){
        LCD_DrawRect(IA.posX-STEP,IA.posY,IA.posX ,IA.posY + PLAYER_WIDTH,1,WHITE);
        LCD_DrawRect(IA.posX,IA.posY,IA.posX + PLAYER_LENGTH,IA.posY + PLAYER_WIDTH,1,IA_COLOR);
    }
    else{        
        LCD_DrawRect(IA.posX,IA.posY,IA.posX +PLAYER_LENGTH ,IA.posY + PLAYER_WIDTH,1,IA_COLOR);
        LCD_DrawRect(IA.posX + PLAYER_LENGTH,IA.posY,IA.posX + PLAYER_LENGTH + STEP,IA.posY + PLAYER_WIDTH,1,WHITE);
    }
}