#include "ball.h"
#include "lcd_highlevel.h"
#include "player.h"
#include "pong.h"
#include "gpo.h"


/******************************************************************************/
/* FUNCTION     : BALL_init                                         */
/* INPUT        : The ball                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : init a ball                 */
/******************************************************************************/
void BALL_init()
{
    updateBallX= 50;
    updateBallY= 20;
    ball.posX = 120;
    ball.posY = 130;
    ball.moveDown = false;
    ball.moveLeft = false;
    LCD_DrawRect(ball.posX,ball.posY,ball.posX + BALL_WIDTH,ball.posY + BALL_WIDTH,1,BALL_COLOR);
}
/******************************************************************************/
/* FUNCTION     : BALL_draw                                       */
/* INPUT        : a ball                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : draw the ball   self              */
/******************************************************************************/
void BALL_draw()
{
    LCD_DrawRect(ball.posX,ball.posY,ball.posX + BALL_WIDTH,ball.posY + BALL_WIDTH,1,BALL_COLOR);
    if(ball.moveDown)
    {
        LCD_DrawRect(ball.posX,ball.posY-1,ball.posX + BALL_WIDTH,ball.posY ,1,WHITE);
    }else{
        LCD_DrawRect(ball.posX,ball.posY+BALL_WIDTH,ball.posX + BALL_WIDTH,ball.posY+BALL_WIDTH+1 ,1,WHITE);
    }
    if(!ball.moveLeft)
    {
        LCD_DrawRect(ball.posX-1,ball.posY,ball.posX,ball.posY + BALL_WIDTH ,1,WHITE);
    }else{
        LCD_DrawRect(ball.posX+BALL_WIDTH-1,ball.posY,ball.posX + BALL_WIDTH,ball.posY+BALL_WIDTH ,1,WHITE);
    }
}
/******************************************************************************/
/* FUNCTION     : BALL_update                                     */
/* INPUT        : the ball, the new position x and y                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : update the position of the ball     and redraw       */
/******************************************************************************/
void BALL_updateX(uint16_t DX)
{
    
        uint8_t  positionX = ball.posX;
        
        if(positionX ==1 && ball.moveLeft)
        {
            ball.moveLeft=false;
         
        }
        if(positionX+BALL_WIDTH == 240 && (!ball.moveLeft))
        {
            ball.moveLeft=true;
            
        }
        
        if( positionX==player.posX+PLAYER_LENGTH)           //collision going down (+4) is callibrage)
        {
            if((ball.posY<=player.posY)&&(ball.posY>=player.posY-PLAYER_WIDTH))
            {
                ball.moveLeft = false;
            }
        }
        if( (positionX+BALL_WIDTH)==player.posX)           //collision going down (+4) is callibrage)
        {
            if((ball.posY<=player.posY)&&(ball.posY>=player.posY-PLAYER_WIDTH))
            {
                ball.moveLeft = true;
            }
        }  
        
    if((!ball.moveLeft)&&(ball.posX+BALL_WIDTH<240))
    {
        ball.posX +=DX;;
    }
        
    else if((ball.moveLeft)&&(ball.posX>0)){
        ball.posX -=DX;        
    }
    BALL_draw();
    ballTimerX();
}


void BALL_updateY(uint16_t DY)
{    
        uint8_t  positionY = ball.posY;
        
        if(positionY == 250 && ball.moveDown)
        {
            ball.moveDown = false;
            ScorePlayer += 1 ;
            XF_pushEvent(EV_SCORE,false);
        }
        if(positionY == 0)
        {
            ball.moveDown = true;
            ScoreIA += 1 ;
            XF_pushEvent(EV_SCORE,false);
        }
        
        
        if(((positionY==IA.posY-PLAYER_WIDTH+4)))           //collision going down (+4) is callibrage)
        {
            if((ball.posX+BALL_WIDTH>=IA.posX)&&(ball.posX<=IA.posX+PLAYER_LENGTH))
            {
                CollOnPlayers(IA.posX);
                ball.moveDown = false;
                setPWMBuzzer(10);
            }
        }
        if(((ball.posY-BALL_WIDTH-6==player.posY)))  // (-6) is the calibrage  collision going up
        {
            if((ball.posX+BALL_WIDTH>=player.posX)&&(ball.posX<=player.posX+PLAYER_LENGTH))
            {
                CollOnPlayers(player.posX);
                ball.moveDown = true;
                setPWMBuzzer(10);
            }
        }     
        
        if(ball.posY==IA.posY-PLAYER_WIDTH-2 ||ball.posY==player.posY+PLAYER_WIDTH+2){
            setPWMBuzzer(0);
        }
    
    if((ball.moveDown)&&(ball.posY<259)){
        ball.posY +=DY;
    }
    else if((!ball.moveDown)){
        ball.posY -=DY;        
    }
    BALL_draw();
    ballTimerY();
}

void ballTimerX()
{
   BallTimeIDX = XF_scheduleTimer(updateBallX,EV_UPDATE_BALL_X,false);    
}
void ballTimerY()
{
    BallTimeIDY = XF_scheduleTimer(updateBallY,EV_UPDATE_BALL_Y,false);
}

void CollOnPlayers(uint16_t posX)//posX is left pooint of player or IA
{
    if(ball.posX<posX+19)
   {
       if(ball.moveLeft)
       {
           updateBallX = 2*updateBallX;
           //updateBallY = updateBallY/2;
       }else{
           if(updateBallX <= 1){
               updateBallX = 2 ;
           }
           else{
           updateBallX = updateBallX/2;
           //updateBallY = updateBallY*2;
           }
       }
   }  
   if(ball.posX>posX+38)
   {
       if(ball.moveLeft)
       {
           //updateBallX = updateBallX/2;
           if(updateBallX <= 1){
               updateBallX = 2 ;
           }
           else
           {
            updateBallX = updateBallX/2;
            //updateBallY = updateBallY*2;
           }
       }else{
           updateBallX = 2*updateBallX;
       }
   }
}