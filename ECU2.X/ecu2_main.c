/*
 * File:   ecu2_main.c
 * Author: Sainath
 *
 * Created on December 18, 2025, 2:29 PM
 */

 /*
 Name : K SRAVAN KUMAR
Date : 05/01/2026
Project name : Can Based Automative Dashboard
Ecu2 -> Transmitting RPM and Indicator*/

#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "ssd.h"
void toggle_led(void);


void init_config()
{
    init_digital_keypad(); 
    init_can();
    init_adc();
   // init_ssd_control();
    TRISB0 = 0;
    TRISB1 = 0;
    
    TRISB6 = 0;
    TRISB7 = 0;
}


int main()
{
    init_config();
    //unsigned int indicator,rpm;
    while(1)
    {
          get_rpm();
          
          process_indicator();  
         // toggle_led();
    }
   
}
