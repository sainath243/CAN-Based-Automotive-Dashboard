/*
 * File:   ecu2_sensor.c
 * Author: Sainath
 *
 * Created on December 18, 2025, 2:30 PM
 */


#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "ssd.h"
#include "digital_keypad.h"
//#include <stdlib.h>
//#define _XTAL_FREQ 2000000


void toggle_led(void);
unsigned char left_flag;
unsigned char right_flag;
unsigned int count = 0;
unsigned char key;
     uint8_t len1 = 0;
     unsigned char data;
         
    unsigned char ch;
    unsigned int msg_id ;
uint16_t get_rpm()
{
    
   
   uint8_t len1 = 0;
    
    
    unsigned char data[4];
    unsigned int msg_id ;
    
    unsigned char digits[] = {0xE7,0x21,0xCB,0x6B,0x2D,0x6E,0xEE,0x23,0xEF,0x6F};
    unsigned  int rpm ;
    unsigned char ssd[4];
    
    
    rpm = (((float)read_adc(CHANNEL4) /1023 )* 6000);
    
   
    char trans[4];
    
    trans[0] = (rpm / 1000)+48;
    trans[1] =((rpm / 100 ) %10)+48;
    trans[2] = ((rpm / 10) % 10)+48;
    trans[3] = (rpm % 10)+48;
//    unsigned int index= 0;
    
     can_transmit(RPM_MSG_ID,trans,5);
    __delay_ms(80);
    // for(unsigned int i=1000;i--;);
    
    
    // can_receive(&msg_id,data,&len1);
     
//    ssd[0] = digits[data[0]-48];
//    ssd[1] = digits[data[1]-48];
//    ssd[2] = digits[data[2]-48];
//    ssd[3] = digits[data[3]-48];
//
//    display(ssd);
//    

    
}




IndicatorStatus process_indicator(void)
{
    

    key = read_digital_keypad(STATE_CHANGE);
    
    if (key == 0x0E)         
    {
        ch='1';
        left_flag ^= 1;
        right_flag = 0;
    }
    else if (key == 0x0B)     
    {
        ch='2';
        right_flag ^= 1;
        left_flag = 0;
    }
    else if (key == 0x0D)     
    {
        ch='0';
        left_flag = 0;
        
        right_flag = 0;
        
        //PORTB = 0x00;
    }
    can_transmit(INDICATOR_MSG_ID,&ch,1);
    __delay_ms(80);
    // can_receive(&msg_id,&data,&len1);
     
//     if(data=='1')
//     {
//        RB0 ^= 1;
//        RB1 ^= 1;
//     }
//     else if(data=='2')
//     {
//         RB6 ^= 1;
//         RB7 ^= 1;
//     }
//     else
//     {
//        RB0 = 0;
//        RB1 = 0;
//        RB6 = 0;
//         RB7 = 0;
//     }
//        

}

//void toggle_led(void)
//{
//    count++;
//
//    if (count >= 200)   
//    {
//        count = 0;
//
//        if (left_flag)
//        {
//            RB0 ^= 1;
//            RB1 ^= 1;
//        }
//        else if (right_flag)
//        {
//            RB6 ^= 1;
//            RB7 ^= 1;
//        }
//    }
//}
