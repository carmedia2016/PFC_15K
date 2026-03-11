// TI File $Revision: /main/1 $
// Checkin $Date: March 18, 2009   09:24:46 $
//###########################################################################
//
// FILE:   CLAShared.h
//
// TITLE:  CLA and CPU shared variables and constants
//
//###########################################################################
// $TI Release: 2803x Header Files V1.01 $
// $Release Date: April 30, 2009 $
//###########################################################################


#ifndef CLA_SHARED_H
#define CLA_SHARED_H

#ifdef __cplusplus
extern "C" {
#endif


  //#include "IQmathLib.h"
  #include "DSP280x_Device.h"

// The following are symbols defined in the CLA assembly code
// Including them in the shared header file makes them 
// .global and the main CPU can make use of them. 
  extern Uint32 Cla1Task1;
  extern Uint32 Cla1Task2;
  extern Uint32 Cla1Task3;
  extern Uint32 Cla1Task4;
  extern Uint32 Cla1Task5;
  extern Uint32 Cla1Task6;
  extern Uint32 Cla1Task7;
  extern Uint32 Cla1Task8;
  extern Uint32 Cla1Prog_Start;

  extern Uint32 Cla1T1End;
  extern Uint32 Cla1T2End;
  extern Uint32 Cla1T3End;
  extern Uint32 Cla1T4End;
  extern Uint32 Cla1T5End;
  extern Uint32 Cla1T6End;
  extern Uint32 Cla1T7End;
  extern Uint32 Cla1T8End;

#ifdef __cplusplus
}
#endif /* extern "C" */
#define		PWMPRD	1200.0//665.0//1332.0



struct ClatoCpuVarStruct
{
	//--------offset=0x001480H-----
	int	  _utemp;				//for test 1480
	int	  _utemp1;				//for test 1481

	float _f32AdVacA;			//0x001482H;ui_Pfc_VanSam
	float _f32AdVacB;			//0x001484H;ui_Pfc_VanSam
	float _f32AdVacC;			//1486
	
	float _f32AcAVoltUse1;		//0x001488H
	float _f32AcBVoltUse1;		//0x00148aH
	float _f32AcCVoltUse1;		//1488c

	float _f32AcAVoltUse2;		//0x00148eH
	float _f32PfcACurrRef;		//0x001490H
	float _f32AcACurr1;			//1492
	float _f32AcACurr;			//0x001494H
	float _f32ACurrErr0;		//0x001496H
	float _f32ACurrErr1;		//0x001498H
	int	 _u16PfcPwmTestA;		//149a
	int	 _u16PfcPwmTestA1;     //149bUnused 
	int	 _u16PfcPwmADir;		//149c
	int	 _u16PfcPwmAValue;		//149d
	float _f32APwmCmpa;			//149e
	float _f32APwmCmpaN;		//14a0

	float _f32AcBVoltUse2;		//0x0014a2H
	float _f32PfcBCurrRef;		//0x0014a4H
	float _f32AcBCurr1;			//14a6
	float _f32AcBCurr;			//14a8
	float _f32BCurrErr0;		//0x0014aaH
	float _f32BCurrErr1;		//0x0014acH
	int	 _u16PfcPwmTestB;		//0x0014aeH
	int	 _u16PfcPwmTestB1;		//0x0014afH
	int	 _u16PfcPwmBDir;		//14b0
	int	 _u16PfcPwmBValue;		//14b1
	float _f32BPwmCmpa;			//14b2
	float _f32BPwmCmpaN;		//14b4


	float _f32AcCVoltUse2;		//0x0014b6
	float _f32PfcCCurrRef;		//0x0014b8H			
	float _f32AcCCurr1;			//14ba
	float _f32AcCCurr;			//14bc
	float _f32CCurrErr0;		//0x0014beH
	float _f32CCurrErr1;		//0x0014c0H
	int	 _u16PfcPwmTestC;		//0x0014c2H
	int	 _u16PfcPwmTestC1;		//0x0014c3H
	int	 _u16PfcPwmCDir;		//14c4
	int	 _u16PfcPwmCValue;		//14c5
	float _f32CPwmCmpa;			//14c6
	float _f32CPwmCmpaN;		//14c8

	int	_u16PfcACurrRef;		//0x0014caH
	int	_u16PfcBCurrRef;		//0x0014cbH
	int	_u16PfcCCurrRef;		//0x0014ccH
	
};
extern volatile struct ClatoCpuVarStruct ClatoCpuVar;

//CPU to CLA RAM 0x1500-0x157F
struct CputoClaVarStruct
{
	//--------offset=0x001500H-----
	signed int	_i16PfcVoltDiffPIOut0;	//0x1500
	unsigned int _u16PfcVoltPiOutTmp;	//0x1501
	
	float _f32PfcIpiK2a;				//0x1502
	float _f32PfcIpiK3a;				//0x1504
	float _f32PfcIpiK2b;				//0x1506
	float _f32PfcIpiK3b;				//0x1508
	float _f32PfcIpiK2c;				//0x150a
	float _f32PfcIpiK3c;				//0x150c

	float _f32PfcIpiK2a10;				//0x150e
	float _f32PfcIpiK3a10;				//0x1510
	float _f32PfcIpiK2b10;				//0x1512
	float _f32PfcIpiK3b10;				//0x1514
	float _f32PfcIpiK2c10;				//0x1516
	float _f32PfcIpiK3c10;				//0x1518

	unsigned int _u16PfcCompenKc;		//0x151a
	UINT16 _u16PfcPwmPermit;		//151b

	float _f32VacARmsSqrInv;			//151c		
	float _f32VacBRmsSqrInv;			//151e

	float _f32IacaSampSysb;				//1520
	float _f32IacaSampSysa;				//1522

	float _f32IacbSampSysb;				//1524
	float _f32IacbSampSysa;				//1526

	float _f32IaccSampSysb;				//1528
	float _f32IaccSampSysa;				//152a

	//for input current adjust
	float _f32IacaSampSysNb;			//152c
	float _f32IacaSampSysNa;			//152e

	float _f32IacbSampSysNb;			//1530
	float _f32IacbSampSysNa;			//1532

	float _f32IaccSampSysNb;			//1534
	float _f32IaccSampSysNa;			//1536


	float _f32AcBCurr;					//1538

		//Pfcisr.ui_Pfc_VPITmp
	unsigned int _u16AcVoltOffset;		//153a
	unsigned int _u16PfcCurrSampOffseta;//153b
	unsigned int _u16PfcCurrSampOffsetb;//153c
	unsigned int _u16IthdK;				//153d
	unsigned int _u16ActionReady;		//153e

	//signed int _i16PfcVoltDiffPIOut0;

//	float _u32VacRmsSqrInv;
	unsigned int _u16PfcCurrSampOffsetc;//153f

	float _u32VacRmsSqrInv;				//1540
	float _u32PfcCompenKc;				//1542

	float _f32PfcCurrOffset;			//1544

	float _f32CurrDiffCal;			    //1546

	signed int _i16PfcCurrOffset;		//1548


};
extern volatile struct CputoClaVarStruct CputoClaVar;



#endif  // end of CLA_SHARED definition
