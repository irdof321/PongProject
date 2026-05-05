# Summer school pong game 2020

This is the basic structure of the project for the game "Pong"

## Getting Started

These instructions will explain you how to start.

### Software tools you need

* [MPLABX IDE v5.35](http://ww1.microchip.com/downloads/en/DeviceDoc/MPLABX-v5.35-windows-installer.exe) - The Integrated Develompent Environment
* [XC8 compiler v1.45](http://ww1.microchip.com/downloads/en/DeviceDoc/xc8-v1.45-full-install-windows-installer.exe) - The C compiler you need

### Hardware tools you need

* PICKIT3 (provided in laboratory)

### What to change in the given code

* You need to change the used pins in ".h" files depending on your hardware
```
  ...
  #define LCD_nWR           LATxy
  ...
```
* You need to change the min/max values in the "tsc.h" file based on test measures
```
  #define MIN_Y_MEAS  3800L
  #define MAX_Y_MEAS  280L
  #define MIN_X_MEAS  380L
  #define MAX_X_MEAS  3800L
```

### What to implement in your code

* You need to fully implement the touchscreen functions below
```
  TscInit()
  TscUpdate()
```
* You need to implement the interrupt on touch events
* You need to implement a timer interrupt for XF_decrementAndQueueTimers
```
void __interrupt high_isr(void)
{
    //--------------------------------------------------------------------------
    // interrupt from touch
    ...
    //--------------------------------------------------------------------------
    // interrupt each xxms
    if((TMRxIE == 1) && (TMRxIF == 1))
    {
        TMRxIF = 0;
        XF_decrementAndQueueTimers();
    }
```

* you need to write the main code for the game
