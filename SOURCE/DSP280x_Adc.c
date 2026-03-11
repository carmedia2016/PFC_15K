// TI File $Revision: /main/1 $
// Checkin $Date: December 1, 2004   11:11:30 $
//###########################################################################
//
// FILE:	DSP280x_Adc.c
//
// TITLE:	DSP280x ADC Initialization & Support Functions.
//
//###########################################################################
// $TI Release: DSP280x V1.30 $
// $Release Date: February 10, 2006 $
//###########################################################################

#include "DSP280x_Device.h"     // DSP280x Headerfile Include File

#define ADC_usDELAY		5000L
#define ADC_SHCLK		0x6		// S/H width in ADC module periods = 2 ADC cycle
#define EPWM4_ADCSOCA	0x0B	//0Bh ADCTRIG5 ¨C ePWM4, ADCSOCA
#define ADC_SOCPrity	0x10	//All in high priority, arbitrated by SOC number


#ifdef GZBoard

// for GZ board
#define TEMPAMBI	0x08     //Result10		TEMPU1_P8
#define VREF		0x00     //Result11		OT_S_P8
#define DCVOLT		0x07     //Result3		Vdc_P8
#define PFCVA		0x0B     //Result13		VACA_P8
#define PFCVB		0x0C     //Result13		VACB_P8
#define PFCVC		0x0D     //Result13		VACC_P8
#define PFCVP		0x09     //Result4		Vpfc_P_P8
#define PFCVN		0x0E     //Result2		Vpfc_N_P8
#define PFCVPOVP	0x03     //Result9		Vpfc_Prt_P_P8
#define PFCVNOVP	0x0F     //Result9		Vpfc_Prt_N_P8
#define DCCURR		0x06     //Result0		IpfcC_P8
#define PFCIA		0x02     //Result0		IpfcA_P8
#define PFCIB		0x04     //Result0		IpfcB_P8
#define PFCIC		0x0A     //Result0		IDC_P8
#define VADCOMM		0x01     //ResultD,E,F	TEMPM1_P8

#endif

#ifdef HVDC15K

#define	TEMPPFC	0x03;	//TEMPPFC
#define	PFCVP	0x08;	//Vp
#define	PFCVN	0x09;	//Vn
#define	PFCVPOVP	0x0A;	//Vp_ovp
#define	PFCVNOVP	0x0B;	//Vn_ovp
#define	PFCVA	0x0E;	//Va
#define	PFCVB	0x0C;	//Vb
#define	PFCVC	0x0F;	//Vc
#define	PFCIA	0x04;	//Ia
#define	PFCIB	0x02;	//Ib
#define	PFCIC	0x06;	//Ic

#endif


//---------------------------------------------------------------------------
// InitAdc: 
//---------------------------------------------------------------------------
// This function initializes ADC to a known state.
//
// PLEASE NOTE, ADC INIT IS DIFFERENT ON 281x vs 280x DEVICES!!!
//
void InitAdc(void)

{

	
	extern void DSP28x_usDelay(Uint32 Count);

	// To powerup the ADC the ADCENCLK bit should be set first to enable
	// clocks, followed by powering up the bandgap, reference circuitry, and ADC core.
	// Before the first conversion is performed a 5ms delay must be observed 
	// after power up to give all analog circuits time to power up and settle

	// Please note that for the delay function below to operate correctly the 
	// CPU_CLOCK_SPEED define statement in the DSP280x_Examples.h file must 
	// contain the correct CPU clock period in nanoseconds.

	//InitAdcAio(); 

    EALLOW;

	AdcRegs.ADCTRL1.bit.ADCREFSEL = 1;     //1: External reference on ADCREFIN

	AdcRegs.ADCTRL1.bit.ADCBGPWD  = 1;		// Power ADC BG
	AdcRegs.ADCTRL1.bit.ADCREFPWD = 1;		// Power reference
	AdcRegs.ADCTRL1.bit.ADCPWDN   = 1;		// Power ADC
	AdcRegs.ADCTRL1.bit.ADCENABLE = 1;		// Enable ADC
	//AdcRegs.ADCTRL1.bit.ADCREFSEL = 0;		// Select interal BG

    DELAY_US(ADC_usDELAY);

  	AdcRegs.ADCSAMPLEMODE.all=0;           // Single sample mode

	AdcRegs.ADCSOC0CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC0CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC0CTL.bit.CHSEL = TEMPPFC; 

	AdcRegs.ADCSOC1CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC1CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC1CTL.bit.CHSEL = PFCVP;  

	AdcRegs.ADCSOC2CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC2CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC2CTL.bit.CHSEL = PFCVN;  

	AdcRegs.ADCSOC3CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC3CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC3CTL.bit.CHSEL = PFCIA;//PFCVA; 
	 
	AdcRegs.ADCSOC4CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC4CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC4CTL.bit.CHSEL = PFCVA;//wy 20100323  

	AdcRegs.ADCSOC5CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC5CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC5CTL.bit.CHSEL = TEMPPFC;    

	AdcRegs.ADCSOC6CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC6CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC6CTL.bit.CHSEL = PFCIB; 	

 	AdcRegs.ADCSOC7CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC7CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC7CTL.bit.CHSEL = PFCVB;//PFCVN;
	
	AdcRegs.ADCSOC8CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC8CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC8CTL.bit.CHSEL = PFCVC;//PFCVPOVP; 
		    
	AdcRegs.ADCSOC9CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC9CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC9CTL.bit.CHSEL = PFCIC;//PFCVNOVP;  

	AdcRegs.ADCSOC10CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC10CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC10CTL.bit.CHSEL = PFCVPOVP;//VREF;   

   	AdcRegs.ADCSOC11CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC11CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC11CTL.bit.CHSEL = PFCVNOVP;//VADCOMM; 
/*
	AdcRegs.ADCSOC12CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC12CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC12CTL.bit.CHSEL = VADCOMM;

	AdcRegs.ADCSOC13CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC13CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC13CTL.bit.CHSEL = TEMPAMBI; 
*/	
	#ifdef GZBoard

	AdcRegs.ADCSOC14CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC14CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC14CTL.bit.CHSEL = DCVOLT; 

	AdcRegs.ADCSOC15CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC15CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC15CTL.bit.CHSEL = DCCURR; 
	
	#endif
/*
	#ifdef G2100A

	AdcRegs.ADCSOC14CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC14CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC14CTL.bit.CHSEL = VADCOMM; 

	AdcRegs.ADCSOC15CTL.bit.TRIGSEL = EPWM4_ADCSOCA;
	AdcRegs.ADCSOC15CTL.bit.ACQPS = ADC_SHCLK;	
	AdcRegs.ADCSOC15CTL.bit.CHSEL = VADCOMM; 
	
	#endif
*/
	AdcRegs.SOCPRICTL.bit.RRPOINTER = 0x0f;

    AdcRegs.SOCPRICTL.bit.SOCPRIORITY = ADC_SOCPrity;

	EDIS;
}	


void InitAdcAio()
{

   EALLOW;

/* Configure ADC pins using AIO regs*/
// This specifies which of the possible AIO pins will be Analog input pins.
// NOTE: AIO1,3,5,7-9,11,13,15 are analog inputs in all AIOMUX1 configurations.
// Comment out other unwanted lines.

    GpioCtrlRegs.AIOMUX1.bit.AIO2 = 2;    // Configure AIO2 for A2 (analog input) operation
    GpioCtrlRegs.AIOMUX1.bit.AIO4 = 2;    // Configure AIO4 for A4 (analog input) operation
    GpioCtrlRegs.AIOMUX1.bit.AIO6 = 2;    // Configure AIO6 for A6 (analog input) operation
    GpioCtrlRegs.AIOMUX1.bit.AIO10 = 2;   // Configure AIO10 for B2 (analog input) operation
    GpioCtrlRegs.AIOMUX1.bit.AIO12 = 2;   // Configure AIO12 for B4 (analog input) operation
    GpioCtrlRegs.AIOMUX1.bit.AIO14 = 2;   // Configure AIO14 for B6 (analog input) operation

    EDIS;
}
	
//===========================================================================
// End of file.
//===========================================================================
