#include "global.h"
#include "task.h"
#include "evolution_scene.h"
#include "evolution_graphics.h"
#include "palette.h"
#include "main.h"
#include "text.h"
#include "text_window.h"
#include "pokemon.h"
#include "string_util.h"
#include "battle.h"
#include "scanline_effect.h"
#include "data.h"
#include "decompress.h"
#include "m4a.h"
#include "trade.h"
#include "menu.h"
#include "pokedex.h"
#include "constants/species.h"
#include "sound.h"
#include "constants/songs.h"
#include "overworld.h"
#include "battle_message.h"
#include "pokemon_summary_screen.h"
#include "menu_cursor.h"
#include "strings.h"
#include "ewram.h"

struct EvoInfo
{
    u8 preEvoSpriteID;
    u8 postEvoSpriteID;
    u8 evoTaskID;
    u8 field_3;

    u8 unk4[0x40];
    u8 unk44[0x40];
    u8 unk84[0x40];

    u8 unkC4[0x40][0x20];    // 0x20148C4
    u8 unk8C4[0x40][0x20];   // 0x20150C4
    u8 unk10C4[0x40][0x20];  // 0x20158C4
    u8 unk18C4[0x40][0x20];  // 0x20160C4
    u8 unk20C4[0x40][0x20];  // 0x20168C4
    u8 unk28C4[0x40][0x20];  // 0x20170C4
    u8 unk30C4[0x40][0x20];  // 0x20178C4
    u8 unk38C4[0x40][0x20];  // 0x20180C4

    u8 *unk40C4[0x40][0x20];  // 0x20188C4

    u16 unk60C4[0x40][0x20];  // 0x201A8C4
    u16 unk70C4[0x40][0x20];  // 0x201B8C4
    u16 unk80C4[0x40][0x20];  // 0x201C8C4
    u16 unk90C4[0x40][0x20];  // 0x201D8C4

    u8 unkA0C4; // 0x201E8C4
};

void EvolutionRenameMon(struct Pokemon *mon, u16 oldSpecies, u16 newSpecies);
void HandleBYTE16(void);
void HandleStateNewSpecies(void);
void InitBattleCommunication(void);
void HandleStateStateFemaleTrainer(void);
void HandleStateBattlescriptCurrInstr(u8, u8, u8, u8, u8);
void nullsub_6(void);
bool32 IsHMMove2(u16 move);

extern struct Window gWindowTemplate_Contest_MoveDescription;
extern u8 gBattleEnvironment;
extern u8 gReservedSpritePaletteCount;
extern u16 gMoveToLearn;
extern struct SpriteTemplate gCreatingSpriteTemplate;
extern bool8 gAffineAnimsDisabled;
extern u8 gDisplayedStringBattle[];
extern u8 gBattleTextBuff2[];

extern u8 gBattleCommunication[];
#define sEvoCursorPos        gBattleCommunication[1] // when learning a new move
#define sEvoGraphicsTaskID   gBattleCommunication[2]

#define EVO_SPECIES_NAME_SIZE 6
#define EVO_WINDOW_TEMPLATE 1
#define EVO_TRADE_WINDOW_TEMPLATE 23

#define EVO_TRADE_BASE_TILE_NUM(state) (*(u8 *)((u8 *)(state) + 0x28))
struct EvoWindowStateView
{
    u8 filler[4];
    u16 state;
};
#define EVO_WINDOW_STATE(win) (((struct EvoWindowStateView *)(win))->state)

extern const u8 gBattleText_StartEvo[];
extern const u8 gBattleText_FinishEvo[];
extern const u8 gBattleText_StopEvo[];
extern const u8 gBattleText_YesNo[];
extern const u8 *const gBattleStringsTable[];
extern const u8 sTradeTextBase[];
extern const u8 sTradeYesNoOptions[][10];
extern const u8 sTradeYesNoFixed[];

const u8 sTradeTextBase[] __attribute__((section(".rodata.sTradeTextBase"))) =
    _("{COLOR DARK_GREY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GREY}はい\nいいえ");

// this file's functions
static void Task_EvolutionScene(u8 taskID);
static void Task_TradeEvolutionScene(u8 taskID);
static void CB2_EvolutionSceneUpdate(void);
static void CB2_TradeEvolutionSceneUpdate(void);
static void EvoDummyFunc(void);
static void PrintTradeYesNoMessage(void);
static void VBlankCB_EvolutionScene(void);
static void VBlankCB_TradeEvolutionScene(void);
static void PrintTradeYesNoPrompt(void);

// iwram common
MainCallback gCB2_AfterEvolution;

// const data
const u8 sTradeYesNoOptions[][10] =
{
    _("▶\n　"),
    _("　\n▶"),
};
const u8 sTradeYesNoFixed[] = _("　\n　");
static const u8 sPadding[9] = {0};

// code

static void CB2_BeginEvolutionScene(void)
{
    UpdatePaletteFade();
    RunTasks();
}

#define tState              data[0]
#define tMonPtrLo           data[1]
#define tMonPtrHi           data[2]
#define tPreEvoSpecies      data[3]
#define tPostEvoSpecies     data[4]
#define tCanStop            data[5] // in first fast data[5] only checks that
#define tBits               data[5] // in the second task, it works as a bitfield
#define tLearnsFirstMove    data[6]
#define tLearnMoveState     data[8]
#define tData9              data[9]
#define tdata10             data[10]
#define tEvoWasStopped      data[11]
#define tPartyID            data[12]

#define TASK_BIT_CAN_STOP       0x1
#define TASK_BIT_LEARN_MOVE     0x80

static void Task_BeginEvolutionScene(u8 taskID)
{
    struct Pokemon* mon = NULL;
    switch (gTasks[taskID].tState)
    {
    case 0:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTasks[taskID].tState++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            u16 speciesToEvolve;
            bool8 canStopEvo;
            u8 partyID;

#if MODERN
            mon = (struct Pokemon*)((u16)gTasks[taskID].tMonPtrLo | (gTasks[taskID].tMonPtrHi << 0x10));
#else
            mon = (struct Pokemon*)(gTasks[taskID].tMonPtrLo | (gTasks[taskID].tMonPtrHi << 0x10));
#endif
            speciesToEvolve = gTasks[taskID].tPostEvoSpecies;
            canStopEvo = gTasks[taskID].tCanStop;
            partyID = gTasks[taskID].tPartyID;

            DestroyTask(taskID);
            EvolutionScene(mon, speciesToEvolve, canStopEvo, partyID);
        }
        break;
    }
}

void BeginEvolutionScene(struct Pokemon* mon, u16 speciesToEvolve, bool8 canStopEvo, u8 partyID)
{
    u8 taskID = CreateTask(Task_BeginEvolutionScene, 0);
    gTasks[taskID].tState = 0;
    gTasks[taskID].tMonPtrLo = (u32)(mon);
    gTasks[taskID].tMonPtrHi = (u32)(mon) >> 0x10;
    gTasks[taskID].tPostEvoSpecies = speciesToEvolve;
    gTasks[taskID].tCanStop = canStopEvo;
    gTasks[taskID].tPartyID = partyID;
    SetMainCallback2(CB2_BeginEvolutionScene);
}

void EvolutionScene(struct Pokemon* mon, u16 speciesToEvolve, bool8 canStopEvo, u8 partyID)
{
    u8 name[20];
    u16 currSpecies;
    u32 TiD, PiD;
    const struct CompressedSpritePalette** pokePal;
    u8 ID;
    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);
    CpuFill32(0, (void*)(VRAM), VRAM_SIZE);

    REG_MOSAIC = 0;
    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WIN1H = 0;
    REG_WIN1V = 0;
    REG_WININ = 0;
    REG_WINOUT = 0;

    Text_LoadWindowTemplate(EVO_WINDOW_TEMPLATE);
    ResetPaletteFade();

    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 256;
    gBattle_BG3_Y = 0;

    Text_InitWindowWithTemplate(&gWindowTemplate_Contest_MoveDescription, EVO_WINDOW_TEMPLATE);
    gBattleEnvironment = BATTLE_ENVIRONMENT_PLAIN;

    InitBattleBgsVideo();
    LoadBattleTextboxAndBackground();
    ResetSpriteData();
    ScanlineEffect_Stop();
    ResetTasks();
    FreeAllSpritePalettes();

    gReservedSpritePaletteCount = 4;

    GetMonData(mon, MON_DATA_NICKNAME, name);
    StringCopy10(gStringVar1, name);
    StringCopy(gStringVar2, &gSpeciesNames[0][0] + speciesToEvolve * EVO_SPECIES_NAME_SIZE);

    // preEvo sprite
    currSpecies = GetMonData(mon, MON_DATA_SPECIES);
    TiD = GetMonData(mon, MON_DATA_OT_ID);
    PiD = GetMonData(mon, MON_DATA_PERSONALITY);
    DecompressPicFromTable_2(&gMonFrontPicTable[currSpecies],
                             gMonFrontPicCoords[currSpecies].coords,
                             gMonFrontPicCoords[currSpecies].y_offset,
                             (void*)EWRAM,
                             gMonSpriteGfx_Sprite_ptr[1], currSpecies);
    pokePal = (void*) GetMonSpritePalStructFromOtIdPersonality(currSpecies, TiD, PiD);
    LoadCompressedPalette(*pokePal, 0x110, 0x20);

    SetMultiuseSpriteTemplateToPokemon(currSpecies, 1);
    gCreatingSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoInfo.preEvoSpriteID = ID = CreateSprite(&gCreatingSpriteTemplate, 120, 64, 30);

    gSprites[ID].callback = nullsub_37;
    gSprites[ID].oam.paletteNum = 1;
    gSprites[ID].invisible = TRUE;

    // postEvo sprite
    DecompressPicFromTable_2(&gMonFrontPicTable[speciesToEvolve],
                             gMonFrontPicCoords[speciesToEvolve].coords,
                             gMonFrontPicCoords[speciesToEvolve].y_offset,
                             (void*)EWRAM,
                             gMonSpriteGfx_Sprite_ptr[3], speciesToEvolve);
    pokePal = (void*) GetMonSpritePalStructFromOtIdPersonality(speciesToEvolve, TiD, PiD);
    LoadCompressedPalette(*pokePal, 0x120, 0x20);

    SetMultiuseSpriteTemplateToPokemon(speciesToEvolve, 3);
    gCreatingSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoInfo.postEvoSpriteID = ID = CreateSprite(&gCreatingSpriteTemplate, 120, 64, 30);
    gSprites[ID].callback = nullsub_37;
    gSprites[ID].oam.paletteNum = 2;
    gSprites[ID].invisible = TRUE;

    LoadEvoSparkleSpriteAndPal();

    sEvoInfo.evoTaskID = ID = CreateTask(Task_EvolutionScene, 0);
    gTasks[ID].tState = 0;
    gTasks[ID].tPreEvoSpecies = currSpecies;
    gTasks[ID].tPostEvoSpecies = speciesToEvolve;
    gTasks[ID].tMonPtrLo = (u32)(mon);
    gTasks[ID].tMonPtrHi = (u32)(mon) >> 0x10;
    gTasks[ID].tCanStop = canStopEvo;
    gTasks[ID].tLearnsFirstMove = TRUE;
    gTasks[ID].tEvoWasStopped = FALSE;
    gTasks[ID].tPartyID = partyID;

    memcpy((void *)(EWRAM + 0x9000), &gPlttBufferUnfaded[0x20], 0x60);

    REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_1D_MAP;
    SetHBlankCallback(EvoDummyFunc);
    SetVBlankCallback(VBlankCB_EvolutionScene);
    m4aMPlayAllStop();
    SetMainCallback2(CB2_EvolutionSceneUpdate);
}

static void CB2_EvolutionSceneLoadGraphics(void)
{
    u8 ID;
    const struct CompressedSpritePalette** pokePal;
    u16 postEvoSpecies;
    u32 TiD, PiD;
    struct Pokemon* Mon = &gPlayerParty[gTasks[sEvoInfo.evoTaskID].tPartyID];

    postEvoSpecies = gTasks[sEvoInfo.evoTaskID].tPostEvoSpecies;
    TiD = GetMonData(Mon, MON_DATA_OT_ID);
    PiD = GetMonData(Mon, MON_DATA_PERSONALITY);

    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);
    CpuFill32(0, (void*)(VRAM), VRAM_SIZE);

    REG_MOSAIC = 0;
    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WIN1H = 0;
    REG_WIN1V = 0;
    REG_WININ = 0;
    REG_WINOUT = 0;
    Text_LoadWindowTemplate(EVO_WINDOW_TEMPLATE);
    ResetPaletteFade();
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 256;
    gBattle_BG3_Y = 0;

    Text_InitWindowWithTemplate(&gWindowTemplate_Contest_MoveDescription, EVO_WINDOW_TEMPLATE);
    gBattleEnvironment = BATTLE_ENVIRONMENT_PLAIN;

    InitBattleBgsVideo();
    LoadBattleTextboxAndBackground();
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 4;

    DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                             gMonFrontPicCoords[postEvoSpecies].coords,
                             gMonFrontPicCoords[postEvoSpecies].y_offset,
                             (void*)EWRAM,
                             gMonSpriteGfx_Sprite_ptr[3], postEvoSpecies);
    pokePal = (void*) GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, TiD, PiD);
    LoadCompressedPalette(*pokePal, 0x120, 0x20);

    SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, 3);
    gCreatingSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoInfo.postEvoSpriteID = ID = CreateSprite(&gCreatingSpriteTemplate, 120, 64, 30);

    gSprites[ID].callback = nullsub_37;
    gSprites[ID].oam.paletteNum = 2;

    REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_1D_MAP;
    SetHBlankCallback(EvoDummyFunc);
    SetVBlankCallback(VBlankCB_EvolutionScene);
    SetMainCallback2(CB2_EvolutionSceneUpdate);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
}

static void CB2_TradeEvolutionSceneLoadGraphics(void)
{
    struct Pokemon* Mon = &gPlayerParty[gTasks[sEvoInfo.evoTaskID].tPartyID];
    u16 postEvoSpecies = gTasks[sEvoInfo.evoTaskID].tPostEvoSpecies;

    switch (gMain.state)
    {
    case 0:
        REG_DISPCNT = 0;
        SetHBlankCallback(NULL);
        SetVBlankCallback(NULL);
        ResetSpriteData();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 4;
        gBattle_BG0_X = 0;
        gBattle_BG0_Y = 0;
        gBattle_BG1_X = 0;
        gBattle_BG1_Y = 0;
        gBattle_BG2_X = 0;
        gBattle_BG2_Y = 0;
        gBattle_BG3_X = 256;
        gBattle_BG3_Y = 0;
        gMain.state++;
        break;
    case 1:
        Text_LoadWindowTemplate(EVO_TRADE_WINDOW_TEMPLATE);
        Text_InitWindowWithTemplate((struct Window *)&gTradeRuntime->window, EVO_TRADE_WINDOW_TEMPLATE);
        gMain.state++;
        break;
    case 2:
        TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)&gTradeRuntime->window);
        EVO_TRADE_BASE_TILE_NUM(gTradeRuntime) = TextWindow_SetBaseTileNum(2);
        TextWindow_LoadStdFrameGraphics((struct TextPrinterWindow *)&gTradeRuntime->window);
        Menu_EraseScreen();
        ResetPaletteFade();
        gMain.state++;
        SetHBlankCallback(EvoDummyFunc);
        SetVBlankCallback(VBlankCB_TradeEvolutionScene);
        break;
    case 3:
        LoadTradeAnimGfx();
        gMain.state++;
        break;
    case 4:
        {
            const struct CompressedSpritePalette** pokePal;
            u32 TiD = GetMonData(Mon, MON_DATA_OT_ID);
            u32 PiD = GetMonData(Mon, MON_DATA_PERSONALITY);
            DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                                     gMonFrontPicCoords[postEvoSpecies].coords,
                                     gMonFrontPicCoords[postEvoSpecies].y_offset,
                                     (void*)EWRAM,
                                     gMonSpriteGfx_Sprite_ptr[3], postEvoSpecies);
            pokePal = (void*) GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, TiD, PiD);
            LoadCompressedPalette(*pokePal, 0x120, 0x20);
            gMain.state++;
        }
        break;
    case 5:
        {
            u8 ID;

            SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, 3);
            gCreatingSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
            sEvoInfo.postEvoSpriteID = ID = CreateSprite(&gCreatingSpriteTemplate, 120, 64, 30);

            gSprites[ID].callback = nullsub_37;
            gSprites[ID].oam.paletteNum = 2;
            gMain.state++;
        }
        break;
    case 6:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        SetMainCallback2(CB2_TradeEvolutionSceneUpdate);
        REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_1D_MAP;
        break;
    }
}

void TradeEvolutionScene(struct Pokemon* mon, u16 speciesToEvolve, u8 preEvoSpriteID, u8 partyID)
{
    u8 name[20];
    u16 currSpecies;
    u32 TiD, PiD;
    const struct CompressedSpritePalette** pokePal;
    u8 ID;

    GetMonData(mon, MON_DATA_NICKNAME, name);
    StringCopy10(gStringVar1, name);
    StringCopy(gStringVar2, &gSpeciesNames[0][0] + speciesToEvolve * EVO_SPECIES_NAME_SIZE);

    gAffineAnimsDisabled = TRUE;

    // preEvo sprite
    currSpecies = GetMonData(mon, MON_DATA_SPECIES);
    PiD = GetMonData(mon, MON_DATA_PERSONALITY);
    TiD = GetMonData(mon, MON_DATA_OT_ID);
    sEvoInfo.preEvoSpriteID = preEvoSpriteID;
    DecompressPicFromTable_2(&gMonFrontPicTable[speciesToEvolve],
                             gMonFrontPicCoords[speciesToEvolve].coords,
                             gMonFrontPicCoords[speciesToEvolve].y_offset,
                             (void*)EWRAM,
                             gMonSpriteGfx_Sprite_ptr[1], speciesToEvolve);
    pokePal = (void*) GetMonSpritePalStructFromOtIdPersonality(speciesToEvolve, TiD, PiD);
    LoadCompressedPalette(*pokePal, 0x120, 0x20);

    SetMultiuseSpriteTemplateToPokemon(speciesToEvolve, 1);
    gCreatingSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoInfo.postEvoSpriteID = ID = CreateSprite(&gCreatingSpriteTemplate, 120, 64, 30);

    gSprites[ID].callback = nullsub_37;
    gSprites[ID].oam.paletteNum = 2;
    gSprites[ID].invisible = TRUE;

    LoadEvoSparkleSpriteAndPal();

    sEvoInfo.evoTaskID = ID = CreateTask(Task_TradeEvolutionScene, 0);
    gTasks[ID].tState = 0;
    gTasks[ID].tPreEvoSpecies = currSpecies;
    gTasks[ID].tPostEvoSpecies = speciesToEvolve;
    gTasks[ID].tMonPtrLo = (u32)(mon);
    gTasks[ID].tMonPtrHi = (u32)(mon) >> 0x10;
    gTasks[ID].tLearnsFirstMove = TRUE;
    gTasks[ID].tEvoWasStopped = FALSE;
    gTasks[ID].tPartyID = partyID;

    SetMainCallback2(CB2_TradeEvolutionSceneUpdate);
}

static void CB2_EvolutionSceneUpdate(void)
{
    AnimateSprites();
    BuildOamBuffer();
    Text_UpdateWindowInBattle(&gWindowTemplate_Contest_MoveDescription);
    UpdatePaletteFade();
    RunTasks();
}

static void CB2_TradeEvolutionSceneUpdate(void)
{
    AnimateSprites();
    BuildOamBuffer();
    Text_UpdateWindow((struct Window *)&gTradeRuntime->window);
    UpdatePaletteFade();
    RunTasks();
}

static void CreateShedinja(u16 preEvoSpecies, struct Pokemon* mon)
{
    u32 data = 0;

    if (gEvolutionTable[preEvoSpecies][0].method == EVO_LEVEL_NINJASK && gPlayerPartyCount < 6)
    {
        s32 i;

        CopyMon(&gPlayerParty[gPlayerPartyCount], mon, sizeof(struct Pokemon));
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_SPECIES, (void*)&gEvolutionTable[preEvoSpecies][1].targetSpecies);
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_NICKNAME,
                   (void*)(&gSpeciesNames[0][0] + gEvolutionTable[preEvoSpecies][1].targetSpecies * EVO_SPECIES_NAME_SIZE));
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_HELD_ITEM, (void*)&data);
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_MARKINGS, (void*)&data);
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_10, (void*)&data);
        for (i = MON_DATA_COOL_RIBBON; i < MON_DATA_COOL_RIBBON + 5; i++)
            SetMonData(&gPlayerParty[gPlayerPartyCount], i, (void*)&data);
        for (i = MON_DATA_CHAMPION_RIBBON; i <= MON_DATA_EVENT_LEGAL; i++)
            SetMonData(&gPlayerParty[gPlayerPartyCount], i, (void*)&data);
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_STATUS, (void*)&data);
        data = 0xFF;
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_MAIL, (void*)&data);

        CalculateMonStats(&gPlayerParty[gPlayerPartyCount]);
        CalculatePlayerPartyCount();

        GetSetPokedexFlag(SpeciesToNationalPokedexNum(gEvolutionTable[preEvoSpecies][1].targetSpecies), 2);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(gEvolutionTable[preEvoSpecies][1].targetSpecies), 3);
    }
}

static void Task_EvolutionScene(u8 taskID)
{
    u32 var;
    struct Pokemon* mon = (struct Pokemon*)(gTasks[taskID].tMonPtrLo | (gTasks[taskID].tMonPtrHi << 0x10));

    // check if B Button was held, so the evolution gets stopped
    if (gMain.heldKeys == B_BUTTON && gTasks[taskID].tState == 8 && gTasks[taskID].tBits & TASK_BIT_CAN_STOP)
    {
        gTasks[taskID].tState = 16;
        if (gTasks[sEvoGraphicsTaskID].isActive)
            gTasks[sEvoGraphicsTaskID].EvoGraphicsTaskEvoStop = TRUE;
    }
    switch (gTasks[taskID].tState)
    {
    case 0:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        gSprites[sEvoInfo.preEvoSpriteID].invisible = FALSE;
        gTasks[taskID].tState++;
        break;
    case 1: // print 'whoa, poke is evolving!!!' msg
        if (!gPaletteFade.active)
        {
            StringExpandPlaceholders(gStringVar4, gBattleText_StartEvo);
            Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gStringVar4, 144, 2, 15);
            gTasks[taskID].tState++;
        }
        break;
    case 2: // wait for string, play cry
        if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0)
        {
            PlayCry_Normal(gTasks[taskID].tPreEvoSpecies, 0);
            gTasks[taskID].tState++;
        }
        break;
    case 3: // wait for cry, play tu du SE
        if (IsCryFinished())
        {
            PlaySE(MUS_EVOLUTION_INTRO);
            gTasks[taskID].tState++;
        }
        break;
    case 4: // play evolution music and fade screen black
        if (!IsSEPlaying())
        {
            PlayNewMapMusic(MUS_EVOLUTION);
            gTasks[taskID].tState++;
            BeginNormalPaletteFade(0x1C, 4, 0, 16, RGB(0, 0, 0));
        }
        break;
    case 5: // after screen fade, preapre evo sparkles
        if (!gPaletteFade.active)
        {
            sEvoGraphicsTaskID = LaunchTask_PreEvoSparklesSet1(17);
            gTasks[taskID].tState++;
        }
        break;
    case 6: // another set of evo sparkles
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            gTasks[taskID].tState++;
            sEvoInfo.field_3 = 1;
            sEvoGraphicsTaskID = LaunchTask_PreEvoSparklesSet2();
        }
        break;
    case 7: // launch task that flashes pre evo with post evo sprites
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            sEvoGraphicsTaskID = CycleEvolutionMonSprite(sEvoInfo.preEvoSpriteID, sEvoInfo.postEvoSpriteID);
            gTasks[taskID].tState++;
        }
        break;
    case 8: // wait for the above task to finish
        if (--sEvoInfo.field_3 == 0)
        {
            sEvoInfo.field_3 = 3;
            if (!gTasks[sEvoGraphicsTaskID].isActive)
                gTasks[taskID].tState++;
        }
        break;
    case 9: // post evo sparkles
        sEvoGraphicsTaskID = LaunchTask_PostEvoSparklesSet1();
        gTasks[taskID].tState++;
        break;
    case 10:
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            sEvoGraphicsTaskID = LaunchTask_PostEvoSparklesSet2AndFlash(gTasks[taskID].tPostEvoSpecies);
            gTasks[taskID].tState++;
        }
        break;
    case 11: // play tu du sound after evolution
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            PlaySE(SE_EXP);
            gTasks[taskID].tState++;
        }
        break;
    case 12: // play poke cry after evolution and return screed to pre-fade state
        if (IsSEPlaying())
        {
            m4aMPlayAllStop();
            PlayCry_Normal(gTasks[taskID].tPostEvoSpecies, 0);
            memcpy(&gPlttBufferUnfaded[0x20], (void *)(EWRAM + 0x9000), 0x60);
            BeginNormalPaletteFade(0x1C, 0, 16, 0, RGB(0, 0, 0));
            gTasks[taskID].tState++;
        }
        break;
    case 13: // congratulations string and rename prompt
        if (IsCryFinished() && !gPaletteFade.active)
        {
            StringExpandPlaceholders(gStringVar4, gBattleText_FinishEvo);
            Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gStringVar4, 144, 2, 15);
            PlayBGM(MUS_EVOLVED);
            gTasks[taskID].tState++;
            SetMonData(mon, MON_DATA_SPECIES, (void*)(&gTasks[taskID].tPostEvoSpecies));
            CalculateMonStats(mon);
            EvolutionRenameMon(mon, gTasks[taskID].tPreEvoSpecies, gTasks[taskID].tPostEvoSpecies);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(gTasks[taskID].tPostEvoSpecies), 2);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(gTasks[taskID].tPostEvoSpecies), 3);
            IncrementGameStat(GAME_STAT_EVOLVED_POKEMON);
        }
        break;
    case 14: // check if it wants to learn a new move
        if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0)
        {
            var = MonTryLearningNewMove(mon, gTasks[taskID].tLearnsFirstMove);
            if (var != 0 && !gTasks[taskID].tEvoWasStopped)
            {
                u8 text[20];

                Overworld_PlaySpecialMapMusic();
                gTasks[taskID].tBits |= TASK_BIT_LEARN_MOVE;
                gTasks[taskID].tLearnsFirstMove = FALSE;
                gTasks[taskID].tLearnMoveState = 0;
                GetMonData(mon, MON_DATA_NICKNAME, text);
                StringCopy10(gBattleTextBuff1, text);
                if (var == 0xFFFF) // no place to learn it
                    gTasks[taskID].tState = 21;
                else if (var == 0xFFFE) // it already knows that move
                    break;
                else
                    gTasks[taskID].tState = 19; // has less than 4 moves, so it's been learned
            }
            else // no move to learn
            {
                BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
                gTasks[taskID].tState++;
            }
        }
        break;
    case 15: // task has finished, return
        if (!gPaletteFade.active)
        {
            if (!(gTasks[taskID].tBits & TASK_BIT_LEARN_MOVE))
                Overworld_PlaySpecialMapMusic();
            if (!gTasks[taskID].tEvoWasStopped)
                CreateShedinja(gTasks[taskID].tPreEvoSpecies, mon);
            DestroyTask(taskID);
            SetMainCallback2(gCB2_AfterEvolution);
        }
        break;
    case 16: // evolution has been canceled, stop music and re-fade palette
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            m4aMPlayAllStop();
            BeginNormalPaletteFade(0x6001C, 0, 16, 0, RGB(31, 31, 31));
            gTasks[taskID].tState++;
        }
        break;
    case 17: // play cry of the pokemon trying to evolve again, evolution has been stopped
        if (!gPaletteFade.active)
        {
            PlayCry_Normal(gTasks[taskID].tPreEvoSpecies, 0);
            gTasks[taskID].tState++;
        }
        break;
    case 18: // after the cry, print the string 'WHOA IT DID NOT EVOLVE!!!'
        if (IsCryFinished())
        {
            StringExpandPlaceholders(gStringVar4, gBattleText_StopEvo);
            Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gStringVar4, 144, 2, 15);
            gTasks[taskID].tEvoWasStopped = TRUE;
            gTasks[taskID].tState = 14;
        }
        break;
    case 19: // pokemon learned a new move, print string and play a fanfare
        if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0 && !IsSEPlaying())
        {
            HandleBYTE16();
            PlayFanfare(MUS_LEVEL_UP);
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[3]);
            Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
            gTasks[taskID].tLearnsFirstMove = 0x40; // re-used as a counter
            gTasks[taskID].tState++;
        }
        break;
    case 20: // wait a bit and check if can learn another move
        if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0 && !IsSEPlaying() && --gTasks[taskID].tLearnsFirstMove == 0)
            gTasks[taskID].tState = 14;
        break;
    case 21: // try to learn a new move
        switch (gTasks[taskID].tLearnMoveState)
        {
        case 0:
            if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0 && !IsSEPlaying())
            {
                HandleBYTE16();
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[4]);
                Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskID].tLearnMoveState++;
            }
            break;
        case 1:
            if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[5]);
                Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskID].tLearnMoveState++;
            }
            break;
        case 2:
            if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) != 0)
                break;
            if (!IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[6]);
                Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskID].tData9 = 5;
                gTasks[taskID].tdata10 = 9;
                gTasks[taskID].tLearnMoveState++;
            }
        case 3:
            if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0 && !IsSEPlaying())
            {
                HandleStateBattlescriptCurrInstr(0x18, 8, 0x1D, 0xD, 0);
                Text_InitWindow(&gWindowTemplate_Contest_MoveDescription, gBattleText_YesNo, 0x100, 0x1A, 0x9);
                Text_PrintWindow8002F44(&gWindowTemplate_Contest_MoveDescription);
                gTasks[taskID].tLearnMoveState++;
                sEvoCursorPos = 0;
                InitBattleCommunication();
            }
            break;
        case 4:
            if (JOY_NEW(DPAD_UP) && sEvoCursorPos != 0)
            {
                PlaySE(SE_SELECT);
                nullsub_6();
                sEvoCursorPos = 0;
                InitBattleCommunication();
            }
            if (JOY_NEW(DPAD_DOWN) && sEvoCursorPos == 0)
            {
                PlaySE(SE_SELECT);
                nullsub_6();
                sEvoCursorPos = 1;
                InitBattleCommunication();
            }
            if (JOY_NEW(A_BUTTON))
            {
                HandleStateBattlescriptCurrInstr(0x18, 8, 0x1D, 0xD, 1);
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[292]);
                Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
                PlaySE(SE_SELECT);
                if (sEvoCursorPos != 0)
                    gTasks[taskID].tLearnMoveState = gTasks[taskID].tdata10;
                else
                {
                    gTasks[taskID].tLearnMoveState = gTasks[taskID].tData9;
                    if (gTasks[taskID].tLearnMoveState == 5)
                        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
                }
            }
            if (JOY_NEW(B_BUTTON))
            {
                HandleStateBattlescriptCurrInstr(0x18, 8, 0x1D, 0xD, 1);
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[292]);
                Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
                PlaySE(SE_SELECT);
                gTasks[taskID].tLearnMoveState = gTasks[taskID].tdata10;
            }
            break;
        case 5:
            if (!gPaletteFade.active)
            {
                ShowSelectMovePokemonSummaryScreen(gPlayerParty, gTasks[taskID].tPartyID,
                            gPlayerPartyCount - 1, CB2_EvolutionSceneLoadGraphics,
                            gMoveToLearn);
                gTasks[taskID].tLearnMoveState++;
            }
            break;
        case 6:
            if (!gPaletteFade.active && gMain.callback2 == CB2_EvolutionSceneUpdate)
            {
                var = GetMoveIndex(); // moveID
                if (var == 4)
                    gTasks[taskID].tLearnMoveState = 9;
                else
                {
                    u16 move = GetMonData(mon, var + MON_DATA_MOVE1);
                    if (IsHMMove2(move))
                    {
                        BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[307]);
                        Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription,
                            gDisplayedStringBattle,
                            144,
                            2,
                            15);
                        gTasks[taskID].tLearnMoveState = 11;
                    }
                    else
                    {
                        gBattleTextBuff2[0] = 0xFD;
                        gBattleTextBuff2[1] = 2;
                        gBattleTextBuff2[2] = move;
                        gBattleTextBuff2[3] = (move & 0xFF00) >> 8;
                        gBattleTextBuff2[4] = EOS;
                        RemoveMonPPBonus(mon, var);
                        SetMonMoveSlot(mon, gMoveToLearn, var);
                        BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[207]);
                        Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription,
                            gDisplayedStringBattle,
                            144,
                            2,
                            15);
                        gTasks[taskID].tLearnMoveState++;
                    }
                }
            }
            break;
        case 7:
            if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[7]);
                Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskID].tLearnMoveState++;
            }
            break;
        case 8:
            if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[208]);
                Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskID].tState = 19;
            }
            break;
        case 9:
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[8]);
            Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
            gTasks[taskID].tData9 = 10;
            gTasks[taskID].tdata10 = 0;
            gTasks[taskID].tLearnMoveState = 3;
            break;
        case 10:
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[9]);
            Contest_StartTextPrinter(&gWindowTemplate_Contest_MoveDescription, gDisplayedStringBattle, 144, 2, 15);
            gTasks[taskID].tState = 14;
            break;
        case 11:
            if (EVO_WINDOW_STATE(&gWindowTemplate_Contest_MoveDescription) == 0 && !IsSEPlaying())
                gTasks[taskID].tLearnMoveState = 5;
            break;
        }
        break;
    }
}

static void Task_TradeEvolutionScene(u8 taskID)
{
    u32 var;
    struct Pokemon* mon = (struct Pokemon*)(gTasks[taskID].tMonPtrLo | (gTasks[taskID].tMonPtrHi << 0x10));

    switch (gTasks[taskID].tState)
    {
    case 0:
        StringExpandPlaceholders(gStringVar4, gBattleText_StartEvo);
        Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
            gStringVar4,
            EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
            2,
            15);
        gTasks[taskID].tState++;
        break;
    case 1:
        if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0)
        {
            PlayCry_Normal(gTasks[taskID].tPreEvoSpecies, 0);
            gTasks[taskID].tState++;
        }
        break;
    case 2:
        if (IsCryFinished())
        {
            m4aSongNumStop(MUS_EVOLUTION);
            PlaySE(MUS_EVOLUTION_INTRO);
            gTasks[taskID].tState++;
        }
        break;
    case 3:
        if (!IsSEPlaying())
        {
            PlayBGM(MUS_EVOLUTION);
            gTasks[taskID].tState++;
            BeginNormalPaletteFade(0x1C, 4, 0, 16, RGB(0, 0, 0));
        }
        break;
    case 4:
        if (!gPaletteFade.active)
        {
            REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_1D_MAP;
            sEvoGraphicsTaskID = LaunchTask_PreEvoSparklesSet1(17);
            gTasks[taskID].tState++;
        }
        break;
    case 5:
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            gTasks[taskID].tState++;
            sEvoInfo.field_3 = 1;
            sEvoGraphicsTaskID = LaunchTask_PreEvoSparklesSet2();
        }
        break;
    case 6:
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            sEvoGraphicsTaskID = CycleEvolutionMonSprite(sEvoInfo.preEvoSpriteID, sEvoInfo.postEvoSpriteID);
            gTasks[taskID].tState++;
        }
        break;
    case 7:
        if (--sEvoInfo.field_3 == 0)
        {
            sEvoInfo.field_3 = 3;
            if (!gTasks[sEvoGraphicsTaskID].isActive)
                gTasks[taskID].tState++;
        }
        break;
    case 8:
        sEvoGraphicsTaskID = LaunchTask_PostEvoSparklesSet1();
        gTasks[taskID].tState++;
        break;
    case 9:
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            sEvoGraphicsTaskID = LaunchTask_PostEvoSparklesSet2AndFlash_Trade(gTasks[taskID].tPostEvoSpecies);
            gTasks[taskID].tState++;
        }
        break;
    case 10:
        if (!gTasks[sEvoGraphicsTaskID].isActive)
        {
            PlaySE(SE_EXP);
            gTasks[taskID].tState++;
        }
        break;
    case 11:
        if (IsSEPlaying())
        {
            PlayCry_Normal(gTasks[taskID].tPostEvoSpecies, 0);
            memcpy(&gPlttBufferUnfaded[0x20], (void *)(EWRAM + 0x9000), 0x60);
            BeginNormalPaletteFade(0x1, 0, 16, 0, RGB(0, 0, 0));
            gTasks[taskID].tState++;
        }
        break;
    case 12:
        if (IsCryFinished() && !gPaletteFade.active)
        {
            StringExpandPlaceholders(gStringVar4, gBattleText_FinishEvo);
            Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                gStringVar4,
                EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                2,
                15);
            PlayFanfare(MUS_EVOLVED);
            gTasks[taskID].tState++;
            SetMonData(mon, MON_DATA_SPECIES, (void*)(&gTasks[taskID].tPostEvoSpecies));
            CalculateMonStats(mon);
            EvolutionRenameMon(mon, gTasks[taskID].tPreEvoSpecies, gTasks[taskID].tPostEvoSpecies);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(gTasks[taskID].tPostEvoSpecies), 2);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(gTasks[taskID].tPostEvoSpecies), 3);
            IncrementGameStat(GAME_STAT_EVOLVED_POKEMON);
        }
        break;
    case 13:
        if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && IsFanfareTaskInactive() == TRUE)
        {
            var = MonTryLearningNewMove(mon, gTasks[taskID].tLearnsFirstMove);
            if (var != 0 && !gTasks[taskID].tEvoWasStopped)
            {
                u8 text[20];

                gTasks[taskID].tBits |= TASK_BIT_LEARN_MOVE;
                gTasks[taskID].tLearnsFirstMove = FALSE;
                gTasks[taskID].tLearnMoveState = 0;
                GetMonData(mon, MON_DATA_NICKNAME, text);
                StringCopy10(gBattleTextBuff1, text);
                if (var == 0xFFFF)
                    gTasks[taskID].tState = 17;
                else if (var == 0xFFFE)
                    break;
                else
                    gTasks[taskID].tState = 15;
            }
            else
            {
                PlayBGM(MUS_EVOLUTION);
                Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                    gOtherText_LinkStandby2,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                    2,
                    15);
                gTasks[taskID].tState++;
            }
        }
        break;
    case 14:
        if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0)
        {
            DestroyTask(taskID);
            SetMainCallback2(gCB2_AfterEvolution);
        }
        break;
    case 15:
        if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && !IsSEPlaying())
        {
            HandleBYTE16();
            PlayFanfare(MUS_LEVEL_UP);
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[3]);
            Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                gDisplayedStringBattle,
                EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                2,
                15);
            gTasks[taskID].tLearnsFirstMove = 0x40; // re-used as a counter
            gTasks[taskID].tState++;
        }
        break;
    case 16:
        if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && IsFanfareTaskInactive() == TRUE && --gTasks[taskID].tLearnsFirstMove == 0)
            gTasks[taskID].tState = 13;
        break;
    case 17:
        switch (gTasks[taskID].tLearnMoveState)
        {
        case 0:
            if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && !IsSEPlaying())
            {
                HandleBYTE16();
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[4]);
                Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                    gDisplayedStringBattle,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                    2,
                    15);
                gTasks[taskID].tLearnMoveState++;
            }
            break;
        case 1:
            if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[5]);
                Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                    gDisplayedStringBattle,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                    2,
                    15);
                gTasks[taskID].tLearnMoveState++;
            }
            break;
        case 2:
            if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) != 0)
                break;
            if (!IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[6]);
                Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                    gDisplayedStringBattle,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                    2,
                    15);
                gTasks[taskID].tData9 = 5;
                gTasks[taskID].tdata10 = 9;
                gTasks[taskID].tLearnMoveState++;
            }
        case 3:
            if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && !IsSEPlaying())
            {
                TextWindow_DrawStdFrame((struct TextPrinterWindow *)&gTradeRuntime->window, 24, 8, 29, 13);
                sEvoCursorPos = 0;
                Text_InitWindow((struct Window *)&gTradeRuntime->window, sTradeTextBase, EVO_TRADE_BASE_TILE_NUM(gTradeRuntime) + 128, 26, 9);
                Text_PrintWindow8002F44((struct Window *)&gTradeRuntime->window);
                PrintTradeYesNoPrompt();
                gTasks[taskID].tLearnMoveState++;
                sEvoCursorPos = 0;
            }
            break;
        case 4:
            if (JOY_NEW(DPAD_UP) && sEvoCursorPos != 0)
            {
                PlaySE(SE_SELECT);
                PrintTradeYesNoMessage();
                sEvoCursorPos = 0;
                PrintTradeYesNoPrompt();
            }
            if (JOY_NEW(DPAD_DOWN) && sEvoCursorPos == 0)
            {
                PlaySE(SE_SELECT);
                PrintTradeYesNoMessage();
                sEvoCursorPos = 1;
                PrintTradeYesNoPrompt();
            }
            if (JOY_NEW(A_BUTTON))
            {
                Text_EraseWindowRect((struct Window *)&gTradeRuntime->window, 0x18, 8, 0x1D, 0xD);
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[292]);
                Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                    gDisplayedStringBattle,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                    2,
                    15);
                PlaySE(SE_SELECT);
                if (sEvoCursorPos != 0)
                    gTasks[taskID].tLearnMoveState = gTasks[taskID].tdata10;
                else
                {
                    gTasks[taskID].tLearnMoveState = gTasks[taskID].tData9;
                    if (gTasks[taskID].tLearnMoveState == 5)
                        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
                }
            }
            if (JOY_NEW(B_BUTTON))
            {
                Text_EraseWindowRect((struct Window *)&gTradeRuntime->window, 0x18, 8, 0x1D, 0xD);
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[292]);
                Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                    gDisplayedStringBattle,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                    2,
                    15);
                PlaySE(SE_SELECT);
                gTasks[taskID].tLearnMoveState = gTasks[taskID].tdata10;
            }
            break;
        case 5:
            if (!gPaletteFade.active)
            {
                ShowSelectMovePokemonSummaryScreen(gPlayerParty, gTasks[taskID].tPartyID,
                            gPlayerPartyCount - 1, CB2_TradeEvolutionSceneLoadGraphics,
                            gMoveToLearn);
                gTasks[taskID].tLearnMoveState++;
            }
            break;
        case 6:
            if (!gPaletteFade.active && gMain.callback2 == CB2_TradeEvolutionSceneUpdate)
            {
                var = GetMoveIndex(); // moveID
                if (var == 4)
                    gTasks[taskID].tLearnMoveState = 9;
                else
                {
                    u16 move = GetMonData(mon, var + MON_DATA_MOVE1);
                    if (IsHMMove2(move))
                    {
                        BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[307]);
                        Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                            gDisplayedStringBattle,
                            EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                            2,
                            15);
                        gTasks[taskID].tLearnMoveState = 11;
                    }
                    else
                    {
                        gBattleTextBuff2[0] = 0xFD;
                        gBattleTextBuff2[1] = 2;
                        gBattleTextBuff2[2] = move;
                        gBattleTextBuff2[3] = (move & 0xFF00) >> 8;
                        gBattleTextBuff2[4] = EOS;
                        RemoveMonPPBonus(mon, var);
                        SetMonMoveSlot(mon, gMoveToLearn, var);
                        BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[207]);
                        Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                            gDisplayedStringBattle,
                            EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                            2,
                            15);
                        gTasks[taskID].tLearnMoveState++;
                    }
                }
            }
            break;
        case 7:
            if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[7]);
                Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                    gDisplayedStringBattle,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                    2,
                    15);
                gTasks[taskID].tLearnMoveState++;
            }
            break;
        case 8:
            if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[208]);
                Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                    gDisplayedStringBattle,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                    2,
                    15);
                gTasks[taskID].tState = 15;
            }
            break;
        case 9:
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[8]);
            Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                gDisplayedStringBattle,
                EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                2,
                15);
            gTasks[taskID].tData9 = 10;
            gTasks[taskID].tdata10 = 0;
            gTasks[taskID].tLearnMoveState = 3;
            break;
        case 10:
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[9]);
            Contest_StartTextPrinter((struct Window *)&gTradeRuntime->window,
                gDisplayedStringBattle,
                EVO_TRADE_BASE_TILE_NUM(gTradeRuntime),
                2,
                15);
            gTasks[taskID].tState = 13;
            break;
        case 11:
            if (EVO_WINDOW_STATE((struct Window *)&gTradeRuntime->window) == 0 && !IsSEPlaying())
                gTasks[taskID].tLearnMoveState = 5;
            break;
        }
        break;
    }
}

/*
DizzyEgg, 27.08.2017
NOTE:
    Functions below are all unused.
    What's more, they do NOT exist in Emerald.
    That's why I think there is no reason to decompile those,
    as they probably were prototypes for the evolution
    functions.
*/

/*
void InitEvolutionMonAnimation(u8 *a, u8 *b)
{
    //u8 *sp0 = a;
    //u8 *sp4 = b;
#define sp0 a
#define sp4 b
    s32 sp8;
    s32 spC = 0;
    u32 sp10 = 0;
    s32 sp14;
    s32 r6;
    u32 r8;

    for (sp8 = 0; sp8 < 64; sp8++)
    {
        sEvoInfo.unk84[sp8] = 0;
        sEvoInfo.round1Points[sp8] = 0;
        sEvoInfo.unk44[sp8] = 0;
        for (r6 = 0; r6 < 32; r6++)
        {
            sEvoInfo.unk10C4[sp8][r6] = 0;
            sEvoInfo.unk18C4[sp8][r6] = 0;
            sEvoInfo.unk20C4[sp8][r6] = 0;
            sEvoInfo.unk28C4[sp8][r6] = 0;
            sEvoInfo.unkC4[sp8][r6] = 0;
            sEvoInfo.unk8C4[sp8][r6] = 0;
            sEvoInfo.unk30C4[sp8][r6] = 0;
            sEvoInfo.unk38C4[sp8][r6] = 0;

            sEvoInfo.unk60C4[sp8][r6] = 0;
            sEvoInfo.unk70C4[sp8][r6] = 0;
            sEvoInfo.unk80C4[sp8][r6] = 0;
            sEvoInfo.unk90C4[sp8][r6] = 0;
        }
    }

    sEvoInfo.unkA0C4 = 64;
    r8 = 0;
    for (sp8 = 0; sp8 < 64; sp8++)
    {
        //_08113C32
        u32 r3 = 0;
        u8 *r2 = sp0 + r8;

        for (r6 = 0; r6 < 64; r6++)
        {
            sEvoInfo.unk40C4[sp8][r6 >> 1] = r2;
            switch (r3)
            {
            case 0:
                switch (r6 & 1)
                {
                case 0:
                    if (*r2 & 0xF)
                    {
                        sEvoInfo.unk10C4[sp8][sEvoInfo.round1Points[sp8]] = r6;
                        r3 = 1;
                    }
                    break;
                case 1:
                    if (*r2 & 0xF0)
                    {
                        sEvoInfo.unk10C4[sp8][sEvoInfo.round1Points[sp8]] = r6;
                        r3 = 1;
                    }
                    break;
                }
                break;
            case 1:
                switch (r6 & r3)
                {
                 case 0:
                    if (*r2 & 0xF)
                    {
                        sEvoInfo.unk18C4[sp8][sEvoInfo.round1Points[sp8]] = r6 - 1;
                        sEvoInfo.round1Points[sp8]++;
                        r3 = 0;
                    }
                    break;
                case 1:
                    if (*r2 & 0xF0)
                    {
                        sEvoInfo.unk18C4[sp8][sEvoInfo.round1Points[sp8]] = r6 - 1;
                        sEvoInfo.round1Points[sp8]++;
                        r3 = 0;
                    }
                    break;
                }
            }
            //if (!((r6 + 1) & 7))
            if ((r6 + 1) % 8 == 0)
                r2 += 0x1D;
            else if (r6 & 1)
                r2 += 1;
        }
        if (r3)
        {
            sEvoInfo.unk18C4[sp8][sEvoInfo.round1Points[sp8]] = r6;
            sEvoInfo.round1Points[sp8]++;
        }
        //_08113D26
        if (!((sp8 + 1) & 7))
            r8 += 0xE4;
        else
            r8 += 4;
    }
    //_08113D4A
    r8 = 0;
    for (sp8 = 0; sp8 < 64; sp8++)
    {
        //_08113D6A
        u32 r3 = 0;
        u8 *r2 = sp4 + r8;

        for (r6 = 0; r6 < 64; r6++)
        {
            switch (r3)
            {
            case 0:
                switch (r6 & 1)
                {
                case 0:
                    if (*r2 & 0xF)
                    {
                        sEvoInfo.unk20C4[sp8][sEvoInfo.unk44[sp8]] = r6;
                        r3 = 1;
                    }
                    break;
                case 1:
                    if (*r2 & 0xF0)
                    {
                        sEvoInfo.unk20C4[sp8][sEvoInfo.unk44[sp8]] = r6;
                        r3 = 1;
                    }
                    break;
                }
                break;
            case 1:
                switch (r6 & r3)
                {
                 case 0:
                    if (*r2 & 0xF)
                    {
                        sEvoInfo.unk28C4[sp8][sEvoInfo.unk44[sp8]] = r6 - 1;
                        sEvoInfo.unk44[sp8]++;
                        r3 = 0;
                    }
                    break;
                case 1:
                    if (*r2 & 0xF0)
                    {
                        sEvoInfo.unk28C4[sp8][sEvoInfo.unk44[sp8]] = r6 - 1;
                        sEvoInfo.unk44[sp8]++;
                        r3 = 0;
                    }
                    break;
                }
            }
            //_08113DE4
            if (!((r6 + 1) & 7))
                r2 += 0x1D;
            else if (r6 & 1)
                r2 += 1;

        }
        if (r3)
        {
            sEvoInfo.unk28C4[sp8][sEvoInfo.unk44[sp8]] = r6;
            sEvoInfo.unk44[sp8]++;
        }
        //if (!((sp8 + 1) & 7))
        if ((sp8 + 1) % 8 == 0)
            r8 += 0xE4;
        else
            r8 += 4;
    }

    for (sp8 = 0; sp8 < 0x40; sp8++)  //_08113E3A
    {
        if (sEvoInfo.round1Points[sp8] < sEvoInfo.unk44[sp8])
        {
            for (spC = 0; spC < sEvoInfo.round1Points[sp8]; spC++)
            {
                sp14 = 0x100;

                for (r6 = 0; r6 < sEvoInfo.unk44[sp8]; r6++)
                {
                    s32 r3;

                    //_08113EA4
                    if (sEvoInfo.unk10C4[sp8][spC] > sEvoInfo.unk20C4[sp8][r6])
                        r3 = sEvoInfo.unk10C4[sp8][spC] - sEvoInfo.unk20C4[sp8][r6];
                    else
                        r3 = sEvoInfo.unk20C4[sp8][r6] - sEvoInfo.unk10C4[sp8][spC];

                    if (sEvoInfo.unk18C4[sp8][spC] > sEvoInfo.unk28C4[sp8][spC])
                        r3 += sEvoInfo.unk18C4[sp8][spC] - sEvoInfo.unk28C4[sp8][spC];
                    else
                        r3 += sEvoInfo.unk28C4[sp8][spC] - sEvoInfo.unk18C4[sp8][spC];

                    if (sp14 >= r3 && sEvoInfo.unkC4[sp8][r6] == 0 && sEvoInfo.unk8C4[sp8][r6] == 0)
                    {
                        sp10 = r6;
                        sp14 = r3;
                    }
                }
                //_08113F3E
                InitEvoInfo(spC, sp10, sp8);
            }
            //_08113F54

            for (r6 = 0; r6 < sEvoInfo.unk44[sp8]; r6++)
            {
                if (sEvoInfo.unkC4[sp8][r6] == 0 && sEvoInfo.unk8C4[sp8][r6] == 0)
                    InitEvoInfoInitialize(r6, sp8);
            }
        }
        //_08113F9E
        if (sEvoInfo.round1Points[sp8] == sEvoInfo.unk44[sp8])
        {
            for (r6 = 0; r6 < sEvoInfo.round1Points[sp8]; r6++)
                InitEvoInfo(r6, r6, sp8);
        }
        //_08113FCC
        if (sEvoInfo.round1Points[sp8] > sEvoInfo.unk44[sp8])
        {
            for (sp10 = 0; sp10 < sEvoInfo.unk44[sp8]; sp10++)
            {
                sp14 = 0x100;

                for (r6 = 0; r6 < sEvoInfo.round1Points[sp8]; r6++)
                {
                    s32 r3;

                    if (sEvoInfo.unk10C4[sp8][r6] > sEvoInfo.unk20C4[sp8][sp10])
                        r3 = sEvoInfo.unk10C4[sp8][r6] - sEvoInfo.unk20C4[sp8][sp10];
                    else
                        r3 = sEvoInfo.unk20C4[sp8][sp10] - sEvoInfo.unk10C4[sp8][r6];

                    if (sEvoInfo.unk18C4[sp8][r6] > sEvoInfo.unk28C4[sp8][sp10])
                        r3 += sEvoInfo.unk18C4[sp8][r6] - sEvoInfo.unk28C4[sp8][sp10];
                    else
                        r3 += sEvoInfo.unk28C4[sp8][sp10] - sEvoInfo.unk18C4[sp8][r6];

                    //r3 = abs(sEvoInfo.unk10C4[sp8][r6] - sEvoInfo.unk20C4[sp8][sp10]);
                    //r3 += abs(sEvoInfo.unk18C4[sp8][r6] - sEvoInfo.unk28C4[sp8][sp10]);

                    if (sp14 > r3 && sEvoInfo.unkC4[sp8][r6] == 0)
                    {
                        spC = r6;
                        sp14 = r3;
                    }
                }
                //_081140C4
                sEvoInfo.unk30C4[sp8][spC] = sEvoInfo.unk20C4[sp8][sp10];
                sEvoInfo.unk38C4[sp8][spC] = sEvoInfo.unk28C4[sp8][sp10];
                sEvoInfo.unkC4[sp8][spC] = 1;
            }
            //_08114104
            for (r6 = 0; r6 < sEvoInfo.round1Points[sp8]; r6++)
            {
                sEvoInfo.unk20C4[sp8][r6] = sEvoInfo.unk30C4[sp8][r6];
                sEvoInfo.unk28C4[sp8][r6] = sEvoInfo.unk38C4[sp8][r6];
                if (sEvoInfo.unkC4[sp8][r6] != 0)
                {
                    sEvoInfo.unkC4[sp8][r6] = 0;
                    InitEvoInfo(r6, r6, sp8);
                }
                else
                {
                    // Ugh, can't get this part right
                    //u8 *ptr1 = &sEvoInfo.unk10C4[sp8][r6];
                    //u8 *ptr2 = &sEvoInfo.unk18C4[sp8][r6];
                    //s32 r2 = *ptr1 + (*ptr2 - *ptr1) / 2;

                    //u8 r0_ = sEvoInfo.unk10C4[sp8][r6];
                    //u8 r2_ = sEvoInfo.unk18C4[sp8][r6];
                    //s32 r2 = (r0_ - r2_) / 2;

                    s32 r2 = (sEvoInfo.unk18C4[sp8][r6] - sEvoInfo.unk10C4[sp8][r6]);
                    s32 r2_ = sEvoInfo.unk10C4[sp8][r6];

                    sEvoInfo.unk20C4[sp8][r6] = sEvoInfo.unk28C4[sp8][r6] = r2_ + r2 / 2;
                    sEvoInfo.unk28C4[sp8][r6]++;
                    InitEvoInfo(r6, r6, sp8);
                }
            }
        }
        //_081141C4
    }
#undef sp0
#undef sp4
}
*/
NAKED
void InitEvolutionMonAnimation()
{
    asm(".syntax unified\n\
    push {r4-r7,lr}\n\
    mov r7, r10\n\
    mov r6, r9\n\
    mov r5, r8\n\
    push {r5-r7}\n\
    sub sp, 0x3C\n\
    str r0, [sp]\n\
    str r1, [sp, 0x4]\n\
    movs r0, 0\n\
    str r0, [sp, 0xC]\n\
    movs r1, 0\n\
    str r1, [sp, 0x10]\n\
    movs r2, 0\n\
    str r2, [sp, 0x8]\n\
    ldr r3, .Levolutionscene_007 @ =gSharedMem + 0x14800\n\
    mov r12, r3\n\
    ldr r4, .Levolutionscene_008 @ =0x000018c4\n\
    add r4, r12\n\
    mov r10, r4\n\
    ldr r5, .Levolutionscene_009 @ =0x000020c4\n\
    add r5, r12\n\
    mov r8, r5\n\
.Levolutionscene_003:\n\
    adds r0, r3, 0\n\
    adds r0, 0x84\n\
    ldr r1, [sp, 0x8]\n\
    adds r0, r1, r0\n\
    strb r2, [r0]\n\
    adds r0, r3, 0x4\n\
    adds r0, r1, r0\n\
    strb r2, [r0]\n\
    ldr r4, .Levolutionscene_010 @ =gSharedMem + 0x14844\n\
    adds r0, r1, r4\n\
    strb r2, [r0]\n\
    movs r6, 0\n\
    lsls r1, 5\n\
    mov r9, r1\n\
    ldr r5, [sp, 0x8]\n\
    lsls r4, r5, 6\n\
.Levolutionscene_004:\n\
    mov r0, r9\n\
    adds r1, r6, r0\n\
    ldr r5, .Levolutionscene_011 @ =gSharedMem + 0x158C4\n\
    adds r0, r1, r5\n\
    strb r2, [r0]\n\
    mov r5, r10\n\
    adds r0, r1, r5\n\
    strb r2, [r0]\n\
    mov r5, r8\n\
    adds r0, r1, r5\n\
    strb r2, [r0]\n\
    ldr r5, .Levolutionscene_012 @ =gSharedMem + 0x170C4\n\
    adds r0, r1, r5\n\
    strb r2, [r0]\n\
    adds r7, r3, 0\n\
    adds r7, 0xC4\n\
    adds r0, r1, r7\n\
    strb r2, [r0]\n\
    ldr r5, .Levolutionscene_013 @ =0x000008c4\n\
    adds r0, r3, r5\n\
    adds r0, r1, r0\n\
    strb r2, [r0]\n\
    ldr r5, .Levolutionscene_014 @ =0x000030c4\n\
    adds r0, r3, r5\n\
    adds r0, r1, r0\n\
    strb r2, [r0]\n\
    ldr r5, .Levolutionscene_015 @ =0x000038c4\n\
    adds r0, r3, r5\n\
    adds r1, r0\n\
    strb r2, [r1]\n\
    lsls r1, r6, 1\n\
    adds r1, r4\n\
    ldr r5, .Levolutionscene_016 @ =0x000060c4\n\
    adds r0, r3, r5\n\
    adds r0, r1, r0\n\
    strh r2, [r0]\n\
    ldr r5, .Levolutionscene_017 @ =0x000070c4\n\
    adds r0, r3, r5\n\
    adds r0, r1, r0\n\
    strh r2, [r0]\n\
    ldr r5, .Levolutionscene_018 @ =0x000080c4\n\
    adds r0, r3, r5\n\
    adds r0, r1, r0\n\
    strh r2, [r0]\n\
    ldr r5, .Levolutionscene_019 @ =0x000090c4\n\
    adds r0, r3, r5\n\
    adds r1, r0\n\
    strh r2, [r1]\n\
    adds r6, 0x1\n\
    cmp r6, 0x1F\n\
    ble .Levolutionscene_004\n\
    ldr r0, [sp, 0x8]\n\
    adds r0, 0x1\n\
    str r0, [sp, 0x8]\n\
    cmp r0, 0x3F\n\
    ble .Levolutionscene_003\n\
    ldr r1, .Levolutionscene_020 @ =0x0000a0c4\n\
    add r1, r12\n\
    movs r0, 0x40\n\
    strb r0, [r1]\n\
    movs r1, 0\n\
    mov r8, r1\n\
    movs r2, 0\n\
    str r2, [sp, 0x8]\n\
    movs r3, 0x80\n\
    lsls r3, 5\n\
    adds r3, r7\n\
    mov r12, r3\n\
    movs r4, 0xC0\n\
    lsls r4, 5\n\
    adds r4, r7\n\
    mov r9, r4\n\
    movs r5, 0\n\
    adds r4, r7, 0\n\
    subs r4, 0xC0\n\
.Levolutionscene_005:\n\
    movs r3, 0\n\
    ldr r2, [sp]\n\
    add r2, r8\n\
    movs r6, 0\n\
    ldr r0, [sp, 0x8]\n\
    adds r0, 0x1\n\
    str r0, [sp, 0x30]\n\
    ldr r1, [sp, 0x8]\n\
    lsls r1, 7\n\
    mov r10, r1\n\
    movs r7, 0x1\n\
    negs r7, r7\n\
.Levolutionscene_006:\n\
    asrs r0, r6, 1\n\
    lsls r0, 2\n\
    add r0, r10\n\
    ldr r1, .Levolutionscene_021 @ =gSharedMem + 0x188C4\n\
    adds r0, r1\n\
    str r2, [r0]\n\
    cmp r3, 0\n\
    beq .Levolutionscene_022\n\
    cmp r3, 0x1\n\
    beq .Levolutionscene_026\n\
    b .Levolutionscene_030\n\
    .align 2, 0\n\
.Levolutionscene_007: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_008: .4byte 0x000018c4\n\
.Levolutionscene_009: .4byte 0x000020c4\n\
.Levolutionscene_010: .4byte gSharedMem + 0x14844\n\
.Levolutionscene_011: .4byte gSharedMem + 0x158C4\n\
.Levolutionscene_012: .4byte gSharedMem + 0x170C4\n\
.Levolutionscene_013: .4byte 0x000008c4\n\
.Levolutionscene_014: .4byte 0x000030c4\n\
.Levolutionscene_015: .4byte 0x000038c4\n\
.Levolutionscene_016: .4byte 0x000060c4\n\
.Levolutionscene_017: .4byte 0x000070c4\n\
.Levolutionscene_018: .4byte 0x000080c4\n\
.Levolutionscene_019: .4byte 0x000090c4\n\
.Levolutionscene_020: .4byte 0x0000a0c4\n\
.Levolutionscene_021: .4byte gSharedMem + 0x188C4\n\
.Levolutionscene_022:\n\
    movs r0, 0x1\n\
    ands r0, r6\n\
    cmp r0, 0\n\
    beq .Levolutionscene_023\n\
    cmp r0, 0x1\n\
    beq .Levolutionscene_024\n\
    b .Levolutionscene_030\n\
.Levolutionscene_023:\n\
    ldrb r1, [r2]\n\
    movs r0, 0xF\n\
    b .Levolutionscene_025\n\
.Levolutionscene_024:\n\
    ldrb r1, [r2]\n\
    movs r0, 0xF0\n\
.Levolutionscene_025:\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    beq .Levolutionscene_030\n\
    ldrb r0, [r4]\n\
    adds r0, r5\n\
    add r0, r12\n\
    strb r6, [r0]\n\
    movs r3, 0x1\n\
    b .Levolutionscene_030\n\
.Levolutionscene_026:\n\
    adds r0, r6, 0\n\
    ands r0, r3\n\
    cmp r0, 0\n\
    beq .Levolutionscene_027\n\
    cmp r0, 0x1\n\
    beq .Levolutionscene_028\n\
    b .Levolutionscene_030\n\
.Levolutionscene_027:\n\
    ldrb r1, [r2]\n\
    movs r0, 0xF\n\
    b .Levolutionscene_029\n\
.Levolutionscene_028:\n\
    ldrb r1, [r2]\n\
    movs r0, 0xF0\n\
.Levolutionscene_029:\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    bne .Levolutionscene_030\n\
    ldrb r0, [r4]\n\
    adds r0, r5\n\
    add r0, r9\n\
    strb r7, [r0]\n\
    ldrb r0, [r4]\n\
    adds r0, 0x1\n\
    strb r0, [r4]\n\
    movs r3, 0\n\
.Levolutionscene_030:\n\
    adds r0, r6, 0x1\n\
    movs r1, 0x7\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    bne .Levolutionscene_031\n\
    adds r2, 0x1D\n\
    b .Levolutionscene_032\n\
.Levolutionscene_031:\n\
    movs r0, 0x1\n\
    ands r0, r6\n\
    cmp r0, 0\n\
    beq .Levolutionscene_032\n\
    adds r2, 0x1\n\
.Levolutionscene_032:\n\
    adds r7, 0x1\n\
    adds r6, 0x1\n\
    cmp r6, 0x3F\n\
    ble .Levolutionscene_006\n\
    cmp r3, 0\n\
    beq .Levolutionscene_033\n\
    ldrb r0, [r4]\n\
    adds r0, r5\n\
    add r0, r9\n\
    strb r6, [r0]\n\
    ldrb r0, [r4]\n\
    adds r0, 0x1\n\
    strb r0, [r4]\n\
.Levolutionscene_033:\n\
    movs r0, 0x7\n\
    ldr r2, [sp, 0x30]\n\
    ands r2, r0\n\
    cmp r2, 0\n\
    bne .Levolutionscene_034\n\
    movs r3, 0xE4\n\
    add r8, r3\n\
    b .Levolutionscene_035\n\
.Levolutionscene_034:\n\
    movs r0, 0x4\n\
    add r8, r0\n\
.Levolutionscene_035:\n\
    adds r5, 0x20\n\
    adds r4, 0x1\n\
    ldr r1, [sp, 0x8]\n\
    adds r1, 0x1\n\
    str r1, [sp, 0x8]\n\
    cmp r1, 0x3F\n\
    bgt .Levolutionscene_036\n\
    b .Levolutionscene_005\n\
.Levolutionscene_036:\n\
    movs r2, 0\n\
    mov r8, r2\n\
    movs r3, 0\n\
    str r3, [sp, 0x8]\n\
    ldr r0, .Levolutionscene_039 @ =gSharedMem + 0x14844\n\
    movs r4, 0x82\n\
    lsls r4, 6\n\
    adds r4, r0\n\
    mov r10, r4\n\
    movs r5, 0xA2\n\
    lsls r5, 6\n\
    adds r7, r0, r5\n\
    movs r5, 0\n\
    adds r4, r0, 0\n\
    movs r0, 0x1\n\
    mov r9, r0\n\
.Levolutionscene_037:\n\
    movs r3, 0\n\
    ldr r2, [sp, 0x4]\n\
    add r2, r8\n\
    movs r6, 0\n\
    ldr r1, [sp, 0x8]\n\
    adds r1, 0x1\n\
    str r1, [sp, 0x30]\n\
.Levolutionscene_038:\n\
    cmp r3, 0\n\
    beq .Levolutionscene_040\n\
    cmp r3, 0x1\n\
    beq .Levolutionscene_044\n\
    b .Levolutionscene_048\n\
    .align 2, 0\n\
.Levolutionscene_039: .4byte gSharedMem + 0x14844\n\
.Levolutionscene_040:\n\
    adds r0, r6, 0\n\
    mov r1, r9\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    beq .Levolutionscene_041\n\
    cmp r0, 0x1\n\
    beq .Levolutionscene_042\n\
    b .Levolutionscene_048\n\
.Levolutionscene_041:\n\
    ldrb r1, [r2]\n\
    movs r0, 0xF\n\
    b .Levolutionscene_043\n\
.Levolutionscene_042:\n\
    ldrb r1, [r2]\n\
    movs r0, 0xF0\n\
.Levolutionscene_043:\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    beq .Levolutionscene_048\n\
    ldrb r0, [r4]\n\
    adds r0, r5\n\
    add r0, r10\n\
    strb r6, [r0]\n\
    movs r3, 0x1\n\
    b .Levolutionscene_048\n\
.Levolutionscene_044:\n\
    adds r0, r6, 0\n\
    ands r0, r3\n\
    cmp r0, 0\n\
    beq .Levolutionscene_045\n\
    cmp r0, 0x1\n\
    beq .Levolutionscene_046\n\
    b .Levolutionscene_048\n\
.Levolutionscene_045:\n\
    ldrb r1, [r2]\n\
    movs r0, 0xF\n\
    b .Levolutionscene_047\n\
.Levolutionscene_046:\n\
    ldrb r1, [r2]\n\
    movs r0, 0xF0\n\
.Levolutionscene_047:\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    bne .Levolutionscene_048\n\
    ldrb r0, [r4]\n\
    adds r0, r5\n\
    adds r0, r7\n\
    subs r1, r6, 0x1\n\
    strb r1, [r0]\n\
    ldrb r0, [r4]\n\
    adds r0, 0x1\n\
    strb r0, [r4]\n\
    movs r3, 0\n\
.Levolutionscene_048:\n\
    adds r1, r6, 0x1\n\
    movs r0, 0x7\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    bne .Levolutionscene_049\n\
    adds r2, 0x1D\n\
    b .Levolutionscene_050\n\
.Levolutionscene_049:\n\
    mov r0, r9\n\
    ands r6, r0\n\
    cmp r6, 0\n\
    beq .Levolutionscene_050\n\
    adds r2, 0x1\n\
.Levolutionscene_050:\n\
    adds r6, r1, 0\n\
    cmp r6, 0x3F\n\
    ble .Levolutionscene_038\n\
    cmp r3, 0\n\
    beq .Levolutionscene_051\n\
    ldrb r0, [r4]\n\
    adds r0, r5\n\
    adds r0, r7\n\
    strb r6, [r0]\n\
    ldrb r0, [r4]\n\
    adds r0, 0x1\n\
    strb r0, [r4]\n\
.Levolutionscene_051:\n\
    movs r0, 0x7\n\
    ldr r1, [sp, 0x30]\n\
    ands r1, r0\n\
    cmp r1, 0\n\
    bne .Levolutionscene_052\n\
    movs r2, 0xE4\n\
    add r8, r2\n\
    b .Levolutionscene_053\n\
.Levolutionscene_052:\n\
    movs r3, 0x4\n\
    add r8, r3\n\
.Levolutionscene_053:\n\
    adds r5, 0x20\n\
    adds r4, 0x1\n\
    ldr r0, [sp, 0x8]\n\
    adds r0, 0x1\n\
    str r0, [sp, 0x8]\n\
    cmp r0, 0x3F\n\
    ble .Levolutionscene_037\n\
    movs r1, 0\n\
    str r1, [sp, 0x8]\n\
.Levolutionscene_054:\n\
    ldr r3, [sp, 0x8]\n\
    ldr r4, .Levolutionscene_058 @ =gSharedMem + 0x14804\n\
    adds r2, r3, r4\n\
    ldr r5, .Levolutionscene_059 @ =gSharedMem + 0x14844\n\
    adds r1, r3, r5\n\
    ldrb r0, [r2]\n\
    adds r3, 0x1\n\
    str r3, [sp, 0x30]\n\
    ldrb r1, [r1]\n\
    cmp r0, r1\n\
    bcc .Levolutionscene_055\n\
    b .Levolutionscene_075\n\
.Levolutionscene_055:\n\
    movs r0, 0\n\
    str r0, [sp, 0xC]\n\
    ldrb r2, [r2]\n\
    cmp r0, r2\n\
    bge .Levolutionscene_072\n\
    ldr r0, .Levolutionscene_060 @ =gSharedMem + 0x14800\n\
    adds r0, 0x4\n\
    ldr r1, [sp, 0x8]\n\
    adds r0, r1, r0\n\
    str r0, [sp, 0x18]\n\
.Levolutionscene_056:\n\
    movs r2, 0x80\n\
    lsls r2, 1\n\
    str r2, [sp, 0x14]\n\
    movs r6, 0\n\
    ldr r3, [sp, 0x8]\n\
    ldr r4, .Levolutionscene_059 @ =gSharedMem + 0x14844\n\
    adds r0, r3, r4\n\
    ldr r5, [sp, 0xC]\n\
    adds r5, 0x1\n\
    str r5, [sp, 0x34]\n\
    ldrb r0, [r0]\n\
    cmp r6, r0\n\
    bge .Levolutionscene_071\n\
    ldr r0, .Levolutionscene_060 @ =gSharedMem + 0x14800\n\
    mov r10, r0\n\
    lsls r0, r3, 5\n\
    ldr r2, [sp, 0xC]\n\
    adds r1, r2, r0\n\
    mov r9, r0\n\
    ldr r0, .Levolutionscene_060 @ =gSharedMem + 0x14800\n\
    adds r0, 0xC4\n\
    mov r3, r9\n\
    adds r7, r3, r0\n\
    mov r5, r9\n\
    ldr r4, .Levolutionscene_060 @ =gSharedMem + 0x14800\n\
    ldr r2, .Levolutionscene_061 @ =0x000010c4\n\
    adds r0, r4, r2\n\
    adds r1, r0\n\
    mov r8, r1\n\
    ldrb r3, [r1]\n\
    str r3, [sp, 0x1C]\n\
.Levolutionscene_057:\n\
    ldr r0, .Levolutionscene_062 @ =0x000020c4\n\
    add r0, r10\n\
    adds r0, r5, r0\n\
    ldr r4, [sp, 0x1C]\n\
    ldrb r1, [r0]\n\
    cmp r4, r1\n\
    bls .Levolutionscene_063\n\
    mov r2, r8\n\
    ldrb r1, [r2]\n\
    ldrb r0, [r0]\n\
    b .Levolutionscene_064\n\
    .align 2, 0\n\
.Levolutionscene_058: .4byte gSharedMem + 0x14804\n\
.Levolutionscene_059: .4byte gSharedMem + 0x14844\n\
.Levolutionscene_060: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_061: .4byte 0x000010c4\n\
.Levolutionscene_062: .4byte 0x000020c4\n\
.Levolutionscene_063:\n\
    ldrb r1, [r0]\n\
    mov r3, r8\n\
    ldrb r0, [r3]\n\
.Levolutionscene_064:\n\
    subs r3, r1, r0\n\
    ldr r1, [sp, 0xC]\n\
    add r1, r9\n\
    ldr r0, .Levolutionscene_065 @ =0x000018c4\n\
    add r0, r10\n\
    adds r4, r1, r0\n\
    ldr r0, .Levolutionscene_066 @ =0x000028c4\n\
    add r0, r10\n\
    adds r2, r5, r0\n\
    ldrb r0, [r4]\n\
    ldr r1, .Levolutionscene_067 @ =gSharedMem + 0x14800\n\
    mov r12, r1\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bls .Levolutionscene_068\n\
    adds r1, r0, 0\n\
    ldrb r0, [r2]\n\
    b .Levolutionscene_069\n\
    .align 2, 0\n\
.Levolutionscene_065: .4byte 0x000018c4\n\
.Levolutionscene_066: .4byte 0x000028c4\n\
.Levolutionscene_067: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_068:\n\
    ldrb r1, [r2]\n\
    ldrb r0, [r4]\n\
.Levolutionscene_069:\n\
    subs r1, r0\n\
    adds r3, r1\n\
    ldr r2, [sp, 0x14]\n\
    cmp r2, r3\n\
    ble .Levolutionscene_070\n\
    ldrb r0, [r7]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_070\n\
    ldr r0, .Levolutionscene_082 @ =0x000008c4\n\
    add r0, r12\n\
    adds r0, r5, r0\n\
    ldrb r0, [r0]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_070\n\
    str r6, [sp, 0x10]\n\
    str r3, [sp, 0x14]\n\
.Levolutionscene_070:\n\
    adds r7, 0x1\n\
    adds r5, 0x1\n\
    adds r6, 0x1\n\
    ldr r3, [sp, 0x8]\n\
    ldr r4, .Levolutionscene_083 @ =gSharedMem + 0x14844\n\
    adds r0, r3, r4\n\
    ldrb r0, [r0]\n\
    cmp r6, r0\n\
    blt .Levolutionscene_057\n\
.Levolutionscene_071:\n\
    ldr r0, [sp, 0xC]\n\
    ldr r1, [sp, 0x10]\n\
    ldr r2, [sp, 0x8]\n\
    bl InitEvoInfo\n\
    ldr r5, [sp, 0x34]\n\
    str r5, [sp, 0xC]\n\
    ldr r0, [sp, 0x18]\n\
    ldrb r0, [r0]\n\
    cmp r5, r0\n\
    blt .Levolutionscene_056\n\
.Levolutionscene_072:\n\
    movs r6, 0\n\
    ldr r2, .Levolutionscene_084 @ =gSharedMem + 0x14800\n\
    ldr r1, [sp, 0x8]\n\
    ldr r3, .Levolutionscene_083 @ =gSharedMem + 0x14844\n\
    adds r0, r1, r3\n\
    adds r4, r2, 0\n\
    mov r12, r4\n\
    ldrb r0, [r0]\n\
    cmp r6, r0\n\
    bge .Levolutionscene_075\n\
    mov r0, r12\n\
    adds r0, 0x44\n\
    adds r4, r1, r0\n\
.Levolutionscene_073:\n\
    ldr r5, [sp, 0x8]\n\
    lsls r0, r5, 5\n\
    adds r1, r6, r0\n\
    adds r0, r2, 0\n\
    adds r0, 0xC4\n\
    adds r0, r1, r0\n\
    ldrb r0, [r0]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_074\n\
    ldr r3, .Levolutionscene_082 @ =0x000008c4\n\
    adds r0, r2, r3\n\
    adds r0, r1, r0\n\
    ldrb r0, [r0]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_074\n\
    adds r0, r6, 0\n\
    adds r1, r5, 0\n\
    bl InitEvoInfoInitialize\n\
.Levolutionscene_074:\n\
    adds r6, 0x1\n\
    ldr r2, .Levolutionscene_084 @ =gSharedMem + 0x14800\n\
    ldrb r5, [r4]\n\
    cmp r6, r5\n\
    blt .Levolutionscene_073\n\
.Levolutionscene_075:\n\
    ldr r0, [sp, 0x8]\n\
    ldr r1, .Levolutionscene_085 @ =gSharedMem + 0x14804\n\
    adds r2, r0, r1\n\
    ldr r3, .Levolutionscene_083 @ =gSharedMem + 0x14844\n\
    adds r1, r0, r3\n\
    ldrb r0, [r2]\n\
    ldrb r1, [r1]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_077\n\
    movs r6, 0\n\
    ldrb r4, [r2]\n\
    cmp r6, r4\n\
    bge .Levolutionscene_077\n\
    adds r4, r2, 0\n\
.Levolutionscene_076:\n\
    adds r0, r6, 0\n\
    adds r1, r6, 0\n\
    ldr r2, [sp, 0x8]\n\
    bl InitEvoInfo\n\
    adds r6, 0x1\n\
    ldrb r5, [r4]\n\
    cmp r6, r5\n\
    blt .Levolutionscene_076\n\
.Levolutionscene_077:\n\
    ldr r0, [sp, 0x8]\n\
    ldr r1, .Levolutionscene_085 @ =gSharedMem + 0x14804\n\
    adds r2, r0, r1\n\
    ldr r3, .Levolutionscene_083 @ =gSharedMem + 0x14844\n\
    adds r1, r0, r3\n\
    ldrb r0, [r2]\n\
    ldr r4, .Levolutionscene_084 @ =gSharedMem + 0x14800\n\
    ldrb r5, [r1]\n\
    cmp r0, r5\n\
    bhi .Levolutionscene_078\n\
    b .Levolutionscene_109\n\
.Levolutionscene_078:\n\
    movs r0, 0\n\
    str r0, [sp, 0x10]\n\
    ldrb r1, [r1]\n\
    cmp r0, r1\n\
    blt .Levolutionscene_079\n\
    b .Levolutionscene_097\n\
.Levolutionscene_079:\n\
    str r2, [sp, 0x2C]\n\
    ldr r1, [sp, 0x8]\n\
    lsls r1, 5\n\
    mov r9, r1\n\
    adds r0, r4, 0\n\
    adds r0, 0x44\n\
    ldr r2, [sp, 0x8]\n\
    adds r0, r2, r0\n\
    str r0, [sp, 0x20]\n\
    mov r3, r9\n\
    str r3, [sp, 0x24]\n\
.Levolutionscene_080:\n\
    movs r4, 0x80\n\
    lsls r4, 1\n\
    str r4, [sp, 0x14]\n\
    movs r6, 0\n\
    ldr r5, [sp, 0x10]\n\
    adds r5, 0x1\n\
    str r5, [sp, 0x38]\n\
    ldr r0, [sp, 0x2C]\n\
    ldrb r0, [r0]\n\
    cmp r6, r0\n\
    bge .Levolutionscene_096\n\
    ldr r1, [sp, 0x10]\n\
    ldr r2, [sp, 0x24]\n\
    adds r1, r2\n\
    mov r10, r1\n\
    ldr r0, .Levolutionscene_084 @ =gSharedMem + 0x14800\n\
    adds r0, 0xC4\n\
    adds r2, r0\n\
    mov r8, r2\n\
    ldr r7, [sp, 0x24]\n\
    ldr r3, .Levolutionscene_084 @ =gSharedMem + 0x14800\n\
    ldr r4, .Levolutionscene_086 @ =0x000010c4\n\
    adds r0, r3, r4\n\
    adds r5, r7, r0\n\
    ldr r0, .Levolutionscene_087 @ =gSharedMem + 0x168C4\n\
    add r0, r10\n\
    mov r12, r0\n\
    ldrb r1, [r0]\n\
    str r1, [sp, 0x28]\n\
.Levolutionscene_081:\n\
    ldrb r0, [r5]\n\
    ldr r2, [sp, 0x28]\n\
    cmp r0, r2\n\
    bls .Levolutionscene_088\n\
    adds r1, r0, 0\n\
    mov r3, r12\n\
    ldrb r0, [r3]\n\
    b .Levolutionscene_089\n\
    .align 2, 0\n\
.Levolutionscene_082: .4byte 0x000008c4\n\
.Levolutionscene_083: .4byte gSharedMem + 0x14844\n\
.Levolutionscene_084: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_085: .4byte gSharedMem + 0x14804\n\
.Levolutionscene_086: .4byte 0x000010c4\n\
.Levolutionscene_087: .4byte gSharedMem + 0x168C4\n\
.Levolutionscene_088:\n\
    mov r4, r12\n\
    ldrb r1, [r4]\n\
    ldrb r0, [r5]\n\
.Levolutionscene_089:\n\
    subs r3, r1, r0\n\
    ldr r1, .Levolutionscene_090 @ =gSharedMem + 0x14800\n\
    ldr r2, .Levolutionscene_091 @ =0x000018c4\n\
    adds r0, r1, r2\n\
    adds r4, r7, r0\n\
    ldr r2, .Levolutionscene_092 @ =gSharedMem + 0x170C4\n\
    add r2, r10\n\
    ldrb r0, [r4]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bls .Levolutionscene_093\n\
    adds r1, r0, 0\n\
    ldrb r0, [r2]\n\
    b .Levolutionscene_094\n\
    .align 2, 0\n\
.Levolutionscene_090: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_091: .4byte 0x000018c4\n\
.Levolutionscene_092: .4byte gSharedMem + 0x170C4\n\
.Levolutionscene_093:\n\
    ldrb r1, [r2]\n\
    ldrb r0, [r4]\n\
.Levolutionscene_094:\n\
    subs r1, r0\n\
    adds r3, r1\n\
    ldr r2, [sp, 0x14]\n\
    cmp r2, r3\n\
    ble .Levolutionscene_095\n\
    mov r4, r8\n\
    ldrb r0, [r4]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_095\n\
    str r6, [sp, 0xC]\n\
    str r3, [sp, 0x14]\n\
.Levolutionscene_095:\n\
    movs r0, 0x1\n\
    add r8, r0\n\
    adds r7, 0x1\n\
    adds r5, 0x1\n\
    adds r6, 0x1\n\
    ldr r1, [sp, 0x2C]\n\
    ldrb r1, [r1]\n\
    cmp r6, r1\n\
    blt .Levolutionscene_081\n\
.Levolutionscene_096:\n\
    ldr r3, [sp, 0xC]\n\
    add r3, r9\n\
    ldr r2, .Levolutionscene_099 @ =gSharedMem + 0x14800\n\
    ldr r4, .Levolutionscene_100 @ =0x000030c4\n\
    adds r1, r2, r4\n\
    adds r1, r3, r1\n\
    ldr r2, [sp, 0x10]\n\
    add r2, r9\n\
    ldr r5, .Levolutionscene_101 @ =gSharedMem + 0x168C4\n\
    adds r0, r2, r5\n\
    ldrb r0, [r0]\n\
    strb r0, [r1]\n\
    ldr r0, .Levolutionscene_099 @ =gSharedMem + 0x14800\n\
    ldr r4, .Levolutionscene_102 @ =0x000038c4\n\
    adds r1, r0, r4\n\
    adds r1, r3, r1\n\
    ldr r5, .Levolutionscene_103 @ =gSharedMem + 0x170C4\n\
    adds r2, r5\n\
    ldrb r0, [r2]\n\
    strb r0, [r1]\n\
    ldr r0, .Levolutionscene_099 @ =gSharedMem + 0x14800\n\
    adds r0, 0xC4\n\
    adds r3, r0\n\
    movs r0, 0x1\n\
    strb r0, [r3]\n\
    ldr r0, [sp, 0x38]\n\
    str r0, [sp, 0x10]\n\
    ldr r1, [sp, 0x20]\n\
    ldrb r1, [r1]\n\
    cmp r0, r1\n\
    bge .Levolutionscene_097\n\
    b .Levolutionscene_080\n\
.Levolutionscene_097:\n\
    movs r6, 0\n\
    ldr r4, .Levolutionscene_099 @ =gSharedMem + 0x14800\n\
    ldr r2, [sp, 0x8]\n\
    ldr r3, .Levolutionscene_104 @ =gSharedMem + 0x14804\n\
    adds r0, r2, r3\n\
    ldrb r0, [r0]\n\
    cmp r6, r0\n\
    bge .Levolutionscene_109\n\
    adds r7, r4, 0\n\
    mov r9, r6\n\
    movs r5, 0xC4\n\
    adds r5, r7\n\
    mov r8, r5\n\
.Levolutionscene_098:\n\
    ldr r1, [sp, 0x8]\n\
    lsls r0, r1, 5\n\
    adds r2, r6, r0\n\
    ldr r3, .Levolutionscene_105 @ =0x000020c4\n\
    adds r0, r7, r3\n\
    adds r0, r2\n\
    mov r10, r0\n\
    ldr r5, .Levolutionscene_100 @ =0x000030c4\n\
    adds r0, r7, r5\n\
    adds r0, r2, r0\n\
    ldrb r0, [r0]\n\
    mov r1, r10\n\
    strb r0, [r1]\n\
    ldr r3, .Levolutionscene_106 @ =0x000028c4\n\
    adds r0, r7, r3\n\
    adds r3, r2, r0\n\
    ldr r5, .Levolutionscene_102 @ =0x000038c4\n\
    adds r0, r7, r5\n\
    adds r0, r2, r0\n\
    ldrb r0, [r0]\n\
    strb r0, [r3]\n\
    mov r0, r8\n\
    adds r1, r2, r0\n\
    ldrb r0, [r1]\n\
    cmp r0, 0\n\
    beq .Levolutionscene_107\n\
    mov r2, r9\n\
    strb r2, [r1]\n\
    adds r0, r6, 0\n\
    adds r1, r6, 0\n\
    ldr r2, [sp, 0x8]\n\
    bl InitEvoInfo\n\
    b .Levolutionscene_108\n\
    .align 2, 0\n\
.Levolutionscene_099: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_100: .4byte 0x000030c4\n\
.Levolutionscene_101: .4byte gSharedMem + 0x168C4\n\
.Levolutionscene_102: .4byte 0x000038c4\n\
.Levolutionscene_103: .4byte gSharedMem + 0x170C4\n\
.Levolutionscene_104: .4byte gSharedMem + 0x14804\n\
.Levolutionscene_105: .4byte 0x000020c4\n\
.Levolutionscene_106: .4byte 0x000028c4\n\
.Levolutionscene_107:\n\
    ldr r5, .Levolutionscene_111 @ =0x000010c4\n\
    adds r1, r4, r5\n\
    adds r1, r2, r1\n\
    ldr r5, .Levolutionscene_112 @ =0x000018c4\n\
    adds r0, r4, r5\n\
    adds r0, r2, r0\n\
    ldrb r0, [r0]\n\
    ldrb r2, [r1]\n\
    subs r0, r2\n\
    lsrs r1, r0, 31\n\
    adds r0, r1\n\
    asrs r0, 1\n\
    adds r2, r0\n\
    strb r2, [r3]\n\
    mov r0, r10\n\
    strb r2, [r0]\n\
    ldrb r0, [r3]\n\
    subs r0, 0x1\n\
    strb r0, [r3]\n\
    adds r0, r6, 0\n\
    adds r1, r6, 0\n\
    ldr r2, [sp, 0x8]\n\
    bl InitEvoInfo\n\
.Levolutionscene_108:\n\
    adds r6, 0x1\n\
    ldr r4, .Levolutionscene_113 @ =gSharedMem + 0x14800\n\
    ldr r1, [sp, 0x8]\n\
    ldr r2, .Levolutionscene_114 @ =gSharedMem + 0x14804\n\
    adds r0, r1, r2\n\
    ldrb r0, [r0]\n\
    cmp r6, r0\n\
    blt .Levolutionscene_098\n\
.Levolutionscene_109:\n\
    ldr r3, [sp, 0x30]\n\
    str r3, [sp, 0x8]\n\
    cmp r3, 0x3F\n\
    bgt .Levolutionscene_110\n\
    b .Levolutionscene_054\n\
.Levolutionscene_110:\n\
    add sp, 0x3C\n\
    pop {r3-r5}\n\
    mov r8, r3\n\
    mov r9, r4\n\
    mov r10, r5\n\
    pop {r4-r7}\n\
    pop {r0}\n\
    bx r0\n\
    .align 2, 0\n\
.Levolutionscene_111: .4byte 0x000010c4\n\
.Levolutionscene_112: .4byte 0x000018c4\n\
.Levolutionscene_113: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_114: .4byte gSharedMem + 0x14804\n\
        .syntax divided");
}

void InitEvoInfo(s32 a, s32 b, s32 c)
{
    u32 r7;

    sEvoInfo.unk30C4[c][b] = sEvoInfo.unk10C4[c][a];
    sEvoInfo.unk38C4[c][b] = sEvoInfo.unk18C4[c][a];

    r7 = 0;
    if (sEvoInfo.unk10C4[c][a] < sEvoInfo.unk20C4[c][b])
    {
        sEvoInfo.unkC4[c][b] = 4;
        r7 = sEvoInfo.unk20C4[c][b] - sEvoInfo.unk10C4[c][a];
    }
    else if (sEvoInfo.unk10C4[c][a] > sEvoInfo.unk20C4[c][b])
    {
        sEvoInfo.unkC4[c][b] = 1;
        r7 = sEvoInfo.unk10C4[c][a] - sEvoInfo.unk20C4[c][b];
    }
    sEvoInfo.unk80C4[c][b] = r7 * 16;

    r7 = 0;
    if (sEvoInfo.unk18C4[c][a] < sEvoInfo.unk28C4[c][b])
    {
        sEvoInfo.unk8C4[c][b] = 3;
        r7 = sEvoInfo.unk28C4[c][b] - sEvoInfo.unk18C4[c][a];
    }
    else if (sEvoInfo.unk18C4[c][a] > sEvoInfo.unk28C4[c][b])
    {
        sEvoInfo.unk8C4[c][b] = 2;
        r7 = sEvoInfo.unk18C4[c][a] - sEvoInfo.unk28C4[c][b];
    }
    sEvoInfo.unk90C4[c][b] = r7 * 16;

    sEvoInfo.unk84[c]++;
}

void InitEvoInfoInitialize(u32 a, u32 b)
{
    u8 r2 = sEvoInfo.unk28C4[b][a];
    u8 r3 = sEvoInfo.unk20C4[b][a];
    s32 r7 = r2 - r3;

    sEvoInfo.unk30C4[b][a] = sEvoInfo.unk38C4[b][a] = r3 + r7 / 2;
    sEvoInfo.unkC4[b][a] = 5;
    sEvoInfo.unk8C4[b][a] = 7;
    sEvoInfo.unk84[b]++;
    r7 = sEvoInfo.unk30C4[b][a] - sEvoInfo.unk20C4[b][a];
    sEvoInfo.unk80C4[b][a] = r7 * 16;
    r7 = sEvoInfo.unk28C4[b][a] - sEvoInfo.unk38C4[b][a];
    sEvoInfo.unk90C4[b][a] = r7 * 16;
}

NAKED
void IsEvolutionMonPixelsOpaque()
{
    asm(".syntax unified\n\
            push {r4-r7,lr}\n\
    mov r7, r10\n\
    mov r6, r9\n\
    mov r5, r8\n\
    push {r5-r7}\n\
    sub sp, 0x14\n\
    movs r0, 0x1\n\
    str r0, [sp, 0x4]\n\
    ldr r0, .Levolutionscene_117 @ =gSharedMem + 0x14800\n\
    ldr r2, .Levolutionscene_118 @ =0x0000a0c4\n\
    adds r1, r0, r2\n\
    ldrb r3, [r1]\n\
    adds r4, r0, 0\n\
    cmp r3, 0\n\
    beq .Levolutionscene_115\n\
    subs r0, r3, 0x1\n\
    strb r0, [r1]\n\
.Levolutionscene_115:\n\
    movs r5, 0\n\
    str r5, [sp]\n\
.Levolutionscene_116:\n\
    movs r3, 0\n\
    adds r2, r4, 0\n\
    adds r0, r4, 0\n\
    adds r0, 0x84\n\
    ldr r1, [sp]\n\
    adds r0, r1, r0\n\
    adds r1, 0x1\n\
    str r1, [sp, 0x8]\n\
    bl .Levolutionscene_289\n\
    .align 2, 0\n\
.Levolutionscene_117: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_118: .4byte 0x0000a0c4\n\
.Levolutionscene_119:\n\
    ldr r5, [sp]\n\
    lsls r0, r5, 5\n\
    adds r1, r3, r0\n\
    adds r2, 0xC4\n\
    adds r1, r2\n\
    ldrb r2, [r1]\n\
    mov r8, r0\n\
    adds r0, r3, 0x1\n\
    mov r10, r0\n\
    cmp r2, 0xC\n\
    bls .Levolutionscene_120\n\
    b .Levolutionscene_197\n\
.Levolutionscene_120:\n\
    lsls r0, r2, 2\n\
    ldr r1, .Levolutionscene_121 @ =.Levolutionscene_122\n\
    adds r0, r1\n\
    ldr r0, [r0]\n\
    mov pc, r0\n\
    .align 2, 0\n\
.Levolutionscene_121: .4byte .Levolutionscene_122\n\
    .align 2, 0\n\
.Levolutionscene_122:\n\
    .4byte .Levolutionscene_197\n\
    .4byte .Levolutionscene_123\n\
    .4byte .Levolutionscene_131\n\
    .4byte .Levolutionscene_140\n\
    .4byte .Levolutionscene_148\n\
    .4byte .Levolutionscene_157\n\
    .4byte .Levolutionscene_161\n\
    .4byte .Levolutionscene_165\n\
    .4byte .Levolutionscene_169\n\
    .4byte .Levolutionscene_173\n\
    .4byte .Levolutionscene_178\n\
    .4byte .Levolutionscene_182\n\
    .4byte .Levolutionscene_188\n\
.Levolutionscene_123:\n\
    movs r1, 0\n\
    str r1, [sp, 0x4]\n\
    lsls r0, r3, 1\n\
    ldr r2, [sp]\n\
    lsls r1, r2, 6\n\
    adds r0, r1\n\
    ldr r5, .Levolutionscene_127 @ =0x000060c4\n\
    adds r2, r4, r5\n\
    adds r2, r0, r2\n\
    ldr r5, .Levolutionscene_128 @ =0x000080c4\n\
    adds r1, r4, r5\n\
    adds r0, r1\n\
    ldrh r1, [r0]\n\
    ldrh r0, [r2]\n\
    adds r1, r0\n\
    movs r0, 0xFF\n\
    lsls r0, 8\n\
    ands r0, r1\n\
    lsrs r5, r0, 8\n\
    movs r0, 0xFF\n\
    ands r1, r0\n\
    strh r1, [r2]\n\
    movs r6, 0\n\
    adds r1, r3, 0x1\n\
    mov r10, r1\n\
    ldr r2, [sp, 0x4]\n\
    cmp r2, r5\n\
    blt .Levolutionscene_124\n\
    b .Levolutionscene_197\n\
.Levolutionscene_124:\n\
    mov r9, r4\n\
    mov r4, r8\n\
    adds r7, r3, r4\n\
    ldr r0, .Levolutionscene_129 @ =0x000030c4\n\
    add r0, r9\n\
    adds r4, r7, r0\n\
    ldr r0, .Levolutionscene_130 @ =0x000020c4\n\
    add r0, r9\n\
    adds r2, r7, r0\n\
.Levolutionscene_125:\n\
    ldrb r0, [r4]\n\
    subs r0, 0x1\n\
    strb r0, [r4]\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    str r2, [sp, 0xC]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoUpdate\n\
    ldrb r0, [r4]\n\
    ldr r2, [sp, 0xC]\n\
    ldr r3, [sp, 0x10]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_126\n\
    b .Levolutionscene_193\n\
.Levolutionscene_126:\n\
    adds r6, 0x1\n\
    cmp r6, r5\n\
    blt .Levolutionscene_125\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_127: .4byte 0x000060c4\n\
.Levolutionscene_128: .4byte 0x000080c4\n\
.Levolutionscene_129: .4byte 0x000030c4\n\
.Levolutionscene_130: .4byte 0x000020c4\n\
.Levolutionscene_131:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r4, .Levolutionscene_135 @ =gSharedMem + 0x14800\n\
    lsls r0, r3, 1\n\
    ldr r5, [sp]\n\
    lsls r1, r5, 6\n\
    adds r0, r1\n\
    ldr r1, .Levolutionscene_136 @ =0x000060c4\n\
    adds r2, r4, r1\n\
    adds r2, r0, r2\n\
    ldr r5, .Levolutionscene_137 @ =0x000080c4\n\
    adds r1, r4, r5\n\
    adds r0, r1\n\
    ldrh r1, [r0]\n\
    ldrh r0, [r2]\n\
    adds r1, r0\n\
    movs r0, 0xFF\n\
    lsls r0, 8\n\
    ands r0, r1\n\
    lsrs r5, r0, 8\n\
    movs r0, 0xFF\n\
    ands r1, r0\n\
    strh r1, [r2]\n\
    movs r6, 0\n\
    adds r1, r3, 0x1\n\
    mov r10, r1\n\
    ldr r2, [sp, 0x4]\n\
    cmp r2, r5\n\
    blt .Levolutionscene_132\n\
    b .Levolutionscene_197\n\
.Levolutionscene_132:\n\
    mov r9, r4\n\
    mov r4, r8\n\
    adds r7, r3, r4\n\
    ldr r0, .Levolutionscene_138 @ =0x000030c4\n\
    add r0, r9\n\
    adds r4, r7, r0\n\
    ldr r0, .Levolutionscene_139 @ =0x000020c4\n\
    add r0, r9\n\
    adds r2, r7, r0\n\
.Levolutionscene_133:\n\
    ldrb r0, [r4]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_134\n\
    b .Levolutionscene_195\n\
.Levolutionscene_134:\n\
    adds r1, r0, 0\n\
    ldr r0, [sp]\n\
    str r2, [sp, 0xC]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoFinish\n\
    ldrb r0, [r4]\n\
    subs r0, 0x1\n\
    strb r0, [r4]\n\
    adds r6, 0x1\n\
    ldr r2, [sp, 0xC]\n\
    ldr r3, [sp, 0x10]\n\
    cmp r6, r5\n\
    blt .Levolutionscene_133\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_135: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_136: .4byte 0x000060c4\n\
.Levolutionscene_137: .4byte 0x000080c4\n\
.Levolutionscene_138: .4byte 0x000030c4\n\
.Levolutionscene_139: .4byte 0x000020c4\n\
.Levolutionscene_140:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    lsls r0, r3, 1\n\
    ldr r5, [sp]\n\
    lsls r1, r5, 6\n\
    adds r0, r1\n\
    ldr r1, .Levolutionscene_144 @ =0x000060c4\n\
    adds r2, r4, r1\n\
    adds r2, r0, r2\n\
    ldr r5, .Levolutionscene_145 @ =0x000080c4\n\
    adds r1, r4, r5\n\
    adds r0, r1\n\
    ldrh r1, [r0]\n\
    ldrh r0, [r2]\n\
    adds r1, r0\n\
    movs r0, 0xFF\n\
    lsls r0, 8\n\
    ands r0, r1\n\
    lsrs r5, r0, 8\n\
    movs r0, 0xFF\n\
    ands r1, r0\n\
    strh r1, [r2]\n\
    movs r6, 0\n\
    adds r1, r3, 0x1\n\
    mov r10, r1\n\
    ldr r2, [sp, 0x4]\n\
    cmp r2, r5\n\
    blt .Levolutionscene_141\n\
    b .Levolutionscene_197\n\
.Levolutionscene_141:\n\
    mov r9, r4\n\
    mov r4, r8\n\
    adds r7, r3, r4\n\
    ldr r0, .Levolutionscene_146 @ =0x000030c4\n\
    add r0, r9\n\
    adds r4, r7, r0\n\
    ldr r0, .Levolutionscene_147 @ =0x000020c4\n\
    add r0, r9\n\
    adds r2, r7, r0\n\
.Levolutionscene_142:\n\
    ldrb r0, [r4]\n\
    adds r0, 0x1\n\
    strb r0, [r4]\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    str r2, [sp, 0xC]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoUpdate\n\
    ldrb r0, [r4]\n\
    ldr r2, [sp, 0xC]\n\
    ldr r3, [sp, 0x10]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_143\n\
    b .Levolutionscene_194\n\
.Levolutionscene_143:\n\
    adds r6, 0x1\n\
    cmp r6, r5\n\
    blt .Levolutionscene_142\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_144: .4byte 0x000060c4\n\
.Levolutionscene_145: .4byte 0x000080c4\n\
.Levolutionscene_146: .4byte 0x000030c4\n\
.Levolutionscene_147: .4byte 0x000020c4\n\
.Levolutionscene_148:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r4, .Levolutionscene_152 @ =gSharedMem + 0x14800\n\
    lsls r0, r3, 1\n\
    ldr r5, [sp]\n\
    lsls r1, r5, 6\n\
    adds r0, r1\n\
    ldr r1, .Levolutionscene_153 @ =0x000060c4\n\
    adds r2, r4, r1\n\
    adds r2, r0, r2\n\
    ldr r5, .Levolutionscene_154 @ =0x000080c4\n\
    adds r1, r4, r5\n\
    adds r0, r1\n\
    ldrh r1, [r0]\n\
    ldrh r0, [r2]\n\
    adds r1, r0\n\
    movs r0, 0xFF\n\
    lsls r0, 8\n\
    ands r0, r1\n\
    lsrs r5, r0, 8\n\
    movs r0, 0xFF\n\
    ands r1, r0\n\
    strh r1, [r2]\n\
    movs r6, 0\n\
    adds r1, r3, 0x1\n\
    mov r10, r1\n\
    ldr r2, [sp, 0x4]\n\
    cmp r2, r5\n\
    blt .Levolutionscene_149\n\
    b .Levolutionscene_197\n\
.Levolutionscene_149:\n\
    mov r9, r4\n\
    mov r4, r8\n\
    adds r7, r3, r4\n\
    ldr r0, .Levolutionscene_155 @ =0x000030c4\n\
    add r0, r9\n\
    adds r4, r7, r0\n\
    ldr r0, .Levolutionscene_156 @ =0x000020c4\n\
    add r0, r9\n\
    adds r2, r7, r0\n\
.Levolutionscene_150:\n\
    ldrb r0, [r4]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_151\n\
    b .Levolutionscene_195\n\
.Levolutionscene_151:\n\
    adds r1, r0, 0\n\
    ldr r0, [sp]\n\
    str r2, [sp, 0xC]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoFinish\n\
    ldrb r0, [r4]\n\
    adds r0, 0x1\n\
    strb r0, [r4]\n\
    adds r6, 0x1\n\
    ldr r2, [sp, 0xC]\n\
    ldr r3, [sp, 0x10]\n\
    cmp r6, r5\n\
    blt .Levolutionscene_150\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_152: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_153: .4byte 0x000060c4\n\
.Levolutionscene_154: .4byte 0x000080c4\n\
.Levolutionscene_155: .4byte 0x000030c4\n\
.Levolutionscene_156: .4byte 0x000020c4\n\
.Levolutionscene_157:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r5, .Levolutionscene_159 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r4, r3, r0\n\
    ldr r1, .Levolutionscene_160 @ =0x000030c4\n\
    adds r0, r5, r1\n\
    adds r0, r4, r0\n\
    ldrb r1, [r0]\n\
    ldr r0, [sp]\n\
    str r3, [sp, 0x10]\n\
    bl HandleAsmFinish\n\
    lsls r0, 24\n\
    ldr r3, [sp, 0x10]\n\
    adds r2, r3, 0x1\n\
    mov r10, r2\n\
    cmp r0, 0\n\
    bne .Levolutionscene_158\n\
    b .Levolutionscene_197\n\
.Levolutionscene_158:\n\
    adds r0, r5, 0\n\
    adds r0, 0xC4\n\
    adds r0, r4, r0\n\
    movs r1, 0x9\n\
    strb r1, [r0]\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_159: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_160: .4byte 0x000030c4\n\
.Levolutionscene_161:\n\
    movs r4, 0\n\
    str r4, [sp, 0x4]\n\
    ldr r5, .Levolutionscene_163 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r4, r3, r0\n\
    ldr r1, .Levolutionscene_164 @ =0x000030c4\n\
    adds r0, r5, r1\n\
    adds r0, r4, r0\n\
    ldrb r1, [r0]\n\
    ldr r0, [sp]\n\
    str r3, [sp, 0x10]\n\
    bl HandleAsmFinish\n\
    lsls r0, 24\n\
    ldr r3, [sp, 0x10]\n\
    adds r2, r3, 0x1\n\
    mov r10, r2\n\
    cmp r0, 0\n\
    bne .Levolutionscene_162\n\
    b .Levolutionscene_197\n\
.Levolutionscene_162:\n\
    adds r0, r5, 0\n\
    adds r0, 0xC4\n\
    adds r0, r4, r0\n\
    movs r1, 0xA\n\
    strb r1, [r0]\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_163: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_164: .4byte 0x000030c4\n\
.Levolutionscene_165:\n\
    movs r4, 0\n\
    str r4, [sp, 0x4]\n\
    ldr r5, .Levolutionscene_167 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r4, r3, r0\n\
    ldr r1, .Levolutionscene_168 @ =0x000030c4\n\
    adds r0, r5, r1\n\
    adds r0, r4, r0\n\
    ldrb r1, [r0]\n\
    ldr r0, [sp]\n\
    str r3, [sp, 0x10]\n\
    bl HandleAsmFinish\n\
    lsls r0, 24\n\
    ldr r3, [sp, 0x10]\n\
    adds r2, r3, 0x1\n\
    mov r10, r2\n\
    cmp r0, 0\n\
    bne .Levolutionscene_166\n\
    b .Levolutionscene_197\n\
.Levolutionscene_166:\n\
    adds r0, r5, 0\n\
    adds r0, 0xC4\n\
    adds r0, r4, r0\n\
    movs r1, 0xB\n\
    strb r1, [r0]\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_167: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_168: .4byte 0x000030c4\n\
.Levolutionscene_169:\n\
    movs r4, 0\n\
    str r4, [sp, 0x4]\n\
    ldr r5, .Levolutionscene_171 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r4, r3, r0\n\
    ldr r1, .Levolutionscene_172 @ =0x000030c4\n\
    adds r0, r5, r1\n\
    adds r0, r4, r0\n\
    ldrb r1, [r0]\n\
    ldr r0, [sp]\n\
    str r3, [sp, 0x10]\n\
    bl HandleAsmFinish\n\
    lsls r0, 24\n\
    ldr r3, [sp, 0x10]\n\
    adds r2, r3, 0x1\n\
    mov r10, r2\n\
    cmp r0, 0\n\
    bne .Levolutionscene_170\n\
    b .Levolutionscene_197\n\
.Levolutionscene_170:\n\
    adds r0, r5, 0\n\
    adds r0, 0xC4\n\
    adds r0, r4, r0\n\
    movs r1, 0xC\n\
    strb r1, [r0]\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_171: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_172: .4byte 0x000030c4\n\
.Levolutionscene_173:\n\
    movs r4, 0\n\
    str r4, [sp, 0x4]\n\
    ldr r6, .Levolutionscene_174 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r5, r3, r0\n\
    ldr r1, .Levolutionscene_175 @ =0x000030c4\n\
    adds r4, r6, r1\n\
    adds r4, r5, r4\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoUpdate\n\
    ldr r2, .Levolutionscene_176 @ =0x000020c4\n\
    adds r0, r6, r2\n\
    adds r0, r5, r0\n\
    ldrb r1, [r4]\n\
    ldr r3, [sp, 0x10]\n\
    ldrb r0, [r0]\n\
    cmp r1, r0\n\
    bne .Levolutionscene_177\n\
    adds r0, r6, 0\n\
    adds r0, 0xC4\n\
    adds r0, r5, r0\n\
    mov r4, sp\n\
    ldrb r4, [r4, 0x4]\n\
    strb r4, [r0]\n\
    b .Levolutionscene_184\n\
    .align 2, 0\n\
.Levolutionscene_174: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_175: .4byte 0x000030c4\n\
.Levolutionscene_176: .4byte 0x000020c4\n\
.Levolutionscene_177:\n\
    adds r0, r6, 0\n\
    adds r0, 0xC4\n\
    adds r0, r5, r0\n\
    movs r1, 0x1\n\
    strb r1, [r0]\n\
    adds r0, r3, 0x1\n\
    mov r10, r0\n\
    b .Levolutionscene_197\n\
.Levolutionscene_178:\n\
    movs r1, 0\n\
    str r1, [sp, 0x4]\n\
    ldr r6, .Levolutionscene_179 @ =gSharedMem + 0x14800\n\
    mov r2, r8\n\
    adds r5, r3, r2\n\
    ldr r0, .Levolutionscene_180 @ =0x000030c4\n\
    adds r4, r6, r0\n\
    adds r4, r5, r4\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoFinish\n\
    ldr r1, .Levolutionscene_181 @ =0x000020c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    ldrb r1, [r4]\n\
    ldr r3, [sp, 0x10]\n\
    ldrb r0, [r0]\n\
    cmp r1, r0\n\
    beq .Levolutionscene_189\n\
    adds r0, r6, 0\n\
    adds r0, 0xC4\n\
    adds r0, r5, r0\n\
    movs r1, 0x2\n\
    b .Levolutionscene_183\n\
    .align 2, 0\n\
.Levolutionscene_179: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_180: .4byte 0x000030c4\n\
.Levolutionscene_181: .4byte 0x000020c4\n\
.Levolutionscene_182:\n\
    movs r0, 0\n\
    str r0, [sp, 0x4]\n\
    ldr r6, .Levolutionscene_185 @ =gSharedMem + 0x14800\n\
    mov r1, r8\n\
    adds r5, r3, r1\n\
    ldr r2, .Levolutionscene_186 @ =0x000030c4\n\
    adds r4, r6, r2\n\
    adds r4, r5, r4\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoUpdate\n\
    ldr r1, .Levolutionscene_187 @ =0x000020c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    ldrb r1, [r4]\n\
    ldr r3, [sp, 0x10]\n\
    ldrb r0, [r0]\n\
    cmp r1, r0\n\
    beq .Levolutionscene_189\n\
    adds r0, r6, 0\n\
    adds r0, 0xC4\n\
    adds r0, r5, r0\n\
    movs r1, 0x3\n\
.Levolutionscene_183:\n\
    strb r1, [r0]\n\
.Levolutionscene_184:\n\
    adds r5, r3, 0x1\n\
    mov r10, r5\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_185: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_186: .4byte 0x000030c4\n\
.Levolutionscene_187: .4byte 0x000020c4\n\
.Levolutionscene_188:\n\
    movs r0, 0\n\
    str r0, [sp, 0x4]\n\
    ldr r6, .Levolutionscene_190 @ =gSharedMem + 0x14800\n\
    mov r1, r8\n\
    adds r5, r3, r1\n\
    ldr r2, .Levolutionscene_191 @ =0x000030c4\n\
    adds r4, r6, r2\n\
    adds r4, r5, r4\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoFinish\n\
    ldr r1, .Levolutionscene_192 @ =0x000020c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    ldrb r1, [r4]\n\
    ldr r3, [sp, 0x10]\n\
    ldrb r0, [r0]\n\
    cmp r1, r0\n\
    bne .Levolutionscene_196\n\
.Levolutionscene_189:\n\
    adds r0, r6, 0\n\
    adds r0, 0xC4\n\
    adds r0, r5, r0\n\
    mov r2, sp\n\
    ldrb r2, [r2, 0x4]\n\
    strb r2, [r0]\n\
    adds r4, r3, 0x1\n\
    mov r10, r4\n\
    b .Levolutionscene_197\n\
    .align 2, 0\n\
.Levolutionscene_190: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_191: .4byte 0x000030c4\n\
.Levolutionscene_192: .4byte 0x000020c4\n\
.Levolutionscene_193:\n\
    mov r0, r9\n\
    adds r0, 0xC4\n\
    adds r0, r7, r0\n\
    movs r5, 0\n\
    strb r5, [r0]\n\
    b .Levolutionscene_197\n\
.Levolutionscene_194:\n\
    mov r0, r9\n\
    adds r0, 0xC4\n\
    adds r0, r7, r0\n\
    movs r1, 0\n\
    strb r1, [r0]\n\
    b .Levolutionscene_197\n\
.Levolutionscene_195:\n\
    mov r0, r9\n\
    adds r0, 0xC4\n\
    adds r0, r7, r0\n\
    movs r1, 0\n\
    strb r1, [r0]\n\
    b .Levolutionscene_197\n\
.Levolutionscene_196:\n\
    adds r0, r6, 0\n\
    adds r0, 0xC4\n\
    adds r0, r5, r0\n\
    movs r1, 0x4\n\
    strb r1, [r0]\n\
    adds r2, r3, 0x1\n\
    mov r10, r2\n\
.Levolutionscene_197:\n\
    ldr r0, .Levolutionscene_199 @ =gSharedMem + 0x14800\n\
    mov r4, r8\n\
    adds r1, r3, r4\n\
    ldr r5, .Levolutionscene_200 @ =0x000008c4\n\
    adds r2, r0, r5\n\
    adds r1, r2\n\
    ldrb r1, [r1]\n\
    adds r4, r0, 0\n\
    cmp r1, 0xC\n\
    bls .Levolutionscene_198\n\
    b .Levolutionscene_288\n\
.Levolutionscene_198:\n\
    lsls r0, r1, 2\n\
    ldr r1, .Levolutionscene_201 @ =.Levolutionscene_202\n\
    adds r0, r1\n\
    ldr r0, [r0]\n\
    mov pc, r0\n\
    .align 2, 0\n\
.Levolutionscene_199: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_200: .4byte 0x000008c4\n\
.Levolutionscene_201: .4byte .Levolutionscene_202\n\
    .align 2, 0\n\
.Levolutionscene_202:\n\
    .4byte .Levolutionscene_288\n\
    .4byte .Levolutionscene_203\n\
    .4byte .Levolutionscene_211\n\
    .4byte .Levolutionscene_220\n\
    .4byte .Levolutionscene_228\n\
    .4byte .Levolutionscene_237\n\
    .4byte .Levolutionscene_242\n\
    .4byte .Levolutionscene_247\n\
    .4byte .Levolutionscene_252\n\
    .4byte .Levolutionscene_257\n\
    .4byte .Levolutionscene_264\n\
    .4byte .Levolutionscene_269\n\
    .4byte .Levolutionscene_274\n\
.Levolutionscene_203:\n\
    movs r0, 0\n\
    str r0, [sp, 0x4]\n\
    lsls r0, r3, 1\n\
    ldr r2, [sp]\n\
    lsls r1, r2, 6\n\
    adds r0, r1\n\
    ldr r5, .Levolutionscene_207 @ =0x000070c4\n\
    adds r2, r4, r5\n\
    adds r2, r0, r2\n\
    ldr r5, .Levolutionscene_208 @ =0x000090c4\n\
    adds r1, r4, r5\n\
    adds r0, r1\n\
    ldrh r1, [r0]\n\
    ldrh r0, [r2]\n\
    adds r1, r0\n\
    movs r0, 0xFF\n\
    lsls r0, 8\n\
    ands r0, r1\n\
    lsrs r5, r0, 8\n\
    movs r0, 0xFF\n\
    ands r1, r0\n\
    strh r1, [r2]\n\
    movs r6, 0\n\
    ldr r1, [sp, 0x4]\n\
    cmp r1, r5\n\
    blt .Levolutionscene_204\n\
    b .Levolutionscene_288\n\
.Levolutionscene_204:\n\
    mov r9, r4\n\
    mov r2, r8\n\
    adds r7, r3, r2\n\
    ldr r0, .Levolutionscene_209 @ =0x000038c4\n\
    add r0, r9\n\
    adds r4, r7, r0\n\
    movs r3, 0\n\
    ldr r0, .Levolutionscene_210 @ =0x000028c4\n\
    add r0, r9\n\
    adds r2, r7, r0\n\
.Levolutionscene_205:\n\
    ldrb r0, [r4]\n\
    subs r0, 0x1\n\
    strb r0, [r4]\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    str r2, [sp, 0xC]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoUpdate\n\
    ldrb r0, [r4]\n\
    ldr r2, [sp, 0xC]\n\
    ldr r3, [sp, 0x10]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_206\n\
    b .Levolutionscene_282\n\
.Levolutionscene_206:\n\
    adds r6, 0x1\n\
    cmp r6, r5\n\
    blt .Levolutionscene_205\n\
    b .Levolutionscene_288\n\
    .align 2, 0\n\
.Levolutionscene_207: .4byte 0x000070c4\n\
.Levolutionscene_208: .4byte 0x000090c4\n\
.Levolutionscene_209: .4byte 0x000038c4\n\
.Levolutionscene_210: .4byte 0x000028c4\n\
.Levolutionscene_211:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r4, .Levolutionscene_215 @ =gSharedMem + 0x14800\n\
    lsls r0, r3, 1\n\
    ldr r5, [sp]\n\
    lsls r1, r5, 6\n\
    adds r0, r1\n\
    ldr r1, .Levolutionscene_216 @ =0x000070c4\n\
    adds r2, r4, r1\n\
    adds r2, r0, r2\n\
    ldr r5, .Levolutionscene_217 @ =0x000090c4\n\
    adds r1, r4, r5\n\
    adds r0, r1\n\
    ldrh r1, [r0]\n\
    ldrh r0, [r2]\n\
    adds r1, r0\n\
    movs r0, 0xFF\n\
    lsls r0, 8\n\
    ands r0, r1\n\
    lsrs r5, r0, 8\n\
    movs r0, 0xFF\n\
    ands r1, r0\n\
    strh r1, [r2]\n\
    movs r6, 0\n\
    ldr r1, [sp, 0x4]\n\
    cmp r1, r5\n\
    blt .Levolutionscene_212\n\
    b .Levolutionscene_288\n\
.Levolutionscene_212:\n\
    mov r9, r4\n\
    mov r2, r8\n\
    adds r7, r3, r2\n\
    ldr r0, .Levolutionscene_218 @ =0x000038c4\n\
    add r0, r9\n\
    adds r4, r7, r0\n\
    ldr r0, .Levolutionscene_219 @ =0x000028c4\n\
    add r0, r9\n\
    adds r2, r7, r0\n\
.Levolutionscene_213:\n\
    ldrb r0, [r4]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_214\n\
    b .Levolutionscene_280\n\
.Levolutionscene_214:\n\
    adds r1, r0, 0\n\
    ldr r0, [sp]\n\
    str r2, [sp, 0xC]\n\
    bl InitEvoInfoFinish\n\
    ldrb r0, [r4]\n\
    subs r0, 0x1\n\
    strb r0, [r4]\n\
    adds r6, 0x1\n\
    ldr r2, [sp, 0xC]\n\
    cmp r6, r5\n\
    blt .Levolutionscene_213\n\
    b .Levolutionscene_288\n\
    .align 2, 0\n\
.Levolutionscene_215: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_216: .4byte 0x000070c4\n\
.Levolutionscene_217: .4byte 0x000090c4\n\
.Levolutionscene_218: .4byte 0x000038c4\n\
.Levolutionscene_219: .4byte 0x000028c4\n\
.Levolutionscene_220:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    lsls r0, r3, 1\n\
    ldr r5, [sp]\n\
    lsls r1, r5, 6\n\
    adds r0, r1\n\
    ldr r1, .Levolutionscene_224 @ =0x000070c4\n\
    adds r2, r4, r1\n\
    adds r2, r0, r2\n\
    ldr r5, .Levolutionscene_225 @ =0x000090c4\n\
    adds r1, r4, r5\n\
    adds r0, r1\n\
    ldrh r1, [r0]\n\
    ldrh r0, [r2]\n\
    adds r1, r0\n\
    movs r0, 0xFF\n\
    lsls r0, 8\n\
    ands r0, r1\n\
    lsrs r5, r0, 8\n\
    movs r0, 0xFF\n\
    ands r1, r0\n\
    strh r1, [r2]\n\
    movs r6, 0\n\
    ldr r1, [sp, 0x4]\n\
    cmp r1, r5\n\
    blt .Levolutionscene_221\n\
    b .Levolutionscene_288\n\
.Levolutionscene_221:\n\
    mov r9, r4\n\
    mov r2, r8\n\
    adds r7, r3, r2\n\
    ldr r0, .Levolutionscene_226 @ =0x000038c4\n\
    add r0, r9\n\
    adds r4, r7, r0\n\
    movs r3, 0\n\
    ldr r0, .Levolutionscene_227 @ =0x000028c4\n\
    add r0, r9\n\
    adds r2, r7, r0\n\
.Levolutionscene_222:\n\
    ldrb r0, [r4]\n\
    adds r0, 0x1\n\
    strb r0, [r4]\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    str r2, [sp, 0xC]\n\
    str r3, [sp, 0x10]\n\
    bl InitEvoInfoUpdate\n\
    ldrb r0, [r4]\n\
    ldr r2, [sp, 0xC]\n\
    ldr r3, [sp, 0x10]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_223\n\
    b .Levolutionscene_282\n\
.Levolutionscene_223:\n\
    adds r6, 0x1\n\
    cmp r6, r5\n\
    blt .Levolutionscene_222\n\
    b .Levolutionscene_288\n\
    .align 2, 0\n\
.Levolutionscene_224: .4byte 0x000070c4\n\
.Levolutionscene_225: .4byte 0x000090c4\n\
.Levolutionscene_226: .4byte 0x000038c4\n\
.Levolutionscene_227: .4byte 0x000028c4\n\
.Levolutionscene_228:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r4, .Levolutionscene_232 @ =gSharedMem + 0x14800\n\
    lsls r0, r3, 1\n\
    ldr r5, [sp]\n\
    lsls r1, r5, 6\n\
    adds r0, r1\n\
    ldr r1, .Levolutionscene_233 @ =0x000070c4\n\
    adds r2, r4, r1\n\
    adds r2, r0, r2\n\
    ldr r5, .Levolutionscene_234 @ =0x000090c4\n\
    adds r1, r4, r5\n\
    adds r0, r1\n\
    ldrh r1, [r0]\n\
    ldrh r0, [r2]\n\
    adds r1, r0\n\
    movs r0, 0xFF\n\
    lsls r0, 8\n\
    ands r0, r1\n\
    lsrs r5, r0, 8\n\
    movs r0, 0xFF\n\
    ands r1, r0\n\
    strh r1, [r2]\n\
    movs r6, 0\n\
    ldr r1, [sp, 0x4]\n\
    cmp r1, r5\n\
    blt .Levolutionscene_229\n\
    b .Levolutionscene_288\n\
.Levolutionscene_229:\n\
    mov r9, r4\n\
    mov r2, r8\n\
    adds r7, r3, r2\n\
    ldr r0, .Levolutionscene_235 @ =0x000038c4\n\
    add r0, r9\n\
    adds r4, r7, r0\n\
    ldr r0, .Levolutionscene_236 @ =0x000028c4\n\
    add r0, r9\n\
    adds r2, r7, r0\n\
.Levolutionscene_230:\n\
    ldrb r0, [r4]\n\
    ldrb r1, [r2]\n\
    cmp r0, r1\n\
    bne .Levolutionscene_231\n\
    b .Levolutionscene_284\n\
.Levolutionscene_231:\n\
    adds r1, r0, 0\n\
    ldr r0, [sp]\n\
    str r2, [sp, 0xC]\n\
    bl InitEvoInfoFinish\n\
    ldrb r0, [r4]\n\
    adds r0, 0x1\n\
    strb r0, [r4]\n\
    adds r6, 0x1\n\
    ldr r2, [sp, 0xC]\n\
    cmp r6, r5\n\
    blt .Levolutionscene_230\n\
    b .Levolutionscene_288\n\
    .align 2, 0\n\
.Levolutionscene_232: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_233: .4byte 0x000070c4\n\
.Levolutionscene_234: .4byte 0x000090c4\n\
.Levolutionscene_235: .4byte 0x000038c4\n\
.Levolutionscene_236: .4byte 0x000028c4\n\
.Levolutionscene_237:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r5, .Levolutionscene_239 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r4, r3, r0\n\
    ldr r1, .Levolutionscene_240 @ =0x000038c4\n\
    adds r0, r5, r1\n\
    adds r0, r4, r0\n\
    ldrb r1, [r0]\n\
    ldr r0, [sp]\n\
    bl HandleAsmFinish\n\
    lsls r0, 24\n\
    cmp r0, 0\n\
    bne .Levolutionscene_238\n\
    b .Levolutionscene_288\n\
.Levolutionscene_238:\n\
    ldr r2, .Levolutionscene_241 @ =0x000008c4\n\
    adds r0, r5, r2\n\
    adds r0, r4, r0\n\
    movs r1, 0x9\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_239: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_240: .4byte 0x000038c4\n\
.Levolutionscene_241: .4byte 0x000008c4\n\
.Levolutionscene_242:\n\
    movs r4, 0\n\
    str r4, [sp, 0x4]\n\
    ldr r5, .Levolutionscene_244 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r4, r3, r0\n\
    ldr r1, .Levolutionscene_245 @ =0x000038c4\n\
    adds r0, r5, r1\n\
    adds r0, r4, r0\n\
    ldrb r1, [r0]\n\
    ldr r0, [sp]\n\
    bl HandleAsmFinish\n\
    lsls r0, 24\n\
    cmp r0, 0\n\
    bne .Levolutionscene_243\n\
    b .Levolutionscene_288\n\
.Levolutionscene_243:\n\
    ldr r2, .Levolutionscene_246 @ =0x000008c4\n\
    adds r0, r5, r2\n\
    adds r0, r4, r0\n\
    movs r1, 0xA\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_244: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_245: .4byte 0x000038c4\n\
.Levolutionscene_246: .4byte 0x000008c4\n\
.Levolutionscene_247:\n\
    movs r4, 0\n\
    str r4, [sp, 0x4]\n\
    ldr r5, .Levolutionscene_249 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r4, r3, r0\n\
    ldr r1, .Levolutionscene_250 @ =0x000038c4\n\
    adds r0, r5, r1\n\
    adds r0, r4, r0\n\
    ldrb r1, [r0]\n\
    ldr r0, [sp]\n\
    bl HandleAsmFinish\n\
    lsls r0, 24\n\
    cmp r0, 0\n\
    bne .Levolutionscene_248\n\
    b .Levolutionscene_288\n\
.Levolutionscene_248:\n\
    ldr r2, .Levolutionscene_251 @ =0x000008c4\n\
    adds r0, r5, r2\n\
    adds r0, r4, r0\n\
    movs r1, 0xB\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_249: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_250: .4byte 0x000038c4\n\
.Levolutionscene_251: .4byte 0x000008c4\n\
.Levolutionscene_252:\n\
    movs r4, 0\n\
    str r4, [sp, 0x4]\n\
    ldr r5, .Levolutionscene_254 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r4, r3, r0\n\
    ldr r1, .Levolutionscene_255 @ =0x000038c4\n\
    adds r0, r5, r1\n\
    adds r0, r4, r0\n\
    ldrb r1, [r0]\n\
    ldr r0, [sp]\n\
    bl HandleAsmFinish\n\
    lsls r0, 24\n\
    cmp r0, 0\n\
    bne .Levolutionscene_253\n\
    b .Levolutionscene_288\n\
.Levolutionscene_253:\n\
    ldr r2, .Levolutionscene_256 @ =0x000008c4\n\
    adds r0, r5, r2\n\
    adds r0, r4, r0\n\
    movs r1, 0xC\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_254: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_255: .4byte 0x000038c4\n\
.Levolutionscene_256: .4byte 0x000008c4\n\
.Levolutionscene_257:\n\
    movs r4, 0\n\
    str r4, [sp, 0x4]\n\
    ldr r6, .Levolutionscene_258 @ =gSharedMem + 0x14800\n\
    mov r0, r8\n\
    adds r5, r3, r0\n\
    ldr r1, .Levolutionscene_259 @ =0x000038c4\n\
    adds r4, r6, r1\n\
    adds r4, r5, r4\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    bl InitEvoInfoUpdate\n\
    ldr r2, .Levolutionscene_260 @ =0x000028c4\n\
    adds r0, r6, r2\n\
    adds r0, r5, r0\n\
    ldrb r1, [r4]\n\
    ldrb r0, [r0]\n\
    cmp r1, r0\n\
    bne .Levolutionscene_262\n\
    ldr r4, .Levolutionscene_261 @ =0x000008c4\n\
    adds r0, r6, r4\n\
    adds r0, r5, r0\n\
    mov r5, sp\n\
    ldrb r5, [r5, 0x4]\n\
    strb r5, [r0]\n\
    b .Levolutionscene_288\n\
    .align 2, 0\n\
.Levolutionscene_258: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_259: .4byte 0x000038c4\n\
.Levolutionscene_260: .4byte 0x000028c4\n\
.Levolutionscene_261: .4byte 0x000008c4\n\
.Levolutionscene_262:\n\
    ldr r1, .Levolutionscene_263 @ =0x000008c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    movs r1, 0x1\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_263: .4byte 0x000008c4\n\
.Levolutionscene_264:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r6, .Levolutionscene_265 @ =gSharedMem + 0x14800\n\
    mov r4, r8\n\
    adds r5, r3, r4\n\
    ldr r0, .Levolutionscene_266 @ =0x000038c4\n\
    adds r4, r6, r0\n\
    adds r4, r5, r4\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    bl InitEvoInfoFinish\n\
    ldr r1, .Levolutionscene_267 @ =0x000028c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    ldrb r1, [r4]\n\
    ldrb r0, [r0]\n\
    cmp r1, r0\n\
    beq .Levolutionscene_275\n\
    ldr r1, .Levolutionscene_268 @ =0x000008c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    movs r1, 0x2\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_265: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_266: .4byte 0x000038c4\n\
.Levolutionscene_267: .4byte 0x000028c4\n\
.Levolutionscene_268: .4byte 0x000008c4\n\
.Levolutionscene_269:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r6, .Levolutionscene_270 @ =gSharedMem + 0x14800\n\
    mov r4, r8\n\
    adds r5, r3, r4\n\
    ldr r0, .Levolutionscene_271 @ =0x000038c4\n\
    adds r4, r6, r0\n\
    adds r4, r5, r4\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    bl InitEvoInfoUpdate\n\
    ldr r1, .Levolutionscene_272 @ =0x000028c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    ldrb r1, [r4]\n\
    ldrb r0, [r0]\n\
    cmp r1, r0\n\
    beq .Levolutionscene_275\n\
    ldr r1, .Levolutionscene_273 @ =0x000008c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    movs r1, 0x3\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_270: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_271: .4byte 0x000038c4\n\
.Levolutionscene_272: .4byte 0x000028c4\n\
.Levolutionscene_273: .4byte 0x000008c4\n\
.Levolutionscene_274:\n\
    movs r2, 0\n\
    str r2, [sp, 0x4]\n\
    ldr r6, .Levolutionscene_276 @ =gSharedMem + 0x14800\n\
    mov r4, r8\n\
    adds r5, r3, r4\n\
    ldr r0, .Levolutionscene_277 @ =0x000038c4\n\
    adds r4, r6, r0\n\
    adds r4, r5, r4\n\
    ldrb r1, [r4]\n\
    ldr r0, [sp]\n\
    bl InitEvoInfoFinish\n\
    ldr r1, .Levolutionscene_278 @ =0x000028c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    ldrb r1, [r4]\n\
    ldrb r0, [r0]\n\
    cmp r1, r0\n\
    bne .Levolutionscene_286\n\
.Levolutionscene_275:\n\
    ldr r2, .Levolutionscene_279 @ =0x000008c4\n\
    adds r0, r6, r2\n\
    adds r0, r5, r0\n\
    mov r4, sp\n\
    ldrb r4, [r4, 0x4]\n\
    strb r4, [r0]\n\
    b .Levolutionscene_288\n\
    .align 2, 0\n\
.Levolutionscene_276: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_277: .4byte 0x000038c4\n\
.Levolutionscene_278: .4byte 0x000028c4\n\
.Levolutionscene_279: .4byte 0x000008c4\n\
.Levolutionscene_280:\n\
    ldr r0, .Levolutionscene_281 @ =0x000008c4\n\
    add r0, r9\n\
    adds r0, r7, r0\n\
    movs r1, 0\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_281: .4byte 0x000008c4\n\
.Levolutionscene_282:\n\
    ldr r0, .Levolutionscene_283 @ =0x000008c4\n\
    add r0, r9\n\
    adds r0, r7, r0\n\
    strb r3, [r0]\n\
    b .Levolutionscene_288\n\
    .align 2, 0\n\
.Levolutionscene_283: .4byte 0x000008c4\n\
.Levolutionscene_284:\n\
    ldr r0, .Levolutionscene_285 @ =0x000008c4\n\
    add r0, r9\n\
    adds r0, r7, r0\n\
    movs r1, 0\n\
    b .Levolutionscene_287\n\
    .align 2, 0\n\
.Levolutionscene_285: .4byte 0x000008c4\n\
.Levolutionscene_286:\n\
    ldr r1, .Levolutionscene_292 @ =0x000008c4\n\
    adds r0, r6, r1\n\
    adds r0, r5, r0\n\
    movs r1, 0x4\n\
.Levolutionscene_287:\n\
    strb r1, [r0]\n\
.Levolutionscene_288:\n\
    mov r3, r10\n\
    ldr r2, .Levolutionscene_293 @ =gSharedMem + 0x14800\n\
    adds r0, r2, 0\n\
    adds r0, 0x84\n\
    ldr r4, [sp]\n\
    adds r0, r4, r0\n\
    adds r4, r2, 0\n\
.Levolutionscene_289:\n\
    ldrb r0, [r0]\n\
    cmp r3, r0\n\
    bge .Levolutionscene_290\n\
    bl .Levolutionscene_119\n\
.Levolutionscene_290:\n\
    ldr r5, [sp, 0x8]\n\
    str r5, [sp]\n\
    cmp r5, 0x3F\n\
    bgt .Levolutionscene_291\n\
    bl .Levolutionscene_116\n\
.Levolutionscene_291:\n\
    ldr r0, [sp, 0x4]\n\
    add sp, 0x14\n\
    pop {r3-r5}\n\
    mov r8, r3\n\
    mov r9, r4\n\
    mov r10, r5\n\
    pop {r4-r7}\n\
    pop {r1}\n\
    bx r1\n\
    .align 2, 0\n\
.Levolutionscene_292: .4byte 0x000008c4\n\
.Levolutionscene_293: .4byte gSharedMem + 0x14800\n\
        .syntax divided");
}

void InitEvoInfoUpdate(u32 a, u8 b)
{
    u8 *r2 = sEvoInfo.unk40C4[a][b / 2];

    if (b % 2 != 0)
        *r2 |= 0xF0;
    else
        *r2 |= 0x0F;
}

void InitEvoInfoFinish(u32 a, u8 b)
{
    u8 *r2 = sEvoInfo.unk40C4[a][b / 2];
    u8 *r1 = r2 + 0x6000;

    if (b % 2 != 0)
    {
        if (!(*r1 & 0xF0))
            *r2 &= 0x0F;
    }
    else
    {
        if (!(*r1 & 0x0F))
            *r2 &= 0xF0;
    }
}

NAKED
void HandleAsmFinish()
{
    asm(".syntax unified\n\
        push {r4-r7,lr}\n\
    adds r4, r0, 0\n\
    lsls r1, 24\n\
    lsrs r6, r1, 24\n\
    ldr r1, .Levolutionscene_295 @ =gSharedMem + 0x14800\n\
    ldr r2, .Levolutionscene_296 @ =0x0000a0c4\n\
    adds r0, r1, r2\n\
    ldrb r0, [r0]\n\
    adds r5, r1, 0\n\
    cmp r0, 0\n\
    bne .Levolutionscene_294\n\
    b .Levolutionscene_309\n\
.Levolutionscene_294:\n\
    movs r1, 0\n\
    movs r3, 0\n\
    cmp r4, 0\n\
    bne .Levolutionscene_297\n\
    movs r1, 0x1\n\
    b .Levolutionscene_298\n\
    .align 2, 0\n\
.Levolutionscene_295: .4byte gSharedMem + 0x14800\n\
.Levolutionscene_296: .4byte 0x0000a0c4\n\
.Levolutionscene_297:\n\
    subs r0, r4, 0x1\n\
    lsls r0, 5\n\
    adds r2, r3, r0\n\
    adds r0, r5, 0\n\
    adds r0, 0xC4\n\
    adds r0, r2, r0\n\
    ldrb r0, [r0]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_298\n\
    ldr r7, .Levolutionscene_300 @ =0x000008c4\n\
    adds r0, r5, r7\n\
    adds r0, r2, r0\n\
    ldrb r0, [r0]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_298\n\
    adds r3, 0x1\n\
    cmp r3, 0x1F\n\
    bgt .Levolutionscene_298\n\
    cmp r4, 0\n\
    bne .Levolutionscene_297\n\
    lsls r0, r1, 24\n\
    movs r1, 0x80\n\
    lsls r1, 17\n\
    adds r0, r1\n\
    lsrs r1, r0, 24\n\
.Levolutionscene_298:\n\
    cmp r3, 0x20\n\
    bne .Levolutionscene_299\n\
    lsls r0, r1, 24\n\
    movs r2, 0x80\n\
    lsls r2, 17\n\
    adds r0, r2\n\
    lsrs r1, r0, 24\n\
.Levolutionscene_299:\n\
    movs r3, 0\n\
    cmp r4, 0x3F\n\
    bne .Levolutionscene_301\n\
    lsls r0, r1, 24\n\
    movs r7, 0x80\n\
    lsls r7, 17\n\
    adds r0, r7\n\
    b .Levolutionscene_302\n\
    .align 2, 0\n\
.Levolutionscene_300: .4byte 0x000008c4\n\
.Levolutionscene_301:\n\
    adds r0, r4, 0x1\n\
    lsls r0, 5\n\
    adds r2, r3, r0\n\
    adds r0, r5, 0\n\
    adds r0, 0xC4\n\
    adds r0, r2, r0\n\
    ldrb r0, [r0]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_303\n\
    ldr r7, .Levolutionscene_310 @ =0x000008c4\n\
    adds r0, r5, r7\n\
    adds r0, r2, r0\n\
    ldrb r0, [r0]\n\
    cmp r0, 0\n\
    bne .Levolutionscene_303\n\
    adds r3, 0x1\n\
    cmp r3, 0x1F\n\
    bgt .Levolutionscene_303\n\
    cmp r4, 0x3F\n\
    bne .Levolutionscene_301\n\
    lsls r0, r1, 24\n\
    movs r1, 0x80\n\
    lsls r1, 17\n\
    adds r0, r1\n\
.Levolutionscene_302:\n\
    lsrs r1, r0, 24\n\
.Levolutionscene_303:\n\
    cmp r3, 0x20\n\
    bne .Levolutionscene_304\n\
    lsls r0, r1, 24\n\
    movs r2, 0x80\n\
    lsls r2, 17\n\
    adds r0, r2\n\
    lsrs r1, r0, 24\n\
.Levolutionscene_304:\n\
    cmp r1, 0x2\n\
    beq .Levolutionscene_309\n\
    subs r0, r6, 0x2\n\
    lsls r0, 24\n\
    lsrs r1, r0, 24\n\
    cmp r0, 0\n\
    bge .Levolutionscene_305\n\
    movs r1, 0\n\
.Levolutionscene_305:\n\
    adds r0, r6, 0x2\n\
    lsls r0, 24\n\
    lsrs r2, r0, 24\n\
    asrs r0, 24\n\
    cmp r0, 0x3F\n\
    ble .Levolutionscene_306\n\
    movs r2, 0x3F\n\
.Levolutionscene_306:\n\
    lsls r1, 24\n\
    asrs r3, r1, 24\n\
    lsls r0, r2, 24\n\
    asrs r2, r0, 24\n\
    adds r6, r1, 0\n\
    adds r7, r0, 0\n\
    cmp r3, r2\n\
    bge .Levolutionscene_314\n\
    cmp r4, 0\n\
    beq .Levolutionscene_314\n\
    subs r0, r4, 0x1\n\
    lsls r5, r0, 7\n\
    ldr r0, .Levolutionscene_311 @ =gSharedMem + 0x188C4\n\
    mov r12, r0\n\
.Levolutionscene_307:\n\
    asrs r0, r3, 1\n\
    lsls r0, 2\n\
    adds r0, r5\n\
    add r0, r12\n\
    ldr r1, [r0]\n\
    movs r0, 0x1\n\
    ands r0, r3\n\
    cmp r0, 0\n\
    beq .Levolutionscene_312\n\
    ldrb r1, [r1]\n\
    movs r0, 0xF0\n\
.Levolutionscene_308:\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    beq .Levolutionscene_313\n\
.Levolutionscene_309:\n\
    movs r0, 0x1\n\
    b .Levolutionscene_320\n\
    .align 2, 0\n\
.Levolutionscene_310: .4byte 0x000008c4\n\
.Levolutionscene_311: .4byte gSharedMem + 0x188C4\n\
.Levolutionscene_312:\n\
    ldrb r1, [r1]\n\
    movs r0, 0xF\n\
    b .Levolutionscene_308\n\
.Levolutionscene_313:\n\
    adds r3, 0x1\n\
    cmp r3, r2\n\
    bge .Levolutionscene_314\n\
    cmp r4, 0\n\
    bne .Levolutionscene_307\n\
.Levolutionscene_314:\n\
    asrs r3, r6, 24\n\
    asrs r1, r7, 24\n\
    cmp r3, r1\n\
    bge .Levolutionscene_319\n\
    cmp r4, 0x3F\n\
    beq .Levolutionscene_319\n\
    adds r0, r4, 0x1\n\
    lsls r5, r0, 7\n\
    ldr r6, .Levolutionscene_316 @ =gSharedMem + 0x188C4\n\
    adds r2, r1, 0\n\
.Levolutionscene_315:\n\
    asrs r0, r3, 1\n\
    lsls r0, 2\n\
    adds r0, r5\n\
    adds r0, r6\n\
    ldr r1, [r0]\n\
    movs r0, 0x1\n\
    ands r0, r3\n\
    cmp r0, 0\n\
    beq .Levolutionscene_317\n\
    ldrb r1, [r1]\n\
    movs r0, 0xF0\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    beq .Levolutionscene_318\n\
    b .Levolutionscene_309\n\
    .align 2, 0\n\
.Levolutionscene_316: .4byte gSharedMem + 0x188C4\n\
.Levolutionscene_317:\n\
    ldrb r1, [r1]\n\
    movs r0, 0xF\n\
    ands r0, r1\n\
    cmp r0, 0\n\
    bne .Levolutionscene_309\n\
.Levolutionscene_318:\n\
    adds r3, 0x1\n\
    cmp r3, r2\n\
    bge .Levolutionscene_319\n\
    cmp r4, 0x3F\n\
    bne .Levolutionscene_315\n\
.Levolutionscene_319:\n\
    movs r0, 0\n\
.Levolutionscene_320:\n\
    pop {r4-r7}\n\
    pop {r1}\n\
    bx r1\n\
        .syntax divided");
}

// Functions below are vblank callbacks and are used

static void EvoDummyFunc(void)
{

}

static void VBlankCB_EvolutionScene(void)
{
    REG_BG0CNT = BGCNT_SCREENBASE(24) | BGCNT_16COLOR | BGCNT_TXT256x256 | BGCNT_AFF512x512 | BGCNT_PRIORITY(3); // 0x9803
    REG_BG0HOFS = gBattle_BG0_X;
    REG_BG0VOFS = gBattle_BG0_Y;
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void VBlankCB_TradeEvolutionScene(void)
{
    REG_BG0HOFS = gBattle_BG0_X;
    REG_BG0VOFS = gBattle_BG0_Y;
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void PrintTradeYesNoPrompt(void)
{
    u8 text[32];

    StringCopy(text, gOtherText_YesNoAndPlayer);
    StringAppend(text, &sTradeYesNoOptions[sEvoCursorPos][0]);
    Text_InitWindow((struct Window *)&gTradeRuntime->window,
                    text,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime) + 0x90,
                    25,
                    9);
    Text_PrintWindow8002F44((struct Window *)&gTradeRuntime->window);
}

static void PrintTradeYesNoMessage(void)
{
    u8 text[32];

    StringCopy(text, gOtherText_YesNoAndPlayer);
    StringAppend(text, sTradeYesNoFixed);
    Text_InitWindow((struct Window *)&gTradeRuntime->window,
                    text,
                    EVO_TRADE_BASE_TILE_NUM(gTradeRuntime) + 0x90,
                    25,
                    9);
    Text_PrintWindow8002F44((struct Window *)&gTradeRuntime->window);
}
