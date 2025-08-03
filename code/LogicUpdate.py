# -*- coding: utf-8 -*-
"""
Created on Mon Mar 13 21:01:21 2023

@author: tanma
"""

import re

def in_list(item,L):
    for i in L:
        if item in i:
            return L.index(i)
    return -1


def GetMemberList(StructureName,TFaultData, SWVarMapList, TUSER_Defined_Data):
    
    UpdatedString = ""
    FoundIndex = []
    for m in range(TFaultData.shape[0]):
        if TFaultData.loc[m][1] == StructureName:
            FoundIndex.append(m)
            
    for m in range(len(FoundIndex)):
            tempstr = ""
            
            #print(FoundIndex)
            
            if TFaultData.loc[FoundIndex[m]][3] != "SNAPSHOT_Data":
                if TFaultData.loc[FoundIndex[m]][3] != "Fault_ID":
                    index = in_list(TFaultData.loc[FoundIndex[m]][3], SWVarMapList)
                    tempstr = tempstr + "Var."+ TFaultData.loc[FoundIndex[m]][3] + " = " + SWVarMapList[index][1] + ";"+ "\n"
                    UpdatedString += "			"+ tempstr
                
            
            if TFaultData.loc[FoundIndex[m]][3] == "SNAPSHOT_Data":
                #print(TUSER_Defined_Data.shape[0])
                FoundEngdataIndex = []
                for h in range(TUSER_Defined_Data.shape[0]):
                    if TUSER_Defined_Data.loc[h][1] == TFaultData.loc[FoundIndex[m]][4]:
                        FoundEngdataIndex.append(h)
                        
                for k in range(len(FoundEngdataIndex)):
                    tempstr = ""
                    index = in_list(TUSER_Defined_Data.loc[FoundEngdataIndex[k]][2], SWVarMapList)
                    tempstr = tempstr + "Var."+ TFaultData.loc[FoundIndex[m]][3] +"." + TUSER_Defined_Data.loc[FoundEngdataIndex[k]][2] + " = " +  SWVarMapList[index][1]+";"+ "\n"
                    UpdatedString += "			" + tempstr
                            
            
            #print(tempstr)

    #print('----------------------')
    #print(UpdatedString)
    #print('----------------------')
    return UpdatedString


def GetInitNVMCode(TFaultData, VarMapList, TFaultIDMap, Offset_Address):
    f = open('template/Logic_Template.c', "r")
    FileData = f.read()
    LineList = []
    for m in re.finditer('####INIT####', FileData):
         LineList.append(m.end())
    
    StrInitFunc = FileData[LineList[0]+1:(LineList[1]-(len('####INIT####')))]
    
    StrInitFunc = StrInitFunc.replace("$$$OffsetAddressTable1$$$", Offset_Address[0])
    StrInitFunc = StrInitFunc.replace("$$$SizeOfMappingTable$$$", str(TFaultIDMap.shape[0]))

    LineList = []
    LineList.append(StrInitFunc.find('/*@@@ Start Loop @@@*/') + len('/*@@@ Start Loop @@@*/'))
    LineList.append(StrInitFunc.find('/*@@@ End Loop @@@*/'))
         
    StrLoop = StrInitFunc[LineList[0]:LineList[1]]
    
    #TempStr = StrLoop
    FinalLoop = ""
    
    for m in range(TFaultIDMap.shape[0]):
       TempStr = StrLoop
       TempStr = TempStr.replace("$$$Fault_ID_X1$$$", (str(TFaultIDMap.loc[m][0])))
       TempStr = TempStr.replace("$$$Fault_Structure_Name$$$", (TFaultIDMap.loc[m][1]))
       #print(TempStr)
       #print('++++++')
       FinalLoop = FinalLoop + TempStr

    #print(FinalLoop)
    #print('---------------')
    #print(StrInitFunc)
    
    StrInitFunc = StrInitFunc.replace(StrLoop, FinalLoop)
    
    f.close()
    
    return(StrInitFunc)

def GetWriteFaultNVMCode(TFaultData, VarMapList, TFaultIDMap, Offset_Address, TUSER_Defined_Data):
    f = open('template/Logic_Template.c', "r")
    FileData = f.read()
    LineList = []
    for m in re.finditer('####Write_FaultData####', FileData):
         LineList.append(m.end())
    
    StrWriteFunc = FileData[LineList[0]+1:(LineList[1]-(len('####Write_FaultData####')))]
    
    StrWriteFunc = StrWriteFunc.replace("$$$OffsetAddressTable1$$$", Offset_Address[0])

    LineList = []
    LineList.append(StrWriteFunc.find('/*@@@ Start Loop @@@*/') + len('/*@@@ Start Loop @@@*/'))
    LineList.append(StrWriteFunc.find('/*@@@ End Loop @@@*/'))
         
    StrLoop = StrWriteFunc[LineList[0]:LineList[1]]
    
    #TempStr = StrLoop
    FinalLoop = ""
    #print(StrLoop)
    #print("-------------------")
    
    for m in range(TFaultIDMap.shape[0]):
       TempStr = StrLoop
       TempStr = TempStr.replace("$$$Fault_ID_X1$$$", (str(TFaultIDMap.loc[m][0])))
       TempStr = TempStr.replace("$$$Fault_Structure_Name$$$", (str(TFaultIDMap.loc[m][1])))
       
       InnerLineList = []
       InnerLineList.append(StrWriteFunc.find('/*@@@ Start Inner Loop @@@*/') + len('/*@@@ Start Inner Loop @@@*/') + 1)
       InnerLineList.append(StrWriteFunc.find('/*@@@ End Inner Loop @@@*/'))
       StrInnerLoop = StrWriteFunc[InnerLineList[0]:InnerLineList[1]]
       TempStr = TempStr.replace(StrInnerLoop, GetMemberList(str(TFaultIDMap.loc[m][1]), TFaultData, VarMapList,TUSER_Defined_Data))
       
       FinalLoop = FinalLoop + TempStr
       #print(TempStr)
       #print('---------------')

    #print(FinalLoop)
    #print('---------------')
    #print(StrInitFunc)
    
    StrWriteFunc = StrWriteFunc.replace(StrLoop, FinalLoop)
    
    #print(StrWriteFunc)
    
    f.close()
    
    return(StrWriteFunc)

def GetReadNVMCode(TFaultData, VarMapList, TFaultIDMap, Offset_Address):
    f = open('template/Logic_Template.c', "r")
    FileData = f.read()
    LineList = []
    for m in re.finditer('####Read_FaultData####', FileData):
         LineList.append(m.end())
    
    StrReadFunc = FileData[LineList[0]+1:(LineList[1]-(len('####Read_FaultData####')))]
    
    StrReadFunc = StrReadFunc.replace("$$$OffsetAddressTable1$$$", Offset_Address[0])

    LineList = []
    LineList.append(StrReadFunc.find('/*@@@ Start Loop @@@*/') + len('/*@@@ Start Loop @@@*/'))
    LineList.append(StrReadFunc.find('/*@@@ End Loop @@@*/'))
         
    StrLoop = StrReadFunc[LineList[0]:LineList[1]]
    
    #TempStr = StrLoop
    FinalLoop = ""
    
    for m in range(TFaultIDMap.shape[0]):
       TempStr = StrLoop
       TempStr = TempStr.replace("$$$Fault_ID_X1$$$", (str(TFaultIDMap.loc[m][0])))
       TempStr = TempStr.replace("$$$Fault_Structure_Name$$$", (TFaultIDMap.loc[m][1]))
       FinalLoop = FinalLoop + TempStr

    
    StrReadFunc = StrReadFunc.replace(StrLoop, FinalLoop)
    
    f.close()
    
    return(StrReadFunc)