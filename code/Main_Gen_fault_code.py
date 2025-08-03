# -*- coding: utf-8 -*-
"""
Created on Sat Jan 28 18:39:46 2023

@author: Tanmaya Kumar Jena
"""
import pandas as pd
#from csnake import CodeWriter, Variable, FormattedLiteral
import numpy as np
import FaultManager_C_Code_Generation as Cgen 


def CreateFileName(name):
    return name+".c", name+".h"

def CreateFunactionName(DataFrame, FunName):
    Dict_Fun = {'Function_Name': FunName};
    for Row in range(TDataWrite_Service.shape[0]):
        Key_name1 = DataFrame.loc[Row][0] + '_type'
        Key_name2 = DataFrame.loc[Row][0] + '_VarName'
        Dict_Fun.update({Key_name1 : DataFrame.loc[Row][1]})
        Dict_Fun.update({Key_name2 : DataFrame.loc[Row][2]})
    return Dict_Fun


def CreateSWVarMppList(List1, List2):
    List =[]
    for i in range(len(List1)):
        if List1[i][1] != 'NotApplicable':
           #print(List1[i])
           List.append(List1[i])
    for i in range(len(List2)):
        if List2[i][1] != 'NotApplicable':
           #print(List2[i])
           List.append(List2[i])

    return List


#Main_Code
# Read from Template Files
TDataMain = pd.read_excel('template/Template.xlsx', sheet_name='Main')
TDataWrite_Service = pd.read_excel('template/Template.xlsx', sheet_name='Write_Service')
TDataRead_Single_Fault_Service = pd.read_excel('template/Template.xlsx', sheet_name='Read_Single_Fault_Service')
TDataRead_All_Fault_Service = pd.read_excel('template/Template.xlsx', sheet_name='Read_All_Fault_Service')
TDataMacros = pd.read_excel('template/Template.xlsx', sheet_name='Macros')
TDataIncludeFileName  = pd.read_excel('template/Template.xlsx', sheet_name='Include_Files')
TFaultData = pd.read_excel('input/Fault_descriptions.xlsm', sheet_name='Fault')
TUSER_Defined_Data = pd.read_excel('input/Fault_descriptions.xlsm', sheet_name='USER_Defined_Data')
TSWVarMap_1 = pd.read_excel('input/Fault_descriptions.xlsm', sheet_name='SW_Variable_Mapping_1')
TSWVarMap_2 = pd.read_excel('input/Fault_descriptions.xlsm', sheet_name='SW_Variable_Mapping_2')
TFaultIDMap = pd.read_excel('input/Fault_descriptions.xlsm', sheet_name='Fault_ID_Catagory_Map')
VarMapList = CreateSWVarMppList(TSWVarMap_1.values.tolist(), TSWVarMap_2.values.tolist())

#Create List with file name
CfileNames = CreateFileName(TDataMain.loc[1][1])

#Create Dictionary with function parameter details
Dict_WriteFun = CreateFunactionName(TDataWrite_Service,TDataMain.loc[2][1])
Dict_ReadSingleFun = CreateFunactionName(TDataRead_Single_Fault_Service, TDataMain.loc[3][1])
Dict_ReadAllFun = CreateFunactionName(TDataRead_Single_Fault_Service, TDataMain.loc[4][1])

Offset_Address = []
Offset_Address.append(TDataMain.loc[5][1])
Offset_Address.append(TDataMain.loc[6][1])

Cgen.GenerateFaultLogHeader(CfileNames, TDataIncludeFileName.values.tolist(), TFaultData)
Cgen.GenerateCode(CfileNames, Dict_WriteFun, Dict_ReadSingleFun, Dict_ReadAllFun, TFaultData, VarMapList, TFaultIDMap, Offset_Address, TUSER_Defined_Data)
Cgen.GenerateUserDefinedHeader('User_Defined_Types.h', TUSER_Defined_Data)




#print(Dict_WriteFun)
#print(Dict_ReadSingleFun)
#print(Dict_ReadAllFun)
#print(TDataWrite_Service)
#print(CfileNames)
#print(TDataMain)
#print(TDataWrite_Service)
#print(TDataRead_Single_Fault_Service)
#print(TDataRead_All_Fault_Service)
#print(TDataMacros)
 


