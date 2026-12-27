#include "global.h"
#include "hall_of_fame.h"
#include "task.h"
#include "palette.h"
#include "sprite.h"
#include "pokemon.h"
#include "text.h"
#include "graphics.h"
#include "main.h"
#include "sound.h"
#include "constants/songs.h"
#include "decompress.h"
#include "save.h"
#include "strings.h"
#include "credits.h"
#include "constants/species.h"
#include "constants/game_stat.h"
#include "string_util.h"
#include "m4a.h"
#include "scanline_effect.h"
#include "trig.h"
#include "random.h"
#include "overworld.h"
#include "menu.h"
#include "pc_screen_effect.h"
#include "fldeff_misc.h"
#include "data.h"
#include "ewram.h"
#include "constants/rgb.h"

#define HALL_OF_FAME_MAX_TEAMS 50
#define TAG_CONFETTI 1001
#define TAG_PC_SCREEN_EFFECT 1002

struct HallofFameMon
{
    u32 tid;
    u32 personality;
    u16 species:9;
    u16 lvl:7;
    u8 nickname[POKEMON_NAME_LENGTH];
};

struct HallofFameTeam
{
    struct HallofFameMon mon[PARTY_SIZE];
};

// Produce a link error if the Hall of Fame is larger than the space
// allotted for it in the flash.
__attribute__((section(".pseudo.hall_of_fame"))) const struct HallofFameTeam _hallOfFame[HALL_OF_FAME_MAX_TEAMS] = {0};

static EWRAM_DATA u32 sHofFadePalettes = 0;

static void ClearVramOamPltt_LoadHofPal(void);
static void LoadHofGfx(void);
static void InitHofBgs(void);
static bool8 CreateHofConfettiSprite(void);
static void Task_Hof_InitMonData(u8 taskId);
static void Task_Hof_InitTeamSaveData(u8 taskId);
static void Task_Hof_SetMonDisplayTask(u8 taskId);
static void Task_Hof_TrySaveData(u8 taskId);
static void Task_Hof_WaitToDisplayMon(u8 taskId);
static void Task_Hof_DisplayMon(u8 taskId);
static void Task_Hof_PrintMonInfoAfterAnimating(u8 taskId);
static void Task_Hof_TryDisplayAnotherMon(u8 taskId);
static void Task_Hof_PaletteFadeAndPrintWelcomeText(u8 taskId);
static void Task_Hof_DoConfetti(u8 taskId);
static void Task_Hof_WaitToDisplayPlayer(u8 taskId);
static void Task_Hof_DisplayPlayer(u8 taskId);
static void Task_Hof_WaitAndPrintPlayerInfo(u8 taskId);
static void Task_Hof_ExitOnKeyPressed(u8 taskId);
static void Task_Hof_HandlePaletteOnExit(u8 taskId);
static void Task_Hof_HandleExit(u8 taskId);
static void Task_HofPC_LoadSaveData(u8 taskId);
static void Task_HofPC_PrintDataIsCorrupted(u8 taskId);
static void Task_HofPC_DrawSpritesPrintText(u8 taskId);
static void Task_HofPC_PrintMonInfo(u8 taskId);
static void Task_HofPC_HandleInput(u8 taskId);
static void Task_HofPC_HandlePaletteOnExit(u8 taskId);
static void Task_HofPC_HandleExit(u8 taskId);
static void Task_HofPC_ExitOnButtonPress(u8 taskId);
static void SpriteCB_GetOnScreen(struct Sprite *sprite);
static void HallOfFame_PrintMonInfo(struct HallofFameMon *currMon, u8 x, u8 y);
static void HallOfFame_PrintWelcomeText(u8 x, u8 y);
static void HallOfFame_PrintPlayerInfo(u8 x, u8 y);
static void SpriteCB_HofConfetti(struct Sprite *sprite);
static void SpriteCB_HallOfFame_Dummy(struct Sprite *sprite);
static u32 HallOfFame_LoadPokemonPic(u16 species, s16 posX, s16 posY, u16 pokeID, u32 otId, u32 personality);
static u32 HallOfFame_LoadTrainerPic(u16 trainerPicId, s16 posX, s16 posY, u16 spriteSlot);

static const struct CompressedSpriteSheet sSpriteSheet_Confetti[] =
{
    {.data = gConfetti_Gfx, .size = 0x220, .tag = TAG_CONFETTI},
    {},
};

static const struct CompressedSpritePalette sSpritePalette_Confetti[] =
{
    {.data = gConfetti_Pal, .tag = TAG_CONFETTI},
    {},
};

static const s16 sHallOfFame_MonFullTeamPositions[PARTY_SIZE][4] =
{
    {120,   210,    120,    40},
    {326,   220,    56,     40},
    {-86,   220,    184,    40},
    {120,   -82,    120,    88},
    {-70,   -92,    200,    88},
    {310,   -92,    40,     88}
};

static const s16 sHallOfFame_MonHalfTeamPositions[PARTY_SIZE / 2][4] =
{
    {120,   234,    120,    64},
    {326,   244,    56,     64},
    {-86,   244,    184,    64}
};

static const struct PCScreenEffectStruct sPCScreenEffectTemplate = {
    .tileTag = TAG_PC_SCREEN_EFFECT,
    .paletteTag = TAG_PC_SCREEN_EFFECT
};

static const u8 sHallOfFame_SlotOrder[PARTY_SIZE] = {
    2, 1, 3,
    6, 4, 5,
};

static const struct OamData sOamData_HallOfFameSprite =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

void *const gHallOfFameGfxBufferPtrs[] =
{
    eHofGfxPtr + 0x0000,
    eHofGfxPtr + 0x2000,
    eHofGfxPtr + 0x4000,
    eHofGfxPtr + 0x6000,
    eHofGfxPtr + 0x8000,
    eHofGfxPtr + 0xC000,
    eHofGfxPtr + 0x10000
};

static const struct SpriteFrameImage sHallOfFameMon0SpriteImages[] =
{
    {eHofGfxPtr + 0x0000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x800, MON_PIC_SIZE},
    {eHofGfxPtr + 0x1000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x1800, MON_PIC_SIZE}
};

static const struct SpriteFrameImage sHallOfFameMon1SpriteImages[] =
{
    {eHofGfxPtr + 0x2000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x2800, MON_PIC_SIZE},
    {eHofGfxPtr + 0x3000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x3800, MON_PIC_SIZE}
};

static const struct SpriteFrameImage sHallOfFameMon2SpriteImages[] =
{
    {eHofGfxPtr + 0x4000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x4800, MON_PIC_SIZE},
    {eHofGfxPtr + 0x5000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x5800, MON_PIC_SIZE}
};

static const struct SpriteFrameImage sHallOfFameMon3SpriteImages[] =
{
    {eHofGfxPtr + 0x6000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x6800, MON_PIC_SIZE},
    {eHofGfxPtr + 0x7000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x7800, MON_PIC_SIZE}
};

static const struct SpriteFrameImage sHallOfFameMon4SpriteImages[] =
{
    {eHofGfxPtr + 0x8000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x8800, MON_PIC_SIZE},
    {eHofGfxPtr + 0x9000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x9800, MON_PIC_SIZE}
};

static const struct SpriteFrameImage sHallOfFameMon5SpriteImages[] =
{
    {eHofGfxPtr + 0xC000, MON_PIC_SIZE},
    {eHofGfxPtr + 0xC800, MON_PIC_SIZE},
    {eHofGfxPtr + 0xD000, MON_PIC_SIZE},
    {eHofGfxPtr + 0xD800, MON_PIC_SIZE}
};

static const struct SpriteFrameImage sHallOfFameTrainerSpriteImages[] =
{
    {eHofGfxPtr + 0x10000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x10800, MON_PIC_SIZE},
    {eHofGfxPtr + 0x11000, MON_PIC_SIZE},
    {eHofGfxPtr + 0x11800, MON_PIC_SIZE}
};

static const struct SpriteFrameImage *const sHallOfFameSpriteImageTables[7] =
{
    sHallOfFameMon0SpriteImages,
    sHallOfFameMon1SpriteImages,
    sHallOfFameMon2SpriteImages,
    sHallOfFameMon3SpriteImages,
    sHallOfFameMon4SpriteImages,
    sHallOfFameMon5SpriteImages,
    sHallOfFameTrainerSpriteImages
};

static const struct SpriteTemplate sSpriteTemplate_HallOfFameSprite =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_NONE,
    .oam = &sOamData_HallOfFameSprite,
    .anims = NULL,
    .images = sHallOfFameMon0SpriteImages,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_HallOfFame_Dummy
};

static const struct OamData sOamData_Confetti =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_PinkConfettiA[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_RedConfettiA[] =
{
    ANIMCMD_FRAME(1, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_BlueConfettiA[] =
{
    ANIMCMD_FRAME(2, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_RedConfettiB[] =
{
    ANIMCMD_FRAME(3, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_BlueConfettiB[] =
{
    ANIMCMD_FRAME(4, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_YellowConfettiA[] =
{
    ANIMCMD_FRAME(5, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_WhiteConfettiA[] =
{
    ANIMCMD_FRAME(6, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_GreenConfettiA[] =
{
    ANIMCMD_FRAME(7, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PinkConfettiB[] =
{
    ANIMCMD_FRAME(8, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_BlueConfettiC[] =
{
    ANIMCMD_FRAME(9, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_YellowConfettiB[] =
{
    ANIMCMD_FRAME(10, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_WhiteConfettiB[] =
{
    ANIMCMD_FRAME(11, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_GreenConfettiB[] =
{
    ANIMCMD_FRAME(12, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PinkConfettiC[] =
{
    ANIMCMD_FRAME(13, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_RedConfettiC[] =
{
    ANIMCMD_FRAME(14, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_YellowConfettiC[] =
{
    ANIMCMD_FRAME(15, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_WhiteConfettiC[] =
{
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Confetti[] =
{
    sAnim_PinkConfettiA,
    sAnim_RedConfettiA,
    sAnim_BlueConfettiA,
    sAnim_RedConfettiB,
    sAnim_BlueConfettiB,
    sAnim_YellowConfettiA,
    sAnim_WhiteConfettiA,
    sAnim_GreenConfettiA,
    sAnim_PinkConfettiB,
    sAnim_BlueConfettiC,
    sAnim_YellowConfettiB,
    sAnim_WhiteConfettiB,
    sAnim_GreenConfettiB,
    sAnim_PinkConfettiC,
    sAnim_RedConfettiC,
    sAnim_YellowConfettiC,
    sAnim_WhiteConfettiC
};

static const struct SpriteTemplate sSpriteTemplate_HofConfetti =
{
    .tileTag = TAG_CONFETTI,
    .paletteTag = TAG_CONFETTI,
    .oam = &sOamData_Confetti,
    .anims = sAnims_Confetti,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_HofConfetti
};

// code

static void VBlankCB_HallOfFame(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_HallOfFame(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static bool8 InitHallOfFameScreen(void)
{
    switch (gMain.state)
    {
    case 0:
    default:
        SetVBlankCallback(NULL);
        ClearVramOamPltt_LoadHofPal();
        gMain.state = 1;
        break;
    case 1:
        LoadHofGfx();
        gMain.state++;
        break;
    case 2:
        {
            u16 saved_IME;

            BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
            SetVBlankCallback(VBlankCB_HallOfFame);
            saved_IME = REG_IME;
            REG_IME = 0;
            REG_IE |= INTR_FLAG_VBLANK;
            REG_IME = saved_IME;
            REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
            gMain.state++;
        }
        break;
    case 3:
        REG_BLDCNT = BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
        REG_BLDALPHA = BLDALPHA_BLEND(16, 7);
        REG_BLDY = 0;
        InitHofBgs();
        gMain.state++;
        break;
    case 4:
        UpdatePaletteFade();
        if (!gPaletteFade.active)
        {
            SetMainCallback2(CB2_HallOfFame);
            PlayBGM(MUS_HALL_OF_FAME);
            return FALSE;
        }
        break;
    }
    return TRUE;
}

#define tDontSaveData       data[0]
#define tDisplayedMonId     data[1]
#define tMonNumber          data[2]
#define tFrameCount         data[3]
#define tPlayerSpriteID     data[4]
#define tMonSpriteId(i)     data[i + 5]

void CB2_DoHallOfFameScreen(void)
{
    if (!InitHallOfFameScreen())
    {
        u8 taskId = CreateTask(Task_Hof_InitMonData, 0);
        gTasks[taskId].tDontSaveData = FALSE;
    }
}

void CB2_DoHallOfFameScreenDontSaveData(void)
{
    if (!InitHallOfFameScreen())
    {
        u8 taskId = CreateTask(Task_Hof_InitMonData, 0);
        gTasks[taskId].tDontSaveData = TRUE;
    }
}

static void Task_Hof_InitMonData(u8 taskId)
{
    u16 i, j;
    struct HallofFameTeam *fameMons = sHofMonPtr;

    gTasks[taskId].tMonNumber = 0; // valid pokes

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u8 nickname[12];
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            fameMons->mon[i].species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
            fameMons->mon[i].tid = GetMonData(&gPlayerParty[i], MON_DATA_OT_ID);
            fameMons->mon[i].personality = GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY);
            fameMons->mon[i].lvl = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
            GetMonData(&gPlayerParty[i], MON_DATA_NICKNAME, nickname);
            for (j = 0; j < POKEMON_NAME_LENGTH; j++)
                fameMons->mon[i].nickname[j] = nickname[j];
            gTasks[taskId].tMonNumber++;
        }
        else
        {
            fameMons->mon[i].species = SPECIES_NONE;
            fameMons->mon[i].tid = 0;
            fameMons->mon[i].personality = 0;
            fameMons->mon[i].lvl = 0;
            fameMons->mon[i].nickname[0] = EOS;
        }
    }

    sHofFadePalettes = 0;
    gTasks[taskId].tDisplayedMonId = 0;
    gTasks[taskId].tPlayerSpriteID = SPRITE_NONE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        gTasks[taskId].tMonSpriteId(i) = SPRITE_NONE;
    }

    if (gTasks[taskId].tDontSaveData)
        gTasks[taskId].func = Task_Hof_SetMonDisplayTask;
    else
        gTasks[taskId].func = Task_Hof_InitTeamSaveData;
}

static void Task_Hof_InitTeamSaveData(u8 taskId)
{
    u16 i;
    struct HallofFameTeam *fameMons = sHofMonPtr;
    struct HallofFameTeam *lastSavedTeam = (struct HallofFameTeam *)(gDecompressionBuffer);

    if (!gHasHallOfFameRecords)
    {
        // Indexing gDecompressionBuffer directly changes the code generated by agbcc.
        for (i = 0; i < SECTOR_SIZE * NUM_HOF_SECTORS; i++)
            gSharedMem[DECOMPRESSION_BUFFER_OFFSET + i] = 0;
    }
    else
        // BUG: A failed read leaves all or part of the old buffer in use. Emerald clears it on failure.
        LoadGameSave(SAVE_HALL_OF_FAME);

    for (i = 0; i < HALL_OF_FAME_MAX_TEAMS; i++, lastSavedTeam++)
    {
        if (lastSavedTeam->mon[0].species == SPECIES_NONE)
            break;
    }
    if (i >= HALL_OF_FAME_MAX_TEAMS)
    {
        struct HallofFameTeam *afterTeam = (struct HallofFameTeam *)(gDecompressionBuffer);
        struct HallofFameTeam *beforeTeam = (struct HallofFameTeam *)(gDecompressionBuffer);
        afterTeam++;
        for (i = 0; i < HALL_OF_FAME_MAX_TEAMS - 1; i++, beforeTeam++, afterTeam++)
        {
            *beforeTeam = *afterTeam;
        }
        lastSavedTeam--;
    }
    *lastSavedTeam = *fameMons;

    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    Menu_PrintText(gText_HOFDexSaving, 4, 15);
    gTasks[taskId].func = Task_Hof_TrySaveData;
}

static void Task_Hof_TrySaveData(u8 taskId)
{
    gGameContinueCallback = CB2_DoHallOfFameScreenDontSaveData;
    TrySavingData(SAVE_HALL_OF_FAME);
    PlaySE(SE_SAVE);
    gTasks[taskId].func = Task_Hof_WaitToDisplayMon;
    gTasks[taskId].tFrameCount = 32;
}

static void Task_Hof_WaitToDisplayMon(u8 taskId)
{
    if (gTasks[taskId].tFrameCount)
        gTasks[taskId].tFrameCount--;
    else
        gTasks[taskId].func = Task_Hof_SetMonDisplayTask;
}

static void Task_Hof_SetMonDisplayTask(u8 taskId)
{
    Text_LoadWindowTemplate(45);
    InitMenuWindow(45);
    gTasks[taskId].func = Task_Hof_DisplayMon;
}

#define sReachedDestination data[0]
#define tDestinationX       data[1]
#define tDestinationY       data[2]

static void Task_Hof_DisplayMon(u8 taskId)
{
    u8 spriteId;
    s16 startX, startY, destX, destY;

    struct HallofFameTeam *fameMons = sHofMonPtr;
    u16 currMonId = gTasks[taskId].tDisplayedMonId;
    struct HallofFameMon *currMon = &fameMons->mon[currMonId];

    if (gTasks[taskId].tMonNumber > PARTY_SIZE / 2)
    {
        startX = sHallOfFame_MonFullTeamPositions[currMonId][0];
        startY = sHallOfFame_MonFullTeamPositions[currMonId][1];
        destX = sHallOfFame_MonFullTeamPositions[currMonId][2];
        destY = sHallOfFame_MonFullTeamPositions[currMonId][3];
    }
    else
    {
        startX = sHallOfFame_MonHalfTeamPositions[currMonId][0];
        startY = sHallOfFame_MonHalfTeamPositions[currMonId][1];
        destX = sHallOfFame_MonHalfTeamPositions[currMonId][2];
        destY = sHallOfFame_MonHalfTeamPositions[currMonId][3];
    }

    spriteId = HallOfFame_LoadPokemonPic(currMon->species, startX, startY, currMonId, currMon->tid, currMon->personality);
    gSprites[spriteId].tDestinationX = destX;
    gSprites[spriteId].tDestinationY = destY;
    gSprites[spriteId].sReachedDestination = FALSE;
    gSprites[spriteId].callback = SpriteCB_GetOnScreen;
    gTasks[taskId].tMonSpriteId(currMonId) = spriteId;
    Menu_EraseWindowRect(0, 14, 29, 19);
    gTasks[taskId].func = Task_Hof_PrintMonInfoAfterAnimating;
}

static void Task_Hof_PrintMonInfoAfterAnimating(u8 taskId)
{
    struct HallofFameTeam *fameMons = sHofMonPtr;
    u16 currMonId = gTasks[taskId].tDisplayedMonId;
    struct HallofFameMon *currMon = &fameMons->mon[currMonId];

    if (gSprites[gTasks[taskId].tMonSpriteId(currMonId)].sReachedDestination)
    {
        if (currMon->species != SPECIES_EGG)
            PlayCry_Normal(currMon->species, 0);
        HallOfFame_PrintMonInfo(currMon, 0, 14);
        gTasks[taskId].tFrameCount = 120;
        gTasks[taskId].func = Task_Hof_TryDisplayAnotherMon;
    }
}

static void Task_Hof_TryDisplayAnotherMon(u8 taskId)
{
    struct HallofFameTeam *fameMons = sHofMonPtr;
    u16 currPokeID = gTasks[taskId].tDisplayedMonId;
    struct HallofFameMon *currMon = &fameMons->mon[currPokeID];

    if (gTasks[taskId].tFrameCount != 0)
    {
        gTasks[taskId].tFrameCount--;
    }
    else
    {
        sHofFadePalettes |= (0x10000 << gSprites[gTasks[taskId].tMonSpriteId(currPokeID)].oam.paletteNum);
        if (gTasks[taskId].tDisplayedMonId < PARTY_SIZE - 1 && currMon[1].species != SPECIES_NONE) // there is another Pokémon to display
        {
            gTasks[taskId].tDisplayedMonId++;
            BeginNormalPaletteFade(sHofFadePalettes, 0, 12, 12, RGB(31, 26, 28));
            gSprites[gTasks[taskId].tMonSpriteId(currPokeID)].oam.priority = 1;
            gTasks[taskId].func = Task_Hof_DisplayMon;
        }
        else
        {
            gTasks[taskId].func = Task_Hof_PaletteFadeAndPrintWelcomeText;
        }
    }
}

static void Task_Hof_PaletteFadeAndPrintWelcomeText(u8 taskId)
{
    u16 i;

    BeginNormalPaletteFade(PALETTES_OBJECTS, 0, 0, 0, RGB_BLACK);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (gTasks[taskId].tMonSpriteId(i) != SPRITE_NONE)
            gSprites[gTasks[taskId].tMonSpriteId(i)].oam.priority = 0;
    }
    Menu_EraseWindowRect(0, 14, 29, 19);
    HallOfFame_PrintWelcomeText(0, 15);
    PlaySE(SE_APPLAUSE);
    gTasks[taskId].tFrameCount = 400;
    gTasks[taskId].func = Task_Hof_DoConfetti;
}

static void Task_Hof_DoConfetti(u8 taskId)
{
    if (gTasks[taskId].tFrameCount != 0)
    {
        gTasks[taskId].tFrameCount--;

        // Create new confetti every 4th frame for the first 290 frames
        // For the last 110 frames wait for the existing confetti to fall offscreen
        if ((gTasks[taskId].tFrameCount & 3) == 0 && gTasks[taskId].tFrameCount > 110)
            CreateHofConfettiSprite();
    }
    else
    {
        u16 i;
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (gTasks[taskId].tMonSpriteId(i) != SPRITE_NONE)
                gSprites[gTasks[taskId].tMonSpriteId(i)].oam.priority = 1;
        }
        BeginNormalPaletteFade(sHofFadePalettes, 0, 12, 12, RGB(31, 26, 28));
        Menu_EraseWindowRect(0, 14, 29, 19);
        gTasks[taskId].tFrameCount = 7;
        gTasks[taskId].func = Task_Hof_WaitToDisplayPlayer;
    }
}

static void Task_Hof_WaitToDisplayPlayer(u8 taskId)
{
    if (gTasks[taskId].tFrameCount >= 16)
    {
        gTasks[taskId].func = Task_Hof_DisplayPlayer;
    }
    else
    {
        gTasks[taskId].tFrameCount++;
        REG_BLDALPHA = gTasks[taskId].tFrameCount * 256;
    }
}

static void Task_Hof_DisplayPlayer(u8 taskId)
{
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
    Text_LoadWindowTemplate(46);
    InitMenuWindow(46);

    gTasks[taskId].tPlayerSpriteID = HallOfFame_LoadTrainerPic(gSaveBlock2.playerGender, 120, 72, PARTY_SIZE);
    gTasks[taskId].tFrameCount = 120;
    gTasks[taskId].func = Task_Hof_WaitAndPrintPlayerInfo;
}

static void Task_Hof_WaitAndPrintPlayerInfo(u8 taskId)
{
    if (gTasks[taskId].tFrameCount != 0)
    {
        gTasks[taskId].tFrameCount--;
    }
    else if (gSprites[gTasks[taskId].tPlayerSpriteID].x != 160)
    {
        gSprites[gTasks[taskId].tPlayerSpriteID].x++;
    }
    else
    {
        Menu_DrawStdWindowFrame(1, 2, 15, 9);
        HallOfFame_PrintPlayerInfo(1, 2);
        Menu_DrawStdWindowFrame(2, 14, 27, 19);
        Menu_PrintText(gText_LeagueChamp, 4, 15);
        gTasks[taskId].func = Task_Hof_ExitOnKeyPressed;
    }
}

static void Task_Hof_ExitOnKeyPressed(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        FadeOutBGM(4);
        gTasks[taskId].func = Task_Hof_HandlePaletteOnExit;
    }
}

static void Task_Hof_HandlePaletteOnExit(u8 taskId)
{
    CpuCopy16(gPlttBufferFaded, gPlttBufferUnfaded, PLTT_SIZE);
    BeginNormalPaletteFade(PALETTES_ALL, 8, 0, 0x10, RGB_BLACK);
    gTasks[taskId].func = Task_Hof_HandleExit;
}

static void Task_Hof_HandleExit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2(CB2_StartCreditsSequence);
    }
}

#undef tDontSaveData
#undef tDisplayedMonId
#undef tMonNumber
#undef tFrameCount
#undef tPlayerSpriteID
#undef tMonSpriteId

#define tCurrTeamNo     data[0]
#define tCurrPageNo     data[1]
#define tCurrMonId      data[2]
#define tMonNo          data[4]
#define tMonSpriteId(i) data[i + 5]

void CB2_DoHallOfFamePC(void)
{
    switch (gMain.state)
    {
    case 0:
    default:
        SetVBlankCallback(NULL);
        ClearVramOamPltt_LoadHofPal();
        gMain.state = 1;
        break;
    case 1:
        LoadHofGfx();
        gMain.state++;
        break;
    case 2:
        {
            u16 savedIme;

            SetVBlankCallback(VBlankCB_HallOfFame);
            savedIme = REG_IME;
            REG_IME = 0;
            REG_IE |= INTR_FLAG_VBLANK;
            REG_IME = savedIme;
            REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
            gMain.state++;
        }
        break;
    case 3:
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        REG_BLDY = 0;
        InitHofBgs();

        eHOFPCScreenEffect = sPCScreenEffectTemplate;

        ComputerScreenOpenEffect(&eHOFPCScreenEffect);
        gMain.state++;
        break;
    case 4:
        AnimateSprites();
        BuildOamBuffer();
        UpdatePaletteFade();
        if (UpdateComputerScreenOpenEffect())
            gMain.state++;
        break;
    case 5:
        REG_BLDCNT = BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
        REG_BLDALPHA = BLDALPHA_BLEND(16, 7);
        REG_BLDY = 0;
        CreateTask(Task_HofPC_LoadSaveData, 0);
        SetMainCallback2(CB2_HallOfFame);
        break;
    }
}

static void Task_HofPC_LoadSaveData(u8 taskId)
{
    if (LoadGameSave(SAVE_HALL_OF_FAME) != SAVE_STATUS_OK)
        gTasks[taskId].func = Task_HofPC_PrintDataIsCorrupted;
    else
    {
        u16 *vram1, *vram2;

        u16 i;
        struct HallofFameTeam *savedTeams = (struct HallofFameTeam *)(gDecompressionBuffer);
        for (i = 0; i < HALL_OF_FAME_MAX_TEAMS; i++, savedTeams++)
        {
            if (savedTeams->mon[0].species == SPECIES_NONE)
                break;
        }

        if (i < HALL_OF_FAME_MAX_TEAMS)
            gTasks[taskId].tCurrTeamNo = i - 1;
        else
            gTasks[taskId].tCurrTeamNo = HALL_OF_FAME_MAX_TEAMS - 1;

        gTasks[taskId].tCurrPageNo = GetGameStat(GAME_STAT_ENTERED_HOF);

        for (i = 0, vram1 = (u16 *)(BG_SCREEN_ADDR(7) + 0x22), vram2 = (u16 *)(BG_SCREEN_ADDR(7) + 0x62); i <= 12; i++)
        {
            *(vram1 + i) = i + 3;
            *(vram2 + i) = i + 16;
        }
        Text_LoadWindowTemplate(45);
        InitMenuWindow(45);
        gTasks[taskId].func = Task_HofPC_DrawSpritesPrintText;
    }
}

static void Task_HofPC_DrawSpritesPrintText(u8 taskId)
{
    struct HallofFameTeam *savedTeams = (struct HallofFameTeam *)(gDecompressionBuffer);
    struct HallofFameMon *currMon;
    u16 i;
    u8 pageNumberText[8];

    for (i = 0; i < gTasks[taskId].tCurrTeamNo; i++)
        savedTeams++;

    currMon = &savedTeams->mon[0];
    sHofFadePalettes = 0;
    gTasks[taskId].tCurrMonId = 0;
    gTasks[taskId].tMonNo = 0;

    for (i = 0; i < PARTY_SIZE; i++, currMon++)
    {
        if (currMon->species != SPECIES_NONE)
            gTasks[taskId].tMonNo++;
    }

    currMon = &savedTeams->mon[0];

    for (i = 0; i < PARTY_SIZE; i++, currMon++)
    {
        if (currMon->species != SPECIES_NONE)
        {
            u16 spriteId;
            s16 posX, posY;

            if (gTasks[taskId].tMonNo > PARTY_SIZE / 2)
            {
                posX = sHallOfFame_MonFullTeamPositions[i][2];
                posY = sHallOfFame_MonFullTeamPositions[i][3];
            }
            else
            {
                posX = sHallOfFame_MonHalfTeamPositions[i][2];
                posY = sHallOfFame_MonHalfTeamPositions[i][3];
            }
            spriteId = HallOfFame_LoadPokemonPic(currMon->species, posX, posY, i, currMon->tid, currMon->personality);
            gSprites[spriteId].oam.priority = 1;
            gTasks[taskId].tMonSpriteId(i) = spriteId;
        }
        else
        {
            gTasks[taskId].tMonSpriteId(i) = SPRITE_NONE;
        }
    }

    BlendPalettes(PALETTES_OBJECTS, 12, RGB(31, 26, 28));

    Menu_PrintText(gText_HOFNumber, 1, 0);
    pageNumberText[0] = gTasks[taskId].tCurrPageNo / 100 + CHAR_0;
    pageNumberText[1] = gTasks[taskId].tCurrPageNo % 100 / 10 + CHAR_0;
    pageNumberText[2] = gTasks[taskId].tCurrPageNo % 10 + CHAR_0;
    if (pageNumberText[0] == CHAR_0)
        pageNumberText[0] = CHAR_SPACE;
    if (pageNumberText[0] == CHAR_SPACE && pageNumberText[1] == CHAR_0)
        pageNumberText[1] = CHAR_SPACE;
    pageNumberText[3] = EOS;
    Menu_PrintText(pageNumberText, 3, 0);

    gTasks[taskId].func = Task_HofPC_PrintMonInfo;
}

static void Task_HofPC_PrintMonInfo(u8 taskId)
{
    struct HallofFameTeam *savedTeams = (struct HallofFameTeam *)(gDecompressionBuffer);
    struct HallofFameMon *currMon;
    u16 i;
    u16 currMonID;

    for (i = 0; i < gTasks[taskId].tCurrTeamNo; i++)
        savedTeams++;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        u16 spriteId = gTasks[taskId].tMonSpriteId(i);
        if (spriteId != SPRITE_NONE)
            gSprites[spriteId].oam.priority = 1;
    }

    currMonID = gTasks[taskId].tMonSpriteId(gTasks[taskId].tCurrMonId);
    gSprites[currMonID].oam.priority = 0;
    sHofFadePalettes = (0x10000 << gSprites[currMonID].oam.paletteNum) ^ PALETTES_OBJECTS;
    BlendPalettesUnfaded(sHofFadePalettes, 12, RGB(31, 26, 28));

    currMon = &savedTeams->mon[gTasks[taskId].tCurrMonId];
    Menu_EraseWindowRect(0, 14, 29, 19);
    if (currMon->species != SPECIES_EGG)
    {
        StopCryAndClearCrySongs();
        PlayCry_Normal(currMon->species, 0);
    }
    HallOfFame_PrintMonInfo(currMon, 0, 14);

    gTasks[taskId].func = Task_HofPC_HandleInput;
}

static void Task_HofPC_HandleInput(u8 taskId)
{
    u16 i;

    if (JOY_NEW(A_BUTTON))
    {
        if (gTasks[taskId].tCurrTeamNo != 0) // prepare another team to view
        {
            gTasks[taskId].tCurrTeamNo--;
            for (i = 0; i < PARTY_SIZE; i++)
            {
                u8 spriteId = gTasks[taskId].tMonSpriteId(i);
                if (spriteId != SPRITE_NONE)
                {
                    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(gSprites[spriteId].oam.paletteNum));
                    DestroySprite(&gSprites[spriteId]);
                }
            }
            if (gTasks[taskId].tCurrPageNo != 0)
                gTasks[taskId].tCurrPageNo--;
            gTasks[taskId].func = Task_HofPC_DrawSpritesPrintText;
        }
        else // no more teams to view, turn off hall of fame PC
        {
            if (IsCryPlayingOrClearCrySongs())
            {
                StopCryAndClearCrySongs();
                m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x100);
            }
            gTasks[taskId].func = Task_HofPC_HandlePaletteOnExit;
        }
    }
    else if (JOY_NEW(B_BUTTON)) // turn off hall of fame PC
    {
        if (IsCryPlayingOrClearCrySongs())
        {
            StopCryAndClearCrySongs();
            m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x100);
        }
        gTasks[taskId].func = Task_HofPC_HandlePaletteOnExit;
    }
    else if (JOY_NEW(DPAD_UP) && gTasks[taskId].tCurrMonId != 0) // change mon -1
    {
        gTasks[taskId].tCurrMonId--;
        gTasks[taskId].func = Task_HofPC_PrintMonInfo;
    }
    else if (JOY_NEW(DPAD_DOWN) && gTasks[taskId].tCurrMonId < gTasks[taskId].tMonNo - 1) // change mon +1
    {
        gTasks[taskId].tCurrMonId++;
        gTasks[taskId].func = Task_HofPC_PrintMonInfo;
    }
}

static void Task_HofPC_HandlePaletteOnExit(u8 taskId)
{
    CpuCopy16(gPlttBufferFaded, gPlttBufferUnfaded, PLTT_SIZE);
    eHOFPCScreenEffect = sPCScreenEffectTemplate;
    ComputerScreenCloseEffect(&eHOFPCScreenEffect);
    gTasks[taskId].func = Task_HofPC_HandleExit;
}

static void Task_HofPC_HandleExit(u8 taskId)
{
    if (UpdateComputerScreenCloseEffect())
    {
        DestroyTask(taskId);
        ReturnFromHallOfFamePC();
    }
}

static void Task_HofPC_PrintDataIsCorrupted(u8 taskId)
{
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    MenuPrintMessage(gText_HOFCorrupted, 4, 15);
    gTasks[taskId].func = Task_HofPC_ExitOnButtonPress;
}

static void Task_HofPC_ExitOnButtonPress(u8 taskId)
{
    if (Menu_UpdateWindowText() && JOY_NEW(A_BUTTON))
        gTasks[taskId].func = Task_HofPC_HandlePaletteOnExit;
}

#undef tCurrTeamNo
#undef tCurrPageNo
#undef tCurrMonId
#undef tMonNo
#undef tMonSpriteId

static void HallOfFame_PrintWelcomeText(u8 x, u8 y)
{
    Menu_PrintText(gText_WelcomeToHOF, x + 7, y + 1);
}

__attribute__((naked))
static void HallOfFame_PrintMonInfo(struct HallofFameMon *currMon, u8 x, u8 y)
{
    asm("        .short 0xB5F0\n\
        .short 0x4657\n\
        .short 0x464E\n\
        .short 0x4645\n\
        .short 0xB4E0\n\
        .short 0xB08A\n\
        .short 0x4681\n\
        .short 0x0609\n\
        .short 0x0E09\n\
        .short 0x4688\n\
        .short 0x0612\n\
        .short 0x0E12\n\
        .short 0x4692\n\
        .short 0x8902\n\
        .short 0x485E\n\
        .short 0x4010\n\
        .short 0x21CE\n\
        .short 0x0049\n\
        .short 0x4288\n\
        .short 0xD03B\n\
        .short 0x05D0\n\
        .short 0x0DC0\n\
        bl SpeciesToPokedexNum\n\
        .short 0x0400\n\
        .short 0x0C07\n\
        .short 0x4859\n\
        .short 0x4287\n\
        .short 0xD032\n\
        .short 0x4859\n\
        .short 0x4641\n\
        .short 0x3105\n\
        .short 0x0609\n\
        .short 0x0E09\n\
        .short 0x4655\n\
        .short 0x3501\n\
        .short 0x062D\n\
        .short 0x0E2D\n\
        .short 0x1C2A\n\
        bl Menu_PrintText\n\
        .short 0x466C\n\
        .short 0x1C38\n\
        .short 0x2164\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7020\n\
        .short 0x466E\n\
        .short 0x1C38\n\
        .short 0x2164\n\
        bl __umodsi3\n\
        .short 0x1C04\n\
        .short 0x0424\n\
        .short 0x0C24\n\
        .short 0x1C20\n\
        .short 0x210A\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7070\n\
        .short 0x466E\n\
        .short 0x1C20\n\
        .short 0x210A\n\
        bl __umodsi3\n\
        .short 0x30A1\n\
        .short 0x70B0\n\
        .short 0x4669\n\
        .short 0x20FF\n\
        .short 0x70C8\n\
        .short 0x4641\n\
        .short 0x3108\n\
        .short 0x0609\n\
        .short 0x0E09\n\
        .short 0x4668\n\
        .short 0x1C2A\n\
        bl Menu_PrintText\n\
        .short 0x2400\n\
        .short 0x464A\n\
        .short 0x320A\n\
        .short 0x4649\n\
        .short 0x7A88\n\
        .short 0x4653\n\
        .short 0x3301\n\
        .short 0x9304\n\
        .short 0x4643\n\
        .short 0x330C\n\
        .short 0x28FF\n\
        .short 0xD00D\n\
        .short 0x4668\n\
        .short 0x1901\n\
        .short 0x1910\n\
        .short 0x7800\n\
        .short 0x7008\n\
        .short 0x1C60\n\
        .short 0x0400\n\
        .short 0x0C04\n\
        .short 0x1910\n\
        .short 0x7800\n\
        .short 0x28FF\n\
        .short 0xD001\n\
        .short 0x2C04\n\
        .short 0xD9F1\n\
        .short 0x466A\n\
        .short 0x1911\n\
        .short 0x20FF\n\
        .short 0x7008\n\
        .short 0x0619\n\
        .short 0x0E09\n\
        .short 0x9B04\n\
        .short 0x061A\n\
        .short 0x0E12\n\
        .short 0x4668\n\
        bl Menu_PrintText\n\
        .short 0x4648\n\
        .short 0x8902\n\
        .short 0x4829\n\
        .short 0x4010\n\
        .short 0x21CE\n\
        .short 0x0049\n\
        .short 0x4288\n\
        .short 0xD100\n\
        .short 0xE108\n\
        .short 0x4669\n\
        .short 0x20BA\n\
        .short 0x7008\n\
        .short 0x2400\n\
        .short 0x4B27\n\
        .short 0x05D1\n\
        .short 0x0DC9\n\
        .short 0x0048\n\
        .short 0x1840\n\
        .short 0x0040\n\
        .short 0x18C0\n\
        .short 0x7800\n\
        .short 0x1C17\n\
        .short 0x4641\n\
        .short 0x3108\n\
        .short 0x9106\n\
        .short 0x4642\n\
        .short 0x3211\n\
        .short 0x9208\n\
        .short 0x3902\n\
        .short 0x9105\n\
        .short 0x2203\n\
        .short 0x4492\n\
        .short 0x3107\n\
        .short 0x9107\n\
        .short 0x4642\n\
        .short 0x3213\n\
        .short 0x9209\n\
        .short 0x28FF\n\
        .short 0xD018\n\
        .short 0x1C1E\n\
        .short 0x05FD\n\
        .short 0x1C62\n\
        .short 0x4668\n\
        .short 0x1883\n\
        .short 0x0DE9\n\
        .short 0x0048\n\
        .short 0x1840\n\
        .short 0x0040\n\
        .short 0x1820\n\
        .short 0x1980\n\
        .short 0x7800\n\
        .short 0x7018\n\
        .short 0x0412\n\
        .short 0x0C14\n\
        .short 0x0048\n\
        .short 0x1840\n\
        .short 0x0040\n\
        .short 0x1820\n\
        .short 0x1980\n\
        .short 0x7800\n\
        .short 0x28FF\n\
        .short 0xD001\n\
        .short 0x2C09\n\
        .short 0xD9E8\n\
        .short 0x480A\n\
        .short 0x4038\n\
        .short 0x2820\n\
        .short 0xD027\n\
        .short 0x281D\n\
        .short 0xD025\n\
        .short 0x05F8\n\
        .short 0x0DC0\n\
        .short 0x464A\n\
        .short 0x6851\n\
        bl GetGenderFromSpeciesAndPersonality\n\
        .short 0x0600\n\
        .short 0x0E00\n\
        .short 0x28FE\n\
        .short 0xD016\n\
        .short 0x28FE\n\
        .short 0xDC0B\n\
        .short 0x2800\n\
        .short 0xD00D\n\
        .short 0x1C62\n\
        .short 0xE01A\n\
        .4byte 0x1FF\n\
        .4byte 0xFFFF\n\
        .4byte gText_Number\n\
        .4byte gSpeciesNames\n\
        .short 0x28FF\n\
        .short 0xD00B\n\
        .short 0x1C62\n\
        .short 0xE00E\n\
        .short 0x1C62\n\
        .short 0x466B\n\
        .short 0x1899\n\
        .short 0x20B5\n\
        .short 0xE008\n\
        .short 0x1C62\n\
        .short 0x4668\n\
        .short 0x1881\n\
        .short 0x20B6\n\
        .short 0xE003\n\
        .short 0x1C62\n\
        .short 0x466B\n\
        .short 0x1899\n\
        .short 0x2000\n\
        .short 0x7008\n\
        .short 0x0410\n\
        .short 0x0C04\n\
        .short 0x1C60\n\
        .short 0x466A\n\
        .short 0x1811\n\
        .short 0x20FF\n\
        .short 0x7008\n\
        .short 0x9B08\n\
        .short 0x0619\n\
        .short 0x0E09\n\
        .short 0x9804\n\
        .short 0x0602\n\
        .short 0x0E12\n\
        .short 0x4668\n\
        bl Menu_PrintText\n\
        .short 0x480E\n\
        .short 0x9A05\n\
        .short 0x0611\n\
        .short 0x0E09\n\
        .short 0x4653\n\
        .short 0x061A\n\
        .short 0x0E12\n\
        bl Menu_PrintText\n\
        .short 0x4649\n\
        .short 0x7A48\n\
        .short 0x0605\n\
        .short 0x0E68\n\
        .short 0x2164\n\
        bl __udivsi3\n\
        .short 0x0400\n\
        .short 0x0C01\n\
        .short 0x2900\n\
        .short 0xD00A\n\
        .short 0x466C\n\
        .short 0x0E68\n\
        .short 0x2164\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7020\n\
        .short 0xE004\n\
        .short 0x0000\n\
        .4byte gText_Level\n\
        .short 0x4668\n\
        .short 0x7001\n\
        .short 0x466D\n\
        .short 0x464A\n\
        .short 0x7A54\n\
        .short 0x0624\n\
        .short 0x0E60\n\
        .short 0x2164\n\
        bl __umodsi3\n\
        .short 0x0400\n\
        .short 0x0C00\n\
        .short 0x210A\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7068\n\
        .short 0x466D\n\
        .short 0x0E64\n\
        .short 0x1C20\n\
        .short 0x2164\n\
        bl __umodsi3\n\
        .short 0x0400\n\
        .short 0x0C00\n\
        .short 0x210A\n\
        bl __umodsi3\n\
        .short 0x30A1\n\
        .short 0x70A8\n\
        .short 0x4669\n\
        .short 0x20FF\n\
        .short 0x70C8\n\
        .short 0x9B06\n\
        .short 0x0619\n\
        .short 0x0E09\n\
        .short 0x4650\n\
        .short 0x0600\n\
        .short 0x0E00\n\
        .short 0x4680\n\
        .short 0x4668\n\
        .short 0x4642\n\
        bl Menu_PrintText\n\
        .short 0x4826\n\
        .short 0x9A07\n\
        .short 0x0611\n\
        .short 0x0E09\n\
        .short 0x4642\n\
        bl Menu_PrintText\n\
        .short 0x466E\n\
        .short 0x464B\n\
        .short 0x881D\n\
        .short 0x4922\n\
        .short 0x1C28\n\
        bl __umodsi3\n\
        .short 0x4C21\n\
        .short 0x1C21\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7030\n\
        .short 0x466E\n\
        .short 0x1C28\n\
        .short 0x1C21\n\
        bl __umodsi3\n\
        .short 0x24FA\n\
        .short 0x00A4\n\
        .short 0x1C21\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7070\n\
        .short 0x466E\n\
        .short 0x1C28\n\
        .short 0x1C21\n\
        bl __umodsi3\n\
        .short 0x2164\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x70B0\n\
        .short 0x466C\n\
        .short 0x1C28\n\
        .short 0x2164\n\
        bl __umodsi3\n\
        .short 0x210A\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x70E0\n\
        .short 0x466C\n\
        .short 0x1C28\n\
        .short 0x210A\n\
        bl __umodsi3\n\
        .short 0x30A1\n\
        .short 0x7120\n\
        .short 0x4669\n\
        .short 0x2001\n\
        .short 0x4240\n\
        .short 0x7148\n\
        .short 0x9809\n\
        .short 0x0601\n\
        .short 0x0E09\n\
        .short 0x4668\n\
        .short 0x4642\n\
        bl Menu_PrintText\n\
        .short 0xB00A\n\
        .short 0xBC38\n\
        .short 0x4698\n\
        .short 0x46A1\n\
        .short 0x46AA\n\
        .short 0xBCF0\n\
        .short 0xBC01\n\
        .short 0x4700\n\
        .4byte gText_IdNumberSlash\n\
        .4byte 0x186A0\n\
        .4byte 0x2710");
}

__attribute__((naked))
static void HallOfFame_PrintPlayerInfo(u8 x, u8 y)
{
    asm("        .short 0xB5F0\n\
        .short 0x4657\n\
        .short 0x464E\n\
        .short 0x4645\n\
        .short 0xB4E0\n\
        .short 0xB086\n\
        .short 0x1C03\n\
        .short 0x1C0A\n\
        .short 0x061B\n\
        .short 0x0612\n\
        .short 0x486E\n\
        .short 0x0E1D\n\
        .short 0x2180\n\
        .short 0x0449\n\
        .short 0x185B\n\
        .short 0x0E1B\n\
        .short 0x0E17\n\
        .short 0x1852\n\
        .short 0x0E12\n\
        .short 0x1C19\n\
        bl Menu_PrintText\n\
        .short 0x2200\n\
        .short 0x4B69\n\
        .short 0x4668\n\
        .short 0x1881\n\
        .short 0x18D0\n\
        .short 0x7800\n\
        .short 0x7008\n\
        .short 0x1C50\n\
        .short 0x0400\n\
        .short 0x0C02\n\
        .short 0x2A04\n\
        .short 0xD9F5\n\
        .short 0x4668\n\
        .short 0x1881\n\
        .short 0x20FF\n\
        .short 0x7008\n\
        .short 0x1C29\n\
        .short 0x3108\n\
        .short 0x9105\n\
        .short 0x0609\n\
        .short 0x0E09\n\
        .short 0x468A\n\
        .short 0x1C7A\n\
        .short 0x0612\n\
        .short 0x0E12\n\
        .short 0x4668\n\
        bl Menu_PrintText\n\
        .short 0x485B\n\
        .short 0x7A84\n\
        .short 0x7AC0\n\
        .short 0x0200\n\
        .short 0x4304\n\
        .short 0x485A\n\
        .short 0x3501\n\
        .short 0x46A8\n\
        .short 0x4641\n\
        .short 0x0609\n\
        .short 0x0E09\n\
        .short 0x4688\n\
        .short 0x1CFE\n\
        .short 0x0636\n\
        .short 0x0E36\n\
        .short 0x1C32\n\
        bl Menu_PrintText\n\
        .short 0x46E9\n\
        .short 0x4954\n\
        .short 0x1C20\n\
        bl __modsi3\n\
        .short 0x4D53\n\
        .short 0x1C29\n\
        bl __divsi3\n\
        .short 0x385F\n\
        .short 0x4649\n\
        .short 0x7008\n\
        .short 0x46E9\n\
        .short 0x1C20\n\
        .short 0x1C29\n\
        bl __umodsi3\n\
        .short 0x0400\n\
        .short 0x0C00\n\
        .short 0x25FA\n\
        .short 0x00AD\n\
        .short 0x1C29\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x4649\n\
        .short 0x7048\n\
        .short 0x46E9\n\
        .short 0x1C20\n\
        .short 0x1C29\n\
        bl __umodsi3\n\
        .short 0x0400\n\
        .short 0x0C00\n\
        .short 0x2164\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x4649\n\
        .short 0x7088\n\
        .short 0x466D\n\
        .short 0x1C20\n\
        .short 0x2164\n\
        bl __umodsi3\n\
        .short 0x0400\n\
        .short 0x0C00\n\
        .short 0x210A\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x70E8\n\
        .short 0x466D\n\
        .short 0x1C20\n\
        .short 0x210A\n\
        bl __umodsi3\n\
        .short 0x30A1\n\
        .short 0x7128\n\
        .short 0x4669\n\
        .short 0x2001\n\
        .short 0x4240\n\
        .short 0x7148\n\
        .short 0x4668\n\
        .short 0x4651\n\
        .short 0x1C32\n\
        bl Menu_PrintText\n\
        .short 0x4834\n\
        .short 0x1D7D\n\
        .short 0x062A\n\
        .short 0x0E12\n\
        .short 0x4641\n\
        bl Menu_PrintText\n\
        .short 0x466C\n\
        .short 0x492C\n\
        .short 0x89C8\n\
        .short 0x2164\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7020\n\
        .short 0x466C\n\
        .short 0x4928\n\
        .short 0x89C8\n\
        .short 0x2164\n\
        bl __umodsi3\n\
        .short 0x0400\n\
        .short 0x0C00\n\
        .short 0x210A\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7060\n\
        .short 0x466C\n\
        .short 0x4922\n\
        .short 0x89C8\n\
        .short 0x210A\n\
        bl __umodsi3\n\
        .short 0x30A1\n\
        .short 0x70A0\n\
        .short 0x4668\n\
        .short 0x7800\n\
        .short 0x9F05\n\
        .short 0x1C2E\n\
        .short 0x28A1\n\
        .short 0xD102\n\
        .short 0x4669\n\
        .short 0x2000\n\
        .short 0x7008\n\
        .short 0x4668\n\
        .short 0x7801\n\
        .short 0x2900\n\
        .short 0xD104\n\
        .short 0x7840\n\
        .short 0x28A1\n\
        .short 0xD101\n\
        .short 0x4668\n\
        .short 0x7201\n\
        .short 0x4669\n\
        .short 0x20F0\n\
        .short 0x70C8\n\
        .short 0x466C\n\
        .short 0x4D13\n\
        .short 0x7C28\n\
        .short 0x2164\n\
        bl __umodsi3\n\
        .short 0x0600\n\
        .short 0x0E00\n\
        .short 0x210A\n\
        bl __udivsi3\n\
        .short 0x30A1\n\
        .short 0x7120\n\
        .short 0x466C\n\
        .short 0x7C28\n\
        .short 0x210A\n\
        bl __umodsi3\n\
        .short 0x30A1\n\
        .short 0x7160\n\
        .short 0x4669\n\
        .short 0x20FF\n\
        .short 0x7188\n\
        .short 0x0639\n\
        .short 0x0E09\n\
        .short 0x0632\n\
        .short 0x0E12\n\
        .short 0x4668\n\
        bl Menu_PrintText\n\
        .short 0xB006\n\
        .short 0xBC38\n\
        .short 0x4698\n\
        .short 0x46A1\n\
        .short 0x46AA\n\
        .short 0xBCF0\n\
        .short 0xBC01\n\
        .short 0x4700\n\
        .short 0x0000\n\
        .4byte gText_Name\n\
        .4byte gSaveBlock2\n\
        .4byte gText_IDNumber\n\
        .4byte 0x186A0\n\
        .4byte 0x2710\n\
        .4byte gText_Time");
}

static void ClearVramOamPltt_LoadHofPal(void)
{
    u16 i;

    REG_DISPCNT = 0;

    REG_BG0CNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;

    REG_BG1CNT = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;

    REG_BG2CNT = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;

    REG_BG3CNT = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;

    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, (void *)OAM, OAM_SIZE);
    DmaClear16(3, (void *)PLTT, PLTT_SIZE);

    LZ77UnCompVram(gHallOfFame_Gfx, (void *)(VRAM));

    for (i = 0; i < 64; i++)
    {
        *((u16 *)BG_SCREEN_ADDR(7) + i) = 1;
    }
    for (i = 0; i < 192; i++)
    {
        *((u16 *)(BG_SCREEN_ADDR(7) + 0x380) + i) = 1;
    }
    for (i = 0; i < BG_SCREEN_SIZE / sizeof(u16); i++)
    {
        *((u16 *)BG_SCREEN_ADDR(6) + i) = 2;
    }

    DmaFillLarge16(3, 0, gSharedMem, 0x4000, 0x1000);
    ResetPaletteFade();
    LoadPalette(gHallOfFame_Pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
}

static void LoadHofGfx(void)
{
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 8;
    LoadCompressedSpriteSheet(sSpriteSheet_Confetti);
    LoadCompressedSpritePalette(sSpritePalette_Confetti);
    Text_LoadWindowTemplate(46);
    InitMenuWindow(46);
}

static void InitHofBgs(void)
{
    REG_BG1CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(6) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
}

static void SpriteCB_GetOnScreen(struct Sprite *sprite)
{
    if (sprite->x != sprite->tDestinationX
        || sprite->y != sprite->tDestinationY)
    {
        if (sprite->x < sprite->tDestinationX)
            sprite->x += 15;
        if (sprite->x > sprite->tDestinationX)
            sprite->x -= 15;

        if (sprite->y < sprite->tDestinationY)
            sprite->y += 10;
        if (sprite->y > sprite->tDestinationY)
            sprite->y -= 10;
    }
    else
    {
        sprite->sReachedDestination = TRUE;
        sprite->callback = SpriteCB_HallOfFame_Dummy;
    }
}

#undef sReachedDestination
#undef tDestinationX
#undef tDestinationY

static void SpriteCB_HallOfFame_Dummy(struct Sprite *sprite)
{

}

void PrepareHallOfFameMonPicSpriteTemplate(u16 paletteTag, u8 spriteSlot)
{
    gMultiuseSpriteTemplate = sSpriteTemplate_HallOfFameSprite;
    gMultiuseSpriteTemplate.paletteTag = paletteTag;
    gMultiuseSpriteTemplate.images = sHallOfFameSpriteImageTables[spriteSlot];
    gMultiuseSpriteTemplate.anims = gAnims_MonPic;
}

void PrepareHallOfFameTrainerPicSpriteTemplate(u16 paletteTag, u8 spriteSlot)
{
    gMultiuseSpriteTemplate = sSpriteTemplate_HallOfFameSprite;
    gMultiuseSpriteTemplate.paletteTag = paletteTag;
    gMultiuseSpriteTemplate.images = sHallOfFameSpriteImageTables[spriteSlot];
    gMultiuseSpriteTemplate.anims = gTrainerFrontAnimsPtrTable[0];
}

static u32 HallOfFame_LoadPokemonPic(u16 species, s16 posX, s16 posY, u16 pokeID, u32 otId, u32 personality)
{
    u8 spriteId;
    const u32 *pokePal;

    LoadSpecialPokePic(&gMonFrontPicTable[species], gMonFrontPicCoords[species].size, gMonFrontPicCoords[species].y_offset, (void *)EWRAM_START, gHallOfFameGfxBufferPtrs[pokeID], species, personality, TRUE);

    pokePal = GetMonSpritePalFromSpeciesAndPersonality(species, otId, personality);
    LoadCompressedPalette(pokePal, OBJ_PLTT_ID(pokeID), PLTT_SIZE_4BPP);

    PrepareHallOfFameMonPicSpriteTemplate(pokeID, pokeID);
    spriteId = CreateSprite(&gMultiuseSpriteTemplate, posX, posY, 10 - pokeID);
    gSprites[spriteId].oam.paletteNum = pokeID;
    return spriteId;
}

static u32 HallOfFame_LoadTrainerPic(u16 trainerPicId, s16 posX, s16 posY, u16 spriteSlot)
{
    u8 spriteId;

    DecompressPicFromTable_2(&gTrainerFrontPicTable[trainerPicId], gTrainerFrontPicCoords[trainerPicId].size, gTrainerFrontPicCoords[trainerPicId].y_offset, (void *)EWRAM_START, gHallOfFameGfxBufferPtrs[spriteSlot], trainerPicId);

    LoadCompressedPalette(gTrainerFrontPicPaletteTable[trainerPicId].data, OBJ_PLTT_ID(spriteSlot), PLTT_SIZE_4BPP);
    PrepareHallOfFameTrainerPicSpriteTemplate(spriteSlot, spriteSlot);

    spriteId = CreateSprite(&gMultiuseSpriteTemplate, posX, posY, 1);
    gSprites[spriteId].oam.paletteNum = spriteSlot;

    return spriteId;
}

#define sSineIdx data[0]
#define sExtraY  data[1]

static void SpriteCB_HofConfetti(struct Sprite *sprite)
{
    if (sprite->y2 > 120)
    {
        DestroySprite(sprite);
    }
    else
    {
        u16 rand;
        u8 sineIdx;

        sprite->y2++;
        sprite->y2 += sprite->sExtraY;

        sineIdx = sprite->sSineIdx;
        rand = (Random() % 4) + 8;
        sprite->x2 = rand * gSineTable[sineIdx] / 256;

        sprite->sSineIdx += 4;
    }
}

static bool8 CreateHofConfettiSprite(void)
{
    u8 spriteID;
    struct Sprite *sprite;

    s16 posX = Random() % DISPLAY_WIDTH;
    s16 posY = -(Random() % 8);

    spriteID = CreateSprite(&sSpriteTemplate_HofConfetti, posX, posY, 0);
    sprite = &gSprites[spriteID];

    StartSpriteAnim(sprite, Random() % ARRAY_COUNT(sAnims_Confetti));

    // 1/4 confetti sprites move an extra Y coord each frame
    if (Random() & 3)
        sprite->sExtraY = 0;
    else
        sprite->sExtraY = 1;

    return FALSE;
}

#undef sSineIdx
#undef sExtraY
