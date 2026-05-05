
#include "menu.h"
#include "lcd_highlevel.h"
#include "tsc.h"
#include "gpo.h"

#include <stdbool.h>
#include <stdint.h>

#define NULL 0






void evSleep()
{
    XF_pushEvent(EV_SLEEP,false);
}

void evStart()
{
    XF_pushEvent(EV_START,false);
}

void evOptionLevel()
{
   XF_pushEvent(EV_LEVEL,false); 
}
void LevelMenu()
{
    
    btn_t bl1;
    btn_t bl2;
    btn_t bl3;
    btn_t bl4;
    LCD_ButtonCreate(20,50,200,48,GRAY,WHITE,"level 1",&arialNarrow_12ptFontInfo,NULL,NULL,NULL,&bl1,2);
    LCD_ButtonCreate(20,100,200,48,GRAY,WHITE,"level 2",&arialNarrow_12ptFontInfo,NULL,NULL,NULL,&bl2,3);
    LCD_ButtonCreate(20,150,200,48,GRAY,WHITE,"level 3",&arialNarrow_12ptFontInfo,NULL,NULL,NULL,&bl3,4);
    LCD_ButtonCreate(20,200,200,48,GRAY,WHITE,"level 4",&arialNarrow_12ptFontInfo,NULL,NULL,NULL,&bl4,5);
    LCD_ButtonDraw(&bl1);
    LCD_ButtonDraw(&bl2);
    LCD_ButtonDraw(&bl3);
    LCD_ButtonDraw(&bl4);
    
    bool main = true;
    tsc.pressed = 0;
    
    while(main){
        
        TSC_ButtonExecute(&bl1, 2);
        TSC_ButtonExecute(&bl2, 3);
        TSC_ButtonExecute(&bl3, 4);
        TSC_ButtonExecute(&bl4, 5);
        TscUpdate();
        if(bl1.pressed==1)
        {
            XF_pushEvent(EV_LEVEL_1,false);
            main = false ;
        }
        else if(bl2.pressed==1)
        {
            XF_pushEvent(EV_LEVEL_2,false);
            main = false ;
        }
        else if(bl3.pressed==1)
        {
            XF_pushEvent(EV_LEVEL_3,false);
            main = false ;
        }
        else if(bl4.pressed==1)
        {
            XF_pushEvent(EV_LEVEL_4,false);
            main = false ;
        }
    }
}
 
void MainMenu()
{
    LCD_Fill(YELLOW);
    btn_t bStart;
    btn_t bOption;
    btn_t bStop ;
    LCD_ButtonCreate(20,48,200,48,GRAY,WHITE,"START",&arialNarrow_12ptFontInfo,NULL,NULL,NULL,&bStart,1);
    LCD_ButtonCreate(20,148,200,48,GRAY,WHITE,"LEVEL",&arialNarrow_12ptFontInfo,NULL,NULL,NULL,&bOption,0);
    LCD_ButtonCreate(20,248,200,48,GRAY,WHITE,"SHUT DOWN",&arialNarrow_12ptFontInfo,NULL,NULL,NULL,&bStop,2);

    LCD_ButtonDraw(&bStart);
    LCD_ButtonDraw(&bOption);
    LCD_ButtonDraw(&bStop);
    bool main = true ;
    tsc.pressed = 0;
    
    while(main){
        
        TSC_ButtonExecute(&bStart, 0);
        TSC_ButtonExecute(&bOption, 1);
        TSC_ButtonExecute(&bStop, 1);
        TscUpdate();
        
        if(bStart.pressed==1)
        {
            evStart();
            main = false ;
        }
        else if(bOption.pressed==1)
        {
            evOptionLevel();
            main = false ;
           
        }
        else if(bStop.pressed==1)
        {
            evSleep();
            main = false ;
           
        }
    }
    
}




