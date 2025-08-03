#include "stdio.h"
#include "stdlib.h"


#include "Types.h"
#include "Fault_Log.h"
#include "User_Defined_Types.h"

UINT8 NVM_DataTable2[100000];
Table_1_Data_S NVM_DataTable1[100];
UINT16 NVM_Fault_Count;
UINT32 NVM_Available_Address;

UINT32 SW_TimeStamp;
UINT16 SW_LRUID;
UINT16 SW_FlightPhase;
UINT16 SW_FlightLeg;

UINT16 SW_Eng_Data_1;
UINT8 SW_Eng_Data_2;
UINT32 SW_Eng_Data_3;
INT16 SW_Eng_Data_4;

void SET_SW_VARIABLE(void);
void Check_Init_DATA(void);
void SET_TESTDATA(Fault_Structure_Name_1 *Data);

void Check_Init_DATA(void);
void Check_Write_DATA(UINT8 TestCase);
void Check_Read_DATA(Fault_Structure_Name_2 *Data);
UINT32 NVM_ADDRESS;
UINT8 NVM_DATA[10000];

void Fault_init(void);
UINT8 Write_Fault_Data(UINT16  Fault_ID, UINT8*  Data);
UINT8 Read_Single_Fault_Data(UINT16  Fault_ID, UINT8*  Data);
UINT8 Read_NVM_Data(UINT32 OffsetAddress, UINT16 Size, UINT8 *Data);
UINT8 Write_NVM_Data(UINT32 OffsetAddress, UINT16 Size, UINT8 *Data);

void main(void)
{
  Fault_Structure_Name_1 TestData;
  Fault_Structure_Name_2  TestData2;


  printf("=========GEN_FAULT_CODE Unit Test===========\n");
  printf("Version:1.0\n");
  printf("============================================\n");
  printf("Init_DATA_Test_Case_1\n");
  SET_SW_VARIABLE();
  Fault_init();
  Check_Init_DATA();
  printf("============================================\n");
  printf("============================================\n");
  printf("Write_Fault_Data_Test_Case_2\n");
  SET_TESTDATA(&TestData);
  Write_Fault_Data(1001, (UINT8*)&TestData);
  Check_Write_DATA(1);

  printf("============================================\n");
  printf("============================================\n");
  printf("Test_Case_3\n");
  Read_Single_Fault_Data(2005, (UINT8*)&TestData2);
  Check_Read_DATA(&TestData2);
  printf("============================================\n");

}


void Check_Init_DATA(void)
{
   UINT8 Status1=0;
   UINT8 Status2=0;
   UINT8 Status3=0;
   Fault_Structure_Name_1 Fault1;
   Fault_Structure_Name_2 Fault2;
   Fault_Structure_Name_3 Fault3;


    printf("Table 1 Data\n");
    for(int i=0;i<3;i++)
    {
      printf("FaultData[%d]\n", i);
      printf("FaultID:%d\n", NVM_DataTable1[i].Fault_ID);
      printf("Physical_Location:%X\n", NVM_DataTable1[i].Physical_Location);
      printf("Occurance_Count:%d\n", NVM_DataTable1[i].Occurance_Count);
    }

    printf("Table 2 Data\n");
    
    memcpy(&Fault1, &NVM_DataTable2[0], sizeof(Fault_Structure_Name_1));
    memcpy(&Fault2, (NVM_DataTable2 + sizeof(Fault_Structure_Name_1)), sizeof(Fault_Structure_Name_2));
    memcpy(&Fault3, (NVM_DataTable2 + sizeof(Fault_Structure_Name_1) + sizeof(Fault_Structure_Name_2)), sizeof(Fault_Structure_Name_3));
    printf("Tabl2Fault1Data\n");
    printf("FaultID:%d\n", Fault1.Fault_ID);
    printf("Flight_Leg:%d\n", Fault1.Flight_Leg);
    printf("Flight_Phase:%d\n", Fault1.Flight_Phase);
    printf("LRU_ID:%d\n", Fault1.LRU_ID);
    printf("Time_Stamp:%x\n", Fault1.Time_Stamp);
    printf("Flight_Para_1:%x\n", Fault1.SNAPSHOT_Data.Flight_Para_1);
    printf("Flight_Para_2:%x\n", Fault1.SNAPSHOT_Data.Flight_Para_2);
    if((Fault1.Fault_ID == 1001) && \
       (Fault1.Flight_Leg == SW_FlightLeg) && \
       (Fault1.Flight_Phase == SW_FlightPhase) && \
       (Fault1.LRU_ID == SW_LRUID) && \
       (Fault1.Time_Stamp == SW_TimeStamp) && \
       (Fault1.SNAPSHOT_Data.Flight_Para_1 == SW_Eng_Data_2) && \
       (Fault1.SNAPSHOT_Data.Flight_Para_2 == SW_Eng_Data_1))
    {
        //printf("Tabl2Fault1Data[%d]_Success\n", Fault1.Fault_ID);
        Status1 = 1;
    }
    else
    {
        //printf("Tabl2Fault1Data[%d]_Failed\n", Fault1.Fault_ID);
        Status1 = 0;
    }

    if((Fault2.Fault_ID == 2005) && \
       (Fault2.Flight_Leg == SW_FlightLeg) && \
       (Fault2.Flight_Phase == SW_FlightPhase) && \
       (Fault2.LRU_ID == SW_LRUID) && \
       (Fault2.Time_Stamp == SW_TimeStamp) && \
       (Fault2.SNAPSHOT_Data.Flight_Para_2 == SW_Eng_Data_1) && \
       (Fault2.SNAPSHOT_Data.Flight_Para_3 == SW_Eng_Data_3))
    {
        //printf("Tabl2Fault1Data[%d]_Success\n", Fault2.Fault_ID);
        Status2 = 1;
    }
    else
    {
        //printf("Tabl2Fault1Data[%d]_Failed\n", Fault2.Fault_ID);
        Status2 = 0;
    }

    if((Fault3.Fault_ID == 1003) && \
       (Fault3.Flight_Leg == SW_FlightLeg) && \
       (Fault3.Flight_Phase == SW_FlightPhase) && \
       (Fault3.LRU_ID == SW_LRUID) && \
       (Fault3.Time_Stamp == SW_TimeStamp))
    {
        //printf("Tabl2Fault1Data[%d]_Success\n", Fault3.Fault_ID);
        Status3 = 1;
    }
    else
    {
        //printf("Tabl2Fault1Data[%d]_Failed\n", Fault3.Fault_ID);
        Status3 = 0;
    }

    if((Status1 == 1) && (Status2 == 1) && (Status3 == 1))
    {
        printf("Init_Success\n");
    }
    else
    {
        printf("Init__Failed\n");
    }

}

void Check_Write_DATA(UINT8 TestCase)
{
   Fault_Structure_Name_1 Var1;
   Table_1_Data_S Test;

   if(TestCase == 1)
   {
      memcpy(&Test, NVM_DATA, sizeof(Table_1_Data_S));
      if((Test.Fault_ID == 1001) && \
        (Test.Physical_Location == 0xFE000200) && \
        (Test.Occurance_Count == 2))
        {
            printf("Write_Success\n");
        }
        else
        {
            printf("Write__Failed\n");
        }
   }
   else
   {
    memcpy(&Var1, NVM_DATA, sizeof(Fault_Structure_Name_1));
    if((Var1.Fault_ID == 1001) && \
        (Var1.Flight_Leg == SW_FlightLeg) && \
        (Var1.Flight_Phase == SW_FlightPhase) && \
        (Var1.LRU_ID == SW_LRUID) && \
        (Var1.Time_Stamp == SW_TimeStamp) && \
        (Var1.SNAPSHOT_Data.Flight_Para_1 == SW_Eng_Data_2) && \
        (Var1.SNAPSHOT_Data.Flight_Para_2 == SW_Eng_Data_1))
        {
            printf("Write_Success\n");
        }
        else
        {
            printf("Write__Failed\n");
        }
   }
}

void Check_Read_DATA(Fault_Structure_Name_2 *Data)
{
   if((Data->Fault_ID == 1001) && \
       (Data->Flight_Leg == SW_FlightLeg) && \
       (Data->Flight_Phase == SW_FlightPhase) && \
       (Data->LRU_ID == SW_LRUID) && \
       (Data->Time_Stamp == SW_TimeStamp) && \
       (Data->SNAPSHOT_Data.Flight_Para_2 == SW_Eng_Data_2) && \
       (Data->SNAPSHOT_Data.Flight_Para_3 == SW_Eng_Data_1))
    {
        printf("FaultID:%d\n", Data->Fault_ID);
        printf("Flight_Leg:%d\n", Data->Flight_Leg);
        printf("Flight_Phase:%d\n", Data->Flight_Phase);
        printf("LRU_ID:%d\n", Data->LRU_ID);
        printf("Time_Stamp:%x\n", Data->Time_Stamp);
        printf("Flight_Para_2:%x\n", Data->SNAPSHOT_Data.Flight_Para_2);
        printf("Flight_Para_3:%x\n", Data->SNAPSHOT_Data.Flight_Para_3);
        printf("Read_Success\n");
    }
    else
    {
        printf("Read__Failed\n");
    } 
}

/**********************************************************************************/
/**********************************************************************************/
/*****************************CODE to be tested************************************/
/**********************************************************************************/
/**********************************************************************************/
void Fault_init(void)
{
/*======This is updated from Logic.c template File============*/
	Table_1_Data_S Table1Data; 
	UINT8 Size = 0;
	UINT8 i = 0;
	UINT8 k = 0;
	UINT32 OffsetAddress = 0x1000000;
	UINT8 * Table2Data;
	
	Read_NVM_Data(OffsetAddress,sizeof(Table1Data),(UINT8 *)&Table1Data);
	
	while(Table1Data.Occurance_Count)
	{
       NVM_DataTable1[Size].Fault_ID = Table1Data.Fault_ID;
	   NVM_DataTable1[Size].Physical_Location = Table1Data.Physical_Location;
	   NVM_DataTable1[Size].Occurance_Count = Table1Data.Occurance_Count;
	   
	   OffsetAddress = OffsetAddress+sizeof(Table1Data);
	   Read_NVM_Data(OffsetAddress,sizeof(Table1Data),(UINT8 *)&Table1Data);

       Size++;
	
	}
	
	NVM_Fault_Count = Size;
	Table2Data = &NVM_DataTable2;
	
	for(i = 0; i < NVM_Fault_Count; i++)
	{
        /*@@@ Start Loop @@@*/
        if(NVM_DataTable1[i].Fault_ID == 1001)
        {
            Read_NVM_Data(NVM_DataTable1[i].Physical_Location, sizeof(Fault_Structure_Name_1), Table2Data);
            Table2Data += sizeof(Fault_Structure_Name_1);
        }
        
        if(NVM_DataTable1[i].Fault_ID == 2005)
        {
            Read_NVM_Data(NVM_DataTable1[i].Physical_Location, sizeof(Fault_Structure_Name_2), Table2Data);
            Table2Data += sizeof(Fault_Structure_Name_2);
        }
        
        if(NVM_DataTable1[i].Fault_ID == 1003)
        {
            Read_NVM_Data(NVM_DataTable1[i].Physical_Location, sizeof(Fault_Structure_Name_3), Table2Data);
            Table2Data += sizeof(Fault_Structure_Name_3);
        }
        /*@@@ End Loop @@@*/
	}
	
	NVM_Available_Address = Table2Data;

/*===========================================================*/
}
UINT8 Write_Fault_Data(UINT16  Fault_ID, UINT8*  Data)
{
/*======This is updated from Logic.c template File============*/
	Table_1_Data_S Table1Data;
	UINT8 i = 0;
	UINT32 OffsetAddress = 0x1000000;
	
	for(i = 0; i < NVM_Fault_Count; i++)
	{
		if(NVM_DataTable1[i].Fault_ID == Fault_ID)
		{
			NVM_DataTable1[i].Occurance_Count += 1;
			Write_NVM_Data((OffsetAddress+(i*sizeof(Table_1_Data_S))), sizeof(Table_1_Data_S), &(NVM_DataTable1[i]));
			break;
		}
	}
	
	if(i == NVM_Fault_Count)
	{
		/*@@@ Start Loop @@@*/
		if(Fault_ID == 1001)
		{
			Fault_Structure_Name_1 Var;
			
			Var.Fault_ID = Fault_ID;
			/*@@@ Start Inner Loop @@@*/
			Var.Time_Stamp = SW_TimeStamp;
			Var.LRU_ID = SW_LRUID;
			Var.Flight_Phase = SW_FlightPhase;
			Var.Flight_Leg = SW_FlightLeg;
			Var.SNAPSHOT_Data.Flight_Para_1 = SW_Eng_Data_2;
			Var.SNAPSHOT_Data.Flight_Para_2 = SW_Eng_Data_1;
/*@@@ End Inner Loop @@@*/
			
			
			Write_NVM_Data(NVM_Available_Address, sizeof(Fault_Structure_Name_1), &Var);
		}
		
		if(Fault_ID == 2005)
		{
			Fault_Structure_Name_2 Var;
			
			Var.Fault_ID = Fault_ID;
			/*@@@ Start Inner Loop @@@*/
			Var.Time_Stamp = SW_TimeStamp;
			Var.LRU_ID = SW_LRUID;
			Var.Flight_Phase = SW_FlightPhase;
			Var.Flight_Leg = SW_FlightLeg;
			Var.SNAPSHOT_Data.Flight_Para_2 = SW_Eng_Data_1;
			Var.SNAPSHOT_Data.Flight_Para_3 = SW_Eng_Data_3;
/*@@@ End Inner Loop @@@*/
			
			
			Write_NVM_Data(NVM_Available_Address, sizeof(Fault_Structure_Name_2), &Var);
		}
		
		if(Fault_ID == 1003)
		{
			Fault_Structure_Name_3 Var;
			
			Var.Fault_ID = Fault_ID;
			/*@@@ Start Inner Loop @@@*/
			Var.Time_Stamp = SW_TimeStamp;
			Var.LRU_ID = SW_LRUID;
			Var.Flight_Phase = SW_FlightPhase;
			Var.Flight_Leg = SW_FlightLeg;
/*@@@ End Inner Loop @@@*/
			
			
			Write_NVM_Data(NVM_Available_Address, sizeof(Fault_Structure_Name_3), &Var);
		}
		/*@@@ End Loop @@@*/	
	}

/*===========================================================*/
    return SUCCESS;
}
UINT8 Read_Single_Fault_Data(UINT16  Fault_ID, UINT8*  Data)
{
/*======This is updated from Logic.c template File============*/
    Table_1_Data_S Table1Data;
	UINT8 i = 0;
	UINT32 OffsetAddress = 0x1000000;
	
	for(i = 0; i < NVM_Fault_Count; i++)
	{
		/*@@@ Start Loop @@@*/
		if(NVM_DataTable1[i].Fault_ID == 1001)
		{
			Read_NVM_Data(NVM_DataTable1[i].Physical_Location, sizeof(Fault_Structure_Name_1), Data);
			break;
		}
		
		if(NVM_DataTable1[i].Fault_ID == 2005)
		{
			Read_NVM_Data(NVM_DataTable1[i].Physical_Location, sizeof(Fault_Structure_Name_2), Data);
			break;
		}
		
		if(NVM_DataTable1[i].Fault_ID == 1003)
		{
			Read_NVM_Data(NVM_DataTable1[i].Physical_Location, sizeof(Fault_Structure_Name_3), Data);
			break;
		}
		/*@@@ End Loop @@@*/
	}

/*===========================================================*/
    return SUCCESS;
}


/* Stub function */

UINT8 Write_NVM_Data(UINT32 OffsetAddress, UINT16 Size, UINT8 *Data)
{
   NVM_ADDRESS = OffsetAddress;

   printf("NVM_Writing_InProgress\n");
   for(int i= 0; i<Size; i++)
   {
      NVM_DATA[i] = Data[i];
      printf("Data[%d]=%x\n", i, NVM_DATA[i]);
   }
   printf("NVM_Write_End\n");
    return 0;
}

UINT8 Read_NVM_Data(UINT32 OffsetAddress, UINT16 Size, UINT8 *Data)
{
   Table_1_Data_S Table1Data;
   Fault_Structure_Name_1 Fault1;
   Fault_Structure_Name_2 Fault2;
   Fault_Structure_Name_3 Fault3;


   if(OffsetAddress == 0x1000000)
   {
      Table1Data.Fault_ID = 1001;
      Table1Data.Physical_Location = 0xFE000200;
      Table1Data.Occurance_Count = 1;
      memcpy(Data, &Table1Data, sizeof(Table1Data));
   }
   else if(OffsetAddress == 0x1000000+sizeof(Table1Data))
   {
      Table1Data.Fault_ID = 2005;
      Table1Data.Physical_Location = 0xFE000204;
      Table1Data.Occurance_Count = 1;
      memcpy(Data, &Table1Data, sizeof(Table1Data));
   }
   else if(OffsetAddress == 0x1000000+(2*sizeof(Table1Data)))
   {
      Table1Data.Fault_ID = 1003;
      Table1Data.Physical_Location = 0xFE00020A;
      Table1Data.Occurance_Count = 1;

      memcpy(Data, &Table1Data, sizeof(Table1Data));
   }
   else if(OffsetAddress == 0x1000000+(3*sizeof(Table1Data)))
   {
      Table1Data.Fault_ID = 0;
      Table1Data.Physical_Location = 0;
      Table1Data.Occurance_Count = 0;

      memcpy(Data, &Table1Data, sizeof(Table1Data));

   }
   else if(OffsetAddress == 0xFE000200)
   {
        Fault1.Fault_ID = 1001;
        Fault1.Flight_Leg = 2;
        Fault1.Flight_Phase = 1;
        Fault1.LRU_ID = 100;
        Fault1.Time_Stamp = 0xAABBCCDD;
        Fault1.SNAPSHOT_Data.Flight_Para_1 = 0xB;
        Fault1.SNAPSHOT_Data.Flight_Para_2 = 0xA;

        memcpy(Data, &Fault1, sizeof(Fault1));
   }
   else if(OffsetAddress == 0xFE000204)
   {
        Fault2.Fault_ID = 2005;
        Fault2.Flight_Leg = 2;
        Fault2.Flight_Phase = 1;
        Fault2.LRU_ID = 100;
        Fault2.Time_Stamp = 0xAABBCCDD;
        Fault2.SNAPSHOT_Data.Flight_Para_2 = 0xA;
        Fault2.SNAPSHOT_Data.Flight_Para_3 = 0xC;

        memcpy(Data, &Fault2, sizeof(Fault2));
   }
   else if(OffsetAddress == 0xFE00020A)
   {
        Fault3.Fault_ID = 1003;
        Fault3.Flight_Leg = 2;
        Fault3.Flight_Phase = 1;
        Fault3.LRU_ID = 100;
        Fault3.Time_Stamp = 0xAABBCCDD;

        memcpy(Data, &Fault3, sizeof(Fault3));
   }
   else
   {

   }
   return 0;
}

void SET_SW_VARIABLE(void)
{
  SW_TimeStamp = 0xAABBCCDD;
  SW_LRUID = 100;
  SW_FlightPhase = 1;
  SW_FlightLeg = 2;

  SW_Eng_Data_1 = 0xA;
  SW_Eng_Data_2 = 0xB;
  SW_Eng_Data_3 = 0xC;
  SW_Eng_Data_4 = 0xD;
}

void SET_TESTDATA(Fault_Structure_Name_1 *Data)
{
    Data->Fault_ID = 1001;
    Data->Flight_Leg = SW_FlightLeg;
    Data->Flight_Phase = SW_FlightPhase;
    Data->LRU_ID = SW_LRUID;
    Data->Time_Stamp = SW_TimeStamp;
    Data->SNAPSHOT_Data.Flight_Para_1 = SW_Eng_Data_2;
    Data->SNAPSHOT_Data.Flight_Para_2 = SW_Eng_Data_1;
}
