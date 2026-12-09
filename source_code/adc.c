#include <LPC214x.h>
#include "lcd.h"
#include "lcd_defines.h"
#include  "kpm.h"
#include "delay.h"
#include "adc.h"

/**************************
 * Function Name : init_adc
 * Description   : Configures the ADC peripheral for the selected
 *                 analog input channel and enables ADC operation.
 * Parameters    : ch - ADC channel number
 * Return        : None
 **************************/
void init_adc(unsigned int ch)
	{

		PINSEL1&=~(3<<24);	// Clear pin function bits for ADC pin P0.28
	
		PINSEL1|=(1<<24);			// Configure P0.28 as ADC input AD0.1

		AD0CR|=1<<ch;				  // Select the required ADC channel

		AD0CR|=4<<8;		  // Configure ADC clock divider

		AD0CR|=1<<21;			// Enable ADC peripheral
	
	}
	
/**************************
 * Function Name : adc
 * Description   : Performs ADC conversion of the LDR analog signal,
 *                 calculates the corresponding input voltage and
 *                 displays the voltage value on the LCD.
 * Parameters    : None
 * Return        : float - Measured analog input voltage.
 **************************/
float adc(void)
{
    unsigned int res;
    unsigned int voltage10;
    float v;

    AD0CR |= (1<<24);		 // Start ADC conversion

    while(((AD0GDR>>31)&1)==0);	 // Wait until ADC conversion is complete

    res=(AD0GDR>>6)&0x3FF;	 // Extract 10-bit ADC conversion result

    v=res*3.3/1023;			 // Convert ADC result into input voltage

    // Convert voltage into one decimal digit
    voltage10=(res*33+511)/1023;

    CmdLCD(GOTO_LINE1_POS0+9);	// Position LCD cursor for LDR label
	
    StrLCD("LDR:");		  // Display LDR identification

    CmdLCD(GOTO_LINE1_POS0+13);		// Position cursor for voltage display

    CharLCD((voltage10/10)+'0');		// Display integer part of voltage
		
    CharLCD('.');					 // Display decimal point
		
    CharLCD((voltage10%10)+'0');		  // Display fractional part of voltage

    return v;		 // Return measured voltage
}	