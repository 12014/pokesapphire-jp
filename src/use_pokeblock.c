//

// Modified by Dizzy Egg on 8/15/17.
//

#include "global.h"
#include "main.h"
#include "overworld.h"
#include "string_util.h"
#include "strings.h"
#include "sprite.h"
#include "pokemon.h"
#include "pokenav.h"
#include "palette.h"
#include "text.h"
#include "menu.h"
#include "sound.h"
#include "constants/songs.h"
#include "pokeblock.h"

#define GFX_TAG_CONDITIONUPDOWN 0

const u16 ConditionUpDownPalette[] = INCBIN_U16("graphics/misc/condition_up_down.gbapal");
const u8 ConditionUpDownTiles[] = INCBIN_U8("graphics/misc/condition_up_down.4bpp");

static const u32 sContestStatsMonData[] = {
    MON_DATA_COOL,
    MON_DATA_TOUGH,
    MON_DATA_SMART,
    MON_DATA_CUTE,
    MON_DATA_BEAUTY
};

static const u8 sContestStatOrder[] = {
    0, 4, 3, 2, 1
};

static const u8 *const sContestStatNames[] = {
    OtherText_Coolness,
    OtherText_Toughness,
    OtherText_Smartness,
    OtherText_Cuteness,
    OtherText_Beauty
};

static const struct SpriteSheet gSpriteSheet_ConditionUpDown = {
    ConditionUpDownTiles,
    sizeof ConditionUpDownTiles,
    GFX_TAG_CONDITIONUPDOWN
};

static const struct SpritePalette gSpritePalette_ConditionUpDown = {
    ConditionUpDownPalette,
    GFX_TAG_CONDITIONUPDOWN
};

static const s16 sConditionIconCoords[][2] = {
    {0x9c, 0x1e},
    {0x75, 0x35},
    {0x75, 0x70},
    {0xc5, 0x70},
    {0xc5, 0x35}
};

static const struct OamData gOamData_AffineOff_ObjNormal_32x16_13 = {
    .shape = 1,
    .size = 2,
    .priority = 1
};

static const union AnimCmd gUsePokeblockSpriteAnim001[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd gUsePokeblockSpriteAnim002[] = {
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END
};

static const union AnimCmd *const gUsePokeblockSpriteAnimTable001[] = {
    gUsePokeblockSpriteAnim001,
    gUsePokeblockSpriteAnim002
};

static const struct SpriteTemplate gUsePokeblockSpriteTemplate001 = {
    GFX_TAG_CONDITIONUPDOWN,
    GFX_TAG_CONDITIONUPDOWN,
    &gOamData_AffineOff_ObjNormal_32x16_13,
    gUsePokeblockSpriteAnimTable001,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

static EWRAM_DATA struct UnkPokenavStruct_Sub1 *sPokeblockListWork = NULL;
static EWRAM_DATA MainCallback sPokeblockListCallback = NULL;
static EWRAM_DATA struct Pokeblock *sPokeblockListItem = NULL;
EWRAM_DATA u8 gPokeblockMonID = 0;
EWRAM_DATA s16 gPokeblockGain = 0;

extern u16 gSpecialVar_ItemId; // FIXME: remove after merge of #349 Pokeblock

#define sPokeblockListState  (sPokeblockListWork->unk50)
#define gPokeblockListCursor (gPokenavScroll->unk87DC)
#define gPokeblockListCount  (gPokenavScroll->unk87DA)

static void PokeblockList_SetCurrentTask(void (*const)(void));
static void CB2_ReturnToUsePokeblockMenu(void);
static void CB2_ShowUsePokeblockMenuForResults(void);
static void CB2_UsePokeblockMenu(void);
static void VBlankCB_UsePokeblockMenu(void);
static void LoadUsePokeblockMenu(void);
static void HandlePokeblockListWork(void);
static void ShowUsePokeblockMenu(void);
static void Task_PokeblockList_Main(void);
static void Task_PokeblockList_ScrollToSelectedMon(void);
void ScanlineEffect_InitHBlankDmaTransfer(void);
static void Task_PokeblockList_Exit(void);
static u8 GetSelectionIdFromPartyId(u8);
static void PokeblockList_ShowFeedPrompt(void);
static s8 PokeblockList_ProcessFeedPrompt(void);
static bool8 PokeblockList_ShowNextEffect(void);
static void PokeblockList_ShowWontEatMessage(void);
static void Task_PokeblockList_BeginFeed(void);
static void PokeblockList_ClosePrompt(void);
static u8 GetPartyIdFromSelectionId(u8);
static void Task_PokeblockList_FeedSelectedMon(void);
static void CalculateConditionEnhancements(void);
static void LoadAndCreateUpDownSprites(void);
static void HandlePokeblockBufferEnhancedStat(void);
static bool8 TryPrintNextEnhancement(void);
static void Pokeblock_BufferEnhancedStatText(u8 *, u8, s16);
static void Pokeblock_MenuWindowTextPrint(const u8 *);
static void CalculatePokeblockEffectiveness(struct Pokeblock *, struct Pokemon *);
static void SpriteCB_UpDown(struct Sprite *);

void ChooseMonToGivePokeblock(struct Pokeblock *pokeblock, MainCallback callback)
{
    sPokeblockListWork = &gPokenavStructPtr->unkD164;
    sPokeblockListWork->pokeblock = pokeblock;
    sPokeblockListWork->callback = callback;
    gPokenavStructPtr->unkD162 = 2;
    PokeblockList_SetCurrentTask(LoadUsePokeblockMenu);
    SetMainCallback2(CB2_UsePokeblockMenu);
}

static void CB2_ReturnAndChooseMonToGivePokeblock(void)
{
    sPokeblockListWork->pokeblock = sPokeblockListItem;
    sPokeblockListWork->callback = sPokeblockListCallback;
    gPokeblockMonID = GetSelectionIdFromPartyId(gPokeblockMonID);
    sPokeblockListWork->unk56 = gPokeblockMonID < 4 ? 0 : 1;
    gPokenavStructPtr->unkD162 = 2;
    PokeblockList_SetCurrentTask(LoadUsePokeblockMenu);
    SetMainCallback2(CB2_ReturnToUsePokeblockMenu);
}

static void CB2_ReturnToUsePokeblockMenu(void)
{
    sPokeblockListWork->unk0();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    if (sPokeblockListWork->unk0 == ShowUsePokeblockMenu)
    {
        REG_DISPCNT = 0;
        sPokeblockListWork->unk50 = 0;
        SetMainCallback2(CB2_ShowUsePokeblockMenuForResults);
    }
}

static void CB2_ShowUsePokeblockMenuForResults(void)
{
    Task_PokeblockList_ScrollToSelectedMon();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_UsePokeblockMenu(void)
{
    sPokeblockListWork->unk0();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_UsePokeblockMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    Pokenav_DrawConditionScanlinesOffset(6);
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void PokeblockList_SetCurrentTask(void (*const func)(void))
{
    sPokeblockListWork->unk0 = func;
    sPokeblockListWork->unk50 = 0;
}

static void LoadUsePokeblockMenu(void)
{
    bool32 c1LinkRelatedActive;
    switch (sPokeblockListWork->unk50)
    {
        case 0:
            c1LinkRelatedActive = is_c1_link_related_active();
            gPokenavStructPtr->unk6DAC = c1LinkRelatedActive;
            if ((bool8)c1LinkRelatedActive == FALSE)
            {
                sPokeblockListWork->unk55 = 0;
                PokeblockList_SetCurrentTask(HandlePokeblockListWork);
                sPokeblockListWork->unk50++;
            }
            break;
        case 1:
            ResetSpriteData();
            FreeAllSpritePalettes();
            sPokeblockListWork->unk50++;
            break;
        case 2:
            SetVBlankCallback(NULL);
            sPokeblockListWork->unk50++;
            break;
        case 3:
            Text_LoadWindowTemplate(36);
            sPokeblockListWork->unk50++;
            break;
        case 4:
            MultistepInitMenuWindowBegin(36);
            sPokeblockListWork->unk50++;
            break;
        case 5:
            if (MultistepInitMenuWindowContinue())
            {
                sPokeblockListWork->unk50++;
            }
            break;
        case 6:
            gPokenavScroll->unk87E0 = NULL;
            gPokenavStructPtr->unk030C = 0x20;
            sPokeblockListWork->unk50++;
            break;
        case 7:
            Pokenav_StateFunc106();
            sPokeblockListWork->unk50++;
            // fallthrough
        case 8:
            if (!Pokenav_StateFunc107())
            {
                sPokeblockListWork->unk50++;
            }
            break;
        case 9:
            Pokenav_StateFunc113(1);
            sPokeblockListWork->unk50++;
            // fallthrough
        case 10:
            if (!Pokenav_StateFunc114(1))
            {
                sPokeblockListWork->unk50++;
            }
            break;
        case 11:
            gKeyRepeatStartDelay = 20;
            gPokenavScroll->unk8828 = CalculatePlayerPartyCount();
            gPokenavScroll->unk9344 = 0;
            gPokenavScroll->unk8768 = NULL;
            Pokenav_LoadPartyMonSort();
            gPokenavStructPtr->unkD160 = 0;
            sPokeblockListWork->unk50++;
            break;
        case 12:
            if (!Pokenav_StateFunc074())
            {
                REG_BG2VOFS = 6;
                REG_BG3VOFS = 6;
                sPokeblockListWork->unk50++;
            }
            break;
        case 13:
            Pokenav_StateFunc120(0);
            gPokenavScroll->unk8768->y2 = 0xffd8;
            sPokeblockListWork->unk50++;
            break;
        case 14:
            if (!Pokenav_StateFunc072())
            {
                sPokeblockListWork->unk50++;
            }
            break;
        case 15:
            Pokenav_StateFunc133();
            sPokeblockListWork->unk50++;
            break;
        case 16:
            DmaClear32(3, BG_SCREEN_ADDR(31), 0x800);
            REG_BG1VOFS = 0;
            REG_BG1HOFS = 0;
            REG_BG1CNT = BGCNT_SCREENBASE(31);
            sPokeblockListWork->unk50++;
            break;
        case 17:
            Pokenav_CalcRadarPositionsEx(gPokenavScroll->unk8ff0[0], gPokenavScroll->unk9004[0]);
            Pokenav_InitScanlineEffect();
            sPokeblockListWork->unk50++;
            break;
        case 18:
            if (!Pokenav_UpdateScanlineEffect())
            {
                sPokeblockListWork->unk50++;
            }
            break;
        case 19:
            Pokenav_SetRadarPoint(gPokenavScroll->unk9004[0]);
            sPokeblockListWork->unk50++;
            break;
        case 20:
            Pokenav_StateFunc075();
            sPokeblockListWork->unk50++;
            break;
        case 21:
            REG_WIN0H = 0xf0;
            REG_WIN1H = 0x9b;
            REG_WIN0V = 0x3273;
            REG_WIN1V = 0x3273;
            REG_WININ = 0x3f3f;
            REG_WINOUT = 0x1b;
            REG_BG0VOFS = 0x28;
            REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
            // fallthrough
        case 22:
            sPokeblockListWork->unk55 = 1;
            PokeblockList_SetCurrentTask(ShowUsePokeblockMenu);
            break;
    }
}

static void HandlePokeblockListWork(void)
{
    while (!sPokeblockListWork->unk55)
    {
        LoadUsePokeblockMenu();
    }
}

static void ShowUsePokeblockMenu(void)
{
    switch (sPokeblockListWork->unk50)
    {
        case 0:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            SetVBlankCallback(VBlankCB_UsePokeblockMenu);
            sPokeblockListWork->unk50++;
            break;
        case 1:
            if (!gPaletteFade.active)
            {
                Pokenav_StateFunc158();
                Pokenav_StateFunc160();
                PokeblockList_SetCurrentTask(Task_PokeblockList_Main);
            }
            break;
    }
}

static void Task_PokeblockList_Main(void)
{
    switch (sPokeblockListState)
    {
        case 0:
            if (JOY_HELD(DPAD_UP))
            {
                PlaySE(SE_SELECT);
                Pokenav_MoveMonSelection(TRUE);
                move_anim_execute();
                sPokeblockListState = 1;
            }
            else if (JOY_HELD(DPAD_DOWN))
            {
                PlaySE(SE_SELECT);
                Pokenav_MoveMonSelection(FALSE);
                move_anim_execute();
                sPokeblockListState = 1;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                sPokeblockListState = 3;
            }
            else if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                if (gPokeblockListCursor == gPokeblockListCount - 1)
                {
                    sPokeblockListState = 3;
                }
                else
                {
                    sPokeblockListState = 5;
                }
            }
            break;
        case 1:
            if (!Pokenav_UpdateActiveTransition())
            {
                sPokeblockListState++;
            }
            break;
        case 2:
            if (!Overworld_IsRecvQueueAtMax())
            {
                Pokenav_StateFunc075();
                Pokenav_StateFunc160();
                sPokeblockListState = 0;
            }
            break;
        case 3:
            PokeblockList_SetCurrentTask(Task_PokeblockList_Exit);
            break;
        case 4:
            break;
        case 5:
            PokeblockList_ShowFeedPrompt();
            sPokeblockListState++;
            break;
        case 6:
            switch (PokeblockList_ProcessFeedPrompt())
            {
                case 1:
                case -1:
                    sPokeblockListState = 0;
                    break;
                case 0:
                    if (PokeblockList_ShowNextEffect())
                    {
                        PokeblockList_ShowWontEatMessage();
                        sPokeblockListState = 7;
                    }
                    else
                    {
                        PokeblockList_SetCurrentTask(Task_PokeblockList_BeginFeed);
                    }
                    break;
            }
            break;
        case 7:
            if (JOY_NEW(A_BUTTON | B_BUTTON))
            {
                PokeblockList_ClosePrompt();
                sPokeblockListState = 0;
            }
            break;
    }
}

static void Task_PokeblockList_BeginFeed(void)
{
    switch (sPokeblockListWork->unk50)
    {
        case 0:
            gPokeblockMonID = GetPartyIdFromSelectionId(gPokenavScroll->unk87DC);
            sPokeblockListCallback = sPokeblockListWork->callback;
            sPokeblockListItem = sPokeblockListWork->pokeblock;
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            sPokeblockListWork->unk50++;
            break;
        case 1:
            if (!gPaletteFade.active)
            {
                gMain.savedCallback = CB2_ReturnAndChooseMonToGivePokeblock;
                CB2_PreparePokeblockFeedScene();
            }
            break;
    }
}

static void Task_PokeblockList_ScrollToSelectedMon(void)
{
    switch (sPokeblockListWork->unk50)
    {
        case 0:
            if (gPokenavScroll->unk87DC != gPokeblockMonID)
            {
                Pokenav_MoveMonSelection(sPokeblockListWork->unk56);
                sPokeblockListWork->unk50++;
            }
            else
            {
                sPokeblockListWork->unk50 = 3;
            }
            break;
        case 1:
            if (!Pokenav_UpdateActiveTransition())
            {
                sPokeblockListWork->unk50++;
            }
            break;
        case 2:
            if (!Overworld_IsRecvQueueAtMax())
            {
                Pokenav_StateFunc075();
                sPokeblockListWork->unk50 = 0;
            }
            break;
        case 3:
            BlendPalettes(0xFFFFFFFF, 16, RGB(0, 0, 0));
            sPokeblockListWork->unk50++;
            break;
        case 4:
            REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
            sPokeblockListWork->unk50++;
            break;
        case 5:
            SetVBlankCallback(VBlankCB_UsePokeblockMenu);
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            sPokeblockListWork->unk50++;
            break;
        case 6:
            if (!gPaletteFade.active)
            {
                Pokenav_StateFunc158();
                Pokenav_StateFunc160();
                PokeblockList_SetCurrentTask(Task_PokeblockList_FeedSelectedMon);
                SetMainCallback2(CB2_UsePokeblockMenu);
            }
            break;
    }
}

static void Task_PokeblockList_FeedSelectedMon(void)
{
    switch (sPokeblockListWork->unk50)
    {
        case 0:
            sPokeblockListWork->pokemon = &gPlayerParty[0];
            sPokeblockListWork->pokemon = &gPlayerParty[gPokenavScroll->unk893c[gPokenavScroll->unk87DC].partyIdx];
            move_anim_execute();
            sPokeblockListWork->unk50++;
            break;
        case 1:
            if (JOY_NEW(A_BUTTON | B_BUTTON))
                sPokeblockListWork->unk50++;
            break;
        case 2:
            CalculateConditionEnhancements();
            Pokenav_CalcRadarPositionsEx(sPokeblockListWork->unk5c, gPokenavScroll->unk9004[3]);
            Pokenav_SetConditionGraphEndpoints(gPokenavScroll->unk9004[gPokenavScroll->unk8fe9], gPokenavScroll->unk9004[3]);
            LoadAndCreateUpDownSprites();
            sPokeblockListWork->unk50++;
            break;
        case 3:
            if (!Pokenav_StepConditionGraphAnim())
            {
                GetTrainersEyePokenavScroll(GetPartyIdFromSelectionId(gPokenavScroll->unk87DC));
                Pokenav_StateFunc160();
                sPokeblockListWork->unk52 = 0;
                sPokeblockListWork->unk50++;
            }
            break;
        case 4:
            if ((++sPokeblockListWork->unk52) > 16)
            {
                HandlePokeblockBufferEnhancedStat();
                sPokeblockListWork->unk50++;
            }
            break;
        case 5:
            if (JOY_NEW(A_BUTTON | B_BUTTON) && !TryPrintNextEnhancement())
            {
                PokeblockClearIfExists((u8)gSpecialVar_ItemId);
                PokeblockList_SetCurrentTask(Task_PokeblockList_Exit);
            }
            break;
    }
}

static void Task_PokeblockList_Exit(void)
{
    switch (sPokeblockListWork->unk50)
    {
        case 0:
            BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
            sPokeblockListWork->unk50++;
            break;
        case 1:
            if (!gPaletteFade.active)
            {
                sPokeblockListWork->unk50 = 2;
            }
            break;
        case 2:
            Pokenav_SetScanlineState();
            sPokeblockListWork->unk50++;
            break;
        case 3:
            SetMainCallback2(sPokeblockListWork->callback);
            break;
    }
}

static void PokeblockList_ShowFeedPrompt(void)
{
    GetMonData(&gPlayerParty[GetPartyIdFromSelectionId(gPokenavScroll->unk87DC)], MON_DATA_NICKNAME, sPokeblockListWork->stringBuffer);
    StringGetEnd10(sPokeblockListWork->stringBuffer);
    StringAppend(sPokeblockListWork->stringBuffer, gOtherText_GetsAPokeBlock);
    BasicInitMenuWindow(37);
    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(sPokeblockListWork->stringBuffer, 1, 17);
    ((void (*)(u8, u8))DisplayYesNoMenu)(23, 10);
    Menu_MoveCursor(0);
}

static s8 PokeblockList_ProcessFeedPrompt(void)
{
    s8 retval = Menu_ProcessInputNoWrap();
    if ((u8)(retval + 1) < 3)
    {
        Menu_EraseScreen();
        BasicInitMenuWindow(36);
    }
    return retval;
}

static void HandlePokeblockBufferEnhancedStat(void)
{
    BasicInitMenuWindow(37);
    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    for (sPokeblockListWork->unk53 = 0; sPokeblockListWork->unk53 < 5 && sPokeblockListWork->unk61[sPokeblockListWork->unk53] == 0; sPokeblockListWork->unk53++);
    if (sPokeblockListWork->unk53 < 5)
    {
        Pokeblock_BufferEnhancedStatText(sPokeblockListWork->stringBuffer, sPokeblockListWork->unk53, sPokeblockListWork->unk61[sPokeblockListWork->unk53]);
    }
    else
    {
        Pokeblock_BufferEnhancedStatText(sPokeblockListWork->stringBuffer, sPokeblockListWork->unk53, 0);
    }
    Pokeblock_MenuWindowTextPrint(sPokeblockListWork->stringBuffer);
}

static bool8 TryPrintNextEnhancement(void)
{
    while (1)
    {
        sPokeblockListWork->unk53++;
        if (sPokeblockListWork->unk53 < 5)
        {
            if (sPokeblockListWork->unk61[sPokeblockListWork->unk53] != 0)
                break;
        }
        else
        {
            sPokeblockListWork->unk53 = 5;
            return FALSE;
        }
    }
    Pokeblock_BufferEnhancedStatText(sPokeblockListWork->stringBuffer, sPokeblockListWork->unk53, sPokeblockListWork->unk61[sPokeblockListWork->unk53]);
    Pokeblock_MenuWindowTextPrint(sPokeblockListWork->stringBuffer);
    return TRUE;
}

static void PokeblockList_ShowWontEatMessage(void)
{
    BasicInitMenuWindow(37);
    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(gOtherText_WontEat, 1, 17);
}

static void PokeblockList_ClosePrompt(void)
{
    Menu_EraseScreen();
    BasicInitMenuWindow(36);
}

static void Pokeblock_MenuWindowTextPrint(const u8 *message)
{
    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(message, 1, 17);
}

void Pokeblock_BufferEnhancedStatText(u8 *dest, u8 statId, s16 enhanced)
{
    if (enhanced)
    {
        // This is a joke.
        if (enhanced > 0)
            enhanced = 0;

        if (enhanced < 0)
            // matches, but can also be a variety of values too
            { u8 unk = -unk; } // see water.c for a similar behavior

        StringCopy(dest, sContestStatNames[statId]);
        StringAppend(dest, gOtherText_WasEnhanced);
    }
    else
    {
        StringCopy(dest, gOtherText_NothingChanged);
    }
}

static void Pokeblock_GetMonContestStats(struct Pokemon *pokemon, u8 *data)
{
    u16 i;
    for (i=0; i<5; i++)
    {
        data[i] = GetMonData(pokemon, sContestStatsMonData[i]);
    }
}

static void AddPokeblockToConditions(struct Pokeblock *pokeblock, struct Pokemon *pokemon)
{
    u16 i;
    s16 cstat;
    u8 data;
    if (GetMonData(pokemon, MON_DATA_SHEEN) != 255)
    {
        CalculatePokeblockEffectiveness(pokeblock, pokemon);
        for (i=0; i<5; i++)
        {
            data = GetMonData(pokemon, sContestStatsMonData[i]);
            cstat = data + sPokeblockListWork->unk66[i];
            if (cstat < 0)
                cstat = 0;
            if (cstat > 255)
                cstat = 255;
            data = cstat;
            SetMonData(pokemon, sContestStatsMonData[i], &data);
        }
        cstat = (u8)GetMonData(pokemon, MON_DATA_SHEEN);
        cstat = cstat + pokeblock->feel;
        if (cstat > 255)
            cstat = 255;
        data = cstat;
        SetMonData(pokemon, MON_DATA_SHEEN, &data);
    }
}

static void CalculateConditionEnhancements(void)
{
    u16 i;
    struct Pokemon *pokemon = gPlayerParty;
    pokemon += gPokenavScroll->unk893c[gPokenavScroll->unk87DC].partyIdx;
    Pokeblock_GetMonContestStats(pokemon, sPokeblockListWork->unk57);
    AddPokeblockToConditions(sPokeblockListWork->pokeblock, pokemon);
    Pokeblock_GetMonContestStats(pokemon, sPokeblockListWork->unk5c);
    for (i=0; i<5; i++)
    {
        sPokeblockListWork->unk61[i] = sPokeblockListWork->unk5c[i] - sPokeblockListWork->unk57[i];
    }
}

static void CalculatePokeblockEffectiveness(struct Pokeblock *pokeblock, struct Pokemon *pokemon)
{
    s8 direction;
    s8 i;
    s16 amount;
    s8 boost;
    s8 taste;
    sPokeblockListWork->unk66[0] = pokeblock->spicy;
    sPokeblockListWork->unk66[1] = pokeblock->sour;
    sPokeblockListWork->unk66[2] = pokeblock->bitter;
    sPokeblockListWork->unk66[3] = pokeblock->sweet;
    sPokeblockListWork->unk66[4] = pokeblock->dry;
    if (gPokeblockGain > 0)
        direction = 1;
    else if (gPokeblockGain < 0)
        direction = -1;
    else
        return;
    for (i=0; i<5; i++)
    {
        amount = sPokeblockListWork->unk66[i];
        boost = amount / 10;
        if (amount % 10 >= 5) // round to the nearest
            boost++;
        taste = GetMonFlavorRelation(pokemon, sContestStatOrder[i]);
        if (taste == direction)
        {
            sPokeblockListWork->unk66[i] += boost * taste;
        }
    }
}

static bool8 PokeblockList_ShowNextEffect(void)
{
    struct Pokemon *pokemon = gPlayerParty;
    pokemon += gPokenavScroll->unk893c[gPokenavScroll->unk87DC].partyIdx;
    if (GetMonData(pokemon, MON_DATA_SHEEN) == 255)
        return TRUE;
    return FALSE;
}

static u8 GetPartyIdFromSelectionId(u8 a0)
{
    u8 i;
    for (i=0; i<PARTY_SIZE; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            if (a0 == 0)
                return i;
            a0--;
        }
    }
    return 0;
}

static u8 GetSelectionIdFromPartyId(u8 a0)
{
    u8 ct;
    u8 i;
    for (i=0, ct=0; i<a0; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            ct++;
        }
    }
    return a0 - ct;
}

u8 GetPartyIdFromSelectionId_(u8 a0)
{
    return GetPartyIdFromSelectionId(a0);
}

static void LoadAndCreateUpDownSprites(void)
{
    u16 flavor;
    u8 spriteidx;
    LoadSpriteSheet(&gSpriteSheet_ConditionUpDown);
    LoadSpritePalette(&gSpritePalette_ConditionUpDown);
    sPokeblockListWork->unk54 = 0;
    for (flavor=0; flavor<5; flavor++)
    {
        if (sPokeblockListWork->unk61[flavor] != 0)
        {
            spriteidx = CreateSprite(&gUsePokeblockSpriteTemplate001, sConditionIconCoords[flavor][0], sConditionIconCoords[flavor][1], 0);
            if (spriteidx != MAX_SPRITES)
            {
                if (sPokeblockListWork->unk61[flavor] != 0)
                {
                    gSprites[spriteidx].callback = SpriteCB_UpDown;
                }
                sPokeblockListWork->unk54++;
            }
        }
    }
}

static void SpriteCB_UpDown(struct Sprite *sprite)
{
    if (sprite->data[0] <= 5)
        sprite->y2 -= 2;
    else if (sprite->data[0] <= 11)
        sprite->y2 += 2;
    if ((++sprite->data[0]) > 60)
    {
        DestroySprite(sprite);
        sPokeblockListWork->unk54--;
    }
}
