/**************************
 * File Name    : interrupt.c
 * Description  : Implements external interrupt initialization, RTC
 *                configuration, ADC conversion, RTC display,
 *                keypad-based RTC editing and adaptive streetlight
 *                control based on time and environmental illumination.
 *
 * Controller   : LPC2148
 * Peripherals  : External Interrupt, RTC, ADC, LCD, Keypad, LDR, LED
 * Application  : Adaptive Street Light Control
 *
 * Author       : Embedded Systems Project
 **************************/
#include <LPC214x.h>
#include "lcd.h"
#include "lcd_defines.h"
#include  "kpm.h"
#include "delay.h"

/**************************
 * Function Name : init_eint
 * Description   : Configures external interrupt EINT0 and assigns
 *                 its interrupt service routine to VIC vector slot 0.
 * Parameters    : None
 * Return        : None
 **************************/
void init_eint(void)
	{

		PINSEL0&=~(3<<(1*2));		// Clear pin function bits for P0.1
	
		PINSEL0|=(3<<2);				// Configure P0.1 pin function
	
		VICIntSelect&=~(1<<14);	// Configure EINT0 as an IRQ interrupt
	
		VICVectCntl0=(1<<5)|14;	  // Enable VIC vector slot 0 for EINT0
	
		VICIntEnable=(1<<14);		// Enable EINT0 interrupt in VIC
	
		EXTINT=1<<0;						// Clear pending EINT0 interrupt flag
	
		EXTMODE=1<<0;						 // Configure EINT0 as edge-sensitive
	
		EXTPOLAR=0;							// Configure EINT0 for falling-edge detection
	
	}




/**************************
 * End of File : interrupt.c
 **************************/
