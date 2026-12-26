#include "constants/songs.h"
#include "global.h"
#include "menu.h"
#include "mystery_event_script.h"
#include "sound.h"
#include "text.h"

void HandleMenuDrawStdWindow(void);

bool8 ShowMysteryEventResult(u8 *script)
{
    u8 result = RunMysteryEventScript(script);
    switch (result)
    {
    case 0:
        return FALSE;
    case 1:
        PlaySE(SE_BOO);
        return TRUE;
    case 2:
        HandleMenuDrawStdWindow();
        return FALSE;
    case 3:
        PlaySE(SE_BOO);
        HandleMenuDrawStdWindow();
        return TRUE;
    default:
        return FALSE;
    }
}

void HandleMenuDrawStdWindow(void)
{
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    Menu_PrintText(gStringVar4, 3, 15);
}
