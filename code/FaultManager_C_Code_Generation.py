# -*- coding: utf-8 -*-
"""
Created on Sun Mar 12 13:16:39 2023

@author: tanma
"""
import cfile as C
import numpy as np
import LogicUpdate as lu

def GetParameterDetails(Dict_Function):
    ParaList = []
    Type_List = []
    VarName_List = []
    for key in Dict_Function.keys():
        if key.endswith("_type"):
            Type_List.append(Dict_Function.get(key))
        if key.endswith("_VarName"):
            VarName_List.append(" " + Dict_Function.get(key))
    
    for i in range(len(Type_List)):
        ParaList.append(Type_List[i] + " " + VarName_List[i])
        
    return ParaList

def GenerateCode(CfileNames, Dict_WriteFun, Dict_ReadSingleFun, Dict_ReadAllFun, TFaultData, VarMapList, TFaultIDMap, Offset_Address, TUSER_Defined_Data):

    #Init Function
    func0 = C.function('Fault_init', 'void')
    body0 = C.block(innerIndent=4)
    #body0.append(C.statement(C.variable('OffsetAddress', typename='UINT32', pointer=1)))
    #body0.append(C.statement(C.variable('Read', typename='UINT8', pointer=1)))
    #Logic to be imported from text file and appended Here
    body0.append(C.comment('======This is updated from Logic.c template File============'))
    
    body0.append(lu.GetInitNVMCode(TFaultData, VarMapList, TFaultIDMap, Offset_Address))
    
    body0.append(C.comment('==========================================================='))
    #Argument = "OffsetAddress" + "," + "Size" + "," + "&Read";
    #body0.append(C.statement(C.fcall('Read_NVM_Data').add_arg(Argument)))
    
    #Write Function
    ParameterList = GetParameterDetails(Dict_WriteFun)
    func1 = C.function(Dict_WriteFun.get("Function_Name"), 'UINT8', params=ParameterList)
    body1 = C.block(innerIndent=4)
    
    #Logic to be imported from text file and appended Here
    body1.append(C.comment('======This is updated from Logic.c template File============'))
    
    body1.append(lu.GetWriteFaultNVMCode(TFaultData, VarMapList, TFaultIDMap, Offset_Address, TUSER_Defined_Data))
    
    body1.append(C.comment('==========================================================='))
    #Argument = "OffsetAddress" + "," + "Size" + "," + "&WriteData";
    #body1.append(C.statement(C.fcall('Write_NVM_Data').add_arg(Argument)))
    body1.append(C.statement('return SUCCESS'))
    
    #Single Read Function
    ParameterList = GetParameterDetails(Dict_ReadSingleFun)
    func2 = C.function(Dict_ReadSingleFun.get("Function_Name"), 'UINT8', params=ParameterList)
    body2 = C.block(innerIndent=4)
    
    #Logic to be imported from text file and appended Here
    body2.append(C.comment('======This is updated from Logic.c template File============'))
    
    body2.append(lu.GetReadNVMCode(TFaultData, VarMapList, TFaultIDMap, Offset_Address))
    
    body2.append(C.comment('==========================================================='))
    #Argument = "OffsetAddress" + "," + "Size" + "," + "&ReadData";
    #body2.append(C.statement(C.fcall('Read_NVM_Data').add_arg(Argument)))
    body2.append(C.statement('return SUCCESS'))

    #All Read Function
    ParameterList = GetParameterDetails(Dict_ReadAllFun)
    func3 = C.function(Dict_ReadAllFun.get("Function_Name"), 'UINT8', params=ParameterList)
    body3 = C.block(innerIndent=4)
    
    #Logic to be imported from text file and appended Here
    body3.append(C.statement('//To be updated'))
    Argument = "OffsetAddress" + "," + "Size" + "," + "&ReadData";
    body3.append(C.statement(C.fcall('Read_NVM_Data').add_arg(Argument)))
    body3.append(C.statement('return SUCCESS'))
    
    Fault_Code = C.sequence()
    #Fault_Code = C.cfile(CfileNames[0])
    Fault_Code.append(C.sysinclude(CfileNames[1]))
    Fault_Code.append(C.blank())
    
    Fault_Code.append(C.statement(C.variable('NVM_DataTable2', typename='UINT8',array=100000)))
    Fault_Code.append(C.statement(C.variable('NVM_DataTable1', typename='Table_1_Data_S',array=100)))
    Fault_Code.append(C.statement(C.variable('NVM_Fault_Count', typename='UINT16',array=None)))
    Fault_Code.append(C.statement(C.variable('NVM_Available_Address', typename='UINT32',array=None)))
    
    Fault_Code.append(func0)
    Fault_Code.append(body0)
    Fault_Code.append(func1)
    Fault_Code.append(body1)
    Fault_Code.append(func2)
    Fault_Code.append(body2)
    #Fault_Code.append(func3)
    #Fault_Code.append(body3)
    Fault_Code.append(C.blank(4))
    #code.append(C.statement(C.fcall(func.name, ['4', '5'])))

    #print(str(Fault_Code))
    f = open('output/' + CfileNames[0], "w")
    f.write(str(Fault_Code))
    f.close()
    
def GenerateFaultLogHeader(CfileNames, IncludeFileNames, TFaultData):
    
    Fault_Header = C.sequence()
    HName = CfileNames[1].upper()
    Fault_Header.append("#ifndef" + " " + HName[:len(HName) - 2] + "_H")
    Fault_Header.append("#define" + " " + HName[:len(HName) - 2] + "_H")
    Fault_Header.append(C.blank(2))
    
    for i in range(len(IncludeFileNames)):
        Fault_Header.append(C.include(IncludeFileNames[i][0],sys=False))
 
    TFaultData.fillna(0)
    
    Start_Index_List = (TFaultData[TFaultData == '#Start'].stack().index.tolist())
    End_Index_List = (TFaultData[TFaultData == '#End'].stack().index.tolist())
    #print(Start_Index_List[0][0])
    #print(End_Index_List[0][0])
    
    for m in range(len(Start_Index_List)):
        row_list = []
        for i in range(Start_Index_List[m][0], End_Index_List[m][0] - 2):
            row_list.append(TFaultData.loc[i+2, :].values.flatten().tolist())

        body = C.block(innerIndent=4)
        for x in range(len(row_list)):
            Member = row_list[x][4] + " " + row_list[x][3]
            body.append(C.statement(Member))
        
        Struct = C.struct(name=row_list[0][1] + '_H', block=body, typedef=row_list[0][1]+";")
        Fault_Header.append(Struct)
        Fault_Header.append(C.blank(1))

    Fault_Header.append(C.blank(4))
    Fault_Header.append("#endif")
    Fault_Header.append(C.blank(1))
    #print(str(Fault_Header))
    f = open('output/' + CfileNames[1], "w")
    f.write(str(Fault_Header))
    f.close()

def GenerateUserDefinedHeader(CfileName, TUSER_Defined_Data):
    UserDefined_Header = C.sequence()
    HName = CfileName.upper()
    UserDefined_Header.append("#ifndef" + " " + HName[:len(HName) - 2] + "_H")
    UserDefined_Header.append("#define" + " " + HName[:len(HName) - 2] + "_H")
    UserDefined_Header.append(C.blank(2))
    
    Start_Index_List = (TUSER_Defined_Data[TUSER_Defined_Data == '#Start'].stack().index.tolist())
    End_Index_List = (TUSER_Defined_Data[TUSER_Defined_Data == '#End'].stack().index.tolist())
    for m in range(len(Start_Index_List)):
        row_list = []
        for i in range(Start_Index_List[m][0], End_Index_List[m][0]-2):
            row_list.append(TUSER_Defined_Data.loc[i+2, :].values.flatten().tolist())
        body = C.block(innerIndent=4)
        for x in range(len(row_list)):
            Member = row_list[x][3] + " " + row_list[x][2]
            body.append(C.statement(Member))
        Struct = C.struct(name=row_list[0][1] + '_H', block=body, typedef=row_list[0][1]+";")
        UserDefined_Header.append(Struct)
        UserDefined_Header.append(C.blank(1))
    
    UserDefined_Header.append(C.blank(4))
    UserDefined_Header.append("#endif")
    UserDefined_Header.append(C.blank(1))
    #print(str(UserDefined_Header))
    f = open('output/' + CfileName, "w")
    f.write(str(UserDefined_Header))
    f.close()

