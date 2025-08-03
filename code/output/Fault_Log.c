#include <Fault_Log.h>

UINT8 NVM_DataTable2[100000];
Table_1_Data_S NVM_DataTable1[100];
UINT16 NVM_Fault_Count;
UINT32 NVM_Available_Address;
void Fault_init(void)
{
/*======This is updated from Logic.c template File============*/
	Table_1_Data_S Table1Data; 
	UINT8 Size = 0;
	UINT8 i = 0;
	UINT8 k = 0;
	UINT32 OffsetAddress = 0x1000000;
	UINT8 * Table2Data;
	
	Read_NVM_Data(OffsetAddress,sizeof(Table1Data),&Table1Data);
	
	while(Table1Data.Occurance_Count)
	{
       NVM_DataTable1[Size].Fault_ID = Table1Data.Fault_ID;
	   NVM_DataTable1[Size].Physical_Location = Table1Data.Physical_Location;
	   NVM_DataTable1[Size].Occurance_Count = Table1Data.Occurance_Count;
	   
	   OffsetAddress = OffsetAddress+sizeof(Table1Data);
	   Read_NVM_Data(OffsetAddress,sizeof(Table1Data),&Table1Data);
	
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




