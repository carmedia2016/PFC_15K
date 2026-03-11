 /*======
 *
 *  FILENAME : DSP280x_Device.h
 *  PURPOSE  : Device variables definitions.
 *				     
 *  HISTORY  :
 *    DATE            VERSION        AUTHOR            NOTE
 * 
 *	
 *----------------------------------------------------------------------------
 *  GLOBAL VARIABLES
 *    NAME                                    DESCRIPTION
 *      
 *----------------------------------------------------------------------------
 *  GLOBAL FUNCTIONS
 *    NAME                                    DESCRIPTION
 *    
 *============================================================================*/

#ifndef DSP280x_DEVICE_H
#define DSP280x_DEVICE_H

#ifdef __cplusplus
extern "C" {
#endif

#define   TARGET   1
//---------------------------------------------------------------------------
// User To Select Target Device:

#define   DSP28_2808   0
#define   DSP28_2806   0
#define   DSP28_2802   0
#define   DSP28_2801    0
#define   FLASH_F2803x   TARGET

//#define GZBoard			TARGET
//#define G2100A		TARGET
#define HVDC15K		TARGET

//---------------------------------------------------------------------------
// Common CPU Definitions:

extern cregister volatile unsigned int IFR;
extern cregister volatile unsigned int IER;

#define  EINT   asm(" clrc INTM")
#define  DINT   asm(" setc INTM")
#define  ERTM   asm(" clrc DBGM")
#define  DRTM   asm(" setc DBGM")
#define  EALLOW asm(" EALLOW")
#define  EDIS   asm(" EDIS")
#define  ESTOP0 asm(" ESTOP0")

#define M_INT1  0x0001
#define M_INT2  0x0002
#define M_INT3  0x0004
#define M_INT4  0x0008
#define M_INT5  0x0010
#define M_INT6  0x0020
#define M_INT7  0x0040
#define M_INT8  0x0080
#define M_INT9  0x0100
#define M_INT10 0x0200
#define M_INT11 0x0400
#define M_INT12 0x0800
#define M_INT13 0x1000
#define M_INT14 0x2000
#define M_DLOG  0x4000
#define M_RTOS  0x8000

#define true    1
#define false   0

//---------------------------------------------------------------------------
// For Portability, User Is Recommended To Use Following Data Type Size
// Definitions For 16-bit and 32-Bit Signed/Unsigned Integers:
//

#ifndef DSP28_DATA_TYPES
#define DSP28_DATA_TYPES
typedef int             int16;
typedef long            int32;
typedef unsigned int    Uint16;
typedef unsigned long   Uint32;
typedef float           float32;
typedef long double     float64;

typedef int             INT16;
typedef long            INT32;
typedef unsigned int    UINT16;
typedef unsigned long   UINT32;
typedef float           FLOAT32;
typedef long double     FLOAT64;
#endif

#ifndef GLOBAL_Q
#define GLOBAL_Q 10 /* Q1 to Q29 */
#endif

// Redefine 20170307
struct FLAGCTRL1_BITS {
	Uint16  ABLIMIT:1;   // bit0 AB
	Uint16  BCLIMIT:1;   // bit1 BC
	Uint16  CALIMIT:1;   // bit2 CA
	Uint16  ABOV:1;      // bit3
	Uint16  BCOV:1;      // bit4
	Uint16  CAOV:1;      // bit5
	Uint16  ABUV:1;      // bit6
	Uint16  BCUV:1;      // bit7
	Uint16  CAUV:1;      // bit8
	Uint16  ABLOW:1;     // bit9
	Uint16  BCLOW:1;     // bit10
	Uint16  CALOW:1;     // bit11
	Uint16  NONOVP:1;    // bit12
	Uint16  STATUSFLAG:2;// bit13~14 
	Uint16  Rsvd:1;     
};

typedef union {
	Uint16                 all;
	struct FLAGCTRL1_BITS  bit;
}FlagCtrl1;

// Redefine 20170307
struct FLAGCTRL2_BITS {
	Uint16  ABNO:1;      // bit0 AB
	Uint16  BCNO:1;      // bit1 BC
	Uint16  CANO:1;      // bit2 CA
	Uint16  Rsvd:13;     
};

typedef union {
	Uint16                 all;
	struct FLAGCTRL2_BITS  bit;
}FlagCtrl2;


struct MDLCTRL_BITS {		// bits  description
    Uint16  DCON:1;		// 0  dc is on or off 			1:on	0:off
    Uint16  FANFULL:1;		// 1  set fan full speed	1:full		0:adjust
    Uint16  ALLOWACOV:1;	// 2  ACOV allow start		1:enable	0:disable
	Uint16  DCQUICKLOOP:1;		// 3  
	Uint16  EStopFlag:1;	  	// 4  Emergent stop Rect    1:off       0:on
	Uint16  DCSHORT:1; 	// 5  
    Uint16  INCALIBR:1;		// 6  the pfc clibrate flag	1:calibrate     0:not
    Uint16  ACOFF:1;			// 7  set rectifier on/off  1:off  		0:on
    Uint16  DCNORMAL:1;			// 8  set rect identify 	1:identify	0:no identify
    Uint16  FANMODE:1;		// 9     red led flag 0x00:off  0x01:on  0x10:twink
    Uint16  FANOFF:1;		// 10  green led flag 0x00:off  0x01:on  0x10:twink
	Uint16  PFCVOLT:1;      // 11 增加PFC电压手动调节功能
    Uint16  rsvd1:4;	// 12~15 yellow led flag 0x00:off  0x01:on  0x10:twink
};

typedef	union {
   Uint16               all;
   struct MDLCTRL_BITS   bit;
}ubitinta;



struct MDLSTAT_BITS {         // bits  description
    Uint16  OFFSTAT:1;			// 0	pfc on/off state		1:on	0:off
   	Uint16  PFCFAIL:1;			// 1  	pfc fail	1:fail	0:normal
    Uint16  PFCOT:1;			// 2	PFC over temp		1:OT	0:normal
    Uint16  CALIBRFAIL:1;		// 3	calibrat data fail	1:fail	0:normal
    Uint16  FANFAIL:1;			// 4	fan fail			1:fail	0:normal
    Uint16  ACUV:1;				// 5	AC under voltage	1:UV	0:normal
    Uint16  ACOV:1;				// 6	AC over voltage		1:OV	0:normal
    Uint16  PFCPUV:1;			// 7	PFC Positive under voltage	1:UV	0:normal
    Uint16  PFCPOV:1;			// 8	PFC Positive over voltage	1:OV	0:normal
    Uint16  PFCNUV:1;			// 9	pfc negetive under voltage	1:UV	0:normal
    Uint16  PFCNOV:1;			// 10	pfc negetive over voltage	1:OV	0:normal
    Uint16  PFCUNBALANCE:1;		// 11	dc over voltage		1:OV	0:normal
   // Uint16  PFCNUV:1;			// 11	load seriously unbalance	1:
    Uint16  OFFSIGNAL:1;		// 12	pfc off state	1:Off	0:normal
    Uint16  ACLACK:1;			// 13	output short        1:fail	0:normal
    Uint16  ACCUT:1;			// 14	ID error            1:fail	0:normal
    Uint16  SCIFAIL:1;			// 15	hvsd lock			1:lock	0:normal
};

typedef	union {
   Uint16               all;
   struct MDLSTAT_BITS   bit;
}ubitintb;

struct RUNFLAG_BITS {         // bits  description
    Uint16  CAL:1;				// 0	circuit calculation		1:set	0:clear
    Uint16  WARN:1;				// 1	warn and control		1:set	0:clear
    Uint16  LOADSHARE:1;		// 2	load sharing flag		1:set	0:clear
    Uint16  SHARESYN:1;			// 3	load share syn send		1:set	0:clear
    Uint16  SHAREDATA:1;		// 4	load share data send	1:set	0:clearl
    Uint16  ADDRCAL:1;			// 5	address calculation		1:set	0:clear
    Uint16  ADC:1;				// 6	ADC filter calculation	1:set	0:clear
    Uint16  LIGHT:1;			// 7	light blink flag		1:set	0:clear
	Uint16  CURRENT_LIGHT:1;    // 8    current light blink flag1:set   0:clear//zzc add
    Uint16  rsd:7;				// 15:9	
};

typedef	union {
   Uint16               all;
   struct RUNFLAG_BITS   bit;
}ubitintc;

struct EPROM_BITS {         // bits  description
    Uint16  VOLTABSYSA:1;		// 0	write Vab adjust coefficient a  1:write
    Uint16  VOLTABSYSB:1;		// 1	write Vab adjust coefficient b  1:write
    Uint16  VOLTBCSYSA:1;		// 2	write Vbc adjust coefficient a  1:write
    Uint16  VOLTBCSYSB:1;		// 3	write Vbc adjust coefficient b  1:write
    Uint16  VOLTCASYSA:1;		// 4	write Vca adjust coefficient a  1:write
    Uint16  VOLTCASYSB:1;		// 5	write Vca adjust coefficient b  1:write
    Uint16  CURRABSYSA:1;		// 6	write Iab adjust coefficient a  1:write
    Uint16  CURRABSYSB:1;		// 7	write Iab adjust coefficient b  1:write
    Uint16  CURRBCSYSA:1;   	// 8	write Ibc adjust coefficient a  1:write
    Uint16  CURRBCSYSB:1;		// 9	write Ibc adjust coefficient b  1:write
    Uint16  CURRCASYSA:1;		// 10	write Ica adjust coefficient a  1:write
    Uint16  CURRCASYSB:1;   	// 11	write Ica adjust coefficient b  1:write
	Uint16	VPFCALLSYS:1;		// 12   write adjust coeff of the Bus volt sum
	Uint16	VPFCUPSYSA:1;		// 13   write adjust coeff of the P Bus
	Uint16	VPFCUPSYSB:1;		// 14   write adjust coeff of the P Bus
	Uint16	VPFCDNSYSA:1;		// 15   write adjust coeff of the P Bus
	Uint16	VPFCDNSYSB:1;		// 16   write adjust coeff of the P Bus
	Uint16	VPFCUPCONA:1;		// 17   write adjust coeff of the P Bus
	Uint16	VPFCUPCONB:1;		// 18   write adjust coeff of the P Bus
	Uint16	VPFCDNCONA:1;		// 19   write adjust coeff of the P Bus
	Uint16	VPFCDNCONB:1;		// 20   write adjust coeff of the P Bus
	Uint16	IACPROT:1;			// 21   write adjust coeff of the Iac protect
	Uint16	IDCMAX:1;			// 22	write adjust coeff of the DC Max Current  
	Uint16	VREF32:1;			// 23	write adjust coeff of the 3.2V voltage 
    Uint16  rsd:7;				// 24-30	
	Uint16	WRITEFLAG:1;		// 31	write data coming from CAN 
};

typedef	union {
   Uint32               all;
   struct EPROM_BITS   bit;
}ubitintd;



struct intData
{
	int iLD;
	int iHD;
};
typedef struct intData intStructData;
typedef	union 
{
	int32 lData;
	intStructData iData;
}longunion;


typedef	union 
{
	unsigned int id ;
	struct   packed_data
	{
		 unsigned highchar : 8;
		 unsigned lowchar  : 8;
	}bitdata;                                                                                                    
}ubitint ;


typedef	union 
{
	float fd ;
	ubitint intdata[2];   
	long	lData;	//
	intStructData iData; //
}ubitfloat ;


typedef union
{
	unsigned int msgaddid[3];
	struct
	{
		unsigned ADDIDL	:16;		/* reserved */
		unsigned ADDIDH	:16;		/* reserved */
		unsigned ADDADD	:8;		/* com attribute */
		unsigned ADDOK	:8;		/* 1:continuous frame */
	}msgaddbit;
}frameaddid;


/*----------for boot---------------*/

typedef struct 
{
	Uint16	*uiLoadAddress;
	Uint16	uiLength;
} APPLICATIONHEADER; 

 
//extern void StartTimerPointer(Uint16 uiDelayTime);
//extern Uint16 TimeIsUpPointer(void);
//extern void ProcessInquiryPointer(void);
//extern void SendBlockRequestPointer(Uint16  uiStatus, Uint32  ulAddr, Uint16  uiLength);
//extern Uint16 GetHeaderPointer(APPLICATIONHEADER *Header, Uint16  uiImageAddr, Uint16 uiHeaderSize);
//extern Uint16 GetDataBlockPointer(Uint16  *uiDestination, Uint16  uiLength, Uint32  ulImageAddr);


//----------------------------------------------------------------------
#define	TIME_20mS				1000
#define	TIME_200mS				10000
//#define	TIME_1000mS					50000

#define	TIME_1000mS					50000

//#define	TIME_3000mS					(Uint32)150000


#define SIZE_OF_BOOTLOADERHEADER		4
#define FIRSTTRIES				255	// We try 255 times on the first header
#define	TRIES					5	// We try five times on subsequent data
#define	BLOCKACKNOWLEDGE		0  	// Block Acknowledge
#define	MISSINGDATAPACKET		1  	// Missing Data Packet in Block
#define	LASTBLOCKACKNOWLEDGE	2  	// Last Block Acknowledge
#define	INVALIDAPPLICATION		3  	//	Invalid Application Image
#define	DEVICEMISPROGRAMMED		4  	//	Device Misprogrammed

#define	FLASHROWSIZE			128	// 128 words = 256 bytes, the maximum size
#define	RAMBLOCKSIZE			128
	
#define MSG_SIZE_8		0x08	// the address arbitration message has 6 bytes of data


extern volatile ubitfloat   g_ubitfEnpSnLo;
extern volatile ubitfloat   g_ubitfEnpSnHi;
extern volatile Uint16	g_u16WaitLoopCount;

extern Uint16 BootRamfuncsLoadStart;
extern Uint16 BootRamfuncsLoadEnd;
extern Uint16 BootRamfuncsRunStart;

extern Uint16 IsrRamfuncsLoadStart;
extern Uint16 IsrRamfuncsLoadEnd;
extern Uint16 IsrRamfuncsRunStart;

//for cla
// These are defined by the linker file
extern Uint16 Cla1funcsLoadStart;
extern Uint16 Cla1funcsLoadEnd;
extern Uint16 Cla1funcsRunStart;

extern volatile Uint16 g_u16FromApplication;
extern volatile	Uint16 g_u16MdlAddr; 
/*-----------------------------------------------------------------*/

// shift from DSP280x_Examples.h
/*-----------------------------------------------------------------------------
      Specify the PLL control register (PLLCR) and divide select (DIVSEL) value.
-----------------------------------------------------------------------------*/

//#define DSP28_DIVSEL   0 // Enable /4 for SYSCLKOUT
//#define DSP28_DIVSEL   1 // Disable /4 for SYSCKOUT
#define DSP28_DIVSEL   2 // Enable /2 for SYSCLKOUT
//#define DSP28_DIVSEL   3 // Enable /1 for SYSCLKOUT


#define DSP28_PLLCR   12    // Uncomment for 60 MHz devices [60 MHz = (10MHz * 12)/2]
//#define DSP28_PLLCR   11
//#define DSP28_PLLCR   10
//#define DSP28_PLLCR    9
//#define DSP28_PLLCR    8      // Uncomment for 40 MHz devices [40 MHz = (10MHz * 8)/2]
//#define DSP28_PLLCR    7
//#define DSP28_PLLCR    6
//#define DSP28_PLLCR    5
//#define DSP28_PLLCR    4
//#define DSP28_PLLCR    3
//#define DSP28_PLLCR    2
//#define DSP28_PLLCR    1
//#define DSP28_PLLCR    0  // PLL is bypassed in this mode
//----------------------------------------------------------------------------

/*-----------------------------------------------------------------------------
      Specify the clock rate of the CPU (SYSCLKOUT) in nS.

      Take into account the input clock frequency and the PLL multiplier
      selected in step 1.

      Use one of the values provided, or define your own.
      The trailing L is required tells the compiler to treat
      the number as a 64-bit value.

      Only one statement should be uncommented.

      Example:   60 MHz devices:
                 CLKIN is a 10 MHz crystal or internal 10 MHz oscillator

                 In step 1 the user specified PLLCR = 0xC for a
                 60 MHz CPU clock (SYSCLKOUT = 60 MHz).

                 In this case, the CPU_RATE will be 16.667L
                 Uncomment the line: #define CPU_RATE 16.667L

-----------------------------------------------------------------------------*/

#define CPU_RATE   16.667L   // for a 60MHz CPU clock speed (SYSCLKOUT)
//#define CPU_RATE   20.000L   // for a 50MHz CPU clock speed  (SYSCLKOUT)
//#define CPU_RATE   25.000L   // for a 40MHz CPU clock speed  (SYSCLKOUT)
//#define CPU_RATE   33.333L   // for a 30MHz CPU clock speed  (SYSCLKOUT)
//#define CPU_RATE   41.667L   // for a 24MHz CPU clock speed  (SYSCLKOUT)
//#define CPU_RATE   50.000L   // for a 20MHz CPU clock speed  (SYSCLKOUT)
//#define CPU_RATE   66.667L   // for a 15MHz CPU clock speed  (SYSCLKOUT)
//#define CPU_RATE  100.000L   // for a 10MHz CPU clock speed  (SYSCLKOUT)

//----------------------------------------------------------------------------

// The following pointer to a function call calibrates the ADC and internal oscillators
#define Device_cal (void   (*)(void))0x3D7C80

//---------------------------------------------------------------------------
// Include Example Header Files:
//

#include "DSP280x_GlobalPrototypes.h"         // Prototypes for global functions within the .c files.
#include "DSP280x_ePwm_defines.h"             // Macros used for PWM examples. 
#include "DSP280x_I2C_defines.h"              // Macros used for I2C examples.
#include "DSP2803x_Cla_defines.h"             // Macros used for CLA examples.

//#define PARTNO_2808 0x3C
//#define PARTNO_2806 0x34
//#define PARTNO_2802 0x24
//#define PARTNO_2801 0x2C

#define   PARTNO_28030PAG   0xAA
#define   PARTNO_28030PN    0xAB

#define   PARTNO_28031PAG   0xAE
#define   PARTNO_28031PN    0xAF

#define   PARTNO_28032PAG   0xB2
#define   PARTNO_28032PN    0xB3

#define   PARTNO_28033PAG   0xB6
#define   PARTNO_28033PN    0xB7

#define   PARTNO_28034PAG   0xBA
#define   PARTNO_28034PN    0xBB

#define   PARTNO_28035PAG   0xBE
#define   PARTNO_28035PN    0xBF

// Include files not used with DSP/BIOS
#ifndef DSP28_BIOS
#include "DSP280x_DefaultISR.h"
#endif


// DO NOT MODIFY THIS LINE.  
#define DELAY_US(A)  DSP28x_usDelay(((((long double) A * 1000.0L) / (long double)CPU_RATE) - 9.0L) / 5.0L)

#define MAX_NUM			    	((UINT16)60)

extern void Load_Code_And_Execute(void);
//extern void ApplicationValidPointer(void);
extern void B1AppEntryPointer(void);
extern void B1RstEntryPointer(void);
extern void InitFlashPointer(void);
extern void MemCopyPointer(Uint16* SourceAddr, Uint16* SourceEndAddr, Uint16* DestAddr);
extern void InitSysCtrlPointer(void);
extern void InitGpioPointer(void);
//extern void InitECanPointer(void);
//extern void InitI2CPointer(void);
//extern void InitCompPointer(void);

//extern void	InitECapAPWMPointer(void);

extern void InitSci(void);
extern void InitSciPointer(void);
extern void InitCpuTimersPointer(void);
extern void DisableDogPointer(void);
extern void EnableDogPointer(void);

//extern void	InitAdcPointer(void);
//extern void	InitEPwmPointer(void);
extern void InitPieCtrlPointer(void);
extern void InitPieVectTablePointer(void);
extern void InitPeripheralsPointer(void);

extern void InitRAMPointer(void);
extern void InitRAM(void);
extern interrupt void USER_ISR_Pointer(void);
extern void Application_Entry_Point(void);

extern void CRC16_CheckWord(void);
extern void Boot_Version(void);

extern unsigned char ucAsc2HexPointer( unsigned char ascl, unsigned char asch );
extern Uint16 uiHex2AscPointer( unsigned char hex );

//---------------------------------------------------------------------------
// Include All Peripheral Header Files:
//
#include "DSP2803x_Cla.h"                // Control Law Accelerator Registers
#include "DSP280x_Adc.h"                // ADC Registers
#include "DSP280x_DevEmu.h"             // Device Emulation Registers
#include "DSP280x_CpuTimers.h"          // 32-bit CPU Timers
#include "DSP280x_ECan.h"               // Enhanced eCAN Registers
#include "DSP280x_ECap.h"               // Enhanced Capture
#include "DSP280x_EPwm.h"               // Enhanced PWM 
#include "DSP280x_EQep.h"               // Enhanced QEP
#include "DSP280x_Gpio.h"               // General Purpose I/O Registers
#include "DSP280x_I2c.h"                // I2C Registers
#include "DSP280x_PieCtrl.h"            // PIE Control Registers
#include "DSP280x_PieVect.h"            // PIE Vector Table
#include "DSP280x_Spi.h"                // SPI Registers
#include "DSP280x_Sci.h"                // SCI Registers
#include "DSP280x_SysCtrl.h"            // System Control/Power Modes
#include "DSP280x_XIntrupt.h"           // External Interrupts
//#include "SFO.h"					    // 280x SFO library headerfile
#include "SFO_V6.h"                     //
#include "IQmathLib.h"
#include "500VU1_isr.h"
#include "500VU1_main.h"
#include "500VU1_macro.h"
#include "500VU1_constant.h"
#include "constant.h"
#include "CanDriver.h"
#include "DSP2803x_Comp.h"
#include "CLAShared.h"
//#include "Library.h"

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif  // end of DSP280x_DEVICE_H definition


//===========================================================================
// End of file.
//===========================================================================
