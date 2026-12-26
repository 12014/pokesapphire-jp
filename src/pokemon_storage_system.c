#define STRING_UTIL_OMIT_DECIMAL_HELPER
#include "global.h"
#include "palette.h"
#include "constants/songs.h"
#include "sound.h"
#include "field_weather.h"
#include "overworld.h"
#include "field_screen_effect.h"
#include "menu.h"
#include "main.h"
#include "strings.h"
#include "string_util.h"
#include "event_data.h"
#include "script.h"
#include "pokemon_storage_system.h"

void StorageSystemCreatePrimaryMenu(u8 whichMenu);
void StorageSystem_CreateBoxSelectionPopup(u8 curBox);
void StorageSystem_DestroyBoxSelectionPopup(void);
void StorageSystem_AdvanceBoxSelection(void);
void StorageSystem_RetreatBoxSelection(void);
void StorageSystem_RefreshBoxSelectionText(void);
void StorageSystem_DrawBoxSelectionText(const u8 *sourceString, u16 tileX, u16 tileY);
void SpriteCallback_BoxSelectionArrow(struct Sprite *sprite);
void Text_DrawGlyphString(const u8 *src, u8 *dest, u8 bgOverride, u16 width, u8 bg, u8 *buffer);

EWRAM_DATA u8 gStorageSystemMenuSelection = 0;
EWRAM_DATA struct BoxSelectionPopupWork *gBoxSelectionPopup = NULL;

const struct PSS_MenuStringPtrs gStorageSystemMenuStringPtrs[] = {
    {PCText_WithdrawPoke, PCText_MovePokeToParty},
    {PCText_DepositPoke,  PCText_StorePokeInBox},
    {PCText_MovePoke,     PCText_OrganizeBoxesParty},
    {PCText_SeeYa,        PCText_ReturnToPrevMenu}
};


static const union AnimCmd sStorageBoxPopupCursorFrame0[] = {
    ANIMCMD_FRAME( 0, 5),
    ANIMCMD_END
};

static const union AnimCmd sStorageBoxPopupCursorFrame1[] = {
    ANIMCMD_FRAME( 4, 5),
    ANIMCMD_END
};

static const union AnimCmd sStorageBoxPopupCursorFrame2[] = {
    ANIMCMD_FRAME( 6, 5),
    ANIMCMD_END
};

static const union AnimCmd sStorageBoxPopupCursorFrame3[] = {
    ANIMCMD_FRAME(10, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sStorageBoxPopupCursorAnimTable[] = {
    sStorageBoxPopupCursorFrame0,
    sStorageBoxPopupCursorFrame1,
    sStorageBoxPopupCursorFrame2,
    sStorageBoxPopupCursorFrame3,
};

static const union AffineAnimCmd sStorageBoxPopupAffineAnim[] = {
    AFFINEANIMCMD_FRAME(0xe0, 0xe0, 0, 0),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sStorageBoxPopupAffineAnimTable[] = {
    sStorageBoxPopupAffineAnim
};

extern const u16 gBoxSelectionPopupPalette[];
extern const u8 gBoxSelectionPopupCenterTiles[];
extern const u8 gBoxSelectionPopupSidesTiles[];

u8 CountPokemonInBoxN(u8 boxId)
{
    u16 i;
    u16 count;

    for (i = 0, count = 0; i < 30; i++)
    {
        if (GetBoxMonData(gPokemonStorage.boxes[boxId] + i, MON_DATA_SPECIES) != 0)
            count++;
    }
    return count;
}

s16 GetIndexOfFirstEmptySpaceInBoxN(u8 boxId)
{
    u16 i;

    for (i = 0; i < 30; i++)
    {
        if (GetBoxMonData(gPokemonStorage.boxes[boxId] + i, MON_DATA_SPECIES) == 0)
            return i;
    }
    return -1;
}

u8 GetNumValidDaycarePartyMons(void)
{
    u16 i;
    u16 count;

    for (i = 0, count = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *pokemon = gPlayerParty + i;
        if (GetMonData(pokemon, MON_DATA_SPECIES) != 0 && !GetMonData(pokemon, MON_DATA_IS_EGG))
            count++;
    }
    return count;
}

u8 CountAlivePartyMonsExceptOne(u8 toSkip)
{
    u16 i;
    u16 count;

    for (i = 0, count = 0; i < PARTY_SIZE; i++)
    {
        if (i != toSkip)
        {
            struct Pokemon *pokemon = gPlayerParty + i;
            if (GetMonData(pokemon, MON_DATA_SPECIES) != 0 && !GetMonData(pokemon, MON_DATA_IS_EGG) && GetMonData(pokemon, MON_DATA_HP) != 0)
                count++;
        }
    }
    return count;
}

u8 CountAlivePartyMonsExceptSelectedOne(void)
{
    return CountAlivePartyMonsExceptOne(gSpecialVar_0x8004);
}

u8 StorageSystemGetPartySize(void)
{
    u16 i;
    u16 count;

    for (i = 0, count = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(gPlayerParty + i, MON_DATA_SPECIES) != 0)
            count++;
    }
    return count;
}

u8 *CopyStringPaddedWithSpaces(u8 *dest, const u8 *src, u16 pad)
{
    u8 *_dest = StringCopy(dest, src);
    while (_dest < dest + pad)
    {
        *_dest++ = CHAR_SPACE;
    }
    *_dest = EOS;
    return _dest;
}

void UnusedWriteRectCpu(u16 *dest, u16 dest_left, u16 dest_top, const u16 *src, u16 src_left, u16 src_top, u16 dest_width, u16 dest_height, u16 src_width)
{
    u16 i;

    dest_width *= 2;
    dest += dest_top * 0x20 + dest_left;
    src += src_top * src_width + src_left;
    for (i = 0; i < dest_height; i++)
    {
        CpuCopy16(src, dest, dest_width);
        dest += 0x20;
        src += src_width;
    }
}

#define MAX_DMA_BLOCK_SIZE 0x1000
#define Dma3FillLarge_(value, dest, size, bit)             \
{                                                          \
    void *_dest = dest;                                    \
    u32 _size = size;                                      \
    while (1)                                              \
    {                                                      \
        if (_size <= MAX_DMA_BLOCK_SIZE)                   \
        {                                                  \
            DmaFill##bit(3, value, _dest, _size);          \
            break;                                         \
        }                                                  \
        DmaFill##bit(3, value, _dest, MAX_DMA_BLOCK_SIZE); \
        _dest += MAX_DMA_BLOCK_SIZE;                       \
        _size -= MAX_DMA_BLOCK_SIZE;                       \
    }                                                      \
}

#define Dma3FillLarge16_(value, dest, size) Dma3FillLarge_(value, dest, size, 16)
#define Dma3FillLarge32_(value, dest, size) Dma3FillLarge_(value, dest, size, 32)

void FillEasyChatTilemapRect(u16 *dest, u16 dest_left, u16 dest_top, u16 width, u16 height)
{
    u16 i;

    dest += dest_top * 0x20 + dest_left;
    width *= 2;
    for (i = 0; i < height; dest += 0x20, i++)
        Dma3FillLarge16_(0, dest, width);
}

s16 StorageSystemGetNextMonIndex(struct BoxPokemon *box, s8 startIdx, u8 stopIdx, u8 mode)
{
    s16 i;
    s16 direction;
    if (mode == 0 || mode == 2)
    {
        direction = 1;
    }
    else
    {
        direction = -1;
    }
    if (mode == 2 || mode == 3)
    {
        for (i = startIdx + direction; i >= 0 && i <= stopIdx; i += direction)
        {
            if (GetBoxMonData(box + i, MON_DATA_SPECIES) != 0)
                return i;
        }
    }
    else
    {
        for (i = startIdx + direction; i >= 0 && i <= stopIdx; i += direction)
        {
            if (GetBoxMonData(box + i, MON_DATA_SPECIES) != 0 && !GetBoxMonData(box + i, MON_DATA_IS_EGG))
                return i;
        }
    }
    return -1;
}

void Task_PokemonStorageSystem(u8 taskId)
{
    struct Task *task = gTasks + taskId;
    switch (task->data[0])
    {
        case 0:
            StorageSystemCreatePrimaryMenu(task->data[1]);
            Menu_DisplayDialogueFrame();
            Menu_PrintText(gStorageSystemMenuStringPtrs[task->data[1]].desc, 4, 15);
            task->data[0]++;
            break;
        case 1:
            if (IsWeatherNotFadingIn())
            {
                task->data[0]++;
            }
            break;
        case 2:
            task->data[2] = Menu_ProcessInput();
            switch(task->data[2])
            {
                case -2:
                    task->data[3] = task->data[1];
                    if (JOY_NEW(DPAD_UP) && --task->data[3] < 0)
                        task->data[3] = 3;

                    if (JOY_NEW(DPAD_DOWN) && ++task->data[3] > 3)
                        task->data[3] = 0;
                    if (task->data[1] != task->data[3])
                    {
                        task->data[1] = task->data[3];
                        Menu_PrintText(gStorageSystemMenuStringPtrs[task->data[1]].desc, 4, 15);
                    }
                    break;
                case -1:
                case  3:
                    Menu_EraseWindowRect(0, 0, 13, 9);
                    UnlockPlayerFieldControls();
                    ScriptContext_Enable();
                    DestroyTask(taskId);
                    break;
                default:
                    if (task->data[2] == 0 && StorageSystemGetPartySize() == PARTY_SIZE)
                    {
                        Menu_PrintText(gPCText_PartyFull2, 4, 15);
                        task->data[0] = 3;
                    }
                    else if (task->data[2] == 1 && StorageSystemGetPartySize() == 1)
                    {
                        Menu_PrintText(gPCText_OnlyOne, 4, 15);
                        task->data[0] = 3;
                    }
                    else
                    {
                        FadeScreen(1, 0);
                        task->data[0] = 4;
                    }
                    break;
            }
            break;
        case 3:
            if (JOY_NEW(A_BUTTON | B_BUTTON))
            {
                Menu_PrintText(gStorageSystemMenuStringPtrs[task->data[1]].desc, 4, 15);
                task->data[0] = 2;
            }
            else if (JOY_NEW(DPAD_UP))
            {
                if (--task->data[1] < 0)
                    task->data[1] = 3;
                Menu_MoveCursor(-1);
                task->data[1] = Menu_GetCursorPos();
                Menu_PrintText(gStorageSystemMenuStringPtrs[task->data[1]].desc, 4, 15);
                task->data[0] = 2;
            }
            else if (JOY_NEW(DPAD_DOWN))
            {
                if (++task->data[1] > 3)
                    task->data[1] = 0;
                Menu_MoveCursor(1);
                task->data[1] = Menu_GetCursorPos();
                Menu_PrintText(gStorageSystemMenuStringPtrs[task->data[1]].desc, 4, 15);
                task->data[0] = 2;
            }
            break;
        case 4:
            if (!gPaletteFade.active)
            {
                task_intro_29(task->data[2]);
                DestroyTask(taskId);
            }
            break;
    }
}

void ShowPokemonStorageSystem(void)
{
    u8 taskId = CreateTask(Task_PokemonStorageSystem, 80);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = 0;
    LockPlayerFieldControls();
}

void FieldCB_ReturnToOverworld(void)
{
    u8 taskId = CreateTask(Task_PokemonStorageSystem, 80);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = gStorageSystemMenuSelection;
    pal_fill_black();
}

void StorageSystemCreatePrimaryMenu(u8 whichMenu)
{
    Menu_DrawStdWindowFrame(0, 0, 13, 9);
    Menu_PrintItems(2, 1, 4, (const struct MenuAction *)gStorageSystemMenuStringPtrs);
    ((void (*)(u8, u8, u8, u8))InitMenu)(1, 1, 4, whichMenu);
}

void StorageSystem_ExitToOverworld(void)
{
    gStorageSystemMenuSelection = gPokemonStorageSystemPtr->unk_0005;
    gFieldCallback = FieldCB_ReturnToOverworld;
    SetMainCallback2(CB2_ReturnToField);
}

void ResetPokemonStorageSystem(void)
{
    u16 boxId;
    u16 boxMon;

    gPokemonStorage.currentBox = 0;
    for (boxId = 0; boxId < 14; boxId++)
    {
        for (boxMon = 0; boxMon < 30; boxMon++)
        {
            ZeroBoxMonData(gPokemonStorage.boxes[boxId] + boxMon);
        }
    }
    for (boxId = 0; boxId < 14; boxId++)
    {
        u8 *dest = StringCopy(gPokemonStorage.boxNames[boxId], gPCText_BOX);
        ConvertIntToDecimalStringN(dest, boxId + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    }
    for (boxId = 0; boxId < 14; boxId++)
    {
        gPokemonStorage.wallpaper[boxId] = boxId & 0x03;
    }
}


void StorageSystem_LoadBoxSelectionPopup(struct BoxSelectionPopupWork *popup, u16 tileTag, u16 palTag, u8 subpriority)
{
    struct SpritePalette palette = {
        gBoxSelectionPopupPalette, palTag
    };
    struct SpriteSheet sheets[] = {
        {gBoxSelectionPopupCenterTiles, 0x800, tileTag},
        {gBoxSelectionPopupSidesTiles,  0x180, tileTag + 1},
        {}
    };
    LoadSpritePalette(&palette);
    LoadSpriteSheets(sheets);
    gBoxSelectionPopup = popup;
    popup->tileTag = tileTag;
    popup->paletteTag = palTag;
    popup->subpriority = subpriority;
}

void StorageSystem_FreeBoxSelectionPopup(void)
{
    FreeSpritePaletteByTag(gBoxSelectionPopup->paletteTag);
    FreeSpriteTilesByTag(gBoxSelectionPopup->tileTag);
    FreeSpriteTilesByTag(gBoxSelectionPopup->tileTag + 1);
}

void StorageSystem_OpenBoxSelectionPopup(u8 curBox)
{
    StorageSystem_CreateBoxSelectionPopup(curBox);
}

void StorageSystem_CloseBoxSelectionPopup(void)
{
    StorageSystem_DestroyBoxSelectionPopup();
}

u8 StorageSystem_HandleBoxSelectionInput(void)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        return 201;
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return gBoxSelectionPopup->curBox;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        PlaySE(SE_SELECT);
        StorageSystem_RetreatBoxSelection();
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        StorageSystem_AdvanceBoxSelection();
    }
    return 200;
}

void StorageSystem_CreateBoxSelectionPopup(u8 curBox)
{
    struct OamData oamData = {
        0, 0, 0, 0, 0, 0,
        0, 0, 3,
        0, 0, 1,
        0
    };
    struct SpriteTemplate template = {
        0, 0, &oamData, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
    };
    u16 i;
    u8 spriteId;
    u8 capacityText[] = {CHAR_SLASH, CHAR_0 + 3, CHAR_0, EOS};

    gBoxSelectionPopup->curBox = curBox;
    template.tileTag = gBoxSelectionPopup->tileTag;
    template.paletteTag = gBoxSelectionPopup->paletteTag;

    spriteId = CreateSprite(&template, 0xA0, 0x60, 0);
    gBoxSelectionPopup->menuSprite = gSprites + spriteId;

    oamData.shape = ST_OAM_V_RECTANGLE;
    oamData.size = 1;
    template.tileTag = gBoxSelectionPopup->tileTag + 1;
    template.anims = sStorageBoxPopupCursorAnimTable;
    for (i = 0; i < 4; i++)
    {
        u16 r5;
        spriteId = CreateSprite(&template, 0x7c, 0x50, gBoxSelectionPopup->subpriority);
        gBoxSelectionPopup->menuSideSprites[i] = gSprites + spriteId;
        r5 = 0;
        if (i & 2)
        {
            gBoxSelectionPopup->menuSideSprites[i]->x = 0xc4;
            r5 = 2;
        }
        if (i & 1)
        {
            gBoxSelectionPopup->menuSideSprites[i]->y = 0x70;
            gBoxSelectionPopup->menuSideSprites[i]->oam.size = 0;
            r5++;
        }
        StartSpriteAnim(gBoxSelectionPopup->menuSideSprites[i], r5);
    }
    for (i = 0; i < 2; i++)
    {
        gBoxSelectionPopup->arrowSprites[i] = StorageSystem_CreateBoxArrowSprite(72 * i + 0x7c, 0x58, i, 0, gBoxSelectionPopup->subpriority);
        if (gBoxSelectionPopup->arrowSprites[i])
        {
            gBoxSelectionPopup->arrowSprites[i]->data[0] = (i == 0 ? -1 : 1);
            gBoxSelectionPopup->arrowSprites[i]->callback = SpriteCallback_BoxSelectionArrow;
        }
    }
    StorageSystem_RefreshBoxSelectionText();
    StorageSystem_DrawBoxSelectionText(capacityText, 5, 3);
}

const u16 gBoxSelectionPopupPalette[] = INCBIN_U16("graphics/pokemon_storage/box_selection_popup.gbapal");

const u8 gBoxSelectionPopupCenterTiles[] = INCBIN_U8("graphics/pokemon_storage/box_selection_popup_center.4bpp");

const u8 gBoxSelectionPopupSidesTiles[] = INCBIN_U8("graphics/pokemon_storage/box_selection_popup_sides.4bpp");

void StorageSystem_DestroyBoxSelectionPopup(void)
{
    u16 i;
    if (gBoxSelectionPopup->menuSprite)
    {
        DestroySprite(gBoxSelectionPopup->menuSprite);
        gBoxSelectionPopup->menuSprite = NULL;
    }
    for (i = 0; i < 4; i++)
    {
        if (gBoxSelectionPopup->menuSideSprites[i])
        {
            DestroySprite(gBoxSelectionPopup->menuSideSprites[i]);
            gBoxSelectionPopup->menuSideSprites[i] = NULL;
        }
    }
    for (i = 0; i < 2; i++)
    {
        if (gBoxSelectionPopup->arrowSprites[i])
            DestroySprite(gBoxSelectionPopup->arrowSprites[i]);
    }
}

void StorageSystem_AdvanceBoxSelection(void)
{
    if (++gBoxSelectionPopup->curBox > 13)
        gBoxSelectionPopup->curBox = 0;
    StorageSystem_RefreshBoxSelectionText();
}

void StorageSystem_RetreatBoxSelection(void)
{
    gBoxSelectionPopup->curBox = (gBoxSelectionPopup->curBox == 0 ? 13 : gBoxSelectionPopup->curBox - 1);
    StorageSystem_RefreshBoxSelectionText();
}

void StorageSystem_RefreshBoxSelectionText(void)
{
    u16 numInBox;
    u8 *stringVar;

    numInBox = CountPokemonInBoxN(gBoxSelectionPopup->curBox);

    stringVar = StringCopy(gBoxSelectionPopup->textBuffer, gPokemonStorage.boxNames[gBoxSelectionPopup->curBox]);
    while (stringVar < &gBoxSelectionPopup->textBuffer[8])
        *stringVar++ = CHAR_SPACE;
    *stringVar = EOS;

    StorageSystem_DrawBoxSelectionText(gBoxSelectionPopup->textBuffer, 0, 1);
    ConvertIntToDecimalStringN(gBoxSelectionPopup->textBuffer, numInBox, STR_CONV_MODE_RIGHT_ALIGN, 2);
    StorageSystem_DrawBoxSelectionText(gBoxSelectionPopup->textBuffer, 3, 3);
}

void StorageSystem_DrawBoxSelectionText(const u8 *sourceString, u16 tileX, u16 tileY)
{
    u8 *vramDest = (u8 *)(BG_CHAR_ADDR(4) + GetSpriteTileStartByTag(gBoxSelectionPopup->tileTag) * 32 + tileY * 256 + tileX * 32);

    Text_DrawGlyphString(sourceString, vramDest, 1, 32 * 8, 1, &gBoxSelectionPopup->textBuffer[0x14]);
}

void SpriteCallback_BoxSelectionArrow(struct Sprite *sprite)
{
    if (++sprite->data[1] > 3)
    {
        sprite->data[1] = 0;
        sprite->x2 += sprite->data[0];
        if (++sprite->data[2] > 5)
        {
            sprite->data[2] = 0;
            sprite->x2 = 0;
        }
    }
}

// Includes
#define STRING_UTIL_OMIT_DECIMAL_HELPER
#include "decompress.h"
#include "constants/species.h"
#include "data.h"
#include "ewram.h"
#include "task.h"
#include "graphics.h"
#include "pokemon_summary_screen.h"
#include "mail.h"
#include "naming_screen.h"

#define STORAGE_NOTICE_TEXT_ACTIVE (gPSSMenuHeader_Tilemap + 0x17c)
#define STORAGE_NOTICE_TEXT_IDLE (gPSSMenuHeader_Tilemap + 0x178)
#define STORAGE_QUICK_MENU_TEXT (gPSSMenuMisc_Tilemap + 0xac)
#define STORAGE_QUICK_MENU_TEXT_IDLE (gPSSMenuMisc_Tilemap + 0xd0)
#define STORAGE_TILEMAP_BUFFER ((u8 *)(gSharedMem + 0xc8))

// Static type declarations

// Static RAM declarations

EWRAM_DATA u8 sStorageReturnToPreviousMenu = 0;
EWRAM_DATA u8 sStorageMenuId = 0;
EWRAM_DATA u8 sStorageSelectedBoxId = 0;
EWRAM_DATA u8 sStorageTransitionMode = 0;

// Static ROM declarations

void MainCallbackPokemonStorage(void);
void ProcessSpriteCopyRequestsUpdate(void);
void Handle0000(void);
void SetPSSCallback(void (*func)(void));
void BlendPalettesInitialize(void);
void SetPSSCallbackWait(void);
void HandleBoxSetMosaic(void);
void SetPSSCallbackFinish(void);
void HandleAddToSomehow(void);
void HandleIsMail(void);
void SetPSSCallbackInitialize(void);
void SetPSSCallbackUpdate(void);
void Task_WaitForStorageMenuMosaic(void);
void HandleCalculatePlayerPartyCount(void);
void HandleStorageSystemHandleBox(void);
void PrintStorageActionTextWait(void);
void SetupClearSaveDataScreen(void);
void PrintStorageActionTextFinish(void);
void HandleCompactPartySlots(void);
void PrintStorageActionTextUpdate(void);
void PrintStorageActionTextInitialize(void);
void HandleStorageSystemHandleBoxInitialize(void);
void MainCallbackStorageTransitionMode(void);
void MainCallbackPlayerPartyCount(void);
void MainCallbackPlayerPartyCountInitialize(void);
void HandleCHARBASEInitialize(void);
void SetPokemonStorageSystemPtrBattleParty(void);
void HandleLZ77UnComp(void);
void GetSpriteTileStartBy(void);
void LoadSpriteSheetWait(void);
void HandlePokemonStorageSystemPtr(void);
void BoxSetMosaic(void);
void SetSpriteCallbackDummyUpdate(struct Sprite *sprite);
void LoadSpriteSheetInitialize(void);
void LoadDisplayMonGfx(u16 species, u32 pid);
void HandleBasicInitMenuWindow(void);
void StartSpriteAnimIfDifferentInitialize(void);
void Task_Scene1_Load(void);
void add_to_c3_somehow(void);
void HandlePokemonStorageDrawParty(void);
void HandleADDR(bool8 flag);
bool8 IsStorageReturnToPrevious(void);
void SetPokemonStorageSystemPtrInitSingle(void);
void SetPokemonStorageSystemPtrCleanup(void);
void SetPokemonStorageSystemPtrFinish(void);
void HandleADDRInitialize(void);
void PlayPokemonStorageSystemPokemonStorageSystem(void);
bool8 IsPokemonStorageSystemPtrInitialize(void);
void PrintStorageActionText(u8 index);
void DisplayNoMenuInitialize(s8);
void HandleMenuEraseWindowRectInput(void);
void HandleStateOrageActionText(void);
void HandleStateOnStorageSystem(u8 a0);

extern const u16 gStorageHeaderTilemap[];
#define gStorageHeaderTilemap (gPSSMenuHeader_Tilemap + 0x138)
extern const u16 gStorageHeaderTilemapAlt[];
#define gStorageHeaderTilemapAlt (gPSSMenuHeader_Tilemap + 0x158)

// .rodata

extern const union AnimCmd gPokemonStorageSystem2SpriteAnim001[];
extern const union AnimCmd gPokemonStorageSystem2SpriteAnim002[];
extern const union AnimCmd gPokemonStorageSystem2SpriteAnim003[];
extern const union AnimCmd gPokemonStorageSystem2SpriteAnim004[];

const u16 gPokemonStorageScrollingBGPalette[] = INCBIN_U16("graphics/pokemon_storage/scrolling_bg.gbapal");

const u16 gPokemonStorageScrollingBGTile[] = INCBIN_U16("graphics/pokemon_storage/scrolling_bg.4bpp");

const u8 gPokemonStorageScrollingBGTilemap[] = INCBIN_U8("graphics/pokemon_storage/scrolling_bg_map.bin.lz");

const u16 gPSSMenu1_Pal[] = INCBIN_U16("graphics/pokemon_storage/pss_menu1.gbapal");

const u16 gPSSMenu2_Pal[] = INCBIN_U16("graphics/pokemon_storage/pss_menu2_fixed.gbapal");

const u8 gPSSMenuHeader_Gfx[] = INCBIN_U8("graphics/pokemon_storage/pss_header.4bpp.lz");

const u8 gPSSMenuHeader_Tilemap[] = INCBIN_U8("graphics/pokemon_storage/pss_header_tilemap_compressed.bin");

const u16 gPSSMenu4_Pal[] = INCBIN_U16("graphics/pokemon_storage/pss_menu4.gbapal");

const u16 gPSSMenu3_Pal[] = INCBIN_U16("graphics/pokemon_storage/pss_menu3.gbapal");

const u8 gPSSMenuMisc_Gfx[] = INCBIN_U8("graphics/pokemon_storage/pss_misc.4bpp.lz");

const u8 gPSSMenuMisc_Tilemap[] = INCBIN_U8("graphics/pokemon_storage/pss_misc_tilemap_compressed.bin");

static const u16 sPartySlotActiveTilemap[4 * 3] =
{
    0x234B, 0x234C, 0x234C, 0x234D,
    0x234E, 0x234F, 0x234F, 0x2350,
    0x2351, 0x2352, 0x2352, 0x2353,
};

static const u16 sPartySlotEmptyTilemap[4 * 3] =
{
    0x2343, 0x2344, 0x2344, 0x2345,
    0x2346, 0x2341, 0x2341, 0x2347,
    0x2348, 0x2349, 0x2349, 0x234A,
};

const u16 WaveformPalette[] = INCBIN_U16("graphics/pokemon_storage/waveform.gbapal");
#define sWaveformPalette WaveformPalette
const struct OamData gOamData_AffineOff_ObjNormal_64x64_3;

const u8 WaveformTiles[] = INCBIN_U8("graphics/pokemon_storage/waveform.4bpp");

const u16 gPokemonStorageWallpaperPalette0[] = INCBIN_U16("graphics/pokemon_storage/83B6D74.gbapal");

const u16 gPokemonStorageWallpaperPalette1[] = INCBIN_U16("graphics/pokemon_storage/83B6D94.gbapal");

struct PokemonStorageSystemData *const gPokemonStorageSystemPtr = &ePokemonStorageSystem;

const struct SpritePalette gWaveformSpritePalette = {
    sWaveformPalette, 0xdacd
};

// .text

void task_intro_29(u8 whichMenu)
{
    sStorageMenuId = whichMenu;
    gPokemonStorageSystemPtr->unk_0005 = whichMenu;
    SetMainCallback2(MainCallbackPokemonStorage);
}

void HandleStateWhichMenu(void)
{
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
}

void ResetForPokeStorage(void)
{
    ResetPaletteFade();
    ResetSpriteData();
    FreeSpriteTileRanges();
    FreeAllSpritePalettes();
    ResetTasks();
    gReservedSpriteTileCount = 0x280;
    SetStorageCopyRequestQueue(&gPokemonStorageSystemPtr->unk_0020, gPokemonStorageSystemPtr->unk_0028, 8);
    gKeyRepeatStartDelay = 20;
}

void SetStorageSelectedBoxId(void)
{
    InitPreviousBoxCursorPositionInitialize();
    sStorageReturnToPreviousMenu = (gPokemonStorageSystemPtr->unk_0005 == 1 ? 1 : 0);
    sStorageSelectedBoxId = 0;
}

void HandleStateStorageSelectedBox(void)
{
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
}

extern u8 sPokemonStorageSystem2Data005;

void MainCallbackPokemonStorage(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        REG_DISPCNT = 0;
        ResetForPokeStorage();
        gMain.state++;
        break;
    case 1:
        Text_InitScreen(8);
        gMain.state++;
        break;
    case 2:
        InitMenuWindow(8);
        Menu_EraseScreen();
        gMain.state++;
        break;
    case 3:
        HandleStateWhichMenu();
        SetStorageSelectedBoxId();
        gMain.state++;
        break;
    case 4:
        ResetPSSMonIconSprites();
        InitCursor();
        gMain.state++;
        break;
    case 5:
        HandleCHARBASEInitialize();
        gMain.state++;
        break;
    case 6:
        HandleLZ77UnComp();
        gMain.state++;
        break;
    case 7:
        Task_Scene1_Load();
        gMain.state++;
        break;
    case 8:
        HandleSpawnBoxIconSprites(gPokemonStorage.currentBox);
        gPokemonStorageSystemPtr->unk_12bc.baseTileTag = 0x000a;
        gPokemonStorageSystemPtr->unk_12bc.basePaletteTag = 0xdacb;
        InitMonMarkingsMenu(&gPokemonStorageSystemPtr->unk_12bc);
        HandleStateTileLoadState();
        gMain.state++;
        break;
    case 9:
        HandleStateStorageSelectedBox();
        SetPSSCallback(BlendPalettesInitialize);
        SetMainCallback2(Handle0000);
        SetVBlankCallback(ProcessSpriteCopyRequestsUpdate);
        gMain.state++;
        break;
    }
}

void MainCallbackStorageMenuId(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        REG_DISPCNT = 0;
        gPokemonStorageSystemPtr->unk_0005 = sStorageMenuId;
        ResetForPokeStorage();
        if (sStorageTransitionMode == 1)
            SetMovingMonOrigBox();
        if (sStorageTransitionMode == 0)
            InitBoxCursorPosition();
        gMain.state++;
        break;
    case 1:
        Text_InitScreen(8);
        gMain.state++;
        break;
    case 2:
        InitMenuWindow(8);
        Menu_EraseScreen();
        gMain.state++;
        break;
    case 3:
        HandleStateWhichMenu();
        gMain.state++;
        break;
    case 4:
        ResetPSSMonIconSprites();
        SetIsMonBeingMoved();
        gMain.state++;
        break;
    case 5:
        HandleCHARBASEInitialize();
        gMain.state++;
        break;
    case 6:
        HandleLZ77UnComp();
        gMain.state++;
        break;
    case 7:
        Task_Scene1_Load();
        gMain.state++;
        break;
    case 8:
        HandleSpawnBoxIconSprites(gPokemonStorage.currentBox);
        gPokemonStorageSystemPtr->unk_12bc.baseTileTag = 0x000a;
        gPokemonStorageSystemPtr->unk_12bc.basePaletteTag = 0xdacb;
        InitMonMarkingsMenu(&gPokemonStorageSystemPtr->unk_12bc);
        HandleStateTileLoadState();
        gMain.state++;
        break;
    case 9:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(ProcessSpriteCopyRequestsUpdate);
        gMain.state++;
        break;
    case 10:
        HandleStateStorageSelectedBox();
        SetPSSCallback(SetPSSCallbackWait);
        SetMainCallback2(Handle0000);
        gMain.state++;
        break;
    }
}


void ProcessSpriteCopyRequestsUpdate(void)
{
    REG_BG2HOFS = gPokemonStorageSystemPtr->unk_08b4;
    REG_BG3HOFS = gPokemonStorageSystemPtr->unk_000a;
    REG_BG3VOFS = gPokemonStorageSystemPtr->unk_0008;
    LoadOam();
    ProcessSpriteCopyRequests();
    HandleCallback();
    TransferPlttBuffer();
}

void Handle0000(void)
{
    gPokemonStorageSystemPtr->unk_0000();
    SetPokemonStorageSystemPtrBattleParty();
    SetPokemonStorageSystemPtrFinish();
    AnimateSprites();
    BuildOamBuffer();
}

void Task_ChangeScreen(void)
{
    switch (gPokemonStorageSystemPtr->unk_0006)
    {
    case 0:
        ShowPokemonSummaryScreen(gPokemonStorageSystemPtr->unk_2690.pokemon, gPokemonStorageSystemPtr->unk_268d, gPokemonStorageSystemPtr->unk_268c, MainCallbackStorageMenuId, gPokemonStorageSystemPtr->unk_268e);
        break;
    case 1:
        DoNamingScreen(1, gPokemonStorage.boxNames[gPokemonStorage.currentBox], 0, 0, 0, MainCallbackStorageMenuId);
        break;
    }
}

void SetPSSCallback(void (*func)(void))
{
    gPokemonStorageSystemPtr->unk_0000 = func;
    gPokemonStorageSystemPtr->unk_0004 = 0;
}

void BlendPalettesInitialize(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        BlendPalettes(0xFFFFFFFF, 16, RGB(0, 0, 0));
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        PlaySE(SE_PC_LOGIN);
        gPokemonStorageSystemPtr->unk_000c.tileTag = 14;
        gPokemonStorageSystemPtr->unk_000c.paletteTag = 0xdad0;
        gPokemonStorageSystemPtr->unk_000c.unk04 = 0;
        gPokemonStorageSystemPtr->unk_000c.unk06 = 0;
        CreateMarkingComboSprite(&gPokemonStorageSystemPtr->unk_000c);
        BlendPalettes(0xFFFFFFFF, 0, RGB(0, 0, 0));
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 2:
        if (IsStruct())
            SetPSSCallback(HandleBoxSetMosaic);
        break;
    }
}

void SetPSSCallbackWait(void)
{
    if (!UpdatePaletteFade())
        SetPSSCallback(HandleBoxSetMosaic);
}

void HandleBoxSetMosaic(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        switch (HandleFuncInitialize())
        {
        case 1:
            PlaySE(SE_SELECT);
            gPokemonStorageSystemPtr->unk_0004 = 1;
            break;
        case 5:
            if (gPokemonStorageSystemPtr->unk_0005 != 2)
            {
                PrintStorageActionText(PC_TEXT_WHICH_ONE_WILL_TAKE);
                gPokemonStorageSystemPtr->unk_0004 = 3;
            }
            else
            {
                InitPreviousBoxCursorPositionInitialize();
                SetPSSCallback(SetPSSCallbackFinish);
            }
            break;
        case 6:
            if (gPokemonStorageSystemPtr->unk_0005 == 2)
            {
                if (IsIsMonBeingMovedInitialize() && ItemIsMail(gPokemonStorageSystemPtr->unk_11f2))
                    gPokemonStorageSystemPtr->unk_0004 = 5;
                else
                    SetPSSCallback(HandleAddToSomehow);
            }
            break;
        case 4:
            SetPSSCallback(MainCallbackPlayerPartyCount);
            break;
        case 16:
            SetPSSCallback(MainCallbackPlayerPartyCountInitialize);
            break;
        case 7:
            PlaySE(SE_SELECT);
            SetPSSCallback(PrintStorageActionTextUpdate);
            break;
        case 8:
            PlaySE(SE_SELECT);
            SetPSSCallback(HandleIsMail);
            break;
        case 9:
            PlaySE(SE_SELECT);
            gPokemonStorageSystemPtr->unk_08b2 = gPokemonStorage.currentBox + 1;
            if (gPokemonStorageSystemPtr->unk_08b2 > 13)
                gPokemonStorageSystemPtr->unk_08b2 = 0;
            SetPokemonStorageSystemPtr(gPokemonStorageSystemPtr->unk_08b2);
            gPokemonStorageSystemPtr->unk_0004 = 2;
            break;
        case 10:
            PlaySE(SE_SELECT);
            gPokemonStorageSystemPtr->unk_08b2 = gPokemonStorage.currentBox - 1;
            if (gPokemonStorageSystemPtr->unk_08b2 < 0)
                gPokemonStorageSystemPtr->unk_08b2 = 13;
            SetPokemonStorageSystemPtr(gPokemonStorageSystemPtr->unk_08b2);
            gPokemonStorageSystemPtr->unk_0004 = 2;
            break;
        case 11:
            if (!IsBoxCursorPosition())
            {
                if (ItemIsMail(gPokemonStorageSystemPtr->unk_11f2))
                {
                    gPokemonStorageSystemPtr->unk_0004 = 5;
                }
                else
                {
                    PlaySE(SE_SELECT);
                    SetPSSCallback(HandleStorageSystemHandleBox);
                }
            }
            else
            {
                gPokemonStorageSystemPtr->unk_0004 = 4;
            }
            break;
        case 13:
            if (IsBoxCursorPosition())
            {
                gPokemonStorageSystemPtr->unk_0004 = 4;
            }
            else
            {
                PlaySE(SE_SELECT);
                SetPSSCallback(SetPSSCallbackInitialize);
            }
            break;
        case 14:
            if (!CanShiftMon())
            {
                gPokemonStorageSystemPtr->unk_0004 = 4;
            }
            else
            {
                PlaySE(SE_SELECT);
                SetPSSCallback(Task_WaitForStorageMenuMosaic);
            }
            break;
        case 12:
            PlaySE(SE_SELECT);
            SetPSSCallback(HandleCalculatePlayerPartyCount);
            break;
        case 15:
            PlaySE(SE_SELECT);
            SetPSSCallback(SetPSSCallbackUpdate);
            break;
        }
        break;
    case 1:
        if (!IsPokemonStorageSystemPtrState())
        {
            if (IsBoxCursorPositionInitialize())
                SetPokemonStorageSystemPtrInitSingle();
            else
                SetPokemonStorageSystemPtrCleanup();
            if (gPokemonStorageSystemPtr->unk_11f6)
                BoxSetMosaic();
            gPokemonStorageSystemPtr->unk_0004 = 0;
        }
        break;
    case 2:
        if (!IsPokemonStorageSystemPtrWait())
        {
            gPokemonStorage.currentBox = gPokemonStorageSystemPtr->unk_08b2;
            if (!sStorageReturnToPreviousMenu && !IsIsMonBeingMovedInitialize())
            {
                HandleStateIsMonBeing();
                BoxSetMosaic();
            }
            gPokemonStorageSystemPtr->unk_0004 = 0;
        }
        break;
    case 3:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            HandleMenuEraseWindowRectInput();
            gPokemonStorageSystemPtr->unk_0004 = 0;
        }
        break;
    case 4:
        PlaySE(SE_FAILURE);
        PrintStorageActionText(PC_TEXT_LAST_POKE);
        gPokemonStorageSystemPtr->unk_0004 = 6;
        break;
    case 5:
        PlaySE(SE_FAILURE);
        PrintStorageActionText(PC_TEXT_PLEASE_REMOVE_MAIL);
        gPokemonStorageSystemPtr->unk_0004 = 6;
        break;
    case 6:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void SetPSSCallbackFinish(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
        case 0:
            PlayPokemonStorageSystemPokemonStorageSystem();
            gPokemonStorageSystemPtr->unk_0004++;
            break;
        case 1:
            if (!IsPokemonStorageSystemPtrInitialize())
                SetPSSCallback(HandleBoxSetMosaic);
            break;
    }
}

void HandleAddToSomehow(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
        case 0:
            PlaySE(SE_SELECT);
            add_to_c3_somehow();
            gPokemonStorageSystemPtr->unk_0004++;
            break;
        case 1:
            if (!IsStorageReturnToPrevious())
            {
                HandleStatePartyCount(GetPreviousBoxCursorPosition());
                gPokemonStorageSystemPtr->unk_0004++;
            }
            break;
        case 2:
            if (!IsPokemonStorageSystemPtrState())
            {
                if (gPokemonStorageSystemPtr->unk_11f6)
                    BoxSetMosaic();
                SetPSSCallback(HandleBoxSetMosaic);
            }
            break;
    }
}

void HandleIsMail(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        PrintStorageActionText(PC_TEXT_IS_SELECTED);
        HandleMenuPrintItems();
        gPokemonStorageSystemPtr->unk_0004 = 1;
        break;
    case 1:
        switch (HandleMenuGetCursorPos())
        {
        case -1:
        case  0:
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
            break;
        case 3:
            if (IsBoxCursorPosition())
            {
                gPokemonStorageSystemPtr->unk_0004 = 2;
            }
            else
            {
                PlaySE(SE_SELECT);
                HandleMenuEraseWindowRectInput();
                SetPSSCallback(SetPSSCallbackInitialize);
            }
            break;
        case 5:
            PlaySE(SE_SELECT);
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(SetPSSCallbackUpdate);
            break;
        case 4:
            if (!CanShiftMon())
            {
                gPokemonStorageSystemPtr->unk_0004 = 2;
            }
            else
            {
                PlaySE(SE_SELECT);
                HandleMenuEraseWindowRectInput();
                SetPSSCallback(Task_WaitForStorageMenuMosaic);
            }
            break;
        case 2:
            PlaySE(SE_SELECT);
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleCalculatePlayerPartyCount);
            break;
        case 1:
            if (IsBoxCursorPosition())
            {
                gPokemonStorageSystemPtr->unk_0004 = 2;
            }
            else if (ItemIsMail(gPokemonStorageSystemPtr->unk_11f2))
            {
                gPokemonStorageSystemPtr->unk_0004 = 3;
            }
            else
            {
                PlaySE(SE_SELECT);
                HandleMenuEraseWindowRectInput();
                SetPSSCallback(HandleStorageSystemHandleBox);
            }
            break;
        case 7:
            if (IsBoxCursorPosition())
            {
                gPokemonStorageSystemPtr->unk_0004 = 2;
            }
            else if (gPokemonStorageSystemPtr->unk_11f9)
            {
                gPokemonStorageSystemPtr->unk_0004 = 4;
            }
            else if (ItemIsMail(gPokemonStorageSystemPtr->unk_11f2))
            {
                gPokemonStorageSystemPtr->unk_0004 = 3;
            }
            else
            {
                PlaySE(SE_SELECT);
                SetPSSCallback(PrintStorageActionTextWait);
            }
            break;
        case 6:
            PlaySE(SE_SELECT);
            SetPSSCallback(SetupClearSaveDataScreen);
            break;
        case 8:
            PlaySE(SE_SELECT);
            SetPSSCallback(PrintStorageActionTextFinish);
            break;
        }
        break;
    case 2:
        PlaySE(SE_FAILURE);
        PrintStorageActionText(PC_TEXT_LAST_POKE);
        gPokemonStorageSystemPtr->unk_0004 = 5;
        break;
    case 4:
        PlaySE(SE_FAILURE);
        PrintStorageActionText(PC_TEXT_CANT_RELEASE_EGG);
        gPokemonStorageSystemPtr->unk_0004 = 5;
        break;
    case 3:
        PlaySE(SE_FAILURE);
        PrintStorageActionText(PC_TEXT_PLEASE_REMOVE_MAIL);
        gPokemonStorageSystemPtr->unk_0004 = 5;
        break;
    case 5:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void SetPSSCallbackInitialize(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        SetBoxCursorMovementCallbacks(0);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        if (!IsPokemonStorageSystemPtrLastMoves())
        {
            if (sStorageReturnToPreviousMenu)
                SetPSSCallback(HandleCompactPartySlots);
            else
                SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void SetPSSCallbackUpdate(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        SetBoxCursorMovementCallbacks(1);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        if (!IsPokemonStorageSystemPtrLastMoves())
        {
            if (sStorageReturnToPreviousMenu)
                SetPSSCallback(HandleCompactPartySlots);
            else
                SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void Task_WaitForStorageMenuMosaic(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        SetBoxCursorMovementCallbacks(2);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        if (!IsPokemonStorageSystemPtrLastMoves())
        {
            BoxSetMosaic();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void HandleCalculatePlayerPartyCount(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        if (CalculatePlayerPartyCount() == 6)
        {
            PrintStorageActionText(PC_TEXT_PARTY_FULL);
            gPokemonStorageSystemPtr->unk_0004 = 1;
        }
        else
        {
            InitPreviousBoxCursorPosition();
            SetBoxCursorMovementCallbacks(0);
            gPokemonStorageSystemPtr->unk_0004 = 2;
        }
        break;
    case 1:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    case 2:
        if (!IsPokemonStorageSystemPtrLastMoves())
        {
            PlayPokemonStorageSystemPokemonStorageSystem();
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 3:
        if (!IsPokemonStorageSystemPtrInitialize())
        {
            SetBoxCursorMovementCallbacks(1);
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 4:
        if (!IsPokemonStorageSystemPtrLastMoves())
        {
            HandleADDRInitialize();
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 5:
        SetPSSCallback(HandleAddToSomehow);
        break;
    }
}

void HandleStorageSystemHandleBox(void)
{
    u8 r4;

    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        PrintStorageActionText(PC_TEXT_DEPOSIT_IN_WHICH_BOX);
        StorageSystem_LoadBoxSelectionPopup(&gPokemonStorageSystemPtr->boxSelectionPopup, 0x0007, 0xdaca, 3);
        StorageSystem_OpenBoxSelectionPopup(sStorageSelectedBoxId);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        r4 = StorageSystem_HandleBoxSelectionInput();
        if (r4 == 200);
        else if (r4 == 201)
        {
            HandleMenuEraseWindowRectInput();
            StorageSystem_CloseBoxSelectionPopup();
            StorageSystem_FreeBoxSelectionPopup();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        else
        {
            if (TryStorePartyMonInBox(r4))
            {
                HandleMenuEraseWindowRectInput();
                StorageSystem_CloseBoxSelectionPopup();
                StorageSystem_FreeBoxSelectionPopup();
                gPokemonStorageSystemPtr->unk_0004 = 2;
            }
            else
            {
                PrintStorageActionText(PC_TEXT_BOX_IS_FULL);
                gPokemonStorageSystemPtr->unk_0004 = 4;
            }
            sStorageSelectedBoxId = r4;
        }
        break;
    case 2:
        CompactPartySlots();
        SetPokemonStorageSystemPtrInitialize();
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 3:
        if (GetPokemonStorageSystemPtr() == 0)
        {
            StartSpriteAnimWait();
            BoxSetMosaic();
            HandleADDRInitialize();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    case 4:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PrintStorageActionText(PC_TEXT_DEPOSIT_IN_WHICH_BOX);
            gPokemonStorageSystemPtr->unk_0004 = 1;
        }
        break;
    }
}

void PrintStorageActionTextWait(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        PrintStorageActionText(PC_TEXT_RELEASE_POKE);
        DisplayNoMenuInitialize(1);
        gPokemonStorageSystemPtr->unk_0004++;
        // fallthrough
    case 1:
        switch (Menu_ProcessInputNoWrap())
        {
            case -1:
            case  1:
                HandleMenuEraseWindowRectInput();
                SetPSSCallback(HandleBoxSetMosaic);
                break;
            case  0:
                HandleMenuEraseWindowRectInput();
                HandleExpandBoxMon();
                HandleStringCopy();
                gPokemonStorageSystemPtr->unk_0004++;
                break;
        }
        break;
    case 2:
        GetBoxMonInitialize();
        if (!IsPokemonStorageSystemPtrPrepare())
        {
            while (1)
            {
                s8 r0 = GetBoxMonInitialize();
                if (r0 == 1)
                {
                    gPokemonStorageSystemPtr->unk_0004++;
                    break;
                }
                if (r0 == 0)
                {
                    gPokemonStorageSystemPtr->unk_0004 = 8;
                    break;
                }
            }
        }
        break;
    case 3:
        HandleGetPreferredBox();
        HandlePokemonStorageSystemPtr();
        PrintStorageActionText(PC_TEXT_WAS_RELEASED);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 4:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PrintStorageActionText(PC_TEXT_BYE_BYE);
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 5:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            HandleMenuEraseWindowRectInput();
            if (sStorageReturnToPreviousMenu)
            {
                CompactPartySlots();
                SetPokemonStorageSystemPtrInitialize();
                gPokemonStorageSystemPtr->unk_0004++;
            }
            else
            {
                gPokemonStorageSystemPtr->unk_0004 = 7;
            }
        }
        break;
    case 6:
        if (GetPokemonStorageSystemPtr() == 0)
        {
            HandleStateIsMonBeing();
            BoxSetMosaic();
            HandleADDRInitialize();
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 7:
        SetPSSCallback(HandleBoxSetMosaic);
        break;
    case 8:
        PrintStorageActionText(PC_TEXT_WAS_RELEASED);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 9:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PrintStorageActionText(PC_TEXT_SURPRISE);
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 10:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            HandleMenuEraseWindowRectInput();
            StartSpriteAffineAnimInitialize();
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 11:
        if (!IsPokemonStorageSystemPtrInput())
        {
            StartSpriteAnimPrepare();
            PrintStorageActionText(PC_TEXT_CAME_BACK);
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 12:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PrintStorageActionText(PC_TEXT_WORRIED);
            gPokemonStorageSystemPtr->unk_0004++;
        }
        break;
    case 13:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void SetupClearSaveDataScreen(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        InitSummaryScreenData();
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            sStorageTransitionMode = 0;
            gPokemonStorageSystemPtr->unk_0006 = 0;
            SetMainCallback2(Task_ChangeScreen);
        }
        break;
    }
}

void PrintStorageActionTextFinish(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        PrintStorageActionText(PC_TEXT_MARK_POKE);
        gPokemonStorageSystemPtr->unk_12bc.markings = gPokemonStorageSystemPtr->unk_11f7;
        OpenMonMarkingsMenu(gPokemonStorageSystemPtr->unk_11f7, 0xb0, 0x10);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        if (!HandleMonMarkingsMenuInput())
        {
            FreeMonMarkingsMenu();
            HandleMenuEraseWindowRectInput();
            SetBoxMon(gPokemonStorageSystemPtr->unk_12bc.markings);
            HandlePokemonStorageSystemPtr();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void HandleCompactPartySlots(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        CompactPartySlots();
        SetPokemonStorageSystemPtrInitialize();
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        if (GetPokemonStorageSystemPtr() == 0)
        {
            HandleADDRInitialize();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void PrintStorageActionTextUpdate(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        PrintStorageActionText(PC_TEXT_WHAT_YOU_DO);
        HandleMenuPrintItems();
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        switch (HandleMenuGetCursorPos())
        {
        case -1:
        case  0:
            InitPokemonStorageSystemPtr(TRUE);
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
            break;
        case 11:
            PlaySE(SE_SELECT);
            SetPSSCallback(MainCallbackStorageTransitionMode);
            break;
        case 10:
            PlaySE(SE_SELECT);
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(PrintStorageActionTextInitialize);
            break;
        case 9:
            PlaySE(SE_SELECT);
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleStorageSystemHandleBoxInitialize);
            break;
        }
        break;
    }
}

void PrintStorageActionTextInitialize(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        HandleStateOrageActionText();
        PrintStorageActionText(PC_TEXT_PICK_A_THEME);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        gPokemonStorageSystemPtr->unk_0d5e = HandleMenuGetCursorPos();
        switch (gPokemonStorageSystemPtr->unk_0d5e)
        {
        case -1:
            InitPokemonStorageSystemPtr(TRUE);
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
            break;
        case 12 ... 15:
            PlaySE(SE_SELECT);
            gPokemonStorageSystemPtr->unk_0d5e -= 12;
            HandleStateOnStorageSystem(gPokemonStorageSystemPtr->unk_0d5e);
            PrintStorageActionText(PC_TEXT_PICK_A_WALLPAPER);
            gPokemonStorageSystemPtr->unk_0004++;
            break;
        }
        break;
    case 2:
        gPokemonStorageSystemPtr->unk_0d60 = HandleMenuGetCursorPos();
        switch (gPokemonStorageSystemPtr->unk_0d60)
        {
        case -1:
            HandleMenuEraseWindowRectInput();
            gPokemonStorageSystemPtr->unk_0004 = 0;
            break;
        case -2:
            break;
        default:
            PlaySE(SE_SELECT);
            HandleMenuEraseWindowRectInput();
            gPokemonStorageSystemPtr->unk_0d60 -= 16;
            HandleGetPreferredBoxFinish(gPokemonStorageSystemPtr->unk_0d60);
            gPokemonStorageSystemPtr->unk_0004++;
            break;
        }
        break;
    case 3:
        if (!IsPokemonStorageSystemPtr())
        {
            InitPokemonStorageSystemPtr(TRUE);
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void HandleStorageSystemHandleBoxInitialize(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        PrintStorageActionText(PC_TEXT_JUMP_TO_WHICH_BOX);
        StorageSystem_LoadBoxSelectionPopup(&gPokemonStorageSystemPtr->boxSelectionPopup, 0x0007, 0xdaca, 3);
        StorageSystem_OpenBoxSelectionPopup(gPokemonStorage.currentBox);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        gPokemonStorageSystemPtr->unk_08b2 = StorageSystem_HandleBoxSelectionInput();
        switch (gPokemonStorageSystemPtr->unk_08b2)
        {
        case 200:
            break;
        default:
            HandleMenuEraseWindowRectInput();
            StorageSystem_CloseBoxSelectionPopup();
            StorageSystem_FreeBoxSelectionPopup();
            if (gPokemonStorageSystemPtr->unk_08b2 == 201 || gPokemonStorageSystemPtr->unk_08b2 == gPokemonStorage.currentBox)
            {
                InitPokemonStorageSystemPtr(TRUE);
                SetPSSCallback(HandleBoxSetMosaic);
            }
            else
            {
                gPokemonStorageSystemPtr->unk_0004++;
            }
            break;
        }
        break;
    case 2:
        SetPokemonStorageSystemPtr(gPokemonStorageSystemPtr->unk_08b2);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 3:
        if (!IsPokemonStorageSystemPtrWait())
        {
            gPokemonStorage.currentBox = gPokemonStorageSystemPtr->unk_08b2;
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    }
}

void MainCallbackStorageTransitionMode(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        InitSavedMovingMon();
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            sStorageTransitionMode = 1;
            gPokemonStorageSystemPtr->unk_0006 = 1;
            SetMainCallback2(Task_ChangeScreen);
        }
        break;
    }
}

void MainCallbackPlayerPartyCount(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        if (IsIsMonBeingMovedInitialize())
        {
            PlaySE(SE_FAILURE);
            PrintStorageActionText(PC_TEXT_HOLDING_POKE);
            gPokemonStorageSystemPtr->unk_0004 = 1;
        }
        else
        {
            PlaySE(SE_SELECT);
            PrintStorageActionText(PC_TEXT_EXIT_BOX);
            DisplayNoMenuInitialize(0);
            gPokemonStorageSystemPtr->unk_0004 = 2;
        }
        break;
    case 1:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrap())
        {
        case 1:
        case -1:
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
            break;
        case 0:
            PlaySE(SE_PC_OFF);
            HandleMenuEraseWindowRectInput();
            gPokemonStorageSystemPtr->unk_0004++;
            break;
        }
        break;
    case 3:
        gPokemonStorageSystemPtr->unk_000c.tileTag = 0x000e;
        gPokemonStorageSystemPtr->unk_000c.paletteTag = 0xdad0;
        gPokemonStorageSystemPtr->unk_000c.unk04 = 20;
        gPokemonStorageSystemPtr->unk_000c.unk06 = 0;
        HandleIndexOfSpritePalette(&gPokemonStorageSystemPtr->unk_000c);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 4:
        if (IsTaskID())
        {
            gPlayerPartyCount = CalculatePlayerPartyCount();
            SetMainCallback2(StorageSystem_ExitToOverworld);
        }
        break;
    }
}

void MainCallbackPlayerPartyCountInitialize(void)
{
    switch (gPokemonStorageSystemPtr->unk_0004)
    {
    case 0:
        if (IsIsMonBeingMovedInitialize())
        {
            PlaySE(SE_FAILURE);
            PrintStorageActionText(PC_TEXT_HOLDING_POKE);
            gPokemonStorageSystemPtr->unk_0004 = 1;
        }
        else
        {
            PlaySE(SE_SELECT);
            PrintStorageActionText(PC_TEXT_CONTINUE_BOX);
            DisplayNoMenuInitialize(0);
            gPokemonStorageSystemPtr->unk_0004 = 2;
        }
        break;
    case 1:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrap())
        {
        case 0:
            HandleMenuEraseWindowRectInput();
            SetPSSCallback(HandleBoxSetMosaic);
            break;
        case -1:
        case 1:
            PlaySE(SE_PC_OFF);
            HandleMenuEraseWindowRectInput();
            gPokemonStorageSystemPtr->unk_0004++;
            break;
        }
        break;
    case 3:
        gPokemonStorageSystemPtr->unk_000c.tileTag = 0x000e;
        gPokemonStorageSystemPtr->unk_000c.paletteTag = 0xdad0;
        gPokemonStorageSystemPtr->unk_000c.unk04 = 20;
        gPokemonStorageSystemPtr->unk_000c.unk06 = 0;
        HandleIndexOfSpritePalette(&gPokemonStorageSystemPtr->unk_000c);
        gPokemonStorageSystemPtr->unk_0004++;
        break;
    case 4:
        if (IsTaskID())
        {
            gPlayerPartyCount = CalculatePlayerPartyCount();
            SetMainCallback2(StorageSystem_ExitToOverworld);
        }
        break;
    }
}

void HandleCHARBASEInitialize(void)
{
    gPokemonStorageSystemPtr->unk_0007 = 0;
    gPokemonStorageSystemPtr->unk_0008 = 0;
    gPokemonStorageSystemPtr->unk_000a = 0;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(3) | BGCNT_SCREENBASE(30);
    DmaCopy16Defvars(3, gPokemonStorageScrollingBGTile, BG_SCREEN_ADDR(28), sizeof gPokemonStorageScrollingBGTile);
    LZ77UnCompVram(gPokemonStorageScrollingBGTilemap, BG_SCREEN_ADDR(30));
    LoadPalette(gPokemonStorageScrollingBGPalette, 0xd0, 0x10);
}

void SetPokemonStorageSystemPtrBattleParty(void)
{
    if (++gPokemonStorageSystemPtr->unk_0007 >= 2)
    {
        gPokemonStorageSystemPtr->unk_0007 = 0;
        gPokemonStorageSystemPtr->unk_0008--;
        gPokemonStorageSystemPtr->unk_000a++;
    }
}

void HandleLZ77UnComp(void)
{
    LZ77UnCompVram(gPSSMenuHeader_Gfx, BG_SCREEN_ADDR(10));
    LZ77UnCompVram(gPSSMenuHeader_Tilemap, BG_SCREEN_ADDR(31));
    LoadPalette(gPSSMenu1_Pal, 0x10, 0x20);
    LoadPalette(gPSSMenu2_Pal, 0x00, 0x20);
    LoadPalette(gPokemonStorageWallpaperPalette0, 0xB0, 0x20);
    LoadPalette(gPokemonStorageWallpaperPalette1, 0xC0, 0x20);
    LoadSpritePalette(&gWaveformSpritePalette);
    LoadSpriteSheetInitialize();
    GetSpriteTileStartBy();
    LoadSpriteSheetWait();
    HandlePokemonStorageSystemPtr();
}

void GetSpriteTileStartBy(void)
{
    gPokemonStorageSystemPtr->unk_12ac = InitMonMarkingsMenuPalette(0x000d, 0xdace, 0);
    gPokemonStorageSystemPtr->unk_12ac->oam.priority = 0;
    gPokemonStorageSystemPtr->unk_12ac->subpriority = 1;
    gPokemonStorageSystemPtr->unk_12ac->x = 0x28;
    gPokemonStorageSystemPtr->unk_12ac->y = 0x90;
    gPokemonStorageSystemPtr->unk_12b8 = BG_CHAR_ADDR(4) + 32 * GetSpriteTileStartByTag(0x000d);
}

const struct SpriteTemplate gPokemonStorageSystem2SpriteTemplate001;

void LoadSpriteSheetWait(void)
{
    u16 i;
    struct SpriteSheet sheet = {WaveformTiles, 0x1c0, 0x0005};

    LoadSpriteSheet(&sheet);
    for (i = 0; i < 2; i++)
    {
        u8 spriteId = CreateSprite(&gPokemonStorageSystem2SpriteTemplate001, i * 63 + 8, 9, 2);
        gPokemonStorageSystemPtr->unk_12b0[i] = gSprites + spriteId;
    }
}

void HandlePokemonStorageSystemPtr(void)
{
    LoadDisplayMonGfx(gPokemonStorageSystemPtr->unk_11f0, gPokemonStorageSystemPtr->unk_11ec);
    HandleBasicInitMenuWindow();
    StartSpriteAnimIfDifferentInitialize();
}

void BoxSetMosaic(void)
{
    HandlePokemonStorageSystemPtr();
    if (gPokemonStorageSystemPtr->unk_2700)
    {
        gPokemonStorageSystemPtr->unk_2700->oam.mosaic = TRUE;
        gPokemonStorageSystemPtr->unk_2700->data[0] = 10;
        gPokemonStorageSystemPtr->unk_2700->data[1] = 1;
        gPokemonStorageSystemPtr->unk_2700->callback = SetSpriteCallbackDummyUpdate;
        REG_MOSAIC = (gPokemonStorageSystemPtr->unk_2700->data[0] << 12) | (gPokemonStorageSystemPtr->unk_2700->data[0] << 8);
    }
}

void SetSpriteCallbackDummyUpdate(struct Sprite *sprite)
{
    sprite->data[0] -= sprite->data[1];
    if (sprite->data[0] < 0)
        sprite->data[0] = 0;
    REG_MOSAIC = (sprite->data[0] << 12) | (sprite->data[0] << 8);
    if (sprite->data[0] == 0)
    {
        sprite->oam.mosaic = FALSE;
        sprite->callback = SpriteCallbackDummy;
    }
}

const struct OamData gOamData_AffineOff_ObjNormal_64x64_3;

void LoadSpriteSheetInitialize(void)
{
    u16 i;
    u16 startTile;
    u8 paletteNum;
    u8 spriteId;

    struct SpriteSheet spriteSheet = {
        .data = gPokemonStorageSystemPtr->unk_2784,
        .size = 0x800,
        .tag = 0x0002
    };
    struct SpritePalette spritePalette = {
        .data = gPokemonStorageSystemPtr->unk_2704,
        .tag = 0xDAC7
    };
    struct SpriteTemplate spriteTemplate = {
        .tileTag = 0x0002,
        .paletteTag = 0xDAC7,
        .oam = &gOamData_AffineOff_ObjNormal_64x64_3,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy
    };

    for (i = 0; i < 0x800; i++)
    {
        gPokemonStorageSystemPtr->unk_2784[i] = 0;
    }
    for (i = 0; i < 0x10; i++)
    {
        gPokemonStorageSystemPtr->unk_2704[i] = 0;
    }
    gPokemonStorageSystemPtr->unk_2700 = NULL;
    do
    {
        startTile = LoadSpriteSheet(&spriteSheet);
        if (startTile == 0)
            break;

        paletteNum = LoadSpritePalette(&spritePalette);
        if (paletteNum == 0xFF)
            break;

        spriteId = CreateSprite(&spriteTemplate, 0x28, 0x30, 0);
        if (spriteId == MAX_SPRITES)
            break;

        gPokemonStorageSystemPtr->unk_2700 = &gSprites[spriteId];
        gPokemonStorageSystemPtr->unk_26fa = 0x100 + 16 * paletteNum;
        gPokemonStorageSystemPtr->unk_26fc = (void *)(OBJ_VRAM0 + 32 * startTile);
    } while (0);
    if (gPokemonStorageSystemPtr->unk_2700 == NULL)
    {
        FreeSpriteTilesByTag(0x0002);
        FreeSpritePaletteByTag(0xDAC7);
    }
}

void LoadDisplayMonGfx(u16 species, u32 pid)
{
    if (gPokemonStorageSystemPtr->unk_2700)
    {
        if (species != SPECIES_NONE)
        {
            HandleLoadSpecialPokePic(gMonFrontPicTable + species, gMonFrontPicCoords[species].coords, 1, gPokemonStorageSystemPtr->unk_4784, gPokemonStorageSystemPtr->unk_2784, species, pid);
            LZ77UnCompWram(gPokemonStorageSystemPtr->unk_11e8, gPokemonStorageSystemPtr->unk_2704);
            CpuCopy32(gPokemonStorageSystemPtr->unk_2784, gPokemonStorageSystemPtr->unk_26fc, 0x800);
            LoadPalette(gPokemonStorageSystemPtr->unk_2704, gPokemonStorageSystemPtr->unk_26fa, 0x20);
            gPokemonStorageSystemPtr->unk_2700->invisible = FALSE;
        }
        else
        {
            gPokemonStorageSystemPtr->unk_2700->invisible = TRUE;
        }
    }
}

void HandleBasicInitMenuWindow(void)
{
    u16 line;
    const u8 *noticeText;

    BasicInitMenuWindow(24);
    for (line = 0; line < 3; line++)
        Menu_PrintText((u8 *)(gSharedMem + 0xc35 + line * 36), 1, ((line << 25) + (0xB0u << 20)) >> 24);
    BasicInitMenuWindow(8);

    if (gPokemonStorageSystemPtr->unk_11f0)
    {
        if (gPokemonStorageSystemPtr->unk_11f9)
            noticeText = STORAGE_NOTICE_TEXT_ACTIVE;
        else if (gPokemonStorageSystemPtr->unk_11f8 <= 99)
            noticeText = STORAGE_NOTICE_TEXT_IDLE;
        else
            noticeText = NULL;
        HandleDmaCopy16Defvars(gPokemonStorageSystemPtr->unk_11f7, gPokemonStorageSystemPtr->unk_12b8);
        gPokemonStorageSystemPtr->unk_12ac->invisible = FALSE;
    }
    else
    {
        noticeText = STORAGE_NOTICE_TEXT_ACTIVE;
        gPokemonStorageSystemPtr->unk_12ac->invisible = TRUE;
    }
    if (noticeText != NULL)
        QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(31), 6, 11, noticeText, 0, 0, 1, 2, 1);
}

void StartSpriteAnimIfDifferentInitialize(void)
{
    u16 i;

    if (gPokemonStorageSystemPtr->unk_11f0)
    {
        QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(31), 1, 0, (const u8 *)gStorageHeaderTilemap, 0, 0, 8, 2, 8);
        for (i = 0; i < 2; i++)
            StartSpriteAnimIfDifferent(gPokemonStorageSystemPtr->unk_12b0[i], i * 2 + 1);
    }
    else
    {
        QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(31), 1, 0, (const u8 *)gStorageHeaderTilemapAlt, 0, 0, 8, 2, 8);
        for (i = 0; i < 2; i++)
            StartSpriteAnim(gPokemonStorageSystemPtr->unk_12b0[i], i * 2);
    }
}

void Task_Scene1_Load(void)
{
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_SCREENBASE(15);
    LZ77UnCompVram(gPSSMenuMisc_Gfx, BG_SCREEN_ADDR(13));
    LZ77UnCompVram(gPSSMenuMisc_Tilemap, STORAGE_TILEMAP_BUFFER);
    LoadPalette(gPSSMenu3_Pal, 0x20, 0x20);
    LoadPalette(gPSSMenu4_Pal, 0x30, 0x20);
    DmaClear16(3, BG_SCREEN_ADDR(15), 0x800);
    HandlePokemonStorageDrawParty();
    if (sStorageReturnToPreviousMenu)
    {
        HandleADDR(TRUE);
        HandleSpawnMonIconSprite(TRUE);
        QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(15), 10, 0, STORAGE_TILEMAP_BUFFER, 0, 0, 12, 22, 12);
    }
    else
    {
        QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(15), 10, 0, STORAGE_TILEMAP_BUFFER, 0, 20, 12, 2, 12);
        HandleADDR(TRUE);
    }
    gPokemonStorageSystemPtr->unk_08af = 0;
}

void SetPokemonStorageSystemPtrPrepare(void)
{
    gPokemonStorageSystemPtr->unk_08a8 = 20;
    gPokemonStorageSystemPtr->unk_08aa = 2;
    gPokemonStorageSystemPtr->unk_08ad = 0;
    HandleSpawnMonIconSprite(FALSE);
}

bool8 IsStorageReturnToPreviousInitialize(void)
{
    if (gPokemonStorageSystemPtr->unk_08ad == 20)
        return FALSE;
    gPokemonStorageSystemPtr->unk_08a8--;
    gPokemonStorageSystemPtr->unk_08aa++;
    QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(15), 10, 0, STORAGE_TILEMAP_BUFFER, 0, gPokemonStorageSystemPtr->unk_08a8, 12, gPokemonStorageSystemPtr->unk_08aa, 12);
    SetPokemonStorageSystemPtrUpdate(8);
    if (++gPokemonStorageSystemPtr->unk_08ad == 20)
    {
        sStorageReturnToPreviousMenu = 1;
        return FALSE;
    }
    return TRUE;
}

void add_to_c3_somehow(void)
{
    gPokemonStorageSystemPtr->unk_08a8 = 0;
    gPokemonStorageSystemPtr->unk_08aa = 22;
    gPokemonStorageSystemPtr->unk_08ad = 0;
}

bool8 IsStorageReturnToPrevious(void)
{
    if (gPokemonStorageSystemPtr->unk_08ad == 20)
        return FALSE;
    gPokemonStorageSystemPtr->unk_08a8++;
    gPokemonStorageSystemPtr->unk_08aa--;
    QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(15), 10, 0, STORAGE_TILEMAP_BUFFER, 0, gPokemonStorageSystemPtr->unk_08a8, 12, gPokemonStorageSystemPtr->unk_08aa, 12);
    IsStorageCopyRequestQueue(BG_SCREEN_ADDR(15), 10, gPokemonStorageSystemPtr->unk_08aa, 12, 1);
    SetPokemonStorageSystemPtrUpdate(-8);
    if (++gPokemonStorageSystemPtr->unk_08ad == 20)
    {
        sStorageReturnToPreviousMenu = 0;
        DestroyMonIconSprite();
        CompactPartySlots();
        QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(15), 21, 0, STORAGE_QUICK_MENU_TEXT, 0, 0, 1, 2, 9);
        return FALSE;
    }
    return TRUE;
}

void HandleADDR(bool8 flag)
{
    if (flag)
        QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(15), 21, 0, STORAGE_QUICK_MENU_TEXT, 0, 0, 9, 2, 9);
    else
        QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(15), 21, 0, STORAGE_QUICK_MENU_TEXT_IDLE, 0, 0, 9, 2, 9);
}

void SetPokemonStorageSystemPtrInitSingle(void)
{
    gPokemonStorageSystemPtr->unk_08af = 1;
    gPokemonStorageSystemPtr->unk_08b0 = 30;
    gPokemonStorageSystemPtr->unk_08b1 = 1;
}

void SetPokemonStorageSystemPtrCleanup(void)
{
    if (gPokemonStorageSystemPtr->unk_08af)
    {
        gPokemonStorageSystemPtr->unk_08af = 0;
        HandleADDR(TRUE);
    }
}

void SetPokemonStorageSystemPtrFinish(void)
{
    if (gPokemonStorageSystemPtr->unk_08af && ++gPokemonStorageSystemPtr->unk_08b0 > 30)
    {
        gPokemonStorageSystemPtr->unk_08b0 = 0;
        gPokemonStorageSystemPtr->unk_08b1 = gPokemonStorageSystemPtr->unk_08b1 ? FALSE : TRUE;
        HandleADDR(gPokemonStorageSystemPtr->unk_08b1);
    }
}

static void PokemonStorage_DrawPartySlotTilemap(u8 partyIndex, u8 isOccupied);

void HandlePokemonStorageDrawParty(void)
{
    u8 i;
    u8 isOccupied;

    for (i = 1; i < PARTY_SIZE; i++)
    {
        isOccupied = GetMonData(gPlayerParty + i, MON_DATA_SPECIES) != 0;
        PokemonStorage_DrawPartySlotTilemap(i, isOccupied);
    }
}

static void PokemonStorage_DrawPartySlotTilemap(u8 partyIndex, u8 isOccupied)
{
    u16 column, row;
    u16 mapOffset;
    const u16 *slotTilemap;

    slotTilemap = isOccupied ? sPartySlotActiveTilemap : sPartySlotEmptyTilemap;
    mapOffset = 7 + (1 + (partyIndex - 1) * 3) * 12;

    for (row = 0; row < 3; row++)
    {
        for (column = 0; column < 4; column++)
            ((u16 *)STORAGE_TILEMAP_BUFFER)[mapOffset + column] = slotTilemap[column];

        slotTilemap += 4;
        mapOffset += 12;
    }
}

void HandleADDRInitialize(void)
{
    HandlePokemonStorageDrawParty();
    QueueStorageTileCopyRequestWithStride(BG_SCREEN_ADDR(15), 10, 0, STORAGE_TILEMAP_BUFFER, 0, 0, 12, 22, 12);
}

void PlayPokemonStorageSystemPokemonStorageSystem(void)
{
    gPokemonStorageSystemPtr->unk_08ae = 0;
    PlaySE(SE_WIN_OPEN);
    SetPokemonStorageSystemPtrPrepare();
}

bool8 IsPokemonStorageSystemPtrInitialize(void)
{
    switch (gPokemonStorageSystemPtr->unk_08ae)
    {
    case 0:
        if (!IsStorageReturnToPreviousInitialize())
        {
            SetCursorInParty();
            gPokemonStorageSystemPtr->unk_08ae++;
        }
        break;
    case 1:
        if (!IsPokemonStorageSystemPtrState())
        {
            if (gPokemonStorageSystemPtr->unk_11f6)
                BoxSetMosaic();
            gPokemonStorageSystemPtr->unk_08ae++;
        }
        break;
    case 2:
        return FALSE;
    }
    return TRUE;
}

const struct StorageAction gPCStorageActionTexts[] =
{
    {PCText_ExitBox, 0},
    {PCText_WhatYouDo, 0},
    {PCText_PickATheme, 0},
    {PCText_PickAWallpaper, 0},
    {PCText_IsSelected, 1},
    {PCText_JumpToWhichBox, 0},
    {PCText_DepositInWhichBox, 0},
    {PCText_WasDeposited, 1},
    {PCText_BoxIsFull, 0},
    {PCText_ReleasePoke, 0},
    {PCText_WasReleased, 4},
    {PCText_ByeBye, 6},
    {PCText_MarkPoke, 0},
    {PCText_LastPoke, 0},
    {PCText_PartyFull, 0},
    {PCText_HoldingPoke, 0},
    {PCText_WhichOneWillTake, 0},
    {PCText_CantReleaseEgg, 0},
    {PCText_ContinueBox, 0},
    {PCText_CameBack, 1},
    {PCText_Worried, 0},
    {PCText_Surprise, 0},
    {PCText_PleaseRemoveMail, 0}
};

void PrintStorageActionText(u8 index)
{
    u8 *ptr;

    Menu_DrawStdWindowFrame(10, 16, 29, 19);

    switch (gPCStorageActionTexts[index].format)
    {
    case PC_TEXT_FMT_UNK_02:
        ptr = StringCopy(gPokemonStorageSystemPtr->unk_2694, gPCStorageActionTexts[index].text);
        ptr = StringCopy(ptr, gPokemonStorageSystemPtr->unk_11fa);
        break;
    case PC_TEXT_FMT_UNK_05:
        ptr = StringCopy(gPokemonStorageSystemPtr->unk_2694, gPCStorageActionTexts[index].text);
        ptr = StringCopy(ptr, gPokemonStorageSystemPtr->unk_26e4);
        break;
    case PC_TEXT_FMT_MON_NAME:
        // {var} + " is selected."
        ptr = StringCopy(gPokemonStorageSystemPtr->unk_2694, gPokemonStorageSystemPtr->unk_11fa);
        ptr = StringCopy(ptr, gPCStorageActionTexts[index].text);
        break;
    case PC_TEXT_FMT_MON_NAME_2:
        // {var} + " was released."
        ptr = StringCopy(gPokemonStorageSystemPtr->unk_2694, gPokemonStorageSystemPtr->unk_26e4);
        ptr = StringCopy(ptr, gPCStorageActionTexts[index].text);
        break;
    case PC_TEXT_FMT_UNK_03:
        {
            const u8 *stringLength;
            const u8 *text;

            text = gPCStorageActionTexts[index].text;
            stringLength = &text[StringLength(text)] + 1;

            ptr = StringCopy(gPokemonStorageSystemPtr->unk_2694, gPCStorageActionTexts[index].text);
            ptr = StringCopy(ptr, gPokemonStorageSystemPtr->unk_11fa);
            ptr = StringCopy(ptr, stringLength);
        }
        break;
    case PC_TEXT_FMT_MON_NAME_AFTER_EXCL_MARK:
        {
            const u8 *stringLength;
            const u8 *text;

            text = gPCStorageActionTexts[index].text;
            stringLength = &text[StringLength(text)] + 1;

            ptr = StringCopy(gPokemonStorageSystemPtr->unk_2694, gPCStorageActionTexts[index].text);
            ptr = StringCopy(ptr, gPokemonStorageSystemPtr->unk_26e4);
            ptr = StringCopy(ptr, stringLength);
        }
        break;
    case PC_TEXT_FMT_NORMAL:
    default:
        ptr = StringCopy(gPokemonStorageSystemPtr->unk_2694, gPCStorageActionTexts[index].text);
        break;
    }

    while (ptr < gPokemonStorageSystemPtr->unk_26a6)
    {
        ptr[0] = CHAR_SPACE;
        ptr++;
    }

    ptr[0] = EOS;
    Menu_PrintText(gPokemonStorageSystemPtr->unk_2694, 11, 17);
}

const struct OamData gOamData_AffineOff_ObjNormal_64x64_3 = {
    .size = 3
};

const struct OamData gOamData_AffineOff_ObjNormal_16x8_3 = {
    .shape = ST_OAM_H_RECTANGLE
};

const union AnimCmd gPokemonStorageSystem2SpriteAnim001[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

const union AnimCmd gPokemonStorageSystem2SpriteAnim002[] = {
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(6, 8),
    ANIMCMD_JUMP(0)
};

const union AnimCmd gPokemonStorageSystem2SpriteAnim003[] = {
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END
};

const union AnimCmd gPokemonStorageSystem2SpriteAnim004[] = {
    ANIMCMD_FRAME(10, 8),
    ANIMCMD_FRAME( 4, 8),
    ANIMCMD_FRAME(12, 8),
    ANIMCMD_JUMP(0)
};

const union AnimCmd *const gPokemonStorageSystem2SpriteAnimTable001[] = {
    gPokemonStorageSystem2SpriteAnim001,
    gPokemonStorageSystem2SpriteAnim002,
    gPokemonStorageSystem2SpriteAnim003,
    gPokemonStorageSystem2SpriteAnim004
};

const struct SpriteTemplate gPokemonStorageSystem2SpriteTemplate001 = {
    0x0005,
    0xdacd,
    &gOamData_AffineOff_ObjNormal_16x8_3,
    gPokemonStorageSystem2SpriteAnimTable001,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

void DisplayNoMenuInitialize(s8 a0)
{
    DisplayYesNoMenu(23, 10);
    Menu_MoveCursor(a0);
}

void HandleMenuEraseWindowRectInput(void)
{
    Menu_EraseWindowRect(10, 16, 29, 19);
    Menu_EraseWindowRect(23, 10, 29, 15);
}

void HandleStateOrageActionText(void)
{
    SetPokemonStorageSystemPtrHISTORY();
    HandleStringLength(12);
    HandleStringLength(13);
    HandleStringLength(14);
    HandleStringLength(15);
    HandleMenuPrintItems();
}

void HandleStateOnStorageSystem(u8 a0)
{
    SetPokemonStorageSystemPtrHISTORY();
    switch (a0)
    {
    case 0:
        HandleStringLength(16);
        HandleStringLength(17);
        HandleStringLength(18);
        HandleStringLength(19);
        break;
    case 1:
        HandleStringLength(20);
        HandleStringLength(21);
        HandleStringLength(22);
        HandleStringLength(23);
        break;
    case 2:
        HandleStringLength(24);
        HandleStringLength(25);
        HandleStringLength(26);
        HandleStringLength(27);
        break;
    case 3:
        HandleStringLength(28);
        HandleStringLength(29);
        HandleStringLength(30);
        HandleStringLength(31);
        break;
    }
    HandleMenuPrintItems();
}

extern const struct OamData gOamData_AffineOff_ObjNormal_32x32;

const struct SpriteTemplate sPokemonStorageSpriteTemplate1 =
{
    0x000f,
    0xdac0,
    &gOamData_AffineOff_ObjNormal_32x32,
    gDummySpriteAnimTable,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

const struct OamData gOamData_AffineOff_ObjNormal_32x32 =
{
    .size = 2
};

const union AffineAnimCmd gPokemonStorageSystem3SpriteAffineAnim001[] =
{
    AFFINEANIMCMD_FRAME(-2, -2, 0, 120),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd gPokemonStorageSystem3SpriteAffineAnim002[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 0),
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 15),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd *const gPokemonStorageSystem3SpriteAffineAnimTable001[] =
{
    gPokemonStorageSystem3SpriteAffineAnim001,
    gPokemonStorageSystem3SpriteAffineAnim002
};
