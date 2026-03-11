// TI File $Revision: /main/2 $
// Checkin $Date: February 24, 2009   15:54:29 $
//###########################################################################
//
// FILE:	DSP2803x_Comp.c
//
// TITLE:	DSP2803x Comparator Initialization & Support Functions.
//
//###########################################################################
// $TI Release: 2803x Header Files V1.01 $
// $Release Date: April 30, 2009 $
//###########################################################################

#include "DSP280x_Device.h"     // DSP2803x Headerfile Include File
//#include "DSP2803x_Examples.h"   // DSP2803x Examples Include File

//---------------------------------------------------------------------------
// InitComp:
//---------------------------------------------------------------------------
// This function initializes the Comp to a known state.

void InitComp(void)
{
	
	InitCompGpio();
	// Initialize Comp: 
	EALLOW;
	GpioCtrlRegs.AIOMUX1.bit.AIO2 = 2;		// Configure AIO2 for CMP1A (analog input) operation
//	AdcRegs.COMPHYSTCTL.bit.COMP1_HYST_DISABLE = 1;
	SysCtrlRegs.PCLKCR3.bit.COMP3ENCLK = 1;               // Enable clock to the Comparator 3 block 
///////////sj
	SysCtrlRegs.PCLKCR3.bit.COMP2ENCLK = 1;               // Enable clock to the Comparator 2 block 
	SysCtrlRegs.PCLKCR3.bit.COMP1ENCLK = 1;               // Enable clock to the Comparator 1 block 
//////////sj
	COMP3Regs.COMPCTL.bit.COMPDACEN = 1;                  // Power up Comparator 3 locally
/////////sj
	COMP2Regs.COMPCTL.bit.COMPDACEN = 1;                  // Power up Comparator 2 locally
	COMP1Regs.COMPCTL.bit.COMPDACEN = 1;                  // Power up Comparator 1 locally
/////////sj
	//   Comp1Regs.COMPCTL.bit.COMPSOURCE = 1;                 // Connect the inverting input to pin COMP2B
	////////////////Uncomment following 2 lines to use DAC instead of pin COMP2B //////////////////
	COMP3Regs.COMPCTL.bit.COMPSOURCE = 0;              	// Connect the inverting input to the internal DAC
/////////sj
	COMP2Regs.COMPCTL.bit.COMPSOURCE = 0;              // Connect the inverting input to the internal DAC
	COMP1Regs.COMPCTL.bit.COMPSOURCE = 0;              // Connect the inverting input to the internal DAC
/////////sj  Imax=15000*1.414/(0.94*0.99*176*3) Imax_volt=Imax*3.2*69.53673/4096
/////////sj  DACVAL=1.3*Imax_volt*1023/3.3=945
/////////sj  DACVAL=1.4*Imax_volt*1023/3.3=1018
	COMP3Regs.DACVAL.bit.DACVAL = 940;//800;//925;//1018;//945; // Set DAC output to testpoint
////////sj
	COMP1Regs.DACVAL.bit.DACVAL = 940;//800;//925;//1018;//945;  // Set DAC output to testpoint
	COMP2Regs.DACVAL.bit.DACVAL = 940;//800;//925;//1018;//945;	// Set DAC output to testpoint
///////sj

///////sj
	COMP1Regs.COMPCTL.bit.CMPINV = 0;//Set comp1 direction +
	COMP1Regs.COMPCTL.bit.SYNCSEL = 0;//Set comp1 unSynchronization

	COMP2Regs.COMPCTL.bit.CMPINV = 0;//Set comp2 direction +
	COMP2Regs.COMPCTL.bit.SYNCSEL = 0;//Set comp2 unSynchronization

	COMP3Regs.COMPCTL.bit.CMPINV = 0;//Set comp2 direction +
	COMP3Regs.COMPCTL.bit.SYNCSEL = 0;//Set comp2 unSynchronization
///////sj
    EDIS;

	//EPWM1 DZ
	EALLOW;
   // Define an event (DCAEVT2) based on COMP1OUT
   EPwm1Regs.DCTRIPSEL.bit.DCAHCOMPSEL = DC_COMP2OUT;        // DCAH = COMP1OUT
	EPwm1Regs.DCTRIPSEL.bit.DCALCOMPSEL = DC_TZ1;           // DCAL = TZ1
   EPwm1Regs.TZDCSEL.bit.DCAEVT2 = TZ_DCAH_HI; // DCAEVT2 =  DCAH high, DCAL do not care;
	EPwm1Regs.DCACTL.bit.EVT2SRCSEL = DC_EVT2;              // DCAEVT2 = DCAEVT2 (not filtered)
   EPwm1Regs.DCACTL.bit.EVT2FRCSYNCSEL = DC_EVT_ASYNC;  // Take async path

   // Enable DCAEVT2 as a cycle-by-cycle trip source
   // Note: DCxEVT1 events can be defined as one-shot.
   //       DCxEVT2 events can be defined as cycle-by-cycle.
   EPwm1Regs.TZSEL.bit.DCAEVT2 = 1;

   // What do we want the one-shot trip to do?
   // Because DCAEVT2 is causes a trip event
   // (in this case cycle-by-cycle) we need to use the TZA
   // the and TZB actions to force EPWM2A and EPWM2B
   // NOTE: TZA and TZB have higher priority over the
   //       DCAEVT1 action.
   EPwm1Regs.TZCTL.bit.TZA = TZ_FORCE_LO;           // EPWM2A will go LOW
   //EPwm1Regs.TZCTL.bit.TZB = TZ_FORCE_LO;           // EPWM2B will go low

    // Enable TZ interrupt
//    EPwm1Regs.TZEINT.bit.CBC = 0;//Disable CBC interrupt generation

   EDIS;

   //EPWM2 DZ
	EALLOW;
   // Define an event (DCAEVT2) based on COMP2OUT
   EPwm2Regs.DCTRIPSEL.bit.DCAHCOMPSEL = DC_COMP3OUT;        // DCAH = COMP1OUT
   EPwm2Regs.DCTRIPSEL.bit.DCALCOMPSEL = DC_TZ1;        // DCAL = TZ2
   EPwm2Regs.TZDCSEL.bit.DCAEVT2 = TZ_DCAH_HI; // DCAEVT2 =  DCAH high, DCAL do not care;
   EPwm2Regs.DCACTL.bit.EVT2SRCSEL = DC_EVT2;           // DCAEVT2 = DCAEVT2 (not filtered)
   EPwm2Regs.DCACTL.bit.EVT2FRCSYNCSEL = DC_EVT_ASYNC;  // Take async path

   // Enable DCAEVT2 as a cycle-by-cycle trip source
   // Note: DCxEVT1 events can be defined as one-shot.
   //       DCxEVT2 events can be defined as cycle-by-cycle.
   EPwm2Regs.TZSEL.bit.DCAEVT2 = 1;

   // What do we want the one-shot trip to do?
   // Because DCAEVT2 is causes a trip event
   // (in this case cycle-by-cycle) we need to use the TZA
   // the and TZB actions to force EPWM2A and EPWM2B
   // NOTE: TZA and TZB have higher priority over the
   //       DCAEVT1 action.
   EPwm2Regs.TZCTL.bit.TZA = TZ_FORCE_LO;           // EPWM2A will go low
   //EPwm1Regs.TZCTL.bit.TZB = TZ_FORCE_LO;           // EPWM2B will go low

    // Enable TZ interrupt
//    EPwm2Regs.TZEINT.bit.CBC = 0;//Disable CBC interrupt generation

   EDIS;

   //EPWM3 DZ
	EALLOW;
   // Define an event (DCAEVT2) based on COMP3OUT
   EPwm3Regs.DCTRIPSEL.bit.DCAHCOMPSEL = DC_COMP1OUT;        // DCAH = COMP1OUT
   EPwm3Regs.DCTRIPSEL.bit.DCALCOMPSEL = DC_TZ1;        // DCAL = TZ2
   EPwm3Regs.TZDCSEL.bit.DCAEVT2 = TZ_DCAH_HI; // DCAEVT2 =  DCAH high, DCAL do not care;
	EPwm3Regs.DCACTL.bit.EVT1SRCSEL = DC_EVT1;              // DCAEVT1 = DCAEVT1 (not filtered)
	EPwm3Regs.DCACTL.bit.EVT1FRCSYNCSEL = DC_EVT_ASYNC;       // Take async path

   // Enable DCAEVT2 as a cycle-by-cycle trip source
   // Note: DCxEVT1 events can be defined as one-shot.
   //       DCxEVT2 events can be defined as cycle-by-cycle.
   EPwm3Regs.TZSEL.bit.DCAEVT2 = 1;

   // What do we want the one-shot trip to do?
   // Because DCAEVT2 is causes a trip event
   // (in this case cycle-by-cycle) we need to use the TZA
   // the and TZB actions to force EPWM2A and EPWM2B
   // NOTE: TZA and TZB have higher priority over the
   //       DCAEVT1 action.
   EPwm3Regs.TZCTL.bit.TZA = TZ_FORCE_LO;           // EPWM2A will go low
   //EPwm1Regs.TZCTL.bit.TZB = TZ_FORCE_LO;           // EPWM2B will go low

	EDIS;
    // Enable TZ interrupt
//   EPwm3Regs.TZEINT.bit.CBC = 0;//Disable CBC interrupt generation

   EDIS;
}

//---------------------------------------------------------------------------
// Example: InitCompGpio:
//---------------------------------------------------------------------------
// This function initializes GPIO pins to function as Comp pins
//
// Each GPIO pin can be configured as a GPIO pin or up to 3 different
// peripheral functional pins. By default all pins come up as GPIO
// inputs after reset.
//
// Caution:
// Only one GPIO pin should be enabled for SDAA operation.
// Only one GPIO pin shoudl be enabled for SCLA operation.
// Comment out other unwanted lines.

void InitCompGpio()
{
    InitComp1Gpio();
   // #if DSP28_COMP2
    //    InitComp2Gpio();
    //#endif
	//#if DSP28_COMP3
    //    InitComp3Gpio();
	//#endif
}

void InitComp1Gpio()
{

   EALLOW;

/* Disable internal pull-up for the selected output pins
   to reduce power consumption */
// Pull-ups can be enabled or disabled disabled by the user.
// Comment out other unwanted lines.

//sj//    GpioCtrlRegs.GPAPUD.bit.GPIO1 = 1;    // Disable pull-up for GPIO1 (CMP1OUT)
//	GpioCtrlRegs.GPAPUD.bit.GPIO20 = 1;   // Disable pull-up for GPIO20 (CMP1OUT)
//  GpioCtrlRegs.GPBPUD.bit.GPIO42 = 1;   // Disable pull-up for GPIO42 (CMP1OUT)

/* Configure Comp pins using GPIO regs*/
// This specifies which of the possible GPIO pins will be Comp functional pins.
// Comment out other unwanted lines.

//sj//   GpioCtrlRegs.GPAMUX1.bit.GPIO1 = 3;   // Configure GPIO1 for CMP1OUT operation
// GpioCtrlRegs.GPAMUX2.bit.GPIO20 = 3;  // Configure GPIO20 for CMP1OUT operation
// GpioCtrlRegs.GPBMUX1.bit.GPIO42 = 3;  // Configure GPIO42 for CMP1OUT operation

	GpioCtrlRegs.AIOMUX1.bit.AIO4 = 2;	 // Configure AIO04 for CMP1B (analog input) operation
	GpioCtrlRegs.AIOMUX1.bit.AIO2 = 2;	 // Configure AIO04 for CMP1B (analog input) operation

    EDIS;
}

//#if DSP28_COMP2
void InitComp2Gpio()
{

   EALLOW;

/* Disable internal pull-up for the selected output pins
   to reduce power consumption */
// Pull-ups can be enabled or disabled disabled by the user.
// Comment out other unwanted lines.

    GpioCtrlRegs.GPAPUD.bit.GPIO3 = 1;    // Disable pull-up for GPIO3 (CMP2OUT)
    GpioCtrlRegs.GPAPUD.bit.GPIO21 = 1;   // Disable pull-up for GPIO21 (CMP2OUT)
//  GpioCtrlRegs.GPBPUD.bit.GPIO34 = 1;   // Disable pull-up for GPIO34 (CMP2OUT)
//  GpioCtrlRegs.GPBPUD.bit.GPIO43 = 1;   // Disable pull-up for GPIO43 (CMP2OUT)

/* Configure Comp pins using GPIO regs*/
// This specifies which of the possible GPIO pins will be Comp functional pins.
// Comment out other unwanted lines.

    GpioCtrlRegs.GPAMUX1.bit.GPIO3 = 3;   // Configure GPIO3 for CMP2OUT operation
    GpioCtrlRegs.GPAMUX2.bit.GPIO21 = 3;  // Configure GPIO21 for CMP2OUT operation
//  GpioCtrlRegs.GPBMUX1.bit.GPIO34 = 1;  // Configure GPIO34 for CMP2OUT operation
//  GpioCtrlRegs.GPBMUX1.bit.GPIO43 = 3;  // Configure GPIO43 for CMP2OUT operation


//sj//    GpioCtrlRegs.AIOMUX1.bit.AIO12 = 2;   // Configure AIO12 for CMP2B (analog input) operation

    EDIS;
}

//#endif //end DSP28_COMP2

//#if DSP28_COMP3
void InitComp3Gpio()
{

   EALLOW;

/* Disable internal pull-up for the selected output pins
   to reduce power consumption */
// Pull-ups can be enabled or disabled disabled by the user.
// Comment out other unwanted lines.

   //GpioCtrlRegs.GPBPUD.bit.GPIO34 = 1;	  // Disable pull-up for GPIO34 (CMP3OUT)

/* Configure Comp pins using GPIO regs*/
// This specifies which of the possible GPIO pins will be Comp functional pins.
// Comment out other unwanted lines.

   //GpioCtrlRegs.GPBMUX1.bit.GPIO34 = 3;  // Configure GPIO34 for CMP3OUT operation

    GpioCtrlRegs.AIOMUX1.bit.AIO6 = 2;    // Configure AIO6 for CMP3A (analog input) operation
    //GpioCtrlRegs.AIOMUX1.bit.AIO14 = 2;   // Configure AIO14 for CMP3B (analog input) operation

    EDIS;
}

//#endif //end DSP28_COMP3

//===========================================================================
// End of file.
//===========================================================================
