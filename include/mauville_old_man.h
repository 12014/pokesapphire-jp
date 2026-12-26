#ifndef GUARD_MAUVILLE_OLD_MAN_H
#define GUARD_MAUVILLE_OLD_MAN_H

#include "constants/mauville_old_man.h"

struct Story
{
    u8 stat;
    u8 minVal;
    const u8 *title;
    const u8 *action;
    const u8 *fullText;
};

void SetupMauvilleOldMan(void);
void ResetMauvilleOldManFlag(void);
void SetMauvilleOldManObjEventGfx(void);
void sMauvilleManData001(u8);
u8 GetCurrentMauvilleOldMan(void);

#endif // GUARD_MAUVILLE_OLD_MAN_H
