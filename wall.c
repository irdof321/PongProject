#include "lcd_highlevel.h"
#include "wall.h"


/******************************************************************************/
/* FUNCTION     : Draw the wall                                            */
/* INPUT        : The wall                           */
/* OUTPUT       : -                                                           */
/* COMMENTS     : Draw a wall                 */
/******************************************************************************/
void Draw_Wall(wall*self)
{
    LCD_DrawRect(self->x1,self->y1,self->x2,self->y2,1,WALL_COLOR);
}
