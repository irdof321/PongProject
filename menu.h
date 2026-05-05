/* 
 * File:   menu.h
 * Author: david.forgione
 *
 * Created on 28. août 2020, 13:22
 */
#ifndef MENU_H
#define	MENU_H

#include "lcd_highlevel.h"
#include <stdbool.h>

#define evTest2 5
#define EV_START 9
#define EV_LEVEL 7
#define EV_MENU 1

#define EV_LEVEL_1 70
#define EV_LEVEL_2 71
#define EV_LEVEL_3 72
#define EV_LEVEL_4 73
#define EV_SLEEP 60


extern const FONT_INFO arialNarrow_12ptFontInfo;

void MainMenu();
void evSleep();
void evStart();
void evOptionLevel();
void LevelMenu();


#endif	/* MENU_H */

