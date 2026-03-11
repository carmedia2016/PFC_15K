/*
// TI File $Revision: /main/3 $
// Checkin $Date: February 23, 2009   13:44:16 $
//###########################################################################
//
// FILE:	F2808.cmd
//
// TITLE:	Linker Command File For F2808 Device
//
//###########################################################################
// $TI Release: DSP2803x C/C++ Header Files V1.10 $
// $Release Date: July 27, 2009 $
//###########################################################################
*/

/* ======================================================
// For Code Composer Studio V2.2 and later
// ---------------------------------------
// In addition to this memory linker command file,
// add the header linker command file directly to the project.
// The header linker command file is required to link the
// peripheral structures to the proper locations within
// the memory map.
//
// The header linker files are found in <base>\DSP2803x_Headers\cmd
//
// For BIOS applications add:      DSP2803x_Headers_BIOS.cmd
// For nonBIOS applications add:   DSP2803x_Headers_nonBIOS.cmd
========================================================= */

/* ======================================================
// For Code Composer Studio prior to V2.2
// --------------------------------------
// 1) Use one of the following -l statements to include the
// header linker command file in the project. The header linker
// file is required to link the peripheral structures to the proper
// locations within the memory map                                    */

/* Uncomment this line to include file only for non-BIOS applications */
/* -l DSP2803x_Headers_nonBIOS.cmd */

/* Uncomment this line to include file only for BIOS applications */
/* -l DSP2803x_Headers_BIOS.cmd */

/* 2) In your project add the path to <base>\DSP2803x_headers\cmd to the
   library search path under project->build options, linker tab,
   library search path (-i).
/*========================================================= */

/* Define the memory block start/length for the F28035
   PAGE 0 will be used to organize program sections
   PAGE 1 will be used to organize data sections

   Notes:
         Memory blocks on F2803x are uniform (ie same
         physical memory) in both PAGE 0 and PAGE 1.
         That is the same memory region should not be
         defined for both PAGE 0 and PAGE 1.
         Doing so will result in corruption of program
         and/or data.

         L0 memory block is mirrored - that is
         it can be accessed in high memory or low memory.
         For simplicity only one instance is used in this
         linker file.

         Contiguous SARAM memory blocks or flash sectors can be
         be combined if required to create a larger memory block.
*/

MEMORY
{
PAGE 0:    /* Program Memory */
           /* Memory (RAM/FLASH/OTP) blocks can be moved to PAGE1 for data allocation */
   RAML0BOOT_PRG   : origin = 0x008920, length = 0x000020	/* on-chip RAM block */	
   RAML0_PRG   : origin = 0x008000, length = 0x000920		/* on-chip RAM block */
   RAMCLA_PRG  : origin = 0x009000, length = 0x001000      // for cla

   OTP         : origin = 0x3D7800, length = 0x000400     /* on-chip OTP */
   APPVEC 	   : origin = 0x3E8000, length = 0x000010
   FLASH       : origin = 0x3E8010, length = 0x00DFEF
   APPCRC	   : origin = 0x3F5FFF, length = 0x000001
   BOOTVEC 	   : origin = 0x3F6000, length = 0x000050
   RAMFLASH	   : origin = 0x3F6050, length = 0x000020
   LIB_FLASH   : origin = 0x3F6070, length = 0x000FC8

   FLASH_BOOT  : origin = 0x3F7248, length = 0x000D38     /* on-chip FLASH */ 
   CSM_RSVD    : origin = 0x3F7F80, length = 0x000076     /* Part of FLASHA.  Program with all 0x0000 when CSM is in use. */
   BEGIN       : origin = 0x3F7FF6, length = 0x000002     /* Part of FLASHA.  Used for "boot to Flash" bootloader mode. */
   CSM_PWL     : origin = 0x3F7FF8, length = 0x000008     /* Part of FLASHA.  CSM password locations in FLASHA */
 
   IQTABLES    : origin = 0x3FE000, length = 0x000B50     /* IQ Math Tables in Boot ROM */
   IQTABLES2   : origin = 0x3FEB50, length = 0x00008C     /* IQ Math Tables in Boot ROM */
   IQTABLES3   : origin = 0x3FEBDC, length = 0x0000AA	  /* IQ Math Tables in Boot ROM */

   ROM         : origin = 0x3FF27C, length = 0x000D44     /* Boot ROM */
   RESET       : origin = 0x3FFFC0, length = 0x000002     /* part of boot ROM  */
   VECTORS     : origin = 0x3FFFC2, length = 0x00003E     /* part of boot ROM  */

PAGE 1 :   /* Data Memory */
           /* Memory (RAM/FLASH/OTP) blocks can be moved to PAGE0 for program allocation */
           /* Registers remain on PAGE1                                                  */
   RAMM0       : origin = 0x000000, length = 0x000400     /* on-chip RAM block M0 */
   RAMM1       : origin = 0x000400, length = 0x000300     /* on-chip RAM block M1 */
   RAML0_DATA  : origin = 0x008940, length = 0x000600 // for cla change
   
   /*RAML0_CLA  : origin = 0x008C00, length = 0x000400*/   
}

/* Allocate sections to memory blocks.
   Note:
         codestart user defined section in DSP28_CodeStartBranch.asm used to redirect code
                   execution when booting to flash
         ramfuncs  user defined section to store functions that will be copied from Flash into RAM
*/

SECTIONS  
{

   /* Allocate program areas: */
   .cinit              : > FLASH      PAGE = 0
   /*.pinit              : > FLASH,     PAGE = 0*/
   .text               : > FLASH      PAGE = 0

   .init			   : LOAD = FLASH_BOOT      PAGE = 0 
   {

		DSP2803x_PieCtrl.obj (.text)
		DSP2803x_PieVect.obj (.text)
		DSP2803x_CpuTimers.obj (.text)
		DSP2803x_DefaultIsr.obj (.text)
		DSP2803x_Gpio.obj (.text)
		DSP2803x_MemCopy.obj (.text)
		DSP2803x_SysCtrl.obj (.text)
		DSP2803x_Sci.obj (.text)
   }

	.cal  : > LIB_FLASH      PAGE = 0      
   {
		-lrts2800_ml.lib <fd_mpy.obj u_div.obj 
		l_div.obj fd_tol.obj fs_tofd.obj fs_tou.obj 
		boot.obj exit.obj _lock.obj> (.text)
				
		-lrts2800_ml.lib <exit.obj _lock.obj> (.cinit)
   } 
   codestart           : > BEGIN       PAGE = 0 

	 bootramfuncs        : LOAD = RAMFLASH, 
                         RUN = RAML0BOOT_PRG, 
                         LOAD_START(_BootRamfuncsLoadStart),
                         LOAD_END(_BootRamfuncsLoadEnd),
                         RUN_START(_BootRamfuncsRunStart),
                         PAGE = 0


   IsrRamfuncs            : LOAD = FLASH, 
                         RUN = RAML0_PRG,
                         LOAD_START(_IsrRamfuncsLoadStart),
                         LOAD_END(_IsrRamfuncsLoadEnd),
                         RUN_START(_IsrRamfuncsRunStart),
                         PAGE = 0
	 //for cla
   Cla1Prog            : LOAD = FLASH,
                         RUN = RAMCLA_PRG,
                         LOAD_START(_Cla1funcsLoadStart),
                         LOAD_END(_Cla1funcsLoadEnd),
                         RUN_START(_Cla1funcsRunStart),
                         PAGE = 0
   
    .appvec             : > APPVEC   PAGE = 0
   appcrc              : > APPCRC   PAGE = 0
   .bootvec            : > BOOTVEC  PAGE = 0
   FlashBoot           : > FLASH_BOOT      PAGE = 0

   csmpasswds          : > CSM_PWL     PAGE = 0
   csm_rsvd            : > CSM_RSVD    PAGE = 0

   /* Allocate uninitalized data sections: */
    BootData           : > RAMM0       PAGE = 1
   .stack              : > RAMM1       PAGE = 1
   .ebss               : > RAML0_DATA       PAGE = 1
   /*.esysmem            : > RAML3       PAGE = 1*/

   /* Initalized sections go in Flash */
   /* For SDFlash to program these, they must be allocated to page 0 */
   .econst             : > FLASH      PAGE = 0
   .switch             : > FLASH      PAGE = 0
	.const              : > FLASH      PAGE = 0

   /* Allocate IQ math areas: */
   IQmath              : > FLASH      PAGE = 0            /* Math Code */
   IQmathTables        : > IQTABLES,   PAGE = 0, TYPE = NOLOAD

  /* Uncomment the section below if calling the IQNexp() or IQexp()
      functions from the IQMath.lib library in order to utilize the
      relevant IQ Math table in Boot ROM (This saves space and Boot ROM
      is 1 wait-state). If this section is not uncommented, IQmathTables2
      will be loaded into other memory (SARAM, Flash, etc.) and will take
      up space, but 0 wait-state is possible.
   */
   /*
   IQmathTables2    : > IQTABLES2, PAGE = 0, TYPE = NOLOAD
   {

              IQmath.lib<IQNexpTable.obj> (IQmathTablesRam)

   }
   */
    /* Uncomment the section below if calling the IQNasin() or IQasin()
       functions from the IQMath.lib library in order to utilize the
       relevant IQ Math table in Boot ROM (This saves space and Boot ROM
       is 1 wait-state). If this section is not uncommented, IQmathTables2
       will be loaded into other memory (SARAM, Flash, etc.) and will take
       up space, but 0 wait-state is possible.
    */
    /*
    IQmathTables3    : > IQTABLES3, PAGE = 0, TYPE = NOLOAD
    {

               IQmath.lib<IQNasinTable.obj> (IQmathTablesRam)

    }
    */

   /* .reset is a standard section used by the compiler.  It contains the */
   /* the address of the start of _c_int00 for C Code.   /*
   /* When using the boot ROM this section and the CPU vector */
   /* table is not needed.  Thus the default type is set here to  */
   /* DSECT  */
   .reset              : > RESET,      PAGE = 0, TYPE = DSECT
   vectors             : > VECTORS     PAGE = 0, TYPE = DSECT


   /*******************************************************************/
/*	These addresses reside in the RAM section and are hard coded */
/* in the linker command files because the liker cannot be trusted */
/* to put them where we want them.  They have to stay the same for */
/* the first and second level boot loaders and the application.    */
/*******************************************************************/

	/*common variants*/	
	{_g_u16MdlStatus		= 0x07F0;}
	{_g_ubitfEnpSnLo		= 0x07F2;}/*Hi & Lo Extended Serial Number */
	{_g_ubitfEnpSnLo_H		= 0x07F3;}/* Note7(A23-A16),Hi_SN(A15-A00),Lo_SN(A23-A00)*/
	{_g_ubitfEnpSnHi		= 0x07F4;}
	{_g_ubitfEnpSnHi_H		= 0x07F5;}/* all 48 bits */
	{_g_u16WriteNumber		= 0x07F6;}
	{_g_u16I2CErrorType		= 0x07F7;}
	
	{_g_u16WaitLoopCount	= 0x07FA;}
	{_g_u16ReadEepromOk		= 0x07FB;}

	{_g_u16MdlAddr			= 0x07FE;}
	{_g_u16FromApplication	= 0x07FF;}

	{_g_u16TempPfcDisp		= 0x07F1;}
	
	{_g_fRdTemp				= 0x8F50;}
	{_g_ECana32Temp			= 0x8F52;}
	{_g_u16MdlCtrl			= 0x8F54;}
	{_g_u16EpromWr			= 0x8F56;}


	{_Application_Entry_Point   = 0x3E8000;}
}

/*
//===========================================================================
// End of file.
//===========================================================================
*/

