/*
 * File:   ecu1_main.c
 * Author: Sainath
 *
 * Created on December 15, 2025, 3:03 PM
 */


#include "adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"
#include "uart.h"
#include "ecu1_clcd.h"
#include "ecu1_mk.h"



void init_config()
{
    // init_clcd();
     init_matrix_keypad();
     init_adc();
     init_can();
}

void main() 
{
    init_config();
    unsigned short int speed=0, gear_pos=0;
    
   while(1)
   {
     
        speed = get_speed();
        gear_pos = get_gear_pos();
       
   }
}