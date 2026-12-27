#include "global.h"
#include "mail.h"
#include "constants/items.h"
#include "overworld.h"
#include "task.h"
#include "scanline_effect.h"
#include "palette.h"
#include "text.h"
#include "menu.h"
#include "menu_helpers.h"
#include "string_util.h"
#include "strings.h"
#include "pokemon_icon.h"
#include "easy_chat.h"
#include "graphics.h"
#include "constants/rgb.h"
#include "debug.h"
#include "data.h"
#include "constants/easy_chat.h"
#include "event_data.h"
#include "constants/species.h"
#include "field_screen_effect.h"
#include "script.h"
#include "sprite.h"
#include "start_menu.h"
#include "ewram.h"

// Bead and Dream mail feature an icon of the Pokémon holding it.
enum {
    ICON_TYPE_NONE,
    ICON_TYPE_BEAD,
    ICON_TYPE_DREAM,
};

struct MailLineLayout
{
    u8 extraYTiles:2;
    u8 numEasyChatWords:2;
    u8 xOffset:4;
};

struct MailLayout
{
    u8 numLines;
    u8 signatureYPos;
    u8 signatureBaseX;
    u8 wordsYPos:4;
    u8 wordsXPos:4;
    const struct MailLineLayout *lines;
};

struct MailGraphics
{
    const u16 *palette;
    const u32 *tiles;
    const u32 *tileMap;
    u32 unused;
    u16 textColor;
    u16 textShadow;
};

struct MailRead
{
    /*0x0000*/ u8 message[8][24];
    /*0x00C0*/ u8 playerName[9];
    /*0x00CC*/ MainCallback exitCallback;
    /*0x00D0*/ MainCallback callback;
    /*0x00D4*/ struct Mail *mail;
    /*0x00D8*/ bool8 hasText;
    /*0x00D9*/ u8 signatureX;
    /*0x00DA*/ u8 mailType;
    /*0x00DB*/ u8 iconType;
    /*0x00DC*/ u8 monIconSpriteId;
    /*0x00DD*/ u8 padDD[1];
    /*0x00DE*/ u8 unusedDE;
    /*0x00DF*/ u8 language;
    /*0x00E0*/ bool8 international;
    /*0x00E1*/ u8 padE1[3];
    /*0x00E4*/ u8 * (*unusedParserSingle)(u8 *dest, u16 word);
    /*0x00E8*/ u8 * (*unusedParserMultiple)(u8 *dest, const u16 *src, u16 length1, u16 length2);
    /*0x00EC*/ const struct MailLayout *layout;
};

static bool8 MailReadBuildGraphics(void);
static void CB2_InitMailRead(void);
static void BufferMailText(void);
static void PrintMailText(void);
static void VBlankCB_MailRead(void);
static void CB2_MailRead(void);
static void CB2_WaitForPaletteExitOnKeyPress(void);
static void CB2_ExitOnKeyPress(void);
static void CB2_ExitMailReadFreeVars(void);

// Background is alternating bars of a dark/light color.
// Either blue or red depending on player's gender
static const u16 sBgColors[GENDER_COUNT][2] = {
    [MALE]   = { RGB(13, 22, 26), RGB(5, 13, 20) },
    [FEMALE] = { RGB(28, 15, 17), RGB(20, 6, 14) }
};

static const struct MailGraphics sMailGraphics[] = {
    [ITEM_TO_MAIL(ITEM_ORANGE_MAIL)] = {
        .palette = gMailPalette_Orange,
        .tiles = gMailTiles_Orange,
        .tileMap = gMailTilemap_Orange,
        .unused = 0x2C0,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_HARBOR_MAIL)] = {
        .palette = gMailPalette_Harbor,
        .tiles = gMailTiles_Harbor,
        .tileMap = gMailTilemap_Harbor,
        .unused = 0x2E0,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_GLITTER_MAIL)] = {
        .palette = gMailPalette_Glitter,
        .tiles = gMailTiles_Glitter,
        .tileMap = gMailTilemap_Glitter,
        .unused = 0x400,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_MECH_MAIL)] = {
        .palette = gMailPalette_Mech,
        .tiles = gMailTiles_Mech,
        .tileMap = gMailTilemap_Mech,
        .unused = 0x1E0,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_WOOD_MAIL)] = {
        .palette = gMailPalette_Wood,
        .tiles = gMailTiles_Wood,
        .tileMap = gMailTilemap_Wood,
        .unused = 0x2E0,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_WAVE_MAIL)] = {
        .palette = gMailPalette_Wave,
        .tiles = gMailTiles_Wave,
        .tileMap = gMailTilemap_Wave,
        .unused = 0x300,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_BEAD_MAIL)] = {
        .palette = gMailPalette_Bead,
        .tiles = gMailTiles_Bead,
        .tileMap = gMailTilemap_Bead,
        .unused = 0x140,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_SHADOW_MAIL)] = {
        .palette = gMailPalette_Shadow,
        .tiles = gMailTiles_Shadow,
        .tileMap = gMailTilemap_Shadow,
        .unused = 0x300,
        .textColor = RGB_WHITE,
        .textShadow = RGB(17, 17, 17),
    },
    [ITEM_TO_MAIL(ITEM_TROPIC_MAIL)] = {
        .palette = gMailPalette_Tropic,
        .tiles = gMailTiles_Tropic,
        .tileMap = gMailTilemap_Tropic,
        .unused = 0x220,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_DREAM_MAIL)] = {
        .palette = gMailPalette_Dream,
        .tiles = gMailTiles_Dream,
        .tileMap = gMailTilemap_Dream,
        .unused = 0x340,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_FAB_MAIL)] = {
        .palette = gMailPalette_Fab,
        .tiles = gMailTiles_Fab,
        .tileMap = gMailTilemap_Fab,
        .unused = 0x2a0,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    },
    [ITEM_TO_MAIL(ITEM_RETRO_MAIL)] = {
        .palette = gMailPalette_Retro,
        .tiles = gMailTiles_Retro,
        .tileMap = gMailTilemap_Retro,
        .unused = 0x520,
        .textColor = RGB(10, 10, 10),
        .textShadow = RGB(25, 25, 25),
    }
};

static const struct MailLineLayout sLineLayouts_Wide[] = {
    { .extraYTiles = 0, .numEasyChatWords = 3, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 3, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 3, .xOffset = 0 }
};

static const struct MailLayout sMailLayouts_Wide[] = {
    [ITEM_TO_MAIL(ITEM_ORANGE_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_HARBOR_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_GLITTER_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_MECH_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_WOOD_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_WAVE_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_BEAD_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_SHADOW_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_TROPIC_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_DREAM_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_FAB_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 16,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
    [ITEM_TO_MAIL(ITEM_RETRO_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Wide),
        .signatureYPos = 15,
        .signatureBaseX = 27,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Wide,
    },
};

static const struct MailLineLayout sLineLayouts_Tall[] = {
    { .extraYTiles = 0, .numEasyChatWords = 2, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 2, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 2, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 2, .xOffset = 0 },
    { .extraYTiles = 0, .numEasyChatWords = 1, .xOffset = 0 }
};

static const struct MailLayout sMailLayouts_Tall[] = {
    [ITEM_TO_MAIL(ITEM_ORANGE_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_HARBOR_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_GLITTER_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 16,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_MECH_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_WOOD_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_WAVE_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 16,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_BEAD_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 16,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_SHADOW_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_TROPIC_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_DREAM_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_FAB_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 16,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
    [ITEM_TO_MAIL(ITEM_RETRO_MAIL)] = {
        .numLines = ARRAY_COUNT(sLineLayouts_Tall),
        .signatureYPos = 15,
        .signatureBaseX = 15,
        .wordsYPos = 4,
        .wordsXPos = 3,
        .lines = sLineLayouts_Tall,
    },
};

// The mail reader uses the start of shared EWRAM for its state.
static struct MailRead *const sMailRead = (struct MailRead *)gSharedMem;

void ReadMail(struct Mail *mail, MainCallback exitCallback, bool8 hasText)
{
    u16 buffer[2];
    u16 species;

    {
        sMailRead->language = GAME_LANGUAGE;
        sMailRead->international = FALSE;
        sMailRead->unusedParserSingle = CopyEasyChatWord;
        sMailRead->unusedParserMultiple = ConvertEasyChatWordsToString;
        if (IS_ITEM_MAIL(mail->itemId))
        {
            sMailRead->mailType = ITEM_TO_MAIL(mail->itemId);
        }
        else
        {
            sMailRead->mailType = ITEM_TO_MAIL(FIRST_MAIL_INDEX);
            hasText = FALSE;
        }
    }
    switch (sMailRead->international)
    {
    case FALSE:
    default:
        sMailRead->layout = &sMailLayouts_Wide[sMailRead->mailType];
        break;
    case TRUE:
        sMailRead->layout = &sMailLayouts_Tall[sMailRead->mailType];
        break;
    }
    species = MailSpeciesToSpecies(mail->species, buffer);
    if (species > SPECIES_NONE && species < NUM_SPECIES)
    {
        switch (sMailRead->mailType)
        {
        case ITEM_TO_MAIL(ITEM_BEAD_MAIL):
            sMailRead->iconType = ICON_TYPE_BEAD;
            break;
        case ITEM_TO_MAIL(ITEM_DREAM_MAIL):
            sMailRead->iconType = ICON_TYPE_DREAM;
            break;
        default:
            sMailRead->iconType = ICON_TYPE_NONE;
            break;
        }
    }
    else
    {
        sMailRead->iconType = ICON_TYPE_NONE;
    }
    sMailRead->mail = mail;
    sMailRead->exitCallback = exitCallback;
    sMailRead->hasText = hasText;
    SetMainCallback2(CB2_InitMailRead);
}

#define RETURN_UP_STATE break
#define RETURN_SKIP_STATE return FALSE

static bool8 MailReadBuildGraphics(void)
{
    u16 icon;

    switch (gMain.state)
    {
        case 0:
            SetVBlankCallback(NULL);
            ScanlineEffect_Stop();
            REG_DISPCNT = DISPCNT_MODE_0;
            RETURN_UP_STATE;
        case 1:
            CpuFill16(0, (void *)OAM, OAM_SIZE);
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
            REG_BLDCNT = BLDCNT_EFFECT_NONE;
            REG_BLDALPHA = BLDALPHA_BLEND(0, 0);
            RETURN_UP_STATE;
        case 6:
            Text_LoadWindowTemplate(11);
            RETURN_UP_STATE;
        case 7:
            MultistepInitMenuWindowBegin(11);
            RETURN_UP_STATE;
        case 8:
            if (MultistepInitMenuWindowContinue() == 0)
                return FALSE;
            RETURN_UP_STATE;
        case 9:
            Menu_EraseScreen();
            RETURN_UP_STATE;
        case 10:
            CpuFill16(1, BG_SCREEN_ADDR(9), BG_SCREEN_SIZE);
            RETURN_UP_STATE;
        case 11:
            LoadPalette(sMailGraphics[sMailRead->mailType].palette, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
            RETURN_UP_STATE;
        case 12:
            LZ77UnCompVram(sMailGraphics[sMailRead->mailType].tileMap, BG_SCREEN_ADDR(8));
            RETURN_UP_STATE;
        case 13:
            LZ77UnCompVram(sMailGraphics[sMailRead->mailType].tiles, BG_CHAR_ADDR(0));

            gPlttBufferUnfaded[BG_PLTT_ID(15) + 1] = sMailGraphics[sMailRead->mailType].textColor;
            gPlttBufferUnfaded[BG_PLTT_ID(15) + 8] = sMailGraphics[sMailRead->mailType].textShadow;
            gPlttBufferUnfaded[BG_PLTT_ID(0) + 10] = sBgColors[gSaveBlock2.playerGender][0];
            gPlttBufferUnfaded[BG_PLTT_ID(0) + 11] = sBgColors[gSaveBlock2.playerGender][1];
            RETURN_UP_STATE;
        case 14:
            if (sMailRead->hasText)
                BufferMailText();
            RETURN_UP_STATE;
        case 15:
            if (sMailRead->hasText)
                PrintMailText();

            SetVBlankCallback(VBlankCB_MailRead);
            gPaletteFade.bufferTransferDisabled = TRUE;
            RETURN_UP_STATE;
        case 16:
            icon = GetIconSpeciesNoPersonality(sMailRead->mail->species);
            switch (sMailRead->iconType)
            {
            case ICON_TYPE_BEAD:
                LoadMonIconPalette(icon);
                sMailRead->monIconSpriteId = CreateMonIconNoPersonality(icon, SpriteCallbackDummy, 96, 128, 0);
                break;
            case ICON_TYPE_DREAM:
                LoadMonIconPalette(icon);
                sMailRead->monIconSpriteId = CreateMonIconNoPersonality(icon, SpriteCallbackDummy, 40, 128, 0);
                break;
            }
            RETURN_UP_STATE;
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
            REG_BLDCNT = BLDCNT_EFFECT_NONE;
            REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            gPaletteFade.bufferTransferDisabled = FALSE;
            sMailRead->callback = CB2_WaitForPaletteExitOnKeyPress;
            return TRUE;
        default:
            return FALSE;
    }
    gMain.state++;
    return FALSE;
}

static void CB2_InitMailRead(void)
{
    do
    {
        if (MailReadBuildGraphics() == TRUE)
        {
            SetMainCallback2(CB2_MailRead);
            break;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static void BufferMailText(void)
{
    u8 fromText[] = _("　より");
    u16 i;
    u8 numWords;
    u8 *name;
    u8 *ptr;

    // Convert the easy chat words to strings line by line and buffer them to message
    numWords = 0;
    for (i = 0; i < sMailRead->layout->numLines; i ++)
    {
        ConvertEasyChatWordsToString(sMailRead->message[i], &sMailRead->mail->words[numWords], sMailRead->layout->lines[i].numEasyChatWords, 1);
        numWords += sMailRead->layout->lines[i].numEasyChatWords;
    }

    // Buffer the signature
    name = sMailRead->playerName;
    ptr = StringCopy(name, sMailRead->mail->playerName);
    if (!sMailRead->international)
    {
        StringCopy(ptr, fromText);
        sMailRead->signatureX = sMailRead->layout->signatureBaseX - StringLength(name);
    }
    else
    {
        sMailRead->signatureX = sMailRead->layout->signatureBaseX;
    }
}

static void PrintMailText(void)
{
    u16 i;
    u8 x;
    u8 y = 0;

    for (i = 0; i < sMailRead->layout->numLines; i ++)
    {
        if (sMailRead->message[i][0] == EOS || sMailRead->message[i][0] == CHAR_SPACE)
            continue;

        x = sMailRead->layout->lines[i].xOffset;
        y += sMailRead->layout->lines[i].extraYTiles;
        Menu_PrintText(sMailRead->message[i], sMailRead->layout->wordsXPos + x, sMailRead->layout->wordsYPos + y);
        y += 2;
    }

    Menu_PrintText(sMailRead->playerName, sMailRead->signatureX, sMailRead->layout->signatureYPos);
}

static void VBlankCB_MailRead(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_MailRead(void)
{
    if (sMailRead->iconType != ICON_TYPE_NONE)
    {
        AnimateSprites();
        BuildOamBuffer();
    }
    sMailRead->callback();
}

static void CB2_WaitForPaletteExitOnKeyPress(void)
{
    if (!UpdatePaletteFade())
    {
        sMailRead->callback = CB2_ExitOnKeyPress;
    }
}

static void CB2_ExitOnKeyPress(void)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sMailRead->callback = CB2_ExitMailReadFreeVars;
    }
}

static void CB2_ExitMailReadFreeVars(void)
{
    if (!UpdatePaletteFade())
    {
        SetMainCallback2(sMailRead->exitCallback);
        switch (sMailRead->iconType)
        {
        case ICON_TYPE_DREAM:
        case ICON_TYPE_BEAD:
            FreeMonIconPalette(GetIconSpeciesNoPersonality(sMailRead->mail->species));
            FreeAndDestroyMonIconSprite(&gSprites[sMailRead->monIconSpriteId]);
            break;
        }
        memset(sMailRead, 0, sizeof(struct MailRead));
        ResetPaletteFade();
    }
}
