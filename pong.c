#include "pong.h"
#include "tsc.h"
#include "menu.h"
#include <stdio.h>
extern const FONT_INFO arialRoundedMTBold18ptFontInfo ;
void pong()
{
    //draw player
    tsc.pressed = 0;
    LCD_Fill(WHITE);
    updateBallY = updateBallY/level;
    Player_Init();
    Player_Draw(); 
    LCD_DrawRect(0,263,240,265,1,BLACK);
    LCD_DrawRect(0,265,240,340,1,DARK_GREEN);
    DrawScore();
    BALL_init();
    //startTimer();
    pongUpdate();
    ballTimerX();
    ballTimerY();
    UpdateIA();
}

void pongUpdate()
{        
    if(tsc.pressed==1)
    {
        if((tsc.posX>player.posX+PLAYER_LENGTH)&&(player.posX+PLAYER_LENGTH<239) ){ //GAUCHE
            player.posX+=STEP;
            player.moveLeft = false ;         
           
        }
        else if((tsc.posX<player.posX)&&(player.posX>1) )
        {
          player.posX-=STEP;
          player.moveLeft = true ;
        }
        
    }      
    startTimer();
    Player_Draw();
}

void startTimer(){
    PongStartID = XF_scheduleTimer(TIME_UPDATE,EV_TIMEOUT,false);
}

void UpdateIA()
{
    /************************IA UPDATE*****************************************/
    if(ball.moveDown){
        if((IA.posX+(PLAYER_LENGTH/2) >= ball.posX + BALL_WIDTH) && (IA.posX>1) )//&& ball.moveLeft)
        {
            IA.posX-=1;
            IA.moveLeft = true;
            Player_IA_Draw();
        }
        else if ((IA.posX+(PLAYER_LENGTH/2) <ball.posX) && (IA.posX+PLAYER_LENGTH<239) )//&& (!ball.moveLeft) )
        {
            IA.posX+=1;
            IA.moveLeft = false;
            Player_IA_Draw();
        }   
        
         
    }
    /******************************************************************/
   TimerIdIA= XF_scheduleTimer(TIME_UPDATE_IA,EV_IA_UPDATE,false);    
   
}

void DrawScore()
{
    LCD_DrawRect(ball.posX,ball.posY,ball.posX+BALL_WIDTH,ball.posY+BALL_WIDTH,1,WHITE);
    uint8_t txtScore [30];
    sprintf(txtScore,"%d - %d",ScorePlayer,ScoreIA);
    LCD_DrawText(txtScore,&arialRoundedMTBold18ptFontInfo,A_CENTER,120,280,YELLOW,BLACK);
}

void Score()
{
    XF_unscheduleTimer(BallTimeIDX,false);
    XF_unscheduleTimer(BallTimeIDY,false);
    XF_unscheduleTimer(PongStartID,false);
    XF_unscheduleTimer(TimerIdIA,false);
    DrawScore();
    bool go = true ;
    if(ScorePlayer == 5)
    {
        LCD_DrawText("WIN",&arialNarrow_12ptFontInfo,A_CENTER,120,130,YELLOW,BLACK );
        level = 1;
        ScoreIA = 0 ;
        ScorePlayer = 0 ;
        while(go){
        TscUpdate();   
        if(tsc.pressed){
            if(tsc.released){
                go = false ;
            }
        }
    }
        XF_pushEvent(EV_MENU,false);
    }
    else if (ScoreIA == 5)
    {
        LCD_DrawText("LOSE",&arialNarrow_12ptFontInfo,A_CENTER,120,130,YELLOW,BLACK );
        level = 1;
        ScoreIA = 0 ;
        ScorePlayer = 0 ;
        while(go){
        TscUpdate();   
        if(tsc.pressed){
            if(tsc.released){
                go = false ;
            }
        }
    }
        XF_pushEvent(EV_MENU,false);
    }
    else
    {
    LCD_DrawText("TOUCH THE SCREEN",&arialNarrow_12ptFontInfo,A_CENTER,120,130,YELLOW,BLACK );
    while(go){
        TscUpdate();   
        if(tsc.pressed){
            if(tsc.released){
                go = false ;
            }
        }
    }
    tsc.pressed = 0 ;
    LCD_DrawText("TOUCH THE SCREEN",&arialNarrow_12ptFontInfo,A_CENTER,120,130,WHITE,WHITE );
    updateBallX = 100;    
    updateBallY = 80;
    BALL_init();
    startTimer();
    ballTimerX();
    ballTimerY();
    UpdateIA();
    }
}

