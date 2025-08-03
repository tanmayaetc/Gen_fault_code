#ifndef NVM_DRIVER_API_H
#define NVM_DRIVER_API_H

extern UINT8 Read_NVM_Data(UINT32 *OffsetAddress, UINT16 Size, UINT8 *Data);
extern UINT8 Write_NVM_Data(UINT32 *OffsetAddress, UINT16 Size, UINT8 *Data);

#endif