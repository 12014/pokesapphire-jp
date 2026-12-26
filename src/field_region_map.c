#include "global.h"
#include "fieldmap.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "region_map.h"
#include "sprite.h"
#include "strings.h"
#include "text.h"
#include "ewram.h"

void FieldInitRegionMap(MainCallback callback)
{
    SetVBlankCallback(NULL);
    eRegionMapState.unk_888[0] = 0;
    eRegionMapState.callback = callback;
    SetMainCallback2(CB2_FieldInitRegionMap);
}

void CB2_FieldInitRegionMap(void)
{
    REG_DISPCNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    ResetSpriteData();
    FreeAllSpritePalettes();
    InitRegionMap(&eRegionMapState.regionMap, 0);
    CreateRegionMapPlayerIcon(0, 0);
    CreateRegionMapCursor(1, 1);
    Text_LoadWindowTemplate(37);
    InitMenuWindow(37);
    Menu_EraseScreen();
    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x256;
    Menu_DrawStdWindowFrame(21, 0, 29, 3);
    Menu_PrintText(gOtherText_Hoenn, 0x16, 1);
    Menu_DrawStdWindowFrame(16, 16, 29, 19);
    HandleMenuBlankWindowRect();
    SetMainCallback2(CB2_FieldRegionMap);
    SetVBlankCallback(VBlankCB_FieldRegionMap);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
}

void VBlankCB_FieldRegionMap(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_FieldRegionMap(void)
{
    FieldUpdateRegionMap();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

void FieldUpdateRegionMap(void)
{
    switch (eRegionMapState.unk_888[0])
    {
    case 0:
        REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
        eRegionMapState.unk_888[0]++;
        break;
    case 1:
        if (!gPaletteFade.active)
            eRegionMapState.unk_888[0]++;
        break;
    case 2:
        switch (DoRegionMapInputCallback())
        {
        case 3:
            HandleMenuBlankWindowRect();
            break;
        case 4:
        case 5:
            eRegionMapState.unk_888[0]++;
        }
        break;
    case 3:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        eRegionMapState.unk_888[0]++;
        break;
    case 4:
        if (!gPaletteFade.active)
        {
            FreeRegionMapIconResources();
            SetMainCallback2(eRegionMapState.callback);
        }
        break;
    }
}

void HandleMenuBlankWindowRect(void)
{
    Menu_BlankWindowRect(17, 17, 28, 18);
    if (eRegionMapState.regionMap.unk16)
        Menu_PrintText(eRegionMapState.regionMap.mapSectionName, 17, 17);
}
