//########################################################
//
// FILE:   H941AU111_isr.h
//
// TITLE:   H941AU111_isr variables definitions.
//
//########################################################
// Running on TMS320LF28030   DCDC part   HA415FU111                
// External clock is 20MHz, PLL * 6/2 , CPU-Clock 60 MHz	      
// Date: from Dec 1, 2009 to May 30, 2010  , (C) mhp
// Version:1.00   Change Date:  (C) 
//########################################################

/***************************************************************************
*             Defines
***************************************************************************/
#ifndef IsrVar_H
#define IsrVar_H

#ifdef __cplusplus
extern "C" {
#endif


/***************************************************************************
*            Constant Definition
***************************************************************************/
#define		PFC_IPFC_MAX		0xF00 		//Q12  0xF00->0x720(1824) GLke 20100812
#define		PFC_PWMMAX			475*64	       //TBD
#define		PFC_VZEROHYS		10//25	
#define		PFC_VINCOMP_MAX		400//200
#define		PFC_VINCOMP_MIN		-400//-200
//#define		Pfc_Vrmsuplimit		3000
//#define		Pfc_Vrmsdnlimit		100
/**************for PeriodPI**********************/
//k3
#define		k3strt	6723//7844
#define		k3low	2//5
#define		k3low_shift	0//1
#define		k3high	1//19
#define		k3high_shift	0//4
#define		k3Limth	10734//12523
#define		k3Limtl	5578//6102//6545//6640
//k4
#define		k4strt	5565//6492
#define		k4low	7//2
#define		k4low_shift	2//0
#define		k4high	7//21//1
#define		k4high_shift	3//4//0
#define		k4Limth	8885//10366
#define		k4Limtl	4617//5051//5417//5496

/***************************************************************************
*            Variables Definition  0x0700-0x07E0
***************************************************************************/
struct IsrVarsStruct
{
////////////////////////0x0700-0x070f//////////////////////////////////
	UINT16	u16PfcVoltRef;		//0700
	UINT16	u16AcAVolt;			//0701
	UINT16	u16AcBVolt;			//0702
	UINT16	u16AcCVolt;			//0703
	UINT16	u16PfcVp;			//0704
	UINT16	u16PfcVn;			//0705
	UINT16	u16PfcOVp;			//0706
	UINT16	u16PfcOVn;			//0707
	UINT16	u16PfcVoltSumOld;	//0708
	UINT16	u16PfcVoltFiltOut;	//0709
	INT16	i16PfcVoltErr0;		//070a
	INT16	i16PfcVoltErr1;		//070b
	UINT16	u16AcABVoltUse;		//070c
	UINT16	u16AcBCVoltUse;		//070d
	UINT16	u16AcCAVoltUse;		//070e
	UINT16	u16AcABVoltRmsTmpUse1;	//070f
////////////////////////0x0710-0x071f//////////////////////////////////
	UINT16	u16AcBCVoltRmsTmpUse1;	//0710
	UINT16	u16AcCAVoltRmsTmpUse1;	//0711
	UINT16	u16AcABVoltRmsUse;	//0712
	UINT16	u16AcBCVoltRmsUse;	//0713
	UINT16	u16AcCAVoltRmsUse;	//0714
	UINT16	u16AcABVoltRmsUse1;	//0715
	UINT16	u16AcBCVoltRmsUse1;	//0716
	UINT16	u16AcCAVoltRmsUse1;	//0717
	UINT16	u16AcABVoltUse1;	//0718
	UINT16	u16AcCAVoltUse1;	//0719
	UINT16	u16AcABVoltRmsTmpUse;	//071a
	UINT16	u16AcBCVoltRmsTmpUse;	//071b
	UINT16	u16AcCAVoltRmsTmpUse;	//071c
	UINT16	u16AcFiltK1;		//071d
	UINT16	u16AcFiltK2;		//071e
	UINT16	u16AcAVoltOffset;	//071f
////////////////////////0x0720-0x072f//////////////////////////////////
	UINT16	u16AcBCVoltUse1;	//0720
	UINT16	u16PfcVoltPiOutTmp;	//0721
	UINT16 	u16VacAMax;			//0722
	UINT16	u16VacBMax;			//0723
	UINT16	u16VacCMax;			//0724
	UINT16	u16AcBVoltOffset;	//0725
	UINT16	u16AcCVoltOffset;	//0726
	UINT16	test0;				//0727
	UINT16	test1;				//0728
	UINT16	test2;				//0729
	UINT16	test3;				//072a
	UINT16  u16PCtrl;			//072b
	UINT16	u16PfcReadRamPoint; //072c
	UINT16	u16PfcReadRamTimer;	//072d
	UINT16	u16PermitOverAc;	//072e
	UINT16	u16VpfcPWMMax;		//072f
////////////////////////0x0730-0x073f//////////////////////////////////
	UINT32	u32VacRmsSqrInv;	//0730
	INT32	i32PfcVoltOut0;		//0732	
	UINT16	u16RelayA;			//0734
	UINT16	u16RelayATimer;		//0735
	UINT16	u16RelayACloseflag;	//0736
	UINT16	u16RelayC;			//0737
	UINT16	u16RelayCTimer;		//0738
	UINT16	u16RelayCloseflag;	//0739
	UINT16	u16AcCurrTestFlag4;	//073a
	UINT16	u16AcCurrTestFlag5;	//073b

	UINT16  u16PfcFiltK1;	//073c
	UINT16	u16PfcFiltK2;	//073d
	UINT16  u16PfcVpiK3;	//073e
	UINT16  u16PfcVpiK4;	//073f
////////////////////////0x0740-0x074f//////////////////////////////////
	UINT16  u16PfcMainTimer;	//0740
	UINT16  u16PfcVpfcSamUse;	//0741
	UINT16  u16PfcIpfcmeanMax;//0742
	UINT16  u16PfcVpipara;	//0743	
	UINT16  u16PfcMainTimer1;	//0744
	UINT16  u16PfcAdcTzflag;	//0745 for test
	UINT16  u16PfcOvpTime;	//0746
	UINT16  u16PfcOvpFlag;	//0747
	UINT16  u16PfcOvnTime;	//0748 
	UINT16  u16PfcOvnFlag;	//0749
	UINT16  u16PfcVersion;		//074a
	UINT16  u16PfcVversion;	//074b
	UINT16  u16PfcDversion;	//074c
	UINT16  u16PfcTversion;	//074d
	//add for compensate PI caculation
	UINT16  u16PfcCompPIK1;	//074e
	UINT16  u16PfcCompPIK2;	//074f
////////////////////////0x0750-0x075f//////////////////////////////////
	UINT16  u16PfcCompPIK3;	//0750
	UINT16  u16PfcCompenCounter;//0751	
	UINT16  u16PfcAdcAvgIa;	//0752
	UINT16  u16PfcAdcAvgIb;	//0753
	UINT16  u16PfcAdcAvgIc;	//0754
	UINT16  u16pfcIpik3a;	//0755
	UINT16  u16pfcIpik4a;	//0756
	UINT16  u16pfcIpik3b;	//0757
	UINT16  u16pfcIpik4b;	//0758
	UINT16  u16pfcIpik3c;	//0759
	UINT16  u16pfcIpik4c;	//075a
	UINT16  u16pfcnoPWM_Flag;	//075b
	UINT16 	u16PfcVpfcSamUse1;//075c
	UINT16  u16PhaseloseTimerA;	//075d
	UINT16  u16PhaseloseTimerB;	//075e
	UINT16  u16PhaseloseTimerC;	//075f
////////////////////////0x0760-0x076f//////////////////////////////////
	UINT16  u16PhaseloseFlagA;	//0760
	UINT16  u16PhaseloseFlagB;	//0761
	UINT16  u16PhaseloseFlagC;	//0762
	UINT16  u16PhaseLoseClearFlag;//0763 
	INT16   i16PfcVoltDiffErr;  //0764
	INT16   i16PfcVoltDiffErrOld;//0765
	INT16   i16PfcVoltDiffErr0; //0766
	INT16   i16PfcVoltDiffErr1; //0767
	INT16   i16PfcVoltDiffErr2; //0768
	INT16   i16PfcVoltDiffErr3; //0769
	INT16   i16PfcVoltDiffPIOut0;//076a
	INT16   i16PfcVoltDiffPIOut1;//076b
	INT16   i16PfcIpfcmean_Min;//076c
	INT16   i16IaSampSysA;		//076d
	INT16   i16IaSampSysB;		//076e
	INT16   i16IbSampSysA;		//076f
////////////////////////0x0770-0x077f//////////////////////////////////
	UINT16	*u16PAddress0;		//0770
	UINT16	*u16PAddress1;		//0772
	UINT16	*u16ReadVar0;		//0774
	UINT16	*u16ReadVar1;		//0776

	INT16  i16IbSampSysB;		//0778
	INT16  i16IcSampSysA;		//0779
	INT16  i16IcSampSysB;		//077a
	INT16  i16IaSampSysNA;		//077b
	INT16  i16IaSampSysNB;		//077c
	INT16  i16IbSampSysNA;		//077d
	INT16  i16IbSampSysNB;		//077e
	INT16  i16IcSampSysNA;		//077f
////////////////////////0x0780-0x078f//////////////////////////////////
	INT16  i16IcSampSysNB;		//0780

//for input current adjust 


};

extern volatile struct IsrVarsStruct IsrVars;


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif

