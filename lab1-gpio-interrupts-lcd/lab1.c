/* --COPYRIGHT--,BSD_EX
 * Copyright (c) 2012, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 *******************************************************************************
 * 
 *                       MSP430 CODE EXAMPLE DISCLAIMER
 *
 * MSP430 code examples are self-contained low-level programs that typically
 * demonstrate a single peripheral function or device feature in a highly
 * concise manner. For this the code may rely on the device's power-on default
 * register values and settings such as the clock configuration and care must
 * be taken when combining code from several examples to avoid potential side
 * effects. Also see www.ti.com/grace for a GUI- and www.ti.com/msp430ware
 * for an API functional library-approach to peripheral configuration.
 *
 * --/COPYRIGHT--*/
//******************************************************************************
//   MSP430F552x Demo - Software Toggle P1.0
//
//   Description: Toggle P1.0 by xor'ing P1.0 inside of a software loop.
//   ACLK = 32.768kHz, MCLK = SMCLK = default DCO~1MHz
//
//                MSP430F552x
//             -----------------
//         /|\|                 |
//          | |                 |
//          --|RST              |
//            |                 |
//            |             P1.0|-->LED
//
//   Bhargavi Nisarga
//   Texas Instruments Inc.
//   April 2009
//   Built with CCSv4 and IAR Embedded Workbench Version: 4.21
//******************************************************************************
#include <msp430.h>
#include "HAL_Dogs102x6.h"
#include "HAL_Buttons.h"

#define BUTTON_PORT_IN    PAIN

void led_status_disp();// displays LED status
void main_menu(int g); //not used
void draw_horz(); // interrupt called to draw a horizontal line
void draw_vert(); // interrupt called to draw vertical line
void diag_one(); // interrupt called to draw first diagonal line
void diag_two();// interrupt called to draw the second diagonal line
void net_id(); //interrupt called when net id is selected
int g=1; // counter used to keep track of location in Menu

int main(void)
{
  volatile unsigned int i;

  uint8_t contrast, brightness;
  contrast = 11;
  brightness = 11;

  WDTCTL = WDTPW+WDTHOLD;                   // Stop WDT

  // Configure LED1 and LED2
  P1DIR |= BIT0;
  P8DIR |= BIT2;

  // Configure button ports
  PADIR &= ~0x0480;               // Buttons on P1.7/P2.2 are inputs
  P2DIR &= 0xfb;

  // Configure Dogs102x6 ports
  P5OUT &= ~(BIT6 + BIT7);        // LCD_C/D, LCD_RST
  P5DIR |= BIT6 + BIT7;
  P7OUT &= ~(BIT4 + BIT6);        // LCD_CS, LCD_BL_EN
  P7DIR |= BIT4 + BIT6;
  P4OUT &= ~(BIT1 + BIT3);        // SIMO, SCK
  P4DIR &= ~BIT2;                 // SOMI pin is input
  P4DIR |= BIT1 + BIT3;

  __enable_interrupt();

  // Buttons Initialization -> S1 - Interrupt based ; S2 - Polling based// i switched it
  Buttons_init(BUTTON_ALL);
  Buttons_interruptEnable(BUTTON_S2);//changed it to S2
  buttonsPressed = 0;

  // LCD initialization
  Dogs102x6_init();
  Dogs102x6_backlightInit();

  // Set Default Contrast
	  contrast = 11;

  // Set Default Brightness
	  brightness = 11;

  Dogs102x6_setBacklight(brightness);
  Dogs102x6_setContrast(contrast);
  Dogs102x6_clearScreen();
  Dogs102x6_stringDraw(1,1,"LAB 1",DOGS102x6_DRAW_NORMAL);
  for(i = 1;i<=5;i++)
  __delay_cycles(200000);
  //led_status_disp();
  //main_menu(g);

  while(1){



	  if(!(BUTTON_PORT_IN & BUTTON_S1))
	  {
	     if(g<6)
	     {
	      g++;
	      if (g==2)
	      {
	          Dogs102x6_clearScreen();
	          Dogs102x6_stringDraw(2,1,"1.Horizontal Line",DOGS102x6_DRAW_INVERT); //cursor pointing to 1st option
	          Dogs102x6_stringDraw(3,1,"2.Vertical Line",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(4,1,"3.Diagonal Line 1",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(5,1,"4.Diagonal Line 2",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(6,1,"5.NetID",DOGS102x6_DRAW_NORMAL);

	      }
	      else if (g==3)
	      {
	          Dogs102x6_clearScreen();
	          Dogs102x6_stringDraw(2,1,"1.Horizontal Line",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(3,1,"2.Vertical Line",DOGS102x6_DRAW_INVERT); //cursor pointing to 2nd option
	          Dogs102x6_stringDraw(4,1,"3.Diagonal Line 1",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(5,1,"4.Diagonal Line 2",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(6,1,"5.NetID",DOGS102x6_DRAW_NORMAL);

	      }

	      else if (g==4)
	      {
	          Dogs102x6_clearScreen();
	          Dogs102x6_stringDraw(2,1,"1.Horizontal Line",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(3,1,"2.Vertical Line",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(4,1,"3.Diagonal Line 1",DOGS102x6_DRAW_INVERT); //cursor pointing to 3rd option
	          Dogs102x6_stringDraw(5,1,"4.Diagonal Line 2",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(6,1,"5.NetID",DOGS102x6_DRAW_NORMAL);

	      }
	      else if (g==5)
	      {
	          Dogs102x6_clearScreen();
	          Dogs102x6_stringDraw(2,1,"1.Horizontal Line",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(3,1,"2.Vertical Line",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(4,1,"3.Diagonal Line 1",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(5,1,"4.Diagonal Line 2",DOGS102x6_DRAW_INVERT); //cursor pointing to 4th option
	          Dogs102x6_stringDraw(6,1,"5.NetID",DOGS102x6_DRAW_NORMAL);

	      }

	      else if (g==6)
	      {
	          Dogs102x6_clearScreen();
	          Dogs102x6_stringDraw(2,1,"1.Horizontal Line",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(3,1,"2.Vertical Line",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(4,1,"3.Diagonal Line 1",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(5,1,"4.Diagonal Line 2",DOGS102x6_DRAW_NORMAL);
	          Dogs102x6_stringDraw(6,1,"5.NetID",DOGS102x6_DRAW_INVERT); //cursor pointing to 5th option
	      }
	     }
	     else
	         g=1; //reset counter



		  //P1OUT ^= BIT0; // LED 1 Toggle
		  //led_status_disp(); // Display LED status in LCD
		  //in_menu();

		  while(!(BUTTON_PORT_IN & BUTTON_S1)); // Wait for debouncing to end
	  }

  }
}
void main_menu(int g)   // not used for this lab// might try to redefine code and incorporate it so i left it hanging
{

   if (g>=6)
       g=1;
   else
       g++;
}

void draw_horz()    // draw horizontal line
{

    Dogs102x6_clearScreen();
    Dogs102x6_horizontalLineDraw(0,101,32,DOGS102x6_DRAW_NORMAL);


}

void draw_vert()    // draw vertical line
{
    Dogs102x6_clearScreen();
    Dogs102x6_verticalLineDraw(0,63,50,DOGS102x6_DRAW_NORMAL);
}

void diag_one()     // draw 1st diagonal line
{
    Dogs102x6_clearScreen();
    Dogs102x6_lineDraw(0, 0, 100, 63, DOGS102x6_DRAW_NORMAL);
}

void diag_two()     // draw 2nd diagonal line
{
    Dogs102x6_clearScreen();
    Dogs102x6_lineDraw(100, 0, 0, 63, DOGS102x6_DRAW_NORMAL);
}

void net_id()       // display netiD
{
    Dogs102x6_clearScreen();
    Dogs102x6_stringDraw(5,1,"Hazem Younis",DOGS102x6_DRAW_NORMAL);
}



void led_status_disp()      //display LED status
{
	Dogs102x6_clearScreen();

	// Display LED1 status
	if(P1IN & BIT0)
		Dogs102x6_stringDraw(2,1,"LED 1 - ON",DOGS102x6_DRAW_NORMAL);
	else
		Dogs102x6_stringDraw(2,1,"LED 1 - OFF",DOGS102x6_DRAW_NORMAL);

	// Display LED2 status
	if(P8IN & BIT2)
		Dogs102x6_stringDraw(3,1,"LED 2 - ON",DOGS102x6_DRAW_NORMAL);
	else
		Dogs102x6_stringDraw(3,1,"LED 2 - OFF",DOGS102x6_DRAW_NORMAL);

}
