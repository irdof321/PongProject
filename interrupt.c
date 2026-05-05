#if defined (_XC)
    #include "xc.h"
#endif

#include <stdint.h>
#include <stdbool.h>
#include <pic18lf25k22.h>

#include "xf.h"

void interrupt high_isr(void)
{
    if((INT1IF==1)&&(INT1IE==1))
    {
        INT1IF = 0;
        INT1IE = 0;
       // XF_pushEvent(EV_MENU,true);
    }
    
    //interrupt each 10 ms
    
    if((TMR0IE == 1)&&(TMR0IF == 1))
    {
       // LATA0=!LATA0;
        
        TMR0IF = 0;
        TMR0 = 49536;        
        XF_decrementAndQueueTimers();
        
        TMR0ON = 1;
    }
}
