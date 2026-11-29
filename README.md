# Microwave Oven Project

Microwave oven made using PIC16F877A on PICGenios board (PICSimLab).
Code written in Embedded C using MPLAB X and XC8 compiler.

## Features
- 4 modes: Micro, Grill, Convection, Start (30 sec quick start)
- Set time using matrix keypad (MM:SS)
- Set temperature and pre-heat in convection mode
- Countdown using Timer2 interrupt
- Pause, resume, stop and +30 sec while cooking
- Door open/close using RB3 button
- Fan, heater and buzzer control

## Hardware
- PIC16F877A @ 20 MHz
- CLCD 16x4
- Matrix keypad
- Fan (RC2), Heater (RC5), Buzzer (RC1), Door (RB3)

## Keys
- `1-4` : select mode
- `0-9` : enter time / temp
- `*` : clear, `#` : enter
- `4` : start/resume (+30 sec), `5` : pause, `6` : stop
- `RB3` : door open/close

## How to run
1. Build the project in MPLAB X
2. Open PICSimLab, select PICGenios and PIC16F877A
3. Set clock to 20 MHz and LCD to 16x4
4. Load the .hex file and turn on the DIP switches

## Author
Alisha Shelke
