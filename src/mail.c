#include "global.h"
#include "mail.h"
#include "data.h"
#include "easy_chat.h"
#include "constants/items.h"
#include "constants/species.h"
#include "field_screen_effect.h"
#include "graphics.h"
#include "menu.h"
#include "menu_helpers.h"
#include "international_string_util.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "overworld.h"
#include "script.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "scanline_effect.h"
#include "ewram.h"

extern u8 (*gMenuCallback)(void);

struct MailRead
{
    /* 0x00*/ u8 words[8][24];
    /* 0xC0*/ u8 playerName[9];
    /* 0xCC*/ MainCallback exitCallback;
    /* 0xD0*/ MainCallback callback;
    /* 0xD4*/ struct MailStruct *mail;
    /* 0xD8*/ u8 hasText;
    /* 0xD9*/ u8 varF9;
    /* 0xDA*/ u8 mailType;
    /* 0xDB*/ u8 varFB;
    /* 0xDC*/ u8 varFC;
    /* 0xDD*/ u8 unusedDD[2];
    /* 0xDF*/ u8 varFF;
    /* 0xE0*/ u8 var100;
    u8 padE1[3];
    /* 0xE4*/ u8 * (*unusedParserSingle)(u8 *dst, u16 word);
    /* 0xE8*/ u8 * (*unusedParserMultiple)(u8 *dst, u16* words, u16 arg2, u16 arg3);
    /* 0xEC*/ const struct MailLayout *layout;
};

extern const u16 sMailBgColors[][2];
extern const struct MailGraphics gMailGraphicsTable[];
extern const struct MailLayout sMailLayouts_Wide[];
extern const struct MailLayout sMailLayouts_Tall[];


// XXX: what is this?
#define sSharedMemPtr ((struct MailRead *)gSharedMem)

static u8 MailReadBuildGraphics(void);
static void CB2_InitMailRead(void);
static void BufferMailText(void);
static void PrintMailText(void);
static void VBlankCB_MailRead(void);
static void CB2_MailRead(void);
static void CB2_WaitForPaletteExitOnKeyPress(void);
static void CB2_ExitOnKeyPress(void);
static void CB2_ExitMailReadFreeVars(void);

extern u16 gSpecialVar_0x8004;
extern u16 gSpecialVar_0x8005;
extern u16 gSpecialVar_0x8006;


void HandleReadMail(struct MailStruct *arg0, MainCallback arg1, bool8 arg2)
{
    u16 buffer[2];
    u16 species;

    {
        sSharedMemPtr->varFF = GAME_LANGUAGE;
        sSharedMemPtr->var100 = 0;
        sSharedMemPtr->unusedParserSingle = EasyChat_GetWordText;
        sSharedMemPtr->unusedParserMultiple = ConvertEasyChatWordsToString;
        if (IS_ITEM_MAIL(arg0->itemId))
        {
            sSharedMemPtr->mailType = arg0->itemId - 0x79;
        }
        else
        {
            sSharedMemPtr->mailType = 0;
            arg2 = FALSE;
        }
    }

    switch (sSharedMemPtr->var100)
    {
    case 0:
    default:
        sSharedMemPtr->layout = &sMailLayouts_Wide[sSharedMemPtr->mailType];
        break;
    case 1:
        sSharedMemPtr->layout = &sMailLayouts_Tall[sSharedMemPtr->mailType];
        break;
    }

    species = MailSpeciesToSpecies(arg0->species, buffer);
    if (species >= 1 && species <= 411)
    {
        switch (sSharedMemPtr->mailType)
        {
        case 6:
            sSharedMemPtr->varFB = 1;
            break;
        case 9:
            sSharedMemPtr->varFB = 2;
            break;
        default:
            sSharedMemPtr->varFB = 0;
            break;
        }
    }
    else
    {
        sSharedMemPtr->varFB = 0;
    }

    sSharedMemPtr->mail = arg0;
    sSharedMemPtr->exitCallback = arg1;
    sSharedMemPtr->hasText = arg2;

    SetMainCallback2(CB2_InitMailRead);
}

#define RETURN_UP_STATE break
#define RETURN_SKIP_STATE return FALSE

static u8 MailReadBuildGraphics(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        ScanlineEffect_Stop();
        REG_DISPCNT = 0;
        RETURN_UP_STATE;

    case 1: CpuFill16(0, (void *)OAM, OAM_SIZE);
        RETURN_UP_STATE;

    case 2:
        ResetPaletteFade();
        RETURN_UP_STATE;

    case 3:
        ResetTasks();
        RETURN_UP_STATE;

    case 4:
        ResetSpriteData();
        RETURN_UP_STATE;

    case 5:
        FreeAllSpritePalettes();
        REG_BG0HOFS = 0;
        REG_BG0VOFS = 0;
        REG_BG1HOFS = 0;
        REG_BG1VOFS = 0;
        REG_BG2VOFS = 0;
        REG_BG2HOFS = 0;
        REG_BG3HOFS = 0;
        REG_BG3VOFS = 0;
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        RETURN_UP_STATE;

    case 6:
        Text_LoadWindowTemplate(11);
        RETURN_UP_STATE;

    case 7:
        MultistepInitMenuWindowBegin(11);
        RETURN_UP_STATE;

    case 8:
        if (MultistepInitMenuWindowContinue() == 0)
        {
            return FALSE;
        }
        RETURN_UP_STATE;

    case 9:
        Menu_EraseScreen();
        RETURN_UP_STATE;

    case 10: CpuFill16(1, (void *)(VRAM + 0x4800), 0x800);
        RETURN_UP_STATE;

    case 11:
        LoadPalette(gMailGraphicsTable[sSharedMemPtr->mailType].palette, 0, 16 * 2);
        RETURN_UP_STATE;

    case 12:
        LZ77UnCompVram(gMailGraphicsTable[sSharedMemPtr->mailType].tileMap, (void *)(VRAM + 0x4000));
        RETURN_UP_STATE;

    case 13:
        LZ77UnCompVram(gMailGraphicsTable[sSharedMemPtr->mailType].tiles, (void *)(VRAM));

        gPlttBufferUnfaded[241] = gMailGraphicsTable[sSharedMemPtr->mailType].color10;
        gPlttBufferUnfaded[248] = gMailGraphicsTable[sSharedMemPtr->mailType].color12;
        gPlttBufferUnfaded[10] = sMailBgColors[gSaveBlock2.playerGender][0];
        gPlttBufferUnfaded[11] = sMailBgColors[gSaveBlock2.playerGender][1];
        RETURN_UP_STATE;

    case 14:
        if (sSharedMemPtr->hasText != 0)
        {
            BufferMailText();
        }
        RETURN_UP_STATE;

    case 15:
        if (sSharedMemPtr->hasText != 0)
        {
            PrintMailText();
        }

        SetVBlankCallback(VBlankCB_MailRead);
        gPaletteFade.bufferTransferDisabled = 1;
        RETURN_UP_STATE;

    case 16:
    {
        u16 local1;

        local1 = GetIconSpeciesNoPersonality(sSharedMemPtr->mail->species);

        switch (sSharedMemPtr->varFB)
        {
        case 1:
            LoadMonIconPalette(local1);
            sSharedMemPtr->varFC = CreateMonIconNoPersonality(local1, SpriteCallbackDummy, 96, 128, 0);
            break;

        case 2:
            LoadMonIconPalette(local1);
            sSharedMemPtr->varFC = CreateMonIconNoPersonality(local1, SpriteCallbackDummy, 40, 128, 0);
            break;
        }
        RETURN_UP_STATE;
    }

    case 17:
        if (Overworld_IsRecvQueueAtMax() != TRUE)
        {
            RETURN_UP_STATE;
        }
        RETURN_SKIP_STATE;

    case 18:
        REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x512;
        REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(8)  | BGCNT_16COLOR | BGCNT_TXT256x256;
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(9)  | BGCNT_16COLOR | BGCNT_TXT256x256;
        REG_BLDCNT = 0;
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        gPaletteFade.bufferTransferDisabled = 0;
        sSharedMemPtr->callback = CB2_WaitForPaletteExitOnKeyPress;
        return TRUE;

    default:
        return FALSE;
    }

    gMain.state += 1;
    return FALSE;
}

static void CB2_InitMailRead(void)
{
    do
    {
        if (MailReadBuildGraphics() == 1)
        {
            SetMainCallback2(CB2_MailRead);
            return;
        }
    } while (MenuHelpers_IsLinkActive() != 1);
}

static void BufferMailText(void)
{
    u8 fromText[] = _("　より");
    u16 i;
    u8 r6;
    u8 *name;
    u8 *dst;

    r6 = 0;
    for (i = 0; i < sSharedMemPtr->layout->var0; i++)
    {
        ConvertEasyChatWordsToString(sSharedMemPtr->words[i], &sSharedMemPtr->mail->words[r6], sSharedMemPtr->layout->var4[i].unk_0_2, 1);
        r6 += sSharedMemPtr->layout->var4[i].unk_0_2;
    }
    name = sSharedMemPtr->playerName;
    dst = StringCopy(name, sSharedMemPtr->mail->playerName);
    if (*(u8 *)(name + 0x20) == 0)
    {
        StringCopy(dst, fromText);
        *(u8 *)(name + 0x19) = sSharedMemPtr->layout->var2 - StringLength(name);
    }
    else
    {
        *(u8 *)(name + 0x19) = sSharedMemPtr->layout->var2;
    }
}

static void PrintMailText(void)
{
    u16 pos;
    u8 x;
    u8 y = 0;

    for (pos = 0; pos < sSharedMemPtr->layout->var0; pos++)
    {
        if (sSharedMemPtr->words[pos][0] == 0xFF)
        {
            continue;
        }

        if (sSharedMemPtr->words[pos][0] == 0x00)
        {
            continue;
        }

        x = sSharedMemPtr->layout->var4[pos].unk_0_4;
        y += sSharedMemPtr->layout->var4[pos].unk_0_0;
        Menu_PrintText(sSharedMemPtr->words[pos], sSharedMemPtr->layout->var3_4 + x, sSharedMemPtr->layout->var3_0 + y);
        y += 2;
    }

    Menu_PrintText(sSharedMemPtr->playerName, sSharedMemPtr->varF9, sSharedMemPtr->layout->var1);
}

static void VBlankCB_MailRead(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_MailRead(void)
{
    if (sSharedMemPtr->varFB != 0)
    {
        AnimateSprites();
        BuildOamBuffer();
    }

    sSharedMemPtr->callback();
}

static void CB2_WaitForPaletteExitOnKeyPress(void)
{
    u8 local0;

    local0 = UpdatePaletteFade();
    if (local0 == 0)
    {
        sSharedMemPtr->callback = CB2_ExitOnKeyPress;
    }
}

static void CB2_ExitOnKeyPress(void)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        sSharedMemPtr->callback = CB2_ExitMailReadFreeVars;
    }
}

static void CB2_ExitMailReadFreeVars(void)
{
    if (!UpdatePaletteFade())
    {
        SetMainCallback2(sSharedMemPtr->exitCallback);
        switch (sSharedMemPtr->varFB)
        {
        case 2:
        case 1:
            FreeMonIconPalette(GetIconSpeciesNoPersonality(sSharedMemPtr->mail->species));
            DestroyPokemonIconSpriteInitialize(&gSprites[sSharedMemPtr->varFC]);
            break;
        }
        memset(sSharedMemPtr, 0, sizeof(struct MailRead));
        ResetPaletteFade();
    }
}

