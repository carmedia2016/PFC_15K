// TI File $Revision: /main/2 $
// Checkin $Date: December 2, 2004   11:50:58 $
//###########################################################################
//
// FILE:	DSP2803x_Gpio.c
//
// TITLE:	DSP280x General Purpose I/O Initialization & Support Functions.
//
//###########################################################################
// $TI Release: DSP280x V1.30 $
// $Release Date: February 10, 2006 $
//###########################################################################

#include "DSP280x_Device.h"     // DSP280x Headerfile Include File


//---------------------------------------------------------------------------
// InitGpio: 
//---------------------------------------------------------------------------
// This function initializes the Gpio to a known (default) state.
//
// For more details on configuring GPIO's as peripheral functions,
// refer to the individual peripheral examples and/or GPIO setup example. 
void InitGpio(void)
{
	EALLOW;
   
   // Each GPIO pin can be: 
   // a) a GPIO input/output
   // b) peripheral function 1
   // c) peripheral function 2
   // d) peripheral function 3
   // By default, all are GPIO Inputs 
	GpioCtrlRegs.GPAMUX1.all = 0x0000;     // GPIO functionality GPIO0-GPIO15
	GpioCtrlRegs.GPAMUX2.all = 0x0000;     // GPIO functionality GPIO16-GPIO31
	GpioCtrlRegs.GPBMUX1.all = 0x0000;     // GPIO functionality GPIO32-GPIO34
    GpioCtrlRegs.AIOMUX1.all = 0x0000; 	   // AIO2,4,6,19,12,14 are digital inputs disable first

	GpioCtrlRegs.GPADIR.all = 0x0000;      // GPIO0-GPIO31 are GP inputs
	GpioCtrlRegs.GPBDIR.all = 0x0000;      // GPIO32-GPIO44 are inputs
	GpioCtrlRegs.AIODIR.all = 0x0000;      // AIO2,4,6,19,12,14 are digital inputs

   // Each input can have different qualification
   // a) input synchronized to SYSCLKOUT
   // b) input qualified by a sampling window
   // c) input sent asynchronously (valid for peripheral inputs only)
   GpioCtrlRegs.GPAQSEL1.all = 0x0000;    // GPIO0-GPIO15 Synch to SYSCLKOUT
   GpioCtrlRegs.GPAQSEL2.all = 0x0000;    // GPIO16-GPIO31 Synch to SYSCLKOUT
   GpioCtrlRegs.GPBQSEL1.all = 0x0000;    // GPIO32-GPIO44 Synch to SYSCLKOUT

   // Pull-ups can be enabled or disabled.
   GpioCtrlRegs.GPAPUD.all = 0x0000;      // Pullup's enabled GPIO0-GPIO31
   GpioCtrlRegs.GPBPUD.all = 0x0000;      // Pullup's enabled GPIO32-GPIO44
   //GpioCtrlRegs.GPAPUD.all = 0xFFFF;    // Pullup's disabled GPIO0-GPIO31
   //GpioCtrlRegs.GPBPUD.all = 0xFFFF;    // Pullup's disabled GPIO32-GPIO44
   

    //GPIO6 PFC-FAIL
   GpioCtrlRegs.GPAPUD.bit.GPIO6 = 0;   // Enable pullup on GPIO6
   GpioDataRegs.GPASET.bit.GPIO6 = 1;   // Load output latch
   GpioCtrlRegs.GPAMUX1.bit.GPIO6 = 0;  // GPIO6 = GPIO6
   GpioCtrlRegs.GPADIR.bit.GPIO6 = 1;   // GPIO6 = output
	//REALY C
   GpioCtrlRegs.GPAPUD.bit.GPIO20 = 0;   // Enable pullup on GPIO20
   GpioDataRegs.GPASET.bit.GPIO20 = 1;   // Load output latch
   GpioCtrlRegs.GPAMUX2.bit.GPIO20 = 0;  // GPIO20 = GPIO20
   GpioCtrlRegs.GPADIR.bit.GPIO20 = 1;   // GPIO20 = output
	//REALY A
   GpioCtrlRegs.GPAPUD.bit.GPIO21 = 0;   // Enable pullup on GPIO21
   GpioDataRegs.GPASET.bit.GPIO21 = 1;   // Load output latch
   GpioCtrlRegs.GPAMUX2.bit.GPIO21 = 0;  // GPIO21 = GPIO21
   GpioCtrlRegs.GPADIR.bit.GPIO21 = 1;   // GPIO21 = output
   //PWM FAN	
   GpioCtrlRegs.GPAPUD.bit.GPIO7 = 0;   // Enable pullup on GPIO7
   GpioDataRegs.GPASET.bit.GPIO7 = 1;   // Load output latch
   GpioCtrlRegs.GPAMUX1.bit.GPIO7 = 0;  // GPIO7 = GPIO7
   GpioCtrlRegs.GPADIR.bit.GPIO7 = 1;   // GPIO7 = output
	//DEBUG LED
   GpioCtrlRegs.GPAPUD.bit.GPIO8 = 0;   // Enable pullup on GPIO8
   GpioDataRegs.GPASET.bit.GPIO8 = 1;   // Load output latch
   GpioCtrlRegs.GPAMUX1.bit.GPIO8 = 0;  // GPIO8 = GPIO8
   GpioCtrlRegs.GPADIR.bit.GPIO8 = 1;   // GPIO8 = output
	//SCI LED
   GpioCtrlRegs.GPAPUD.bit.GPIO9 = 0;   // Enable pullup on GPIO9
   GpioDataRegs.GPACLEAR.bit.GPIO9 = 1;   // Load output latch
   GpioCtrlRegs.GPAMUX1.bit.GPIO9 = 0;  // GPIO9 = GPIO9
   GpioCtrlRegs.GPADIR.bit.GPIO9 = 1;   // GPIO9 = output

	//TESTP2
//   GpioCtrlRegs.GPAPUD.bit.GPIO10 = 0;   // Enable pullup on GPIO11
//   GpioDataRegs.GPASET.bit.GPIO10 = 1;   // Load output latch
//   GpioCtrlRegs.GPAMUX1.bit.GPIO10 = 0;  // GPIO11 = GPIO11
//   GpioCtrlRegs.GPADIR.bit.GPIO10 = 1;   // GPIO11 = output

   ///WP_PFC
   GpioCtrlRegs.GPAPUD.bit.GPIO23= 0;  	 // Enable pullup on GPIO23
   GpioCtrlRegs.GPAMUX2.bit.GPIO23= 0;	 // GPIO23= GPIO23
   GpioCtrlRegs.GPADIR.bit.GPIO23= 1;    // GPIO23 = output

//   GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
//   GpioDataRegs.GPACLEAR.bit.GPIO21 = 1;
//   GpioDataRegs.GPACLEAR.bit.GPIO6 = 1;
//   GpioDataRegs.GPACLEAR.bit.GPIO7 = 1;
//   GpioDataRegs.GPACLEAR.bit.GPIO8 = 1;
//   GpioDataRegs.GPACLEAR.bit.GPIO9 = 1;
//   GpioDataRegs.GPACLEAR.bit.GPIO10 = 1;

					

   EDIS;

	///////  for neccessary I/O initialization //////////////////////////////////////
	mRelayAOpen();	//Main relay A Open (defalt open)
	mRelayCOpen();	//Main relay C Open (defalt open)
	mPfcOff();
	mFanPWMLow();
	mPFCfailOn();
	mSCILedOff();
	mWDLedOff();
//	mLEDClearOn();
//	mRedLedOff();
//	mYellowLedOff();
//	mGreenLedOff();
//	mWrDisable();
//	mLED9Off();//20110125
//	mLED10Off();//20110125
}	
	
//===========================================================================
// End of file.
//===========================================================================
