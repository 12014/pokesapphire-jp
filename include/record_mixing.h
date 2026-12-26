#ifndef GUARD_RECORD_MIXING_H
#define GUARD_RECORD_MIXING_H

#include <stddef.h>

void RecordMixing_PrepareExchangePacket(void);
void RecordMixing_ReceiveExchangePacket(u32 which);
void Task_RecordMixing_SoundEffect(u8 taskId);
void Task_RecordMixing_Main(u8 taskId);
void Task_MixingRecordsRecv(u8 taskId);
void Task_RecordMixing_SendPacket(u8 taskId);
void Task_RecordMixing_CopyReceiveBuffer(u8 taskId);
void Task_WaitReceivePacket(u8 taskId);
void Task_RecordMixing_ReceivePacket(u8 taskId);
void Task_RecordMixing_SendPacket_SwitchToReceive(u8 taskId);
void *LoadPtrFromTaskData(u16 *);
void StorePtrInTaskData(void *, u16 *);
u8 GetMultiplayerId_(void);
u16 *GetPlayerRecvBuffer(u8 player);
void Task_CopyReceiveBuffer(void);
void ShufflePlayerIndices(u8 *a);
void ReceiveOldManData(u8 *a, size_t size, u8 index);
void ReceiveBattleTowerData(void *battleTowerRecord, u32 size, u8 index);
u8 GetDaycareMailItemId(struct DayCareMail *a);
void SwapDaycareMail(u8 *, size_t, u8[][2], u8 d, u8 e);
u8 HandleStateAyCareMail(u8 *a);

// ASM
void ReceiveDaycareMailData(struct RecordMixingDayCareMail *src, size_t recordSize, u8 which, TVShow *shows);
void ReceiveGiftItem(u16 *pItemId, u8 b);
void Task_DoRecordMixing(u8);

#endif // GUARD_RECORD_MIXING_H
