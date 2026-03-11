// TI File $Revision: /main/1 $
// Checkin $Date: December 5, 2008   18:01:09 $
//###########################################################################
//
// FILE:	DSP2803x_Sci.c
//
// TITLE:	DSP2803x SCI Initialization & Support Functions.
//
//###########################################################################
// $TI Release: 2803x C/C++ Header Files V1.21 $
// $Release Date: December 1, 2009 $
//###########################################################################

#include "DSP280x_Device.h"     // DSP2803x Headerfile Include File

//---------------------------------------------------------------------------
// InitSci:
//---------------------------------------------------------------------------
// This function initializes the SCI(s) to a known state.
//

void scia_fifo_init(void);
	

void InitSci(void)
{
	InitSciGpio();
	
	SciaRegs.SCICCR.all = 0x0027;   // 1 stop, odd parity,8 char, async mode, idle-line
	SciaRegs.SCICTL1.all = 0x0003;  // bit0,enable RX, bit5,reset SCI, bit1,enable TX
	SciaRegs.SCICTL2.all = 0x0000;  // bit0:TX INT  bit1:RX/BK INT all disable

	SciaRegs.SCIHBAUD = 0x0000;	///  LSPCLK = 15MHz (60 MHz SYSCLK).
	SciaRegs.SCILBAUD = 0x0030;//C2;//0x0030;	///  60 000 000/(38400*8*4) - 1 = 48 = 0x0030
								///  C2=9600
	SciaRegs.SCIRXST.all = 0x00;   //Read access only
	SciaRegs.SCIRXEMU    = 0x00;   //Read access only

	SciaRegs.SCIRXBUF.all= 0x00;
	SciaRegs.SCITXBUF    = 0x00;

	SciaRegs.SCIPRI.all  =0x10;  // 1 0 Complete current receive/transmit sequence before stopping 

	SciaRegs.SCIFFTX.all=0xE040; //1110 0000 0100 0000B
	SciaRegs.SCIFFRX.all=0x2044;

	SciaRegs.SCIFFCT.all=0x0;

	SciaRegs.SCICTL1.all =0x0023;  // Relinquish SCI from Reset

	//tbd...

}	

//---------------------------------------------------------------------------
// Example: InitSciGpio: 
//---------------------------------------------------------------------------
// This function initializes GPIO pins to function as SCI pins
//
// Each GPIO pin can be configured as a GPIO pin or up to 3 different
// peripheral functional pins. By default all pins come up as GPIO
// inputs after reset.  
// 
// Caution: 
// Only one GPIO pin should be enabled for SCITXDA/B operation.
// Only one GPIO pin shoudl be enabled for SCIRXDA/B operation. 
// Comment out other unwanted lines.

void InitSciGpio()
{
   InitSciaGpio();   
   //InitScibGpio();   
}

void InitSciaGpio()
{
   EALLOW;

/* Enable internal pull-up for the selected pins */
// Pull-ups can be enabled or disabled disabled by the user.  
// This will enable the pullups for the specified pins.

	GpioCtrlRegs.GPAPUD.bit.GPIO28 = 0;    // Enable pull-up for GPIO28 (SCIRXDA)
	GpioCtrlRegs.GPAPUD.bit.GPIO29 = 0;	   // Enable pull-up for GPIO29 (SCITXDA)

/* Set qualification for selected pins to asynch only */
// Inputs are synchronized to SYSCLKOUT by default.  
// This will select asynch (no qualification) for the selected pins.

	GpioCtrlRegs.GPAQSEL2.bit.GPIO28 = 3;  // Asynch input GPIO28 (SCIRXDA)

/* Configure SCI-A pins using GPIO regs*/
// This specifies which of the possible GPIO pins will be SCI functional pins.

	GpioCtrlRegs.GPAMUX2.bit.GPIO28 = 1;   // Configure GPIO28 for SCIRXDA operation
	GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 1;   // Configure GPIO29 for SCITXDA operation
	
    EDIS;
}
void scia_fifo_init()										
{
    SciaRegs.SCIFFTX.all=0xE040; //1110 0000 0100 0000B
    SciaRegs.SCIFFRX.all=0x2044; //0110 0000 0100 1111B
    SciaRegs.SCIFFCT.all=0x0;    //
    
}  

//===========================================================================
// End of file.
//===========================================================================
