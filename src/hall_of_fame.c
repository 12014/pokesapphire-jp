#include "global.h"

const u16 gHallOfFame_Pal[] = INCBIN_U16("graphics/hall_of_fame/palette.gbapal");
const u8 gHallOfFame_Gfx[] = INCBIN_U8("graphics/hall_of_fame/gfx.4bpp.lz");

#include "main.h"
#include "task.h"
#include "palette.h"
#include "sound.h"
#include "constants/songs.h"
#include "pokemon.h"
#include "text.h"
#include "strings.h"
#include "string_util.h"
#include "menu.h"
#include "save.h"
#include "constants/species.h"
#include "overworld.h"
#include "m4a.h"
#include "data.h"
#include "decompress.h"
#include "random.h"
#include "scanline_effect.h"
#include "trig.h"
#include "hall_of_fame.h"
#include "credits.h"
#include "pc_screen_effect.h"
#include "ewram.h"

static EWRAM_DATA u32 sHofFadePalettes = 0;

extern bool8 gHasHallOfFameRecords; // has hall of fame records
extern void (*gGameContinueCallback)(void);
extern struct MusicPlayerInfo gMPlayInfo_BGM;
extern u8 gReservedSpritePaletteCount;
extern struct SpriteTemplate gCreatingSpriteTemplate;

extern const u8 gContestConfetti_Gfx[];
extern const u8 gContestConfetti_Pal[];
extern const u8 gHallOfFame_Gfx[];
extern const u16 gHallOfFame_Pal[];

static const struct OamData sOamData_Confetti;

struct HallofFameMon
{
    u32 tid;
    u32 personality;
    u16 species : 9;
    u16 lvl : 7;
    u8 nick[10];
};

struct HallofFameMons
{
    struct HallofFameMon mons[6];
};

#define HALL_OF_FAME_MAX_TEAMS 50

static void Task_Hof_InitMonData(u8 taskID);
static void Task_Hof_SetMonDisplayTask(u8 taskID);
static void Task_Hof_InitTeamSaveData(u8 taskID);
static void Task_Hof_TrySaveData(u8 taskID);
static void Task_Hof_WaitToDisplayMon(u8 taskID);
static void Task_Hof_DisplayMon(u8 taskID);
static void Task_Hof_PrintMonInfoAfterAnimating(u8 taskID);
static void Task_Hof_TryDisplayAnotherMon(u8 taskID);
static void Task_Hof_PaletteFadeAndPrintWelcomeText(u8 taskID);
static void Task_Hof_DoConfetti(u8 taskID);
static void Task_Hof_WaitToDisplayPlayer(u8 taskID);
static void Task_Hof_DisplayPlayer(u8 taskID);
static void Task_Hof_WaitAndPrintPlayerInfo(u8 taskID);
static void Task_Hof_ExitOnKeyPressed(u8 taskID);
static void Task_Hof_HandlePaletteOnExit(u8 taskID);
static void Task_Hof_HandleExit(u8 taskID);
static void Task_HofPC_CopySaveData(u8 taskID);
static void Task_HofPC_PrintDataIsCorrupted(u8 taskID);
static void Task_HofPC_DrawSpritesPrintText(u8 taskID);
static void Task_HofPC_PrintMonInfo(u8 taskID);
static void Task_HofPC_HandleInput(u8 taskID);
static void Task_HofPC_HandlePaletteOnExit(u8 taskID);
static void Task_HofPC_HandleExit(u8 taskID);
static void Task_HofPC_ExitOnButtonPress(u8 taskID);

static void SetSpriteCallbackHallOf(struct Sprite* sprite);
static void SpriteCB_HofConfetti(struct Sprite* sprite);
static void SpriteCB_HallOfFame_Dummy(struct Sprite* sprite);

static void HandleMenuPrintTextUpdate(u8 a0, u8 a1);
static void HallOfFame_PrintMonInfo(struct HallofFameMon* currMon, u8 a1, u8 a2);
static void HallOfFame_PrintPlayerInfo(u8 a0, u8 a1);
static void ClearVramOamPltt_LoadHofPal(void);
static void LoadHofGfx(void);
static void HandleStateHallOfFame(void);
static u32 HallOfFame_LoadPokemonPic(u16 species, s16 posX, s16 posY, u16 pokeID, u32 tid, u32 pid);
static u32 HallOfFame_LoadTrainerPic(u16 trainerPicID, s16 posX, s16 posY, u16 a3);
static bool8 CreateHofConfettiSprite(void);

// data and gfx

static const struct CompressedSpriteSheet sHallOfFame_ConfettiSpriteSheet =
{
      gContestConfetti_Gfx, 0x220, 1001
};

static const u8 sUnused0[8] = {};

static const struct CompressedSpritePalette sHallOfFame_ConfettiSpritePalette =
{
      gContestConfetti_Pal, 1001
};

static const u8 sUnused1[8] = {};

static const s16 sHallOfFame_MonsFullTeamPositions[6][4] =
{
    {120,   210,    120,    40},
    {326,   220,    56,     40},
    {-86,   220,    184,    40},
    {120,   -82,    120,    88},
    {-70,   -92,    200,    88},
    {310,   -92,    40,     88}
};

static const s16 sHallOfFame_MonsHalfTeamPositions[3][4] =
{
    {120,   234,    120,    64},
    {326,   244,    56,     64},
    {-86,   244,    184,    64}
};

static const struct PCScreenEffectStruct sPCScreenEffectTemplate = {
    .tileTag = 0x3ea,
    .paletteTag = 0x3ea
};

static const u8 sUnused2[6] = {2, 1, 3, 6, 4, 5};

static const struct OamData sOamData_Confetti =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

void* const gSpecialMonPicBuffers[] =
{
    eHofGfxPtr + 0x0000,
    eHofGfxPtr + 0x2000,
    eHofGfxPtr + 0x4000,
    eHofGfxPtr + 0x6000,
    eHofGfxPtr + 0x8000,
    eHofGfxPtr + 0xC000,
    eHofGfxPtr + 0x10000
};

static const struct SpriteFrameImage sHallOfFameSpriteImageTable001[] =
{
    {eHofGfxPtr + 0x0000, 0x800},
    {eHofGfxPtr + 0x800, 0x800},
    {eHofGfxPtr + 0x1000, 0x800},
    {eHofGfxPtr + 0x1800, 0x800}
};

static const struct SpriteFrameImage sHallOfFameSpriteImageTable002[] =
{
    {eHofGfxPtr + 0x2000, 0x800},
    {eHofGfxPtr + 0x2800, 0x800},
    {eHofGfxPtr + 0x3000, 0x800},
    {eHofGfxPtr + 0x3800, 0x800}
};

static const struct SpriteFrameImage sHallOfFameSpriteImageTable003[] =
{
    {eHofGfxPtr + 0x4000, 0x800},
    {eHofGfxPtr + 0x4800, 0x800},
    {eHofGfxPtr + 0x5000, 0x800},
    {eHofGfxPtr + 0x5800, 0x800}
};

static const struct SpriteFrameImage sHallOfFameSpriteImageTable004[] =
{
    {eHofGfxPtr + 0x6000, 0x800},
    {eHofGfxPtr + 0x6800, 0x800},
    {eHofGfxPtr + 0x7000, 0x800},
    {eHofGfxPtr + 0x7800, 0x800}
};

static const struct SpriteFrameImage sHallOfFameSpriteImageTable005[] =
{
    {eHofGfxPtr + 0x8000, 0x800},
    {eHofGfxPtr + 0x8800, 0x800},
    {eHofGfxPtr + 0x9000, 0x800},
    {eHofGfxPtr + 0x9800, 0x800}
};

static const struct SpriteFrameImage sHallOfFameSpriteImageTable006[] =
{
    {eHofGfxPtr + 0xC000, 0x800},
    {eHofGfxPtr + 0xC800, 0x800},
    {eHofGfxPtr + 0xD000, 0x800},
    {eHofGfxPtr + 0xD800, 0x800}
};

static const struct SpriteFrameImage sHallOfFameSpriteImageTable007[] =
{
    {eHofGfxPtr + 0x10000, 0x800},
    {eHofGfxPtr + 0x10800, 0x800},
    {eHofGfxPtr + 0x11000, 0x800},
    {eHofGfxPtr + 0x11800, 0x800}
};

static const struct SpriteFrameImage* const sHallOfFameSpriteImages[7] =
{
    sHallOfFameSpriteImageTable001,
    sHallOfFameSpriteImageTable002,
    sHallOfFameSpriteImageTable003,
    sHallOfFameSpriteImageTable004,
    sHallOfFameSpriteImageTable005,
    sHallOfFameSpriteImageTable006,
    sHallOfFameSpriteImageTable007
};

static const struct SpriteTemplate sHallOfFameSpriteTemplate =
{
    .tileTag = -1,
    .paletteTag = -1,
    .oam = &sOamData_Confetti,
    .anims = NULL,
    .images = sHallOfFameSpriteImageTable001,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_HallOfFame_Dummy
};

static const struct OamData sOamData_HallOfFameMon =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 0,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sHallOfFameSpriteAnim001[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim002[] =
{
    ANIMCMD_FRAME(1, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim003[] =
{
    ANIMCMD_FRAME(2, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim004[] =
{
    ANIMCMD_FRAME(3, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim005[] =
{
    ANIMCMD_FRAME(4, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim006[] =
{
    ANIMCMD_FRAME(5, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim007[] =
{
    ANIMCMD_FRAME(6, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim008[] =
{
    ANIMCMD_FRAME(7, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim009[] =
{
    ANIMCMD_FRAME(8, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim010[] =
{
    ANIMCMD_FRAME(9, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim011[] =
{
    ANIMCMD_FRAME(10, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim012[] =
{
    ANIMCMD_FRAME(11, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim013[] =
{
    ANIMCMD_FRAME(12, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim014[] =
{
    ANIMCMD_FRAME(13, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim015[] =
{
    ANIMCMD_FRAME(14, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim016[] =
{
    ANIMCMD_FRAME(15, 30),
    ANIMCMD_END
};

static const union AnimCmd sHallOfFameSpriteAnim017[] =
{
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_END
};

static const union AnimCmd* const sHallOfFameSpriteAnimTable001[] =
{
    sHallOfFameSpriteAnim001,
    sHallOfFameSpriteAnim002,
    sHallOfFameSpriteAnim003,
    sHallOfFameSpriteAnim004,
    sHallOfFameSpriteAnim005,
    sHallOfFameSpriteAnim006,
    sHallOfFameSpriteAnim007,
    sHallOfFameSpriteAnim008,
    sHallOfFameSpriteAnim009,
    sHallOfFameSpriteAnim010,
    sHallOfFameSpriteAnim011,
    sHallOfFameSpriteAnim012,
    sHallOfFameSpriteAnim013,
    sHallOfFameSpriteAnim014,
    sHallOfFameSpriteAnim015,
    sHallOfFameSpriteAnim016,
    sHallOfFameSpriteAnim017
};

static const struct SpriteTemplate sHallOfFameSpriteTemplate001 =
{
    .tileTag = 1001,
    .paletteTag = 1001,
    .oam = &sOamData_HallOfFameMon,
    .anims = sHallOfFameSpriteAnimTable001,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_HofConfetti
};

// code

#define tDisplayedPoke      data[1]
#define tPokesNumber        data[2]
#define tFrameCount         data[3]
#define tPlayerSpriteID     data[4]
#define tMonSpriteID(i)     data[i + 5]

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

            BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
            SetVBlankCallback(VBlankCB_HallOfFame);
            saved_IME = REG_IME;
            REG_IME = 0;
            REG_IE |= 1;
            REG_IME = saved_IME;
            REG_DISPSTAT |= 8;
            gMain.state++;
        }
        break;
    case 3:
        REG_BLDCNT = 0x3F42;
        REG_BLDALPHA = 0x710;
        REG_BLDY = 0;
        HandleStateHallOfFame();
        gMain.state++;
        break;
    case 4:
        UpdatePaletteFade();
        if (!gPaletteFade.active)
        {
            SetMainCallback2(CB2_HallOfFame);
            PlayBGM(MUS_HALL_OF_FAME);
            return 0;
        }
        break;
    }
    return 1;
}

void CB2_DoHallOfFameScreen(void)
{
    if (InitHallOfFameScreen() == 0)
    {
        u8 taskID = CreateTask(Task_Hof_InitMonData, 0);
        gTasks[taskID].data[0] = 0;
    }
}

static void CB2_DoHallOfFameScreenDontSaveData(void)
{
    if (InitHallOfFameScreen() == 0)
    {
        u8 taskID = CreateTask(Task_Hof_InitMonData, 0);
        gTasks[taskID].data[0] = 1;
    }
}

static void Task_Hof_InitMonData(u8 taskID)
{
    u16 i, j;
    struct HallofFameMons* fameMons = eHofMonPtr;

    gTasks[taskID].tPokesNumber = 0; // valid pokes
    for (i = 0; i < 6; i++)
    {
        u8 nick[12];
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            fameMons->mons[i].species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES2);
            fameMons->mons[i].tid = GetMonData(&gPlayerParty[i], MON_DATA_OT_ID);
            fameMons->mons[i].personality = GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY);
            fameMons->mons[i].lvl = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
            GetMonData(&gPlayerParty[i], MON_DATA_NICKNAME, nick);
            for (j = 0; j < 10; j++)
            {
                fameMons->mons[i].nick[j] = nick[j];
            }
            gTasks[taskID].tPokesNumber++;
        }
        else
        {
            fameMons->mons[i].species = 0;
            fameMons->mons[i].tid = 0;
            fameMons->mons[i].personality = 0;
            fameMons->mons[i].lvl = 0;
            fameMons->mons[i].nick[0] = EOS;
        }
    }
    sHofFadePalettes = 0;
    gTasks[taskID].tDisplayedPoke = 0;
    gTasks[taskID].data[4] = 0xFF;
    for (i = 0; i < 6; i++)
    {
        gTasks[taskID].tMonSpriteID(i) = 0xFF;
    }
    if (gTasks[taskID].data[0])
        gTasks[taskID].func = Task_Hof_SetMonDisplayTask;
    else
        gTasks[taskID].func = Task_Hof_InitTeamSaveData;
}

static void Task_Hof_InitTeamSaveData(u8 taskID)
{
    u16 i;
    struct HallofFameMons* fameMons = eHofMonPtr;
    struct HallofFameMons* lastSavedTeam = (struct HallofFameMons *)gDecompressionBuffer;

    if (gHasHallOfFameRecords == FALSE)
    {
        for (i = 0; i < 0x2000; i++)
            gSharedMem[0x1E000 + i] = 0; // gDecompressionBuffer[i] = 0;
    }
    else
        Save_LoadGameData(SAVE_HALL_OF_FAME);

    for (i = 0; i < HALL_OF_FAME_MAX_TEAMS; i++, lastSavedTeam++)
    {
        if (lastSavedTeam->mons[0].species == 0)
            break;
    }
    if (i >= HALL_OF_FAME_MAX_TEAMS)
    {
        struct HallofFameMons *afterTeam = (struct HallofFameMons *)gDecompressionBuffer;
        struct HallofFameMons *beforeTeam = (struct HallofFameMons *)gDecompressionBuffer;
        afterTeam++;
        for (i = 0; i < HALL_OF_FAME_MAX_TEAMS - 1; i++, beforeTeam++, afterTeam++)
        {
            *beforeTeam = *afterTeam;
        }
        lastSavedTeam--;
    }
    *lastSavedTeam = *fameMons;
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    Menu_PrintText(gMenuText_HOFSaving, 4, 15);
    gTasks[taskID].func = Task_Hof_TrySaveData;
}

static void Task_Hof_TrySaveData(u8 taskID)
{
    gGameContinueCallback = CB2_DoHallOfFameScreenDontSaveData;
    Save_WriteData(3);
    PlaySE(SE_SAVE);
    gTasks[taskID].func = Task_Hof_WaitToDisplayMon;
    gTasks[taskID].tFrameCount = 32;
}

static void Task_Hof_WaitToDisplayMon(u8 taskID)
{
    if (gTasks[taskID].tFrameCount)
        gTasks[taskID].tFrameCount--;
    else
        gTasks[taskID].func = Task_Hof_SetMonDisplayTask;
}

static void Task_Hof_SetMonDisplayTask(u8 taskID)
{
    Text_LoadWindowTemplate(45);
    InitMenuWindow(45);
    gTasks[taskID].func = Task_Hof_DisplayMon;
}

static void Task_Hof_DisplayMon(u8 taskID)
{
    u8 spriteID;
    s16 xPos, yPos, field4, field6;

    struct HallofFameMons* fameMons = eHofMonPtr;
    u16 currPokeID = gTasks[taskID].tDisplayedPoke;
    struct HallofFameMon* currMon = &fameMons->mons[currPokeID];

    if (gTasks[taskID].tPokesNumber > 3)
    {
        xPos = sHallOfFame_MonsFullTeamPositions[currPokeID][0];
        yPos = sHallOfFame_MonsFullTeamPositions[currPokeID][1];
        field4 = sHallOfFame_MonsFullTeamPositions[currPokeID][2];
        field6 = sHallOfFame_MonsFullTeamPositions[currPokeID][3];
    }
    else
    {
        xPos = sHallOfFame_MonsHalfTeamPositions[currPokeID][0];
        yPos = sHallOfFame_MonsHalfTeamPositions[currPokeID][1];
        field4 = sHallOfFame_MonsHalfTeamPositions[currPokeID][2];
        field6 = sHallOfFame_MonsHalfTeamPositions[currPokeID][3];
    }

    spriteID = HallOfFame_LoadPokemonPic(currMon->species, xPos, yPos, currPokeID, currMon->tid, currMon->personality);
    gSprites[spriteID].data[1] = field4;
    gSprites[spriteID].data[2] = field6;
    gSprites[spriteID].data[0] = 0;
    gSprites[spriteID].callback = SetSpriteCallbackHallOf;
    gTasks[taskID].tMonSpriteID(currPokeID) = spriteID;
    Menu_EraseWindowRect(0, 14, 29, 19);
    gTasks[taskID].func = Task_Hof_PrintMonInfoAfterAnimating;
}

static void Task_Hof_PrintMonInfoAfterAnimating(u8 taskID)
{
    struct HallofFameMons* fameMons = eHofMonPtr;
    u16 currPokeID = gTasks[taskID].tDisplayedPoke;
    struct HallofFameMon* currMon = &fameMons->mons[currPokeID];

    if (gSprites[gTasks[taskID].tMonSpriteID(currPokeID)].data[0] != 0)
    {
        if (currMon->species != SPECIES_EGG)
            PlayCry_Normal(currMon->species, 0);
        HallOfFame_PrintMonInfo(currMon, 0, 14);
        gTasks[taskID].tFrameCount = 120;
        gTasks[taskID].func = Task_Hof_TryDisplayAnotherMon;
    }
}

static void Task_Hof_TryDisplayAnotherMon(u8 taskID)
{
    struct HallofFameMons* fameMons = eHofMonPtr;
    u16 currPokeID = gTasks[taskID].tDisplayedPoke;
    struct HallofFameMon* currMon = &fameMons->mons[currPokeID];

    if (gTasks[taskID].tFrameCount != 0)
        gTasks[taskID].tFrameCount--;
    else
    {
        sHofFadePalettes |= (0x10000 << gSprites[gTasks[taskID].tMonSpriteID(currPokeID)].oam.paletteNum);
        if (gTasks[taskID].tDisplayedPoke <= 4 && currMon[1].species != 0) // there is another pokemon to display
        {
            gTasks[taskID].tDisplayedPoke++;
            BeginNormalPaletteFade(sHofFadePalettes, 0, 12, 12, RGB(31, 26, 28));
            gSprites[gTasks[taskID].tMonSpriteID(currPokeID)].oam.priority = 1;
            gTasks[taskID].func = Task_Hof_DisplayMon;
        }
        else
            gTasks[taskID].func = Task_Hof_PaletteFadeAndPrintWelcomeText;
    }
}

static void Task_Hof_PaletteFadeAndPrintWelcomeText(u8 taskID)
{
    u16 i;

    BeginNormalPaletteFade(0xFFFF0000, 0, 0, 0, RGB(0, 0, 0));
    for (i = 0; i < 6; i++)
    {
        if (gTasks[taskID].tMonSpriteID(i) != 0xFF)
            gSprites[gTasks[taskID].tMonSpriteID(i)].oam.priority = 0;
    }
    Menu_EraseWindowRect(0, 14, 29, 19);
    HandleMenuPrintTextUpdate(0, 15);
    PlaySE(SE_APPLAUSE);
    gTasks[taskID].tFrameCount = 400;
    gTasks[taskID].func = Task_Hof_DoConfetti;
}

static void Task_Hof_DoConfetti(u8 taskID)
{
    if (gTasks[taskID].tFrameCount != 0)
    {
        gTasks[taskID].tFrameCount--;
        if ((gTasks[taskID].tFrameCount & 3) == 0 && gTasks[taskID].tFrameCount > 110)
            CreateHofConfettiSprite();
    }
    else
    {
        u16 i;
        for (i = 0; i < 6; i++)
        {
            if (gTasks[taskID].tMonSpriteID(i) != 0xFF)
                gSprites[gTasks[taskID].tMonSpriteID(i)].oam.priority = 1;
        }
        BeginNormalPaletteFade(sHofFadePalettes, 0, 12, 12, RGB(31, 26, 28));
        Menu_EraseWindowRect(0, 14, 29, 19);
        gTasks[taskID].tFrameCount = 7;
        gTasks[taskID].func = Task_Hof_WaitToDisplayPlayer;
    }
}

static void Task_Hof_WaitToDisplayPlayer(u8 taskID)
{
    if (gTasks[taskID].tFrameCount >= 16)
        gTasks[taskID].func = Task_Hof_DisplayPlayer;
    else
    {
        gTasks[taskID].tFrameCount++;
        REG_BLDALPHA = gTasks[taskID].tFrameCount * 256;
    }
}

static void Task_Hof_DisplayPlayer(u8 taskID)
{
    REG_DISPCNT = 0x1940;
    Text_LoadWindowTemplate(46);
    InitMenuWindow(46);

    gTasks[taskID].tPlayerSpriteID = HallOfFame_LoadTrainerPic(gSaveBlock2.playerGender, 120, 72, 6);
    gTasks[taskID].tFrameCount = 120;
    gTasks[taskID].func = Task_Hof_WaitAndPrintPlayerInfo;
}

static void Task_Hof_WaitAndPrintPlayerInfo(u8 taskID)
{
    if (gTasks[taskID].tFrameCount != 0)
        gTasks[taskID].tFrameCount--;
    else
    {
        if (gSprites[gTasks[taskID].tPlayerSpriteID].x != 160)
            gSprites[gTasks[taskID].tPlayerSpriteID].x++;
        else
        {
            Menu_DrawStdWindowFrame(1, 2, 15, 9);
            HallOfFame_PrintPlayerInfo(1, 2);
            Menu_DrawStdWindowFrame(2, 14, 27, 19);
            Menu_PrintText(gMenuText_HOFCongratulations, 4, 15);
            gTasks[taskID].func = Task_Hof_ExitOnKeyPressed;
        }
    }
}

static void Task_Hof_ExitOnKeyPressed(u8 taskID)
{
    if (JOY_NEW(A_BUTTON))
    {
        FadeOutBGM(4);
        gTasks[taskID].func = Task_Hof_HandlePaletteOnExit;
    }
}

static void Task_Hof_HandlePaletteOnExit(u8 taskID)
{
    CpuSet(gPlttBufferFaded, gPlttBufferUnfaded, 0x200);
    BeginNormalPaletteFade(0xFFFFFFFF, 8, 0, 16, RGB(0, 0, 0));
    gTasks[taskID].func = Task_Hof_HandleExit;
}

static void Task_Hof_HandleExit(u8 taskID)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskID);
        SetMainCallback2(CB2_StartCreditsSequence);
    }
}

#undef tDisplayedPoke
#undef tPokesNumber
#undef tFrameCount
#undef tPlayerSpriteID
#undef tMonSpriteID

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
            REG_IE |= 1;
            REG_IME = savedIme;
            REG_DISPSTAT |= 8;
            gMain.state++;
        }
        break;
    case 3:
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        REG_BLDY = 0;
        HandleStateHallOfFame();

        eHOFPCScreenEffect = sPCScreenEffectTemplate;

        CreateMarkingComboSprite(&eHOFPCScreenEffect);
        gMain.state++;
        break;
    case 4:
        AnimateSprites();
        BuildOamBuffer();
        UpdatePaletteFade();
        if (IsStruct())
            gMain.state++;
        break;
    case 5:
        REG_BLDCNT = 0x3F42;
        REG_BLDALPHA = 0x710;
        REG_BLDY = 0;
        CreateTask(Task_HofPC_CopySaveData, 0);
        SetMainCallback2(CB2_HallOfFame);
        break;
    }
}

#define tCurrTeamNo     data[0]
#define tCurrPageNo     data[1]
#define tCurrPokeID     data[2]
#define tPokesNo        data[4]
#define tMonSpriteID(i) data[i + 5]

static void Task_HofPC_CopySaveData(u8 taskID)
{
    if (Save_LoadGameData(SAVE_HALL_OF_FAME) != SAVE_STATUS_OK)
        gTasks[taskID].func = Task_HofPC_PrintDataIsCorrupted;
    else
    {
        u16 *vram1, *vram2;

        u16 i;
        struct HallofFameMons* savedTeams = (struct HallofFameMons *)gDecompressionBuffer;
        for (i = 0; i < HALL_OF_FAME_MAX_TEAMS; i++, savedTeams++)
        {
            if (savedTeams->mons[0].species == 0)
                break;
        }
        if (i < HALL_OF_FAME_MAX_TEAMS)
            gTasks[taskID].tCurrTeamNo = i - 1;
        else
            gTasks[taskID].tCurrTeamNo = HALL_OF_FAME_MAX_TEAMS - 1;
        gTasks[taskID].tCurrPageNo = GetGameStat(10);

        for (i = 0, vram1 = (u16*)(VRAM + 0x3822), vram2 = (u16*)(VRAM + 0x3862); i <= 12; i++)
        {
            *(vram1 + i) = i + 3;
            *(vram2 + i) = i + 16;
        }
        Text_LoadWindowTemplate(45);
        InitMenuWindow(45);
        gTasks[taskID].func = Task_HofPC_DrawSpritesPrintText;
    }
}

static void Task_HofPC_DrawSpritesPrintText(u8 taskID)
{
    struct HallofFameMons* savedTeams = (struct HallofFameMons *)gDecompressionBuffer;
    struct HallofFameMon* currMon;
    u16 i;
    u8 pageNumberText[8];

    for (i = 0; i < gTasks[taskID].tCurrTeamNo; i++)
        savedTeams++;

    currMon = &savedTeams->mons[0];
    sHofFadePalettes = 0;
    gTasks[taskID].tCurrPokeID = 0;
    gTasks[taskID].tPokesNo = 0;

    for (i = 0; i < 6; i++, currMon++)
    {
        if (currMon->species != 0)
            gTasks[taskID].tPokesNo++;
    }

    currMon = &savedTeams->mons[0];

    for (i = 0; i < 6; i++, currMon++)
    {
        if (currMon->species != 0)
        {
            u16 spriteID;
            s16 posX, posY;
            if (gTasks[taskID].tPokesNo > 3)
            {
                posX = sHallOfFame_MonsFullTeamPositions[i][2];
                posY = sHallOfFame_MonsFullTeamPositions[i][3];
            }
            else
            {
                posX = sHallOfFame_MonsHalfTeamPositions[i][2];
                posY = sHallOfFame_MonsHalfTeamPositions[i][3];
            }
            spriteID = HallOfFame_LoadPokemonPic(currMon->species, posX, posY, i, currMon->tid, currMon->personality);
            gSprites[spriteID].oam.priority = 1;
            gTasks[taskID].tMonSpriteID(i) = spriteID;
        }
        else
            gTasks[taskID].tMonSpriteID(i) = 0xFF;
    }

    BlendPalettes(0xFFFF0000, 12, RGB(31, 26, 28));

    Menu_PrintText(gMenuText_HOFNumber, 1, 0);
    pageNumberText[0] = gTasks[taskID].tCurrPageNo / 100 + CHAR_0;
    pageNumberText[1] = gTasks[taskID].tCurrPageNo % 100 / 10 + CHAR_0;
    pageNumberText[2] = gTasks[taskID].tCurrPageNo % 10 + CHAR_0;
    if (pageNumberText[0] == CHAR_0)
        pageNumberText[0] = 0;
    if (pageNumberText[0] == 0 && pageNumberText[1] == CHAR_0)
        pageNumberText[1] = 0;
    pageNumberText[3] = EOS;
    Menu_PrintText(pageNumberText, 3, 0);

    gTasks[taskID].func = Task_HofPC_PrintMonInfo;
}

static void Task_HofPC_PrintMonInfo(u8 taskID)
{
    struct HallofFameMons* savedTeams = (struct HallofFameMons *)gDecompressionBuffer;
    struct HallofFameMon* currMon;
    u16 i;
    u16 currMonID;

    for (i = 0; i < gTasks[taskID].tCurrTeamNo; i++)
        savedTeams++;

    for (i = 0; i < 6; i++)
    {
        u16 spriteID = gTasks[taskID].tMonSpriteID(i);
        if (spriteID != 0xFF)
            gSprites[spriteID].oam.priority = 1;
    }

    currMonID = gTasks[taskID].tMonSpriteID(gTasks[taskID].tCurrPokeID);
    gSprites[currMonID].oam.priority = 0;
    sHofFadePalettes = (0x10000 << gSprites[currMonID].oam.paletteNum) ^ 0xFFFF0000;
    BlendPalettesUnfaded(sHofFadePalettes, 12, RGB(31, 26, 28));

    currMon = &savedTeams->mons[gTasks[taskID].tCurrPokeID];
    Menu_EraseWindowRect(0, 14, 29, 19);
    if (currMon->species != SPECIES_EGG)
    {
        StopCryAndClearCrySongs();
        PlayCry_Normal(currMon->species, 0);
    }
    HallOfFame_PrintMonInfo(currMon, 0, 14);

    gTasks[taskID].func = Task_HofPC_HandleInput;
}

static void Task_HofPC_HandleInput(u8 taskID)
{
    u16 i;
    if (JOY_NEW(A_BUTTON))
    {
        if (gTasks[taskID].tCurrTeamNo != 0) // prepare another team to view
        {
            gTasks[taskID].tCurrTeamNo--;
            for (i = 0; i < 6; i++)
            {
                u8 spriteID = gTasks[taskID].tMonSpriteID(i);
                if (spriteID != 0xFF)
                {
                    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(gSprites[spriteID].oam.paletteNum));
                    DestroySprite(&gSprites[spriteID]);
                }
            }
            if (gTasks[taskID].tCurrPageNo != 0)
                gTasks[taskID].tCurrPageNo--;
            gTasks[taskID].func = Task_HofPC_DrawSpritesPrintText;
        }
        else // no more teams to view, turn off hall of fame PC
        {
            if (IsCryPlayingOrClearCrySongs())
            {
                StopCryAndClearCrySongs();
                m4aMPlayVolumeControl(&gMPlayInfo_BGM, 0xFFFF, 0x100);
            }
            gTasks[taskID].func = Task_HofPC_HandlePaletteOnExit;
        }
    }
    else if (JOY_NEW(B_BUTTON)) // turn off hall of fame PC
    {
        if (IsCryPlayingOrClearCrySongs())
        {
            StopCryAndClearCrySongs();
            m4aMPlayVolumeControl(&gMPlayInfo_BGM, 0xFFFF, 0x100);
        }
        gTasks[taskID].func = Task_HofPC_HandlePaletteOnExit;
    }
    else if (JOY_NEW(DPAD_UP) && gTasks[taskID].tCurrPokeID != 0) // change poke -1
    {
        gTasks[taskID].tCurrPokeID--;
        gTasks[taskID].func = Task_HofPC_PrintMonInfo;
    }
    else if (JOY_NEW(DPAD_DOWN) && gTasks[taskID].tCurrPokeID < gTasks[taskID].tPokesNo - 1) // change poke +1
    {
        gTasks[taskID].tCurrPokeID++;
        gTasks[taskID].func = Task_HofPC_PrintMonInfo;
    }
}

static void Task_HofPC_HandlePaletteOnExit(u8 taskID)
{
    CpuSet(gPlttBufferFaded, gPlttBufferUnfaded, 0x200);
    eHOFPCScreenEffect = sPCScreenEffectTemplate;
    HandleIndexOfSpritePalette(&eHOFPCScreenEffect);
    gTasks[taskID].func = Task_HofPC_HandleExit;
}

static void Task_HofPC_HandleExit(u8 taskID)
{
    if (IsTaskID())
    {
        DestroyTask(taskID);
        ReturnFromHallOfFamePC();
    }
}

static void Task_HofPC_PrintDataIsCorrupted(u8 taskID)
{
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    MenuPrintMessage(gMenuText_HOFCorrupt, 4, 15);
    gTasks[taskID].func = Task_HofPC_ExitOnButtonPress;
}

static void Task_HofPC_ExitOnButtonPress(u8 taskID)
{
    if (Menu_UpdateWindowText() && JOY_NEW(A_BUTTON))
        gTasks[taskID].func = Task_HofPC_HandlePaletteOnExit;
}

#undef tCurrTeamNo
#undef tCurrPageNo
#undef tCurrPokeID
#undef tPokesNo
#undef tMonSpriteID

static void HandleMenuPrintTextUpdate(u8 a0, u8 a1)
{
    Menu_PrintText(gMenuText_HOFEntryCongratulations, a0 + 7, a1 + 1);
}

__attribute__((naked))
static void HallOfFame_PrintMonInfo(struct HallofFameMon* currMon, u8 a1, u8 a2)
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
        .4byte gOtherText_Number2\n\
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
        .4byte gOtherText_Level3\n\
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
        .4byte gOtherText_IDNumber\n\
        .4byte 0x186A0\n\
        .4byte 0x2710");
}

#define ByteRead16(ptr) ((ptr)[0] | ((ptr)[1] << 8))

__attribute__((naked))
static void HallOfFame_PrintPlayerInfo(u8 a0, u8 a1)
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
        .4byte gOtherText_Name\n\
        .4byte gSaveBlock2\n\
        .4byte gOtherText_IDNumber2\n\
        .4byte 0x186A0\n\
        .4byte 0x2710\n\
        .4byte gMainMenuString_Time");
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

    DmaFill16Large(3, 0, VRAM, 0x18000, 0x1000);
    DmaFill32Defvars(3, 0, OAM, OAM_SIZE);
    DmaFill16Defvars(3, 0, PLTT, PLTT_SIZE);

    LZ77UnCompVram(gHallOfFame_Gfx, (void*)(VRAM));

    for (i = 0; i < 64; i++)
    {
        *((u16*)(VRAM + 0x3800) + i) = 1;
    }
    for (i = 0; i < 192; i++)
    {
        *((u16*)(VRAM + 0x3B80) + i) = 1;
    }
    for (i = 0; i < 1024; i++)
    {
        *((u16*)(VRAM + 0x3000) + i) = 2;
    }

    DmaFill16Large(3, 0, gSharedMem, 0x4000, 0x1000);
    ResetPaletteFade();
    LoadPalette(gHallOfFame_Pal, 0, 0x20);
}

static void LoadHofGfx(void)
{
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 8;
    LoadCompressedObjectPic(&sHallOfFame_ConfettiSpriteSheet);
    LoadCompressedObjectPalette(&sHallOfFame_ConfettiSpritePalette);
    Text_LoadWindowTemplate(46);
    InitMenuWindow(46);
}

static void HandleStateHallOfFame(void)
{
    REG_BG1CNT = 0x700;
    REG_BG3CNT = 0x603;
    REG_DISPCNT = 0x1B40;
}

static void SetSpriteCallbackHallOf(struct Sprite* sprite)
{
    if (sprite->x != sprite->data[1] || sprite->y != sprite->data[2])
    {
        if (sprite->x < sprite->data[1])
            sprite->x += 15;
        if (sprite->x > sprite->data[1])
            sprite->x -= 15;

        if (sprite->y < sprite->data[2])
            sprite->y += 10;
        if (sprite->y > sprite->data[2])
            sprite->y -= 10;
    }
    else
    {
        sprite->data[0] = 1;
        sprite->callback = SpriteCB_HallOfFame_Dummy;
    }
}

static void SpriteCB_HallOfFame_Dummy(struct Sprite* sprite)
{

}

void SetHallOfFameAnim(u16 paletteTag, u8 animID)
{
    gCreatingSpriteTemplate = sHallOfFameSpriteTemplate;
    gCreatingSpriteTemplate.paletteTag = paletteTag;
    gCreatingSpriteTemplate.images = sHallOfFameSpriteImages[animID];
    gCreatingSpriteTemplate.anims = gHallOfFameSpriteAnimTable001;
}

void SetMonFrontAnimTables(u16 paletteTag, u8 animID)
{
    gCreatingSpriteTemplate = sHallOfFameSpriteTemplate;
    gCreatingSpriteTemplate.paletteTag = paletteTag;
    gCreatingSpriteTemplate.images = sHallOfFameSpriteImages[animID];
    gCreatingSpriteTemplate.anims = gMonFrontSpriteAnimTables[0];
}

static u32 HallOfFame_LoadPokemonPic(u16 species, s16 posX, s16 posY, u16 pokeID, u32 tid, u32 pid)
{
    u8 spriteID;
    const u8* pokePal;

    LoadSpecialPokePic(&gMonFrontPicTable[species], gMonFrontPicCoords[species].coords, gMonFrontPicCoords[species].y_offset, (void *)EWRAM, gSpecialMonPicBuffers[pokeID], species, pid, 1);

    pokePal = GetMonSpritePalFromOtIdPersonality(species, tid, pid);
    LoadCompressedPalette(pokePal, 16 * pokeID + 256, 0x20);

    SetHallOfFameAnim(pokeID, pokeID);
    spriteID = CreateSprite(&gCreatingSpriteTemplate, posX, posY, 10 - pokeID);
    gSprites[spriteID].oam.paletteNum = pokeID;
    return spriteID;
}

static u32 HallOfFame_LoadTrainerPic(u16 trainerPicID, s16 posX, s16 posY, u16 a3)
{
    u8 spriteID;

    DecompressPicFromTable_2(&gTrainerFrontPicTable[trainerPicID], gTrainerFrontPicCoords[trainerPicID].coords, gTrainerFrontPicCoords[trainerPicID].y_offset, (void*)EWRAM, gSpecialMonPicBuffers[a3], trainerPicID);

    LoadCompressedPalette(gTrainerFrontPicPaletteTable[trainerPicID].data, 16 * a3 + 256, 0x20);
    SetMonFrontAnimTables(a3, a3);

    spriteID = CreateSprite(&gCreatingSpriteTemplate, posX, posY, 1);
    gSprites[spriteID].oam.paletteNum = a3;

    return spriteID;
}

static void SpriteCB_HofConfetti(struct Sprite* sprite)
{
    if (sprite->y2 > 120)
        DestroySprite(sprite);
    else
    {
        u16 rand;
        u8 tableID;

        sprite->y2++;
        sprite->y2 += sprite->data[1];

        tableID = sprite->data[0];
        rand = (Random() % 4) + 8;
        sprite->x2 = rand * gSineTable[tableID] / 256;

        sprite->data[0] += 4;
    }
}

static bool8 CreateHofConfettiSprite(void)
{
    u8 spriteID;
    struct Sprite* sprite;

    s16 posX = Random() % 240;
    s16 posY = -(Random() % 8);

    spriteID = CreateSprite(&sHallOfFameSpriteTemplate001, posX, posY, 0);
    sprite = &gSprites[spriteID];

    StartSpriteAnim(sprite, Random() % 17);

    if (Random() & 3)
        sprite->data[1] = 0;
    else
        sprite->data[1] = 1;

    return 0;
}
