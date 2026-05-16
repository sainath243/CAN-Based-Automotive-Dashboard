/*
 * File:   ecu1_sensor.c
 * Author: Sainath
 *
 * Created on December 16, 2025, 1:48 PM
 */

#include <xc.h>
#include "ecu1_main.h"
#include "ecu1_sensor.h"
#include "adc.h"
#include "ecu1_clcd.h"
#include "can.h"
#include "msg_id.h"
#include "uart.h"
#include "ecu1_mk.h"
#include<string.h>
uint16_t get_speed()
{
    unsigned char str[3];
    unsigned int len = 0;
    
    unsigned char data[3];
    unsigned int msg_id ;
    unsigned short int speed;
    speed = read_adc(CHANNEL4);
    speed = speed / 10.33;
    str[0]=speed / 10 + '0';
    str[1]=speed % 10 + '0';
    str[2]='\0';
    can_transmit(SPEED_MSG_ID,str,2);
    __delay_ms(80);
}


unsigned char get_gear_pos()
{
   
    unsigned char key;
    static int index = 0;
    char event[9][3] = {"ON", "GN", "G1", "G2", "G3", "G4", "G5", "GR", "C_"};
    
    uint16_t message_id2;
    uint8_t data2[3];
    uint8_t len3 = 0;
    
    key = read_switches(STATE_CHANGE);
        
        if(index == 8 && (key == MK_SW1 || key == MK_SW2))
        {
            index = 1;
        }
        else if(key == MK_SW1)
        {
            index++;
            if(index > 7)
            {
                index = 7;
            }
        }
        else if(key == MK_SW2)
        {
            index--;
            if(index == 0)
            {
               index = 1; 
            }
        }
        else if(key == MK_SW3)
        {
            index = 8;
        }
        can_transmit(GEAR_MSG_ID, event[index], strlen(event[index]));
        __delay_ms(80);
}

