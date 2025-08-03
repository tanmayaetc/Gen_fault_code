####INIT####
	Table_1_Data_S Table1Data; 
	UINT8 Size = 0;
	UINT8 i = 0;
	UINT8 k = 0;
	UINT32 OffsetAddress = $$$OffsetAddressTable1$$$;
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
		if(NVM_DataTable1[i].Fault_ID == $$$Fault_ID_X1$$$)
		{
			Read_NVM_Data(NVM_DataTable1[i].Physical_Location, sizeof($$$Fault_Structure_Name$$$), Table2Data);
			Table2Data += sizeof($$$Fault_Structure_Name$$$);
		}
		/*@@@ End Loop @@@*/
	}
	
	NVM_Available_Address = Table2Data;
####INIT####

####Write_FaultData####
	Table_1_Data_S Table1Data;
	UINT8 i = 0;
	UINT32 OffsetAddress = $$$OffsetAddressTable1$$$;
	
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
		if(Fault_ID == $$$Fault_ID_X1$$$)
		{
			$$$Fault_Structure_Name$$$ Var;
			
			Var.Fault_ID = Fault_ID;
			/*@@@ Start Inner Loop @@@*/
			$$$Var.Member_DataX = SW_Variable_Name$$$$;
			/*@@@ End Inner Loop @@@*/
			
			
			Write_NVM_Data(NVM_Available_Address, sizeof($$$Fault_Structure_Name$$$), &Var);
		}
		/*@@@ End Loop @@@*/	
	}
####Write_FaultData####

####Read_FaultData####
    Table_1_Data_S Table1Data;
	UINT8 i = 0;
	UINT32 OffsetAddress = $$$OffsetAddressTable1$$$;
	
	for(i = 0; i < NVM_Fault_Count; i++)
	{
		/*@@@ Start Loop @@@*/
		if(NVM_DataTable1[i].Fault_ID == $$$Fault_ID_X1$$$)
		{
			Read_NVM_Data(NVM_DataTable1[i].Physical_Location, sizeof($$$Fault_Structure_Name$$$), Data);
			break;
		}
		/*@@@ End Loop @@@*/
	}
####Read_FaultData####

####Read_AllFaultData####
{
    //To be updated;
    Read_NVM_Data(FaultAddress, &ReadData);
    return SUCCESS;
}
####Read_AllFaultData####