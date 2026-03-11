// TI File $Revision: /main/3 $
// Checkin $Date: December 2, 2004   14:44:36 $
//###########################################################################
//
// FILE:   DSP280x_ECap.c
//
// TITLE:  DSP280x eCAP Initialization & Support Functions.
//
//###########################################################################
// $TI Release: DSP280x V1.30 $
// $Release Date: February 10, 2006 $
//###########################################################################

#include "DSP280x_Device.h"     // DSP280x Headerfile Include File

//---------------------------------------------------------------------------
// InitECap: 
//---------------------------------------------------------------------------
// This function initializes the eCAP(s) to a known state.
//
void InitECapAPWM(void)
{
   // Initialize eCAP1 APWM
	EALLOW;
/* Enable internal pull-up for the selected pins */
// Pull-ups can be enabled or disabled by the user. 
// This will enable the pullups for the specified pins.
// Comment out other unwanted lines.

	GpioCtrlRegs.GPAPUD.bit.GPIO24 = 0;     // Enable pull-up on GPIO24 (CAP1)

// Inputs are synchronized to SYSCLKOUT by default.  
// Comment out other unwanted lines.

	GpioCtrlRegs.GPAQSEL2.bit.GPIO24 = 0;   // Synch to SYSCLKOUT GPIO24 (CAP1)

/* Configure eCAP-1 pins using GPIO regs*/
// This specifies which of the possible GPIO pins will be eCAP1 functional pins.
// Comment out other unwanted lines.

	GpioCtrlRegs.GPAMUX2.bit.GPIO24 = 1;    // Configure GPIO24 as CAP1
    
	EDIS;
	
	// Setup APWM mode on CAP1, set period and compare registers
  
   ECap1Regs.ECCTL2.bit.CAP_APWM = 1;	// Enable APWM mode
   ECap1Regs.ECCTL2.bit.APWMPOL = 0;	//Output is active high
   //ECap1Regs.ECCTL2.all |= 0x0600;

   // Set Period value 240*16.667ns=4000us, f=250KHz
   ECap1Regs.CAP1 = 240;	
   ECap1Regs.CAP2 = 1;				// Set Compare value
   ECap1Regs.ECCLR.all = 0x0FF;			// Clear pending interrupts
   ECap1Regs.ECEINT.all = 0x00;		// disable Compare Equal Int
   
   
   
   
   // Start counters
   ECap1Regs.ECCTL2.bit.TSCTRSTOP = 1;
}


//===========================================================================
// End of file.
//===========================================================================
