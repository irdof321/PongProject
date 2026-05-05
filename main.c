/*
 * File:   main.c
 * Author: you
 *
 * Created on 28. july 2020, 10:15
 */

#define NULL 0
/**
 * event list
 */





// default size button

#define BUTTON_SIZE 20


#define evTest 100


/**
 * 
 * 
 */

#define STD_WIDTH_BUTTON 10
#define STD_HEIGHT_BUTTON 10    
#define EV_UPDATE_TSC 25

#define TIME_UPDATE_TSC  50
#define TIME_BEFORE_SLEEP 2000

//uint8_t TimerIdSleep ;


<<<<<<< HEAD
#include <xc.h>
#include "xf.h"
=======
//#include <xc.h>
//#include "xf.h"
>>>>>>> 897ad555524898bff9da9945d5557ae502e5eef6
#include "menu.h"
#include "gpo.h"
//#include "lcd_highlevel.h"
//#include "lcd_lowlevel.h"
#include "tsc.h"
#include "wall.h"
#include "pong.h"



void main(void) {
    
    PLLEN = 1;            // activate PLL x4                                        
    OSCCON = 0b01110000;  // for 64MHz cpu clock (default is 8MHz)     
    ADC_init();
    LCD_Init();
    GPO_init();
    XF_init();
    LCD_Fill(YELLOW);
    TscInit();
    

    
    

    
    /*****TSC TIMER INIT*************************/
    XF_scheduleTimer(TIME_UPDATE_TSC,EV_UPDATE_TSC,false);
    
    
    //DEBUG WITH BUZZER
    TRISA0 = 0;
   
    
    
    /****************************************************************************
     **********************GAME DISPLAY INIT**************************************
     *  **************************************************************************/
    
    
   //LCD_ButtonDraw(&bLeft);
  
    XF_pushEvent(EV_MENU,false);
  
    while(1){
        Event onEv;
        onEv = XF_popEvent(false);
        
        
        
        switch (onEv){
            case NULLEVENT :{
                                
                break;
            } 
            case EV_SLEEP :
            {
                LCD_PowerOff(); 
                Tsc_interrupt_mode();
                IDLEN = 0 ;
                TRISA = 0xFF ;
                PR2 = 0;
                WPUB1 = 1;
                TRISB1 = 1;
                INT0IE = 1;
                SLEEP();
                RESET();
                break;
            }
            case EV_MENU :
            {
                LCD_Fill(YELLOW);
                MainMenu();
                break ; 
            }
            case EV_START : 
            {
               // LCD_Fill(WHITE);
                pong();
                //look what is pressed !!!
                break ;
            }
            case EV_LEVEL:
            {
                LCD_Fill(ORANGE);                
                LevelMenu();
                //look what is pressed !!!
                break ;  
            }
           
            case evTest2 :
            {                
                LCD_Fill(BLUE);
                break ;
            }
            case EV_TIMEOUT :
            {
                pongUpdate();
                break;
            }
            case EV_UPDATE_BALL_X:
            {
                BALL_updateX(1);
                break;
            }
            case EV_UPDATE_BALL_Y :
            {
                BALL_updateY(1);
                break;
            }
            case EV_UPDATE_TSC :
            {
                TscUpdate();
                XF_scheduleTimer(TIME_UPDATE_TSC,EV_UPDATE_TSC,false);
                break;
            }
            case EV_IA_UPDATE:
            {
                UpdateIA();
                break;
            }
            case EV_SCORE :
            {
                Score();
                break;
            }
            case EV_LEVEL_1:
            {
                level = 1;
                MainMenu();
                break;
            }
            case EV_LEVEL_2:
            {
                level = 2;
                MainMenu();
                break;
            }
            case EV_LEVEL_3:
            {
                level = 3;
                MainMenu();
                break;
            }
            case EV_LEVEL_4:
            {
                level = 4;
                MainMenu();
                break;
            }

            default :
            {
                break ;
            }
            
            
            
        }
        
           }
    

   
    
}
