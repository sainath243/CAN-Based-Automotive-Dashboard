/*Name : C.SAINATH
Date : 08/01/2026
Project name : Can Based Automative Dashboard
ECU3 -> Receiving Gear, speed, RPM and Indicator and displaying in the lcd display*/


#include <xc.h>
#include <stdint.h>
#include "can.h"
#include "clcd.h"
#include "msg_id.h"
#include "message_handler.h"
//#include "isr.h"
#include "timer0.h"
 int flag=0;
void __interrupt() isr();
static int init_leds() {
    TRISB = 0x08; // Set RB2 as output, RB3 as input, remaining as output
    PORTB = 0x00;
}

static void init_config(void) {
    // Initialize CLCD and CANBUS
    init_clcd();
    init_can();
    init_leds();

    // Enable Interrupts
    PEIE = 1;
    GIE = 1;
    init_timer0();
}

void main(void) {
    // Initialize peripherals
   
    init_config();
    unsigned char msg_id;
    unsigned char data[5];
    unsigned int len;
    /* ECU1 main loop */
    while (1) {
        // Read CAN Bus data and handle it
       // process_canbus_data();
        clcd_print("SP ", LINE1(0));
        clcd_print("GR ", LINE1(3));
        clcd_print("RPM ", LINE1(6));
        clcd_print("IND ", LINE1(11));
        can_receive(&msg_id, data, &len);
        
        if(msg_id == SPEED_MSG_ID)
        {
            
            clcd_putch(data[0], LINE2(0));
            clcd_putch(data[1], LINE2(1));
        }
        else if(msg_id == GEAR_MSG_ID)
        {
            
            //data[2] = '\0';
            clcd_putch(data[0], LINE2(3));
            clcd_putch(data[1], LINE2(4));
        }
        else if(msg_id == RPM_MSG_ID)
        {
            data[4]='\0';
            clcd_print(data, LINE2(6));
        }
        else if(msg_id == INDICATOR_MSG_ID)
        {
            if(data[0]=='1')
            {
                RB6 = 0;
                RB7 = 0;
                if(flag)
                {
                    clcd_print("->", LINE2(11));
                    RB0 = 1;
                    RB1  = 1;
                }
                else
                {
                    RB0 = 0;
                    RB1  = 0;
                    clcd_print("  ", LINE2(11)); 
                }
            }
            else if(data[0]=='2')
            {
                RB0 = 0;
                RB1  = 0;
                if(flag)
                {
                    clcd_print("<-", LINE2(11)); 
                    RB6 = 1;
                    RB7 = 1;
                }
                else
                {
                    RB6 = 0;
                    RB7 = 0;
                    clcd_print("  ", LINE2(11)); 
                }
                
            }
            else if(data[0]=='0')
            {
                clcd_print("__", LINE2(11));
                RB0 = 0;
                RB1 = 0;
                RB6 = 0;
                RB7 = 0;
            }
        }
   
    }

    return;
}
void __interrupt() isr()
{
    static unsigned int count=0;
    if(TMR0IF==1)
    {
        TMR0=TMR0+8;
        if(++count==10000)
        {
            flag=!flag;
            count=0;
        }
        TMR0IF=0;
    }
}
