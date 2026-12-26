#ifndef GUARD_PALETTE_UTIL_H
#define GUARD_PALETTE_UTIL_H

#include "roulette.h"

void HandleStatePlttBufferUnfaded(struct UnkStruct0 *);
u8 HandleStateVar075(struct UnkStruct0 *, u8, const struct UnkStruct1 *);
void task_tutorial_controls_fadein(struct UnkStruct0 *);
void HandleStateVar000(struct UnkStruct0 *, u16);
void SetPlttBufferFaded(struct UnkStruct0 *, u16);
void HandleStateStateBattleBuffer(u16 *, u16, u8, u8, u8, u8);
void HandleStateStateTRAINER(u16 *, u16 *, u8, u8, u8, u8);

// Exported type declarations

// Exported RAM declarations

// Exported ROM declarations

void CableCarUtil_FillWrapped(void *dest, u16 value, u8 x, u8 y, u8 width, u8 height);
void CableCarUtil_CopyWrapped(void *dest, const u16 *src, u8 x, u8 y, u8 width, u8 height);

#endif // GUARD_PALETTE_UTIL_H
