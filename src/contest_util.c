#include "global.h"
#include "contest_util.h"
#include "battle.h"
#include "util.h"
#include "constants/songs.h"
#include "contest.h"
#include "contest_link.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "ewram.h"
#include "field_effect.h"
#include "field_specials.h"
#include "graphics.h"
#include "link.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon_icon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "trig.h"
#include "tv.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

u8 StringLengthU8(const u8 *str) asm("StringLength");

#define GET_CONTEST_WINNER(var) {           \
    for ((var) = 0; (var) < 4; (var)++)     \
    {                                       \
        if (gContestFinalStandings[i] == 0) \
            break;                          \
    }                                       \
}

struct UnkEwramStruct18000 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0a;
    s16 unk_0c[4];
    u8 unk_14;
};

struct UnkEwramStruct18018 {
    s32 unk_00;
    s32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
};

#define eContestLink80C2020Struct2018000 (*(struct UnkEwramStruct18000 *)(gSharedMem + 0x18000))
#define eContestLink80C2020Struct2018018 ((struct UnkEwramStruct18018 *)(gSharedMem + 0x18018))
#define eContestLink80C2020Struct2018068 (gSharedMem + 0x18068)

static void HandleRunTasksInitialize(void);
static void HandleScanlineEffectInitBlank(void);
static void SetOtherTextLinkStandby(u8 taskId);
static void GetLinkPlayerCountInitialize(u8 taskId);
static void SetTaskFuncWithFollowup(u8 taskId);
static void IsLinkTaskFinishedInitialize(u8 taskId);
static void CreateTaskUpdate(u8 taskId);
static void TaskTaskId(u8 taskId);
static void SetContestTextRoundResults(u8 taskId);
static void TaskTaskIdInitialize(u8 taskId);
static void Task_AnnounceWinner(u8 taskId);
static void Task_ShowWinnerMonBanner(u8 taskId);
static void Task_SetSeenWinnerMon(u8 taskId);
static void SetCloseLinkCallbackInitialize(u8 taskId);
static void SetIsLinkContest(u8 taskId);
static void GetContestWinnerSaveIdxInitialize(u8 taskId);
static void Task_EndShowContestResults(u8 taskId);
static void InitBattleBGInitialize(u8 taskId);
static void BlendPaletteFinish(u8 taskId);
static void LoadAllContestMonIcons(u8 srcOffset, bool8 useDmaNow);
void LoadAllContestMonIconPalettes(void);
void HandleAsmUnified(const u8 *string, u32 spriteId);
void LoadSpriteSheetFinish(void);
u16 HandleAsmUnifiedFinish(const u8 *string);
void SetSpriteCallbackContestLink(s16 data4, u16 pos0y, u16 data5, u16 data6);
void SetSpriteCallbackContestLinkInitialize(u16 a0);
void SetSpriteCallbackContestLinkUpdate(struct Sprite *sprite);
void HandleState04(struct Sprite *sprite);
void SpriteCallbackState(struct Sprite *sprite);
void ShowLinkResultsTextBox(const u8 *string);
void SpriteCallbackBattleWIN(void);
void HandleAsmUnifiedInitialize(void);
u8 InitContestMonRoundPoints(u8 a0, u8 a1);
s8 InitContestMonRoundPointsInitialize(u8 a0, u8 a1);
void Task_DrawFinalStandingNumber(u8 taskId);
void BlendPaletteWait(u8 taskId);
void HandleAsmUnifiedUpdate(u8 taskId);
void SetSpriteCallbackDummyWait(struct Sprite *sprite);
void SetSpriteCallbackDummyPrepare(struct Sprite *sprite);
void Task_CreateConfetti(u8 taskId);
void HandleAsmUpdate(struct Sprite *sprite);
void CreateTaskPrepare(u8 a0, u8 a1);
void InitContestMons(u8 taskId);
void CalculateContestantsResultData(void);
void MultiBootWaitCycles(u8 a0, u8 a1);
void Task_ShowTourneyTree(u8 taskId);
void Task_StartCommunication(u8 taskId);
void Task_StartCommunicateRng(u8 taskId);
void Task_StartCommunicateLeaderIds(u8 taskId);
void Task_StartCommunicateCategory(u8 taskId);
void Task_LinkContest_SetUpContest(u8 taskId);
void Task_LinkContest_CalculateTurnOrder(u8 taskId);
void Task_LinkContest_FinalizeConnection(u8 taskId);
void Task_LinkContest_Disconnect(u8 taskId);
void Task_LinkContest_WaitDisconnect(u8 taskId);

const u16 gContestLinkMonIcon0[] = INCBIN_U16("graphics/unknown/unknown_3D1624/0.4bpp");
const u16 gContestLinkMonIcon1[] = INCBIN_U16("graphics/unknown/unknown_3D1624/1.4bpp");
const u16 gContestLinkMonIcon2[] = INCBIN_U16("graphics/unknown/unknown_3D1624/2.4bpp");
const u16 gContestLinkMonIcon3[] = INCBIN_U16("graphics/unknown/unknown_3D1624/3.4bpp");
const u16 gContestLinkMonIcon4[] = INCBIN_U16("graphics/unknown/unknown_3D1624/4.4bpp");
const u16 gContestLinkMonIcon5[] = INCBIN_U16("graphics/unknown/unknown_3D1624/5.4bpp");
const u16 gContestLinkMonIcon6[] = INCBIN_U16("graphics/unknown/unknown_3D1624/6.4bpp");
const u16 gContestLinkMonIcon7[] = INCBIN_U16("graphics/unknown/unknown_3D1624/7.4bpp");
const u16 gMiscBlank_Pal[] = INCBIN_U16("graphics/interface/blank.gbapal");

const struct OamData gOamData_AffineOff_ObjNormal_64x32_7 = {
    .shape = ST_OAM_H_RECTANGLE,
    .size = 3,
    .priority = 3,
    .paletteNum = 2
};

const struct SpriteTemplate gContestLinkUtilSpriteTemplate001 = {
    0xbc1,
    0xbc1,
    &gOamData_AffineOff_ObjNormal_64x32_7,
    gDummySpriteAnimTable,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCallbackDummy
};

const struct SpriteSheet gContestLinkMonSpriteSheets[] = {
    {gMiscBlank_Gfx, 0x400, 0xbc1},
    {gMiscBlank_Gfx, 0x400, 0xbc2},
    {gMiscBlank_Gfx, 0x400, 0xbc3},
    {gMiscBlank_Gfx, 0x400, 0xbc4},
    {gMiscBlank_Gfx, 0x400, 0xbc5},
    {gMiscBlank_Gfx, 0x400, 0xbc6},
    {gMiscBlank_Gfx, 0x400, 0xbc7},
    {gMiscBlank_Gfx, 0x400, 0xbc8},
};

const struct SpritePalette gContestLinkMonSpritePalette = {
    gMiscBlank_Pal, 0xbc1
};

const struct OamData gOamData_AffineOff_ObjNormal_8x8_13 = {};

const struct SpriteTemplate gContestLinkUtilSpriteTemplate002 = {
    0xbc9,
    0xbc9,
    &gOamData_AffineOff_ObjNormal_8x8_13,
    gDummySpriteAnimTable,
    NULL,
    gDummySpriteAffineAnimTable,
    HandleAsmUpdate
};

const struct CompressedSpriteSheet gContestConfettiSpriteSheet = {gContestConfetti_Gfx, 0x220, 0xbc9};

const struct CompressedSpritePalette gContestConfettiSpritePalette = {gContestConfetti_Pal, 0xbc9};

extern const u8 sText_ContestColorRed[];
extern const u8 sText_ContestSlash[];
extern const u8 gText_ContestResultsTextWindowStyle[];

void HandleTextInitWindowWith(void)
{
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP;
    Text_LoadWindowTemplate(26);
    Text_InitWindowWithTemplate(&gMenuWindow, 26);
    REG_BG0CNT = BGCNT_WRAP | BGCNT_SCREENBASE(30);
    REG_BG1CNT = BGCNT_PRIORITY(3) | BGCNT_SCREENBASE(24);
    REG_BG2CNT = BGCNT_PRIORITY(3) | BGCNT_SCREENBASE(28);
    REG_BG3CNT = BGCNT_WRAP | BGCNT_PRIORITY(3) | BGCNT_SCREENBASE(26);
    REG_MOSAIC = 0;
    REG_WININ = 0x3f3f;
    REG_WINOUT = 0x3f2e;
    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WIN1H = 0;
    REG_WIN1V = 0;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_DISPCNT |= DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;
    gBattle_WIN0H = 0;
    gBattle_WIN0V = 0;
    gBattle_WIN1H = 0;
    gBattle_WIN1V = 0;
}

void HandleABS(void)
{
    int i;
    int j;
    s8 r7;
    s8 r4;
    u16 r6;
    u16 r3;
    register const u8 *src asm("r0");

    DmaFill32Large(3, 0, (void *)VRAM, VRAM_SIZE, 0x1000);
    src = gContestMisc2Gfx;
    LZDecompressVram(src, (void *)VRAM);
    LZDecompressVram(gContestMisc2Tilemap3, BG_SCREEN_ADDR(26));
    LZDecompressVram(gContestMisc2Tilemap2, BG_SCREEN_ADDR(28));
    LZDecompressVram(gContestMisc2Tilemap1, BG_SCREEN_ADDR(30));
    HandleAsmUnifiedInitialize();
    LoadCompressedPalette(gContestMisc2Palette, 0, 0x200);
    LoadFontDefaultPalette(26);
    for (i = 0; i < 4; i++)
    {
        r7 = InitContestMonRoundPoints(i, 1);
        r4 = InitContestMonRoundPointsInitialize(i, 1);
        for (j = 0; j < 10; j++)
        {
            r6 = 0x60b2;
            if (j < r7)
                r6 = 0x60b4;
            if (j < ABS(r4))
            {
                r3 = 0x60a4;
                if (r4 < 0)
                    r3 = 0x60a6;
            }
            else
                r3 = 0x60a2;
            ((u16 *)BG_VRAM)[i * 0x60 + j + 0x60b3] = r6;
            ((u16 *)BG_VRAM)[i * 0x60 + j + 0x60d3] = r3;
        }
    }
}

void LoadContestMonName(u8 monIndex)
{
    u16 top = 4 + 3 * monIndex;
    u8 *str;

    if (monIndex == gContestPlayerMonIndex)
        str = StringCopy(gDisplayedStringBattle, sText_ContestColorRed);
    else
        str = gDisplayedStringBattle;
    StringCopy(str, gContestMons[monIndex].nickname);
    Text_InitWindowAndPrintText(&gMenuWindow, gDisplayedStringBattle, monIndex * 20 + 770, 7, top);
    if (monIndex == gContestPlayerMonIndex)
        str = StringCopy(gDisplayedStringBattle, sText_ContestColorRed);
    else
        str = gDisplayedStringBattle;
    StringCopy(str, sText_ContestSlash);
    StringAppend(str, gContestMons[monIndex].trainerName);
    Text_InitWindowAndPrintText(&gMenuWindow, gDisplayedStringBattle, monIndex * 16 + 850, 12, top);
}

void HandleStateDisplayedStringBattle(void)
{
    int i;

    for (i = 0; i < 4; i++)
        LoadContestMonName(i);
}

void CB2_StartShowContestResults(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetVBlankCallback(NULL);
    HandleTextInitWindowWith();
    ScanlineEffect_Clear();
    ResetPaletteFade();
    ResetSpriteData();
    ResetTasks();
    FreeAllSpritePalettes();
    HandleABS();
    LoadAllContestMonIconPalettes();
    LoadAllContestMonIcons(0, TRUE);
    HandleStateDisplayedStringBattle();
    eContestLink80C2020Struct2018000 = (struct UnkEwramStruct18000){};
    memset(eContestLink80C2020Struct2018018, 0, 4 * sizeof(struct UnkEwramStruct18018));
    LoadSpriteSheetFinish();
    BeginNormalPaletteFade(0xffffffff, 0, 16, 0, 0);
    gPaletteFade.bufferTransferDisabled = FALSE;
    eContestLink80C2020Struct2018000.unk_02 = CreateTask(SetOtherTextLinkStandby, 5);
    SetMainCallback2(HandleRunTasksInitialize);
    gBattle_WIN1H = 0xf0;
    gBattle_WIN1V = 0x80a0;
    CreateTask(InitBattleBGInitialize, 20);
    CalculateContestantsResultData();
    PlayBGM(MUS_CONTEST_RESULTS);
    SetVBlankCallback(HandleScanlineEffectInitBlank);
}

static void HandleRunTasksInitialize(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

static void HandleScanlineEffectInitBlank(void)
{
    REG_BG0HOFS = gBattle_BG0_X;
    REG_BG0VOFS = gBattle_BG0_Y;
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;
    REG_WIN0H = gBattle_WIN0H;
    REG_WIN0V = gBattle_WIN0V;
    REG_WIN1H = gBattle_WIN1H;
    REG_WIN1V = gBattle_WIN1V;
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void SetOtherTextLinkStandby(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (gIsLinkContest & 1)
        {
            ShowLinkResultsTextBox(gOtherText_LinkStandby);
            gTasks[taskId].func = GetLinkPlayerCountInitialize;
        }
        else
        {
            gTasks[taskId].func = CreateTaskUpdate;
        }
    }
}

static void GetLinkPlayerCountInitialize(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers && GetLinkPlayerCount() == MAX_LINK_PLAYERS)
    {
        CreateTask(SetTaskFuncWithFollowup, 0);
        gTasks[taskId].func = TaskDummy;
    }
}

static void SetTaskFuncWithFollowup(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateMonIdxs, IsLinkTaskFinishedInitialize);
}

static void IsLinkTaskFinishedInitialize(u8 taskId)
{
    if (IsLinkTaskFinished())
    {
        DestroyTask(taskId);
        gTasks[eContestLink80C2020Struct2018000.unk_02].func = CreateTaskUpdate;
        SpriteCallbackBattleWIN();
    }
}

static void CreateTaskUpdate(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0)
    {
        CreateTask(BlendPaletteFinish, 20);
        HandleAsmUnified(gContestText_AnnounceResults, eContestLink80C2020Struct2018000.unk_00);
        SetSpriteCallbackContestLink(HandleAsmUnifiedFinish(gContestText_AnnounceResults), 0x90, 0x78, 0x440);
        gTasks[taskId].data[0]++;
    }
    else if (gTasks[taskId].data[0] == 1)
    {
        if (eContestLink80C2020Struct2018000.unk_04 == 0)
        {
            gTasks[taskId].data[1] = 0;
            gTasks[taskId].data[0]++;
        }
    }
    else if (gTasks[taskId].data[0] == 2)
    {
        if (++gTasks[taskId].data[1] == 0x15)
        {
            gTasks[taskId].data[1] = 0;
            gTasks[taskId].data[0]++;
        }
    }
    else if (gTasks[taskId].data[0] == 3)
    {
        HandleAsmUnified(gContestText_PreliminaryResults, eContestLink80C2020Struct2018000.unk_00);
        SetSpriteCallbackContestLink(HandleAsmUnifiedFinish(gContestText_PreliminaryResults), 0x90, 0xffff, 0x440);
        gTasks[taskId].data[0]++;
    }
    else if (gTasks[taskId].data[0] == 4)
    {
        if (eContestLink80C2020Struct2018000.unk_04 == 2)
        {
            gTasks[taskId].data[0] = 0;
            gTasks[taskId].func = TaskTaskId;
        }
    }
}

static void TaskTaskId(u8 taskId)
{
    switch (gTasks[taskId].data[0])
    {
        case 0:
            if (eContestLink80C2020Struct2018000.unk_0a == 0)
            {
                MultiBootWaitCycles(0, gTasks[taskId].data[2]++);
                if (eContestLink80C2020Struct2018000.unk_14 == 0)
                {
                    gTasks[taskId].data[0] = 2;
                }
                else
                {
                    gTasks[taskId].data[0]++;
                }
            }
            break;
        case 1:
            if (eContestLink80C2020Struct2018000.unk_14 == 0)
            {
                gTasks[taskId].data[0] = 0;
            }
            break;
        case 2:
            SetSpriteCallbackContestLinkInitialize(0x440);
            gTasks[taskId].data[0] = 0;
            gTasks[taskId].data[2] = 0;
            gTasks[taskId].func = SetContestTextRoundResults;
            break;
    }
}

static void SetContestTextRoundResults(u8 taskId)
{
    if (eContestLink80C2020Struct2018000.unk_04 == 0)
    {
        if (++gTasks[taskId].data[1] == 21)
        {
            gTasks[taskId].data[1] = 0;
            HandleAsmUnified(gContestText_Round2Results, eContestLink80C2020Struct2018000.unk_00);
            SetSpriteCallbackContestLink(HandleAsmUnifiedFinish(gContestText_Round2Results), 0x90, 0xffff, 0x440);
        }
    }
    else if (eContestLink80C2020Struct2018000.unk_04 == 2)
    {
        gTasks[taskId].func = TaskTaskIdInitialize;
    }
}

static void TaskTaskIdInitialize(u8 taskId)
{
    switch (gTasks[taskId].data[0])
    {
        case 0:
            if (eContestLink80C2020Struct2018000.unk_0a == 0)
            {
                MultiBootWaitCycles(1, gTasks[taskId].data[2]++);
                if (eContestLink80C2020Struct2018000.unk_14 == 0)
                {
                    gTasks[taskId].data[0] = 2;
                }
                else
                {
                    gTasks[taskId].data[0]++;
                }
            }
            break;
        case 1:
            if (eContestLink80C2020Struct2018000.unk_14 == 0)
            {
                gTasks[taskId].data[0] = 0;
            }
            break;
        case 2:
            SetSpriteCallbackContestLinkInitialize(0x440);
            gTasks[taskId].data[0] = 0;
            gTasks[taskId].func = Task_AnnounceWinner;
            break;
    }
}

static void Task_AnnounceWinner(u8 taskId)
{
    int i;
    u8 taskId2;
    u8 strbuf[100];

    switch (gTasks[taskId].data[0])
    {
        case 0:
            if (eContestLink80C2020Struct2018000.unk_04 == 0)
                gTasks[taskId].data[0]++;
            break;
        case 1:
            if (++gTasks[taskId].data[1] == 31)
            {
                gTasks[taskId].data[1] = 0;
                gTasks[taskId].data[0]++;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++)
            {
                taskId2 = CreateTask(Task_DrawFinalStandingNumber, 10);
                gTasks[taskId2].data[0] = gContestFinalStandings[i];
                gTasks[taskId2].data[1] = i;
            }
            gTasks[taskId].data[0]++;
            break;
        case 3:
            if (eContestLink80C2020Struct2018000.unk_05 == 4)
            {
                if (++gTasks[taskId].data[1] == 31)
                {
                    gTasks[taskId].data[1] = 0;
                    CreateTask(HandleAsmUnifiedUpdate, 10);
                    gTasks[taskId].data[0]++;
                    GET_CONTEST_WINNER(i);
                    CreateTaskPrepare(i, 14);
                }
            }
            break;
        case 4:
            if (++gTasks[taskId].data[1] == 21)
            {
                gTasks[taskId].data[1] = 0;
                GET_CONTEST_WINNER(i);
                StringCopy(gStringVar1, gContestMons[i].trainerName);
                StringCopy(gStringVar2, gContestMons[i].nickname);
                StringExpandPlaceholders(strbuf, gContestText_PokeWon);
                HandleAsmUnified(strbuf, eContestLink80C2020Struct2018000.unk_00);
                SetSpriteCallbackContestLink(HandleAsmUnifiedFinish(strbuf), 0x90, 0xffff, 0x440);
                gTasks[taskId].data[0]++;
            }
            break;
        case 5:
            gTasks[taskId].data[0] = 0;
            gTasks[taskId].func = Task_ShowWinnerMonBanner;
            break;
    }
}

static void Task_ShowWinnerMonBanner(u8 taskId)
{
    int i;
    u8 spriteId;
    u16 species;
    u32 personality;
    u32 otId;
    const struct CompressedSpritePalette *monPal;

    switch (gTasks[taskId].data[0])
    {
        case 0:
            gBattle_WIN0H = 0xf0;
            gBattle_WIN0V = 0x5050;
            GET_CONTEST_WINNER(i);
            species = gContestMons[i].species;
            personality = gContestMons[i].personality;
            otId = gContestMons[i].otId;
            HandleLoadSpecialPokePic(gMonFrontPicTable + species, gMonFrontPicCoords[species].coords, gMonFrontPicCoords[species].y_offset, (void *)gSharedMem, gMonSpriteGfx_Sprite_ptr[1], species, personality);
            monPal = GetMonSpritePalStructFromOtIdPersonality(species, otId, personality);
            LoadCompressedObjectPalette(monPal);
            SetMultiuseSpriteTemplateToPokemon(species, 1);
            gCreatingSpriteTemplate.paletteTag = monPal->tag;
            spriteId = CreateSprite(&gCreatingSpriteTemplate, 0x110, 0x50, 10);
            gSprites[spriteId].data[1] = species;
            gSprites[spriteId].oam.priority = 0;
            gSprites[spriteId].callback = SetSpriteCallbackDummyWait;
            eContestLink80C2020Struct2018000.unk_08 = spriteId;
            LoadCompressedObjectPic(&gContestConfettiSpriteSheet);
            LoadCompressedObjectPalette(&gContestConfettiSpritePalette);
            CreateTask(Task_CreateConfetti, 10);
            gTasks[taskId].data[0]++;
            break;
        case 1:
            if (++gTasks[taskId].data[3] == 1)
            {
                u8 win0v;
                gTasks[taskId].data[3] = 0;
                gTasks[taskId].data[2] += 2;
                if (gTasks[taskId].data[2] > 0x20)
                    gTasks[taskId].data[2] = 0x20;
                win0v = gTasks[taskId].data[2];
                gBattle_WIN0V = ((0x50 - win0v) << 8) | (0x50 + win0v);
                if (win0v == 0x20)
                {
                    gTasks[taskId].data[0]++;
                }
            }
            break;
        case 2:
            if (eContestLink80C2020Struct2018000.unk_06 == 1)
            {
                gTasks[taskId].data[0]++;
            }
            break;
        case 3:
            if (++gTasks[taskId].data[1] == 121)
            {
                gTasks[taskId].data[1] = 0;
                gSprites[eContestLink80C2020Struct2018000.unk_08].callback = SetSpriteCallbackDummyPrepare;
                gTasks[taskId].data[0]++;
            }
            break;
        case 4:
            if (eContestLink80C2020Struct2018000.unk_06 == 2)
            {
                u8 win0v = (gBattle_WIN0V >> 8);
                win0v += 2;
                if (win0v > 0x50)
                    win0v = 0x50;
                gBattle_WIN0V = (win0v << 8) | (0xa0 - win0v);
                if (win0v == 0x50)
                {
                    gTasks[taskId].data[0]++;
                }
            }
            break;
        case 5:
            if (eContestLink80C2020Struct2018000.unk_06 == 2)
            {
                eContestLink80C2020Struct2018000.unk_09 = 1;
                gTasks[taskId].data[0] = 0;
                gTasks[taskId].func = Task_SetSeenWinnerMon;
            }
            break;
    }
}

static void Task_SetSeenWinnerMon(u8 taskId)
{
    int i;

    if (JOY_NEW(A_BUTTON))
    {
        if (!(gIsLinkContest & 1))
        {
            for (i = 0; i < 4; i++)
            {
                GetSetPokedexFlag(SpeciesToNationalPokedexNum(gContestMons[i].species), FLAG_SET_SEEN);
            }
        }
        gTasks[taskId].func = SetCloseLinkCallbackInitialize;
    }
}

static void SetCloseLinkCallbackInitialize(u8 taskId)
{
    if (gIsLinkContest & 1)
    {
        ShowLinkResultsTextBox(gOtherText_LinkStandby);
        SetCloseLinkCallback();
        gTasks[taskId].func = SetIsLinkContest;
    }
    else
    {
        gTasks[taskId].func = GetContestWinnerSaveIdxInitialize;
    }
}

static void SetIsLinkContest(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers == 0)
    {
        gIsLinkContest = 0;
        SpriteCallbackBattleWIN();
        gTasks[taskId].func = GetContestWinnerSaveIdxInitialize;
    }
}

static void GetContestWinnerSaveIdxInitialize(u8 taskId)
{
    BravoTrainerPokemonProfile_BeforeInterview2(gContestFinalStandings[gContestPlayerMonIndex]);
    TryGainNewFanFromCounter(2);
    Contest_SaveWinner(gSpecialVar_ContestRank);
    Contest_SaveWinner(0xFE);
    eCurContestWinnerIsForArtist = TRUE;
    eCurContestWinnerSaveIdx = GetContestWinnerSaveIdx(0xfe, 0);
    BeginHardwarePaletteFade(0xff, 0, 0, 16, 0);
    gTasks[taskId].func = Task_EndShowContestResults;
}

static void Task_EndShowContestResults(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (gTasks[taskId].data[1] == 0)
        {
            DestroyTask(eContestLink80C2020Struct2018000.unk_03);
            BlendPalettes(0x0000ffff, 16, 0);
            gTasks[taskId].data[1]++;
        }
        else if (gTasks[taskId].data[1] == 1)
        {
            BlendPalettes(0xffff0000, 16, 0);
            gTasks[taskId].data[1]++;
        }
        else
        {
            REG_BLDCNT = 0;
            REG_BLDY = 0;
            DestroyTask(taskId);
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        }
    }
}

static void InitBattleBGInitialize(u8 taskId)
{
    gBattle_BG3_X += 2;
    gBattle_BG3_Y++;
    if (gBattle_BG3_X > 0xff)
        gBattle_BG3_X -= 0xff;
    if (gBattle_BG3_Y > 0xff)
        gBattle_BG3_Y -= 0xff;
}

static void BlendPaletteFinish(u8 taskId)
{
    if (++gTasks[taskId].data[0] == 2)
    {
        gTasks[taskId].data[0] = 0;
        if (gTasks[taskId].data[2] == 0)
            gTasks[taskId].data[1]++;
        else
            gTasks[taskId].data[1]--;
        if (gTasks[taskId].data[1] == 16)
            gTasks[taskId].data[2] = 1;
        else if (gTasks[taskId].data[1] == 0)
            gTasks[taskId].data[2] = 0;
        BlendPalette(0x6b, 0x01, gTasks[taskId].data[1], RGB(30, 22, 11));
        BlendPalette(0x68, 0x01, gTasks[taskId].data[1], RGB(31, 31, 31));
        BlendPalette(0x6e, 0x01, gTasks[taskId].data[1], RGB(30, 29, 29));
    }
    if (gTasks[taskId].data[1] == 0)
        eContestLink80C2020Struct2018000.unk_0a = 0;
    else
        eContestLink80C2020Struct2018000.unk_0a = 1;
}

void LoadContestMonIcon(u16 species, u8 destOffset, u8 srcOffset, bool8 useDmaNow, u32 personality)
{
    int i;
    int j;
    u16 tile;
    u16 offset;
    u16 var0;
    u16 var1;

    if (useDmaNow)
    {
        DmaCopy32Defvars(3, GetMonIconPtr(species, personality) + (srcOffset << 9) + 0x80, BG_CHAR_ADDR(1) + (destOffset << 9), 0x180);
        var0 = ((destOffset + 10) << 12);
        var1 = (destOffset * 16 + 0x200);
        tile = var1 | var0;
        offset = destOffset * 0x60 + 0x83;
        for (i = 0; i < 3; i++)
        {
            for (j = 0; j < 4; j++)
            {
                ((u16 *)BG_CHAR_ADDR(3))[(i << 5) + j + offset] = tile;
                tile++;
            }
        }
    }
    else
    {
        RequestSpriteCopy(GetMonIconPtr(species, personality) + (srcOffset << 9) + 0x80, BG_CHAR_ADDR(1) + (destOffset << 9), 0x180);
    }
}

static void LoadAllContestMonIcons(u8 srcOffset, bool8 useDmaNow)
{
    int i;

    for (i = 0; i < 4; i++)
    {
        LoadContestMonIcon(gContestMons[i].species, i, srcOffset, useDmaNow, gContestMons[i].personality);
    }
}

void LoadAllContestMonIconPalettes(void)
{
    int i;
    register u16 species asm("r0");

    for (i = 0; i < 4; i++)
    {
        species = mon_icon_convert_unown_species_id(gContestMons[i].species, 0);
        LoadPalette(gMonIconPalettes[gMonIconPaletteIndices[species]], 0xa0 + 0x10 * i, 0x20);
    }
}

asm(".include \"constants/gba_constants.inc\"");
asm(".include \"asm/macros.inc\"");
NAKED
void HandleAsmUnified(const u8 *string, u32 spriteId)
{
    asm_unified("\tpush {r4-r7,lr}\n"
                "\tmov r7, r10\n"
                "\tmov r6, r9\n"
                "\tmov r5, r8\n"
                "\tpush {r5-r7}\n"
                "\tsub sp, 0x1C\n"
                "\tmov r10, r0\n"
                "\tlsls r1, 24\n"
                "\tlsrs r1, 24\n"
                "\tlsls r2, r1, 4\n"
                "\tadds r2, r1\n"
                "\tlsls r2, 2\n"
                "\tldr r3, _3158_L1 @ =gSprites\n"
                "\tadds r2, r3\n"
                "\tmov r1, sp\n"
                "\tldrh r0, [r2, 0x4]\n"
                "\tlsls r0, 22\n"
                "\tlsrs r0, 22\n"
                "\tstrh r0, [r1]\n"
                "\tmov r4, sp\n"
                "\tmovs r0, 0x2E\n"
                "\tldrsh r1, [r2, r0]\n"
                "\tlsls r0, r1, 4\n"
                "\tadds r0, r1\n"
                "\tlsls r0, 2\n"
                "\tadds r0, r3\n"
                "\tldrh r0, [r0, 0x4]\n"
                "\tlsls r0, 22\n"
                "\tlsrs r0, 22\n"
                "\tstrh r0, [r4, 0x2]\n"
                "\tmovs r0, 0x30\n"
                "\tldrsh r1, [r2, r0]\n"
                "\tlsls r0, r1, 4\n"
                "\tadds r0, r1\n"
                "\tlsls r0, 2\n"
                "\tadds r0, r3\n"
                "\tldrh r0, [r0, 0x4]\n"
                "\tlsls r0, 22\n"
                "\tlsrs r0, 22\n"
                "\tstrh r0, [r4, 0x4]\n"
                "\tmovs r0, 0x32\n"
                "\tldrsh r1, [r2, r0]\n"
                "\tlsls r0, r1, 4\n"
                "\tadds r0, r1\n"
                "\tlsls r0, 2\n"
                "\tadds r0, r3\n"
                "\tldrh r0, [r0, 0x4]\n"
                "\tlsls r0, 22\n"
                "\tlsrs r0, 22\n"
                "\tstrh r0, [r4, 0x6]\n"
                "\tldr r1, _3158_L2 @ =gDisplayedStringBattle\n"
                "\tmov r8, r1\n"
                "\tldr r0, _3158_L3 @ =gText_ContestResultsTextWindowStyle\n"
                "\tmov r9, r0\n"
                "\tldr r1, _3158_L4 @ =0x06010000\n"
                "\tldr r3, _3158_L5 @ =0x040000d4\n"
                "\tldr r7, _3158_L6 @ =0x85000100\n"
                "\tmov r2, sp\n"
                "\tmovs r6, 0\n"
                "\tadd r5, sp, 0x8\n"
                "\tmovs r4, 0x3\n"
                "_3158_CLEAR:\n"
                "\tldrh r0, [r2]\n"
                "\tlsls r0, 5\n"
                "\tadds r0, r1\n"
                "\tstr r6, [sp, 0x8]\n"
                "\tstr r5, [r3]\n"
                "\tstr r0, [r3, 0x4]\n"
                "\tstr r7, [r3, 0x8]\n"
                "\tldr r0, [r3, 0x8]\n"
                "\tadds r2, 0x2\n"
                "\tsubs r4, 0x1\n"
                "\tcmp r4, 0\n"
                "\tbge _3158_CLEAR\n"
                "\tmov r0, r8\n"
                "\tmov r1, r9\n"
                "\tbl StringCopy\n"
                "\tmov r1, r10\n"
                "\tbl StringCopy\n"
                "\tldr r0, _3158_L7 @ =gSharedMem + 0x18068\n"
                "\tmov r1, r8\n"
                "\tbl RenderTextHandleBold\n"
                "\tmov r0, r10\n"
                "\tbl StringLength\n"
                "\tlsls r0, 24\n"
                "\tlsrs r0, 24\n"
                "\tmov r10, r0\n"
                "\tmov r0, sp\n"
                "\tldrh r4, [r0]\n"
                "\tlsls r4, 5\n"
                "\tldr r1, _3158_L4 @ =0x06010000\n"
                "\tadds r7, r4, r1\n"
                "\tldr r0, _3158_L8 @ =gContestLinkMonIcon0\n"
                "\tmov r9, r0\n"
                "\tldr r1, _3158_L9 @ =REG_BG0CNT\n"
                "\tmov r8, r1\n"
                "\tadds r1, r7, 0\n"
                "\tmov r2, r8\n"
                "\tbl CpuSet\n"
                "\tmov r5, r9\n"
                "\tadds r5, 0x80\n"
                "\tldr r0, _3158_L10 @ =0x06010100\n"
                "\tadds r1, r4, r0\n"
                "\tadds r0, r5, 0\n"
                "\tmov r2, r8\n"
                "\tbl CpuSet\n"
                "\tldr r0, _3158_L11 @ =0x06010200\n"
                "\tadds r1, r4, r0\n"
                "\tadds r0, r5, 0\n"
                "\tmov r2, r8\n"
                "\tbl CpuSet\n"
                "\tmov r0, r9\n"
                "\tadds r0, 0x40\n"
                "\tldr r1, _3158_L12 @ =0x06010300\n"
                "\tadds r4, r4, r1\n"
                "\tadds r1, r4, 0\n"
                "\tmov r2, r8\n"
                "\tbl CpuSet\n"
                "\tmovs r4, 0\n"
                "\tcmp r4, r10\n"
                "\tbgt _3158_DONE\n"
                "\tmov r6, sp\n"
                "\tmov r5, r8\n"
                "\tldr r0, _3158_L7 @ =gSharedMem + 0x18068\n"
                "\tadds r0, 0x20\n"
                "\tstr r0, [sp, 0xC]\n"
                "\tldr r1, _3158_L7 @ =gSharedMem + 0x18068\n"
                "\tstr r1, [sp, 0x10]\n"
                "\tldr r0, _3158_L13 @ =0x0600fd20\n"
                "\tstr r0, [sp, 0x14]\n"
                "\tldr r1, _3158_L14 @ =0x0600fe20\n"
                "\tstr r1, [sp, 0x18]\n"
                "\tldr r0, _3158_L15 @ =0x0600ff20\n"
                "\tmov r9, r0\n"
                "\tldr r1, _3158_L16 @ =0x06010020\n"
                "\tmov r8, r1\n"
                "_3158_ROW:\n"
                "\tcmp r4, 0x6\n"
                "\tbgt _3158_ROW14\n"
                "\tldrh r0, [r6]\n"
                "\tlsls r0, 5\n"
                "\tmov r1, r8\n"
                "\tb _3158_COPY\n"
                "\t.align 2, 0\n"
                "_3158_L1: .4byte gSprites\n"
                "_3158_L2: .4byte gDisplayedStringBattle\n"
                "_3158_L3: .4byte gText_ContestResultsTextWindowStyle\n"
                "_3158_L4: .4byte 0x06010000\n"
                "_3158_L5: .4byte 0x040000d4\n"
                "_3158_L6: .4byte 0x85000100\n"
                "_3158_L7: .4byte gSharedMem + 0x18068\n"
                "_3158_L8: .4byte gContestLinkMonIcon0\n"
                "_3158_L9: .4byte REG_BG0CNT\n"
                "_3158_L10: .4byte 0x06010100\n"
                "_3158_L11: .4byte 0x06010200\n"
                "_3158_L12: .4byte 0x06010300\n"
                "_3158_L13: .4byte 0x0600fd20\n"
                "_3158_L14: .4byte 0x0600fe20\n"
                "_3158_L15: .4byte 0x0600ff20\n"
                "_3158_L16: .4byte 0x06010020\n"
                "_3158_ROW14:\n"
                "\tcmp r4, 0xE\n"
                "\tbgt _3158_ROW22\n"
                "\tldrh r0, [r6, 0x2]\n"
                "\tlsls r0, 5\n"
                "\tmov r1, r9\n"
                "\tb _3158_COPY\n"
                "_3158_ROW22:\n"
                "\tcmp r4, 0x16\n"
                "\tbgt _3158_ROW30\n"
                "\tldrh r0, [r6, 0x4]\n"
                "\tlsls r0, 5\n"
                "\tldr r1, [sp, 0x18]\n"
                "\tb _3158_COPY\n"
                "_3158_ROW30:\n"
                "\tldrh r0, [r6, 0x6]\n"
                "\tlsls r0, 5\n"
                "\tldr r1, [sp, 0x14]\n"
                "_3158_COPY:\n"
                "\tadds r7, r0, r1\n"
                "\tcmp r4, r10\n"
                "\tbeq _3158_DONE\n"
                "\tldr r0, _3158_L17 @ =gContestLinkMonIcon6\n"
                "\tadds r1, r7, 0\n"
                "\tadds r2, r5, 0\n"
                "\tbl CpuSet\n"
                "\tmovs r0, 0xC0\n"
                "\tlsls r0, 2\n"
                "\tadds r1, r7, r0\n"
                "\tldr r0, _3158_L17 @ =gContestLinkMonIcon6\n"
                "\tadds r0, 0x20\n"
                "\tadds r2, r5, 0\n"
                "\tbl CpuSet\n"
                "\tmovs r0, 0x80\n"
                "\tlsls r0, 1\n"
                "\tadds r1, r7, r0\n"
                "\tldr r0, [sp, 0x10]\n"
                "\tadds r2, r5, 0\n"
                "\tbl CpuSet\n"
                "\tmovs r0, 0x80\n"
                "\tlsls r0, 2\n"
                "\tadds r1, r7, r0\n"
                "\tldr r0, [sp, 0xC]\n"
                "\tadds r2, r5, 0\n"
                "\tbl CpuSet\n"
                "\tldr r1, [sp, 0xC]\n"
                "\tadds r1, 0x40\n"
                "\tstr r1, [sp, 0xC]\n"
                "\tldr r0, [sp, 0x10]\n"
                "\tadds r0, 0x40\n"
                "\tstr r0, [sp, 0x10]\n"
                "\tldr r1, [sp, 0x14]\n"
                "\tadds r1, 0x20\n"
                "\tstr r1, [sp, 0x14]\n"
                "\tldr r0, [sp, 0x18]\n"
                "\tadds r0, 0x20\n"
                "\tstr r0, [sp, 0x18]\n"
                "\tmovs r1, 0x20\n"
                "\tadd r9, r1\n"
                "\tadd r8, r1\n"
                "\tadds r4, 0x1\n"
                "\tcmp r4, r10\n"
                "\tble _3158_ROW\n"
                "_3158_DONE:\n"
                "\tldr r4, _3158_L18 @ =gContestLinkMonIcon1\n"
                "\tldr r5, _3158_L19 @ =REG_BG0CNT\n"
                "\tadds r0, r4, 0\n"
                "\tadds r1, r7, 0\n"
                "\tadds r2, r5, 0\n"
                "\tbl CpuSet\n"
                "\tadds r6, r4, 0\n"
                "\tadds r6, 0x80\n"
                "\tmovs r0, 0x80\n"
                "\tlsls r0, 1\n"
                "\tadds r1, r7, r0\n"
                "\tadds r0, r6, 0\n"
                "\tadds r2, r5, 0\n"
                "\tbl CpuSet\n"
                "\tmovs r0, 0x80\n"
                "\tlsls r0, 2\n"
                "\tadds r1, r7, r0\n"
                "\tadds r0, r6, 0\n"
                "\tadds r2, r5, 0\n"
                "\tbl CpuSet\n"
                "\tadds r4, 0x40\n"
                "\tmovs r0, 0xC0\n"
                "\tlsls r0, 2\n"
                "\tadds r1, r7, r0\n"
                "\tadds r0, r4, 0\n"
                "\tadds r2, r5, 0\n"
                "\tbl CpuSet\n"
                "\tadd sp, 0x1C\n"
                "\tpop {r3-r5}\n"
                "\tmov r8, r3\n"
                "\tmov r9, r4\n"
                "\tmov r10, r5\n"
                "\tpop {r4-r7}\n"
                "\tpop {r0}\n"
                "\tbx r0\n"
                "\t.align 2, 0\n"
                "_3158_L17: .4byte gContestLinkMonIcon6\n"
                "_3158_L18: .4byte gContestLinkMonIcon1\n"
                "_3158_L19: .4byte REG_BG0CNT");
}

void LoadSpriteSheetFinish(void)
{
    int i;
    struct SpriteTemplate template;
    u8 spriteIds[8];

    template = gContestLinkUtilSpriteTemplate001;
    for (i = 0; i <8; i++)
        LoadSpriteSheet(&gContestLinkMonSpriteSheets[i]);

    LoadSpritePalette(&gContestLinkMonSpritePalette);
    for (i = 0; i < 8; i++)
    {
        spriteIds[i] = CreateSprite(&template, 272, 144, 10);
        template.tileTag++;
    }

    gSprites[spriteIds[0]].data[0] = spriteIds[1];
    gSprites[spriteIds[0]].data[1] = spriteIds[2];
    gSprites[spriteIds[0]].data[2] = spriteIds[3];

    gSprites[spriteIds[4]].data[0] = spriteIds[5];
    gSprites[spriteIds[4]].data[1] = spriteIds[6];
    gSprites[spriteIds[4]].data[2] = spriteIds[7];

    eContestLink80C2020Struct2018000.unk_00 = spriteIds[0];
    eContestLink80C2020Struct2018000.unk_04 = 0;
    eContestLink80C2020Struct2018000.unk_01 = spriteIds[4];
    SpriteCallbackBattleWIN();
}

NAKED
u16 HandleAsmUnifiedFinish(const u8 * string)
{
    asm_unified("\tpush {lr}\n"
                "\tbl StringLength\n"
                "\tadds r1, r0, 0\n"
                "\tlsls r1, 24\n"
                "\tlsrs r1, 22\n"
                "\tmovs r0, 0x78\n"
                "\tsubs r0, r0, r1\n"
                "\tlsls r0, 16\n"
                "\tldr r1, _34AC_L1\n"
                "\tadds r0, r0, r1\n"
                "\tlsrs r0, 16\n"
                "\tpop {r1}\n"
                "\tbx r1\n"
                "\t.align 2, 0\n"
                "_34AC_L1: .4byte 0xFFF80000");
}

void SetSpriteCallbackContestLink(s16 arg0, u16 y, u16 arg2, u16 arg3)
{
    struct Sprite *sprite = &gSprites[eContestLink80C2020Struct2018000.unk_00];
    sprite->x = 272;
    sprite->y = y;
    sprite->x2 = 0;
    sprite->y2 = 0;
    sprite->data[4] = arg0 + 32;
    sprite->data[5] = arg2;
    sprite->data[6] = arg3;
    sprite->data[7] = 0;
    sprite->callback = SetSpriteCallbackContestLinkUpdate;
    eContestLink80C2020Struct2018000.unk_04 = 1;
}

void SetSpriteCallbackContestLinkInitialize(u16 arg0)
{
    struct Sprite *sprite = &gSprites[eContestLink80C2020Struct2018000.unk_00];
    sprite->x += sprite->x2;
    sprite->y += sprite->y2;
    sprite->y2 = 0;
    sprite->x2 = 0;
    sprite->data[6] = arg0;
    sprite->data[7] = 0;
    sprite->callback = SpriteCallbackState;
    eContestLink80C2020Struct2018000.unk_04 = 3;
}

void SetSpriteCallbackDummyMain(struct Sprite *sprite)
{
    sprite->x = 272;
    sprite->y = 144;
    sprite->y2 = 0;
    sprite->x2 = 0;
    sprite->callback = SpriteCallbackDummy;
    eContestLink80C2020Struct2018000.unk_04 = 0;
}

void SetSpriteCallbackContestLinkUpdate(struct Sprite *sprite)
{
    int i;
    s16 var0;

    var0 = (u16)sprite->data[7] + (u16)sprite->data[6];
    sprite->x -= var0 >> 8;
    sprite->data[7] = (sprite->data[6] + sprite->data[7]) & 0xFF;
    if (sprite->x < sprite->data[4])
        sprite->x = sprite->data[4];

    for (i = 0; i < 3; i++)
    {
        struct Sprite *sprite2 = &gSprites[sprite->data[i]];
        sprite2->x = sprite->x + sprite->x2 + (i + 1) * 64;
    }

    if (sprite->x == sprite->data[4])
        sprite->callback = HandleState04;
}

void HandleState04(struct Sprite *sprite)
{
    eContestLink80C2020Struct2018000.unk_04 = 2;
    if ((u16)sprite->data[5] != 0xFFFF)
    {
        if (--sprite->data[5] == -1)
            SetSpriteCallbackContestLinkInitialize(sprite->data[6]);
    }
}

void SpriteCallbackState(struct Sprite *sprite)
{
    int i;
    s16 var0;

    var0 = (u16)sprite->data[7] + (u16)sprite->data[6];
    sprite->x -= var0 >> 8;
    sprite->data[7] = (sprite->data[6] + sprite->data[7]) & 0xFF;
    for (i = 0; i < 3; i++)
    {
        struct Sprite *sprite2 = &gSprites[sprite->data[i]];
        sprite2->x = sprite->x + sprite->x2 + (i + 1) * 64;
    }

    if (sprite->x + sprite->x2 < -224)
        SetSpriteCallbackDummyMain(sprite);
}

void ShowLinkResultsTextBox(const u8 *text)
{
    int i;
    u16 x;
    struct Sprite *sprite;

    HandleAsmUnified(text, eContestLink80C2020Struct2018000.unk_01);
    x = HandleAsmUnifiedFinish(text);
    sprite = &gSprites[eContestLink80C2020Struct2018000.unk_01];
    sprite->x = x + 32;
    sprite->y = 80;
    sprite->invisible = FALSE;
    for (i = 0; i < 3; i++)
    {
        gSprites[sprite->data[i]].x = sprite->x + sprite->x2 + (i + 1) * 64;
        gSprites[sprite->data[i]].y = sprite->y;
        gSprites[sprite->data[i]].invisible = FALSE;
    }

    gBattle_WIN0H = 0x00F0;
    gBattle_WIN0V = ((sprite->y - 16) << 8) | (sprite->y + 16);
    REG_WININ = WININ_WIN1_BG_ALL | WININ_WIN1_OBJ | WININ_WIN1_CLR | WININ_WIN0_BG1 | WININ_WIN0_BG2 | WININ_WIN0_BG3 | WININ_WIN0_OBJ | WININ_WIN0_CLR;
}

void SpriteCallbackBattleWIN(void)
{
    int i;
    struct Sprite *sprite;

    sprite = &gSprites[eContestLink80C2020Struct2018000.unk_01];
    sprite->invisible = TRUE;
    for (i = 0; i < 3; i++)
        gSprites[sprite->data[i]].invisible = TRUE;

    gBattle_WIN0H = 0;
    gBattle_WIN0V = 0;
    REG_WIN0H = gBattle_WIN0H;
    REG_WIN0V = gBattle_WIN0V;
    REG_WININ = WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR  | WININ_WIN1_BG_ALL | WININ_WIN1_OBJ | WININ_WIN1_CLR;
}

NAKED
void HandleAsmUnifiedInitialize(void)
{
    asm_unified("\tpush {r4-r7,lr}\n"
                "\tmov r7, r8\n"
                "\tpush {r7}\n"
                "\tmovs r6, 0\n"
                "\tmovs r0, 0x40\n"
                "\tmov r8, r0\n"
                "\tldr r0, _37E4_L1 @ =gIsLinkContest\n"
                "\tldrb r1, [r0]\n"
                "\tmovs r0, 0x1\n"
                "\tands r0, r1\n"
                "\tcmp r0, 0\n"
                "\tbeq _37E4_NOT_LINK\n"
                "\tmovs r6, 0x1\n"
                "\tldr r4, _37E4_L2 @ =gContestResultsTitle_Link_Tilemap\n"
                "\tb _37E4_COPY_A\n"
                "\t.align 2, 0\n"
                "_37E4_L1: .4byte gIsLinkContest\n"
                "_37E4_L2: .4byte gContestResultsTitle_Link_Tilemap\n"
                "_37E4_NOT_LINK:\n"
                "\tldr r0, _37E4_L3 @ =gSpecialVar_ContestRank\n"
                "\tldrh r0, [r0]\n"
                "\tcmp r0, 0\n"
                "\tbne _37E4_CAT1\n"
                "\tldr r4, _37E4_L4 @ =gContestResultsTitle_Normal_Tilemap\n"
                "\tb _37E4_COPY_A\n"
                "\t.align 2, 0\n"
                "_37E4_L3: .4byte gSpecialVar_ContestRank\n"
                "_37E4_L4: .4byte gContestResultsTitle_Normal_Tilemap\n"
                "_37E4_CAT1:\n"
                "\tcmp r0, 0x1\n"
                "\tbne _37E4_CAT2\n"
                "\tldr r4, _37E4_L5 @ =gContestResultsTitle_Super_Tilemap\n"
                "\tb _37E4_COPY_A\n"
                "\t.align 2, 0\n"
                "_37E4_L5: .4byte gContestResultsTitle_Super_Tilemap\n"
                "_37E4_CAT2:\n"
                "\tcmp r0, 0x2\n"
                "\tbne _37E4_OTHER\n"
                "\tldr r4, _37E4_L6 @ =gContestResultsTitle_Hyper_Tilemap\n"
                "_37E4_COPY_A:\n"
                "\tldr r5, _37E4_L7 @ =0x0600E000\n"
                "\tadds r1, r5, 0\n"
                "\tadds r1, 0x4A\n"
                "\tadds r0, r4, 0\n"
                "\tmovs r2, 0x8\n"
                "\tbl CpuSet\n"
                "\tadds r4, 0x10\n"
                "\tadds r5, 0x8A\n"
                "\tadds r0, r4, 0\n"
                "\tadds r1, r5, 0\n"
                "\tmovs r2, 0x8\n"
                "\tbl CpuSet\n"
                "\tb _37E4_PAL\n"
                "\t.align 2, 0\n"
                "_37E4_L6: .4byte gContestResultsTitle_Hyper_Tilemap\n"
                "_37E4_L7: .4byte 0x0600E000\n"
                "_37E4_OTHER:\n"
                "\tldr r4, _37E4_L8 @ =gContestResultsTitle_Master_Tilemap\n"
                "\tldr r5, _37E4_L9 @ =0x0600E000\n"
                "\tadds r1, r5, 0\n"
                "\tadds r1, 0x4A\n"
                "\tadds r0, r4, 0\n"
                "\tmovs r2, 0x8\n"
                "\tbl CpuSet\n"
                "\tadds r4, 0x10\n"
                "\tadds r5, 0x8A\n"
                "\tadds r0, r4, 0\n"
                "\tadds r1, r5, 0\n"
                "\tmovs r2, 0x8\n"
                "\tbl CpuSet\n"
                "_37E4_PAL:\n"
                "\tlsls r0, r6, 17\n"
                "\tmovs r1, 0xD0\n"
                "\tlsls r1, r1, 13\n"
                "\tadds r0, r0, r1\n"
                "\tlsrs r1, r0, 16\n"
                "\tmovs r6, 0\n"
                "\tldr r0, _37E4_L10 @ =gSpecialVar_ContestCategory\n"
                "\tldrh r0, [r0]\n"
                "\tcmp r0, 0\n"
                "\tbne _37E4_PCAT1\n"
                "\tmovs r7, 0\n"
                "\tldr r5, _37E4_L11 @ =gContestResultsTitle_Cool_Tilemap\n"
                "\tb _37E4_PCOPY\n"
                "\t.align 2, 0\n"
                "_37E4_L8: .4byte gContestResultsTitle_Master_Tilemap\n"
                "_37E4_L9: .4byte 0x0600E000\n"
                "_37E4_L10: .4byte gSpecialVar_ContestCategory\n"
                "_37E4_L11: .4byte gContestResultsTitle_Cool_Tilemap\n"
                "_37E4_PCAT1:\n"
                "\tcmp r0, 0x1\n"
                "\tbne _37E4_PCAT2\n"
                "\tmovs r7, 0x1\n"
                "\tldr r5, _37E4_L12 @ =gContestResultsTitle_Beauty_Tilemap\n"
                "\tb _37E4_PCOPY\n"
                "\t.align 2, 0\n"
                "_37E4_L12: .4byte gContestResultsTitle_Beauty_Tilemap\n"
                "_37E4_PCAT2:\n"
                "\tcmp r0, 0x2\n"
                "\tbne _37E4_PCAT3\n"
                "\tmovs r7, 0x2\n"
                "\tsubs r0, r6, 0x1\n"
                "\tlsls r0, r0, 16\n"
                "\tlsrs r6, r0, 16\n"
                "\tldr r5, _37E4_L13 @ =gContestResultsTitle_Cute_Tilemap\n"
                "\tb _37E4_PCOPY\n"
                "\t.align 2, 0\n"
                "_37E4_L13: .4byte gContestResultsTitle_Cute_Tilemap\n"
                "_37E4_PCAT3:\n"
                "\tcmp r0, 0x3\n"
                "\tbne _37E4_POTHER\n"
                "\tmovs r7, 0x3\n"
                "\tsubs r0, r6, 0x1\n"
                "\tlsls r0, r0, 16\n"
                "\tlsrs r6, r0, 16\n"
                "\tldr r5, _37E4_L14 @ =gContestResultsTitle_Smart_Tilemap\n"
                "_37E4_PCOPY:\n"
                "\tldr r4, _37E4_L15 @ =0x0600E000\n"
                "\tadd r4, r8\n"
                "\tadds r4, r1, r4\n"
                "\tadds r0, r5, 0\n"
                "\tadds r1, r4, 0\n"
                "\tmovs r2, 0x5\n"
                "\tbl CpuSet\n"
                "\tadds r5, 0xA\n"
                "\tadds r4, 0x40\n"
                "\tadds r0, r5, 0\n"
                "\tadds r1, r4, 0\n"
                "\tmovs r2, 0x5\n"
                "\tbl CpuSet\n"
                "\tb _37E4_APPLY\n"
                "\t.align 2, 0\n"
                "_37E4_L14: .4byte gContestResultsTitle_Smart_Tilemap\n"
                "_37E4_L15: .4byte 0x0600E000\n"
                "_37E4_POTHER:\n"
                "\tmovs r7, 0x4\n"
                "\tldr r5, _37E4_L16 @ =gContestResultsTitle_Tough_Tilemap\n"
                "\tldr r4, _37E4_L17 @ =0x0600E000\n"
                "\tadd r4, r8\n"
                "\tadds r4, r1, r4\n"
                "\tadds r0, r5, 0\n"
                "\tadds r1, r4, 0\n"
                "\tmovs r2, 0x5\n"
                "\tbl CpuSet\n"
                "\tadds r5, 0xA\n"
                "\tadds r4, 0x40\n"
                "\tadds r0, r5, 0\n"
                "\tadds r1, r4, 0\n"
                "\tmovs r2, 0x5\n"
                "\tbl CpuSet\n"
                "_37E4_APPLY:\n"
                "\tlsls r0, r6, 17\n"
                "\tmovs r1, 0x98\n"
                "\tlsls r1, r1, 14\n"
                "\tadds r0, r0, r1\n"
                "\tlsrs r1, r0, 16\n"
                "\tldr r5, _37E4_L18 @ =gContestResultsTitle_Tilemap\n"
                "\tldr r6, _37E4_L17 @ =0x0600E000\n"
                "\tmov r0, r8\n"
                "\tadds r4, r0, r6\n"
                "\tadds r4, r1, r4\n"
                "\tadds r0, r5, 0\n"
                "\tadds r1, r4, 0\n"
                "\tmovs r2, 0x5\n"
                "\tbl CpuSet\n"
                "\tadds r5, 0xA\n"
                "\tadds r4, 0x40\n"
                "\tadds r0, r5, 0\n"
                "\tadds r1, r4, 0\n"
                "\tmovs r2, 0x5\n"
                "\tbl CpuSet\n"
                "\tldr r4, _37E4_L19 @ =0x00000FFF\n"
                "\tlsls r3, r7, 12\n"
                "\tmovs r2, 0x7F\n"
                "_37E4_TINT:\n"
                "\tldrh r1, [r6]\n"
                "\tadds r0, r4, 0\n"
                "\tands r0, r1\n"
                "\tstrh r0, [r6]\n"
                "\tldrh r1, [r6]\n"
                "\tadds r0, r3, 0\n"
                "\torrs r0, r1\n"
                "\tstrh r0, [r6]\n"
                "\tadds r6, 0x2\n"
                "\tsubs r2, 0x1\n"
                "\tcmp r2, 0\n"
                "\tbge _37E4_TINT\n"
                "\tpop {r3}\n"
                "\tmov r8, r3\n"
                "\tpop {r4-r7}\n"
                "\tpop {r0}\n"
                "\tbx r0\n"
                "\t.align 2, 0\n"
                "_37E4_L16: .4byte gContestResultsTitle_Tough_Tilemap\n"
                "_37E4_L17: .4byte 0x0600E000\n"
                "_37E4_L18: .4byte gContestResultsTitle_Tilemap\n"
                "_37E4_L19: .4byte 0x00000FFF");
}

// fakematching?
u8 InitContestMonRoundPoints(u8 monIndex, u8 arg1)
{
    u32 var0;
    u32 var1;

    var0 = gContestMonRound1Points[monIndex] << 16;
    var1 = var0 / 0x3F;
    if (var1 & 0xFFFF)
        var1 += 0x10000;

    var1 >>= 16;
    if (var1 == 0 && var0)
        var1 = 1;

    if (arg1 && var1 > 10)
        var1 = 10;

    return var1;
}

s8 InitContestMonRoundPointsInitialize(u8 arg0, u8 arg1)
{
    u32 r4;
    u32 r2;
    s16 val;
    s8 ret;

    val = gContestMonRound2Points[arg0];
    if (val < 0)
        r4 = -val << 16;
    else
        r4 =  val << 16;
    r2 = r4 / 80;
    if (r2 & 0xFFFF)
        r2 += 0x10000;

    r2 >>= 16;
    if (r2 == 0 && r4 != 0)
        r2 = 1;

    if (arg1 != 0 && r2 > 10)
        r2 = 10;

    if (gContestMonRound2Points[arg0] < 0)
        ret = -r2;
    else
        ret =  r2;

    return ret;
}

void Task_DrawFinalStandingNumber(u8 taskId)
{
    u16 firstTileNum;

    if (gTasks[taskId].data[10] == 0)
    {
        gTasks[taskId].data[11] = (3 - gTasks[taskId].data[0]) * 40;
        gTasks[taskId].data[10]++;
    }
    else if (gTasks[taskId].data[10] == 1)
    {
        if (--gTasks[taskId].data[11] == -1)
        {
            firstTileNum = gTasks[taskId].data[0] * 2 + 0x5043;
            *(vu16 *)((VRAM + 0xE142) + gTasks[taskId].data[1] * 192) = firstTileNum + 0x00;
            *(vu16 *)((VRAM + 0xE144) + gTasks[taskId].data[1] * 192) = firstTileNum + 0x01;
            *(vu16 *)((VRAM + 0xE182) + gTasks[taskId].data[1] * 192) = firstTileNum + 0x10;
            *(vu16 *)((VRAM + 0xE184) + gTasks[taskId].data[1] * 192) = firstTileNum + 0x11;
            eContestLink80C2020Struct2018000.unk_05++;
            DestroyTask(taskId);
            PlaySE(SE_CONTEST_PLACE);
        }
    }
}

#ifdef NONMATCHING
void HandleAsmUnifiedUpdate(u8 taskId)
{
    int i, j, k;

    for (i = 0; i < 4 && gContestFinalStandings[i] != 0; i++)
        ;

    for (j = 0; j < 3; j++)
    {
        for (k = 0; k < 30; k++)
        {
            ((u16 *)((VRAM + 0xE100) + 2 * (96 * i + 32 * j)))[k] &= 0x0FFF;
            ((u16 *)((VRAM + 0xE100) + 2 * (96 * i + 32 * j)))[k] |= 0x9000;
        }
    }
    gTasks[taskId].data[10] = i;
    gTasks[taskId].data[12] = 1;
    gTasks[taskId].func = BlendPaletteWait;
    eContestLink80C2020Struct2018000.unk_03 = taskId;
}
#else
NAKED
void HandleAsmUnifiedUpdate(u8 taskId)
{
    asm_unified("\tpush {r4-r7,lr}\n"
                "\tmov r7, r10\n"
                "\tmov r6, r9\n"
                "\tmov r5, r8\n"
                "\tpush {r5-r7}\n"
                "\tlsls r0, 24\n"
                "\tlsrs r0, 24\n"
                "\tmov r12, r0\n"
                "\tmovs r5, 0\n"
                "\tldr r1, .Lcontestlinkutil_072 @ =gContestFinalStandings\n"
                "\tldrb r0, [r1]\n"
                "\tldr r2, .Lcontestlinkutil_073 @ =gTasks\n"
                "\tmov r10, r2\n"
                "\tcmp r0, 0\n"
                "\tbeq .Lcontestlinkutil_069\n"
                ".Lcontestlinkutil_068:\n"
                "\tadds r5, 0x1\n"
                "\tcmp r5, 0x3\n"
                "\tbgt .Lcontestlinkutil_069\n"
                "\tadds r0, r5, r1\n"
                "\tldrb r0, [r0]\n"
                "\tcmp r0, 0\n"
                "\tbne .Lcontestlinkutil_068\n"
                ".Lcontestlinkutil_069:\n"
                "\tmovs r1, 0\n"
                "\tlsls r0, r5, 1\n"
                "\tmov r2, r12\n"
                "\tlsls r2, 2\n"
                "\tmov r9, r2\n"
                "\tadds r0, r5\n"
                "\tlsls r0, 5\n"
                "\tmov r8, r0\n"
                "\tldr r7, .Lcontestlinkutil_074 @ =0x00000fff\n"
                "\tmovs r0, 0x90\n"
                "\tlsls r0, 8\n"
                "\tadds r6, r0, 0\n"
                ".Lcontestlinkutil_070:\n"
                "\tlsls r0, r1, 5\n"
                "\tadds r4, r1, 0x1\n"
                "\tadd r0, r8\n"
                "\t@ the next two instructions are swapped\n"
                "\tmovs r3, 0x1D\n"
                "\tlsls r0, 1\n"
                "\tldr r1, .Lcontestlinkutil_075 @ =0x0600e100\n"
                "\tadds r2, r0, r1\n"
                ".Lcontestlinkutil_071:\n"
                "\tldrh r1, [r2]\n"
                "\tadds r0, r7, 0\n"
                "\tands r0, r1\n"
                "\torrs r0, r6\n"
                "\tstrh r0, [r2]\n"
                "\tadds r2, 0x2\n"
                "\tsubs r3, 0x1\n"
                "\tcmp r3, 0\n"
                "\tbge .Lcontestlinkutil_071\n"
                "\tadds r1, r4, 0\n"
                "\tcmp r1, 0x2\n"
                "\tble .Lcontestlinkutil_070\n"
                "\tmov r0, r9\n"
                "\tadd r0, r12\n"
                "\tlsls r0, 3\n"
                "\tadd r0, r10\n"
                "\tstrh r5, [r0, 0x1C]\n"
                "\tmovs r1, 0x1\n"
                "\tstrh r1, [r0, 0x20]\n"
                "\tldr r2, .Lcontestlinkutil_076 @ =BlendPaletteWait\n"
                "\tstr r2, [r0]\n"
                "\tmov r1, r12\n"
                "\tldr r0, .Lcontestlinkutil_077 @ =gSharedMem + 0x18000\n"
                "\tstrb r1, [r0, 0x3]\n"
                "\tpop {r3-r5}\n"
                "\tmov r8, r3\n"
                "\tmov r9, r4\n"
                "\tmov r10, r5\n"
                "\tpop {r4-r7}\n"
                "\tpop {r0}\n"
                "\tbx r0\n"
                "\t.align 2, 0\n"
                ".Lcontestlinkutil_072: .4byte gContestFinalStandings\n"
                ".Lcontestlinkutil_073: .4byte gTasks\n"
                ".Lcontestlinkutil_074: .4byte 0x00000fff\n"
                ".Lcontestlinkutil_075: .4byte 0x0600e100\n"
                ".Lcontestlinkutil_076: .4byte BlendPaletteWait\n"
                ".Lcontestlinkutil_077: .4byte gSharedMem + 0x18000");
}
#endif

void BlendPaletteWait(u8 taskId)
{
    if (++gTasks[taskId].data[11] == 1)
    {
        gTasks[taskId].data[11] = 0;
        BlendPalette(0x91, 1, gTasks[taskId].data[12], RGB(13, 28, 27));
        if (gTasks[taskId].data[13] == 0)
        {
            if (++gTasks[taskId].data[12] == 16)
                gTasks[taskId].data[13] = 1;
        }
        else
        {
            if (--gTasks[taskId].data[12] == 0)
                gTasks[taskId].data[13] = 0;
        }
    }
}

void SetSpriteCallbackDummyWait(struct Sprite *sprite)
{
    if (sprite->data[0] < 10)
    {
        if (++sprite->data[0] == 10)
        {
            PlayCry_Normal(sprite->data[1], 0);
            sprite->data[1] = 0;
        }
    }
    else
    {
        s16 delta = (u16)sprite->data[1] + 0x600;
        sprite->x -= delta >> 8;
        sprite->data[1] = (sprite->data[1] + 0x600) & 0xFF;
        if (sprite->x < 120)
            sprite->x = 120;

        if (sprite->x == 120)
        {
            sprite->callback = SpriteCallbackDummy;
            sprite->data[1] = 0;
            eContestLink80C2020Struct2018000.unk_06 = 1;
        }
    }
}

void SetSpriteCallbackDummyPrepare(struct Sprite *sprite)
{
    s16 delta = (u16)sprite->data[1] + 0x600;
    sprite->x -= delta >> 8;
    sprite->data[1] = (sprite->data[1] + 0x600) & 0xFF;
    if (sprite->x < -32)
    {
        sprite->callback = SpriteCallbackDummy;
        sprite->invisible = TRUE;
        eContestLink80C2020Struct2018000.unk_06 = 2;
    }
}

void Task_CreateConfetti(u8 taskId)
{
    if (++gTasks[taskId].data[0] == 5)
    {
        gTasks[taskId].data[0] = 0;
        if (eContestLink80C2020Struct2018000.unk_07 < 40)
        {
            u8 spriteId = CreateSprite(&gContestLinkUtilSpriteTemplate002, (Random() % 240) - 20, 44, 5);
            gSprites[spriteId].data[0] = Random() % 512;
            gSprites[spriteId].data[1] = (Random() % 24) + 16;
            gSprites[spriteId].data[2] = (Random() % 256) + 48;
            gSprites[spriteId].oam.tileNum += Random() % 17;
            eContestLink80C2020Struct2018000.unk_07++;
        }
    }

    if (eContestLink80C2020Struct2018000.unk_09)
        DestroyTask(taskId);
}

void HandleAsmUpdate(struct Sprite *sprite)
{
    register s16 var0 asm("r1");

    sprite->data[3] += sprite->data[0];
    sprite->x2 = Sin(sprite->data[3] >> 8, sprite->data[1]);
    var0 = sprite->data[4] + sprite->data[2];
    sprite->x += var0 >> 8;
    var0 = var0 & 0xFF;
    sprite->data[4] = var0;
    sprite->y++;
    if (eContestLink80C2020Struct2018000.unk_09)
        sprite->invisible = TRUE;

    if (sprite->x > 248 || sprite->y > 116)
    {
        DestroySprite(sprite);
        eContestLink80C2020Struct2018000.unk_07--;
    }
}

void CreateTaskPrepare(u8 monIndex, u8 numFrames)
{
    u8 taskId = CreateTask(InitContestMons, 8);
    gTasks[taskId].data[0] = monIndex;
    gTasks[taskId].data[1] = numFrames;
    gTasks[taskId].data[2] = gContestMons[monIndex].species;
}

void InitContestMons(u8 taskId)
{
    u8 monIndex = gTasks[taskId].data[0];
    if (gTasks[taskId].data[10]++ == gTasks[taskId].data[1])
    {
        gTasks[taskId].data[10] = 0;
        LoadContestMonIcon(gTasks[taskId].data[2], monIndex, gTasks[taskId].data[11], FALSE, gContestMons[monIndex].personality);
        gTasks[taskId].data[11] ^= 1;
    }
}

void CalculateContestantsResultData(void)
{
    s32 i;
    s16 r2 = gContestMonTotalPoints[0];
    s32 r4;
    u32 r5;
    s8 r0;

    for (i = 1; i < 4; i++)
    {
        if (r2 < gContestMonTotalPoints[i])
            r2 = gContestMonTotalPoints[i];
    }

    if (r2 < 0)
    {
        r2 = gContestMonTotalPoints[0];

        for (i = 1; i < 4; i++)
        {
            if (r2 > gContestMonTotalPoints[i])
                r2 = gContestMonTotalPoints[i];
        }
    }

    for (i = 0; i < 4; i++)
    {
        r4 = 1000 * gContestMonRound1Points[i] / ABS(r2);
        if ((r4 % 10) >= 5)
            r4 += 10;
        eContestLink80C2020Struct2018018[i].unk_00 = r4 / 10;

        r4 = 1000 * ABS(gContestMonRound2Points[i]) / ABS(r2);
        if ((r4 % 10) >= 5)
            r4 += 10;
        eContestLink80C2020Struct2018018[i].unk_04 = r4 / 10;

        if (gContestMonRound2Points[i] < 0)
            eContestLink80C2020Struct2018018[i].unk_10 = 1;

        r5 = 22528 * eContestLink80C2020Struct2018018[i].unk_00 / 100;
        if ((r5 % 256) >= 128)
            r5 += 256;
        eContestLink80C2020Struct2018018[i].unk_08 = r5 / 256;

        r5 = eContestLink80C2020Struct2018018[i].unk_04 * 22528 / 100;
        if ((r5 % 256) >= 128)
            r5 += 256;
        eContestLink80C2020Struct2018018[i].unk_0c = r5 / 256;

        eContestLink80C2020Struct2018018[i].unk_11 = InitContestMonRoundPoints(i, 1);
        r0 = InitContestMonRoundPointsInitialize(i, 1);
        eContestLink80C2020Struct2018018[i].unk_12 = ABS(r0);

        if (gContestFinalStandings[i])
        {
            s16 r2__ = eContestLink80C2020Struct2018018[i].unk_08;
            s16 r1__ = eContestLink80C2020Struct2018018[i].unk_0c;
            if (eContestLink80C2020Struct2018018[i].unk_10)
                r1__ = -r1__;
            if (r2__ + r1__ == 88)
            {
                if (r1__ > 0)
                    eContestLink80C2020Struct2018018[i].unk_0c--;
                else if (r2__ > 0)
                    eContestLink80C2020Struct2018018[i].unk_08--;
            }
        }
    }
}

#ifdef NONMATCHING
void MultiBootWaitCycles(u8 arg0, u8 arg1)
{
    int i;
    u8 taskId;
    u8 sp8, spC;

    sp8 = 0;
    spC = 0;
    if (!arg0)
    {
        u32 var0;
        for (i = 0; i < 4; i++)
        {
            u8 var1 = eContestLink80C2020Struct2018018[i].unk_11;
            if (arg1 < var1)
            {
                int x = var1 + 19;
                x += 32 * (i * 3 + 5);
                x -= arg1;
                x--;
                *(vu16 *)((VRAM + 0xC000) + 2 * x) = 0x60B3;
                taskId = CreateTask(Task_ShowTourneyTree, 10);
                var0 = ((eContestLink80C2020Struct2018018[i].unk_08 << 16) / eContestLink80C2020Struct2018018[i].unk_11) * (arg1 + 1);
                if ((var0 % 0x10000) >= 0x8000)
                    var0 += 0x10000;

                gTasks[taskId].data[0] = i;
                gTasks[taskId].data[1] = var0 >> 16;
                eContestLink80C2020Struct2018000.unk_14++;
                sp8++;
            }
        }
    }
    else
    {
        u32 var0;
        for (i = 0; i < 4; i++)
        {
            int tile;
            s8 var1 = eContestLink80C2020Struct2018018[i].unk_12;
            tile = eContestLink80C2020Struct2018018[i].unk_10 ? 0x60A5 : 0x60A3;
            if (arg1 < var1)
            {
                int x = var1 + 19;
                x += 32 * (i * 3 + 6);
                x -= arg1;
                x--;
                *(vu16 *)((VRAM + 0xC000) + 2 * x) = tile;
                taskId = CreateTask(Task_ShowTourneyTree, 10);
                var0 = ((eContestLink80C2020Struct2018018[i].unk_0c << 16) / eContestLink80C2020Struct2018018[i].unk_12) * (arg1 + 1);
                if ((var0 % 0x10000) >= 0x8000)
                    var0 += 0x10000;

                gTasks[taskId].data[0] = i;
                if (eContestLink80C2020Struct2018018[i].unk_10)
                {
                    gTasks[taskId].data[2] = 1;
                    spC++;
                }
                else
                {
                    sp8++;
                }

                if (eContestLink80C2020Struct2018018[i].unk_10)
                    gTasks[taskId].data[1] =  -(var0 >> 16) + eContestLink80C2020Struct2018018[i].unk_08;
                else
                    gTasks[taskId].data[1] = (var0 >> 16) + eContestLink80C2020Struct2018018[i].unk_08;

                eContestLink80C2020Struct2018000.unk_14++;
            }
        }
    }

    if (spC)
        PlaySE(SE_BOO);

    if (sp8)
        PlaySE(SE_PIN);
}
#else
// Assorted register differences
NAKED
void MultiBootWaitCycles(u8 arg0, u8 arg1)
{
    asm_unified("\tpush {r4-r7,lr}\n"
                "\tmov r7, r10\n"
                "\tmov r6, r9\n"
                "\tmov r5, r8\n"
                "\tpush {r5-r7}\n"
                "\tsub sp, 0x8\n"
                "\tlsls r0, 24\n"
                "\tlsls r1, 24\n"
                "\tlsrs r7, r1, 24\n"
                "\tmovs r1, 0\n"
                "\tmov r10, r1\n"
                "\tmovs r2, 0\n"
                "\tstr r2, [sp]\n"
                "\tcmp r0, 0\n"
                "\tbne .Lcontestlinkutil_088\n"
                "\tmov r8, r2\n"
                "\tldr r0, .Lcontestlinkutil_081 @ =gSharedMem + 0x18018\n"
                "\tsubs r1, 0x18\n"
                "\tadds r1, r0\n"
                "\tmov r9, r1\n"
                "\tadds r4, r0, 0\n"
                "\tadds r4, 0x8\n"
                "\tmovs r6, 0xA0\n"
                ".Lcontestlinkutil_078:\n"
                "\tldrb r0, [r4, 0x9]\n"
                "\tcmp r7, r0\n"
                "\tbcs .Lcontestlinkutil_080\n"
                "\tadds r0, 0x13\n"
                "\tadds r0, r6, r0\n"
                "\tsubs r0, r7\n"
                "\tlsls r0, 1\n"
                "\tldr r2, .Lcontestlinkutil_082 @ =0x0600bffe\n"
                "\tadds r0, r2\n"
                "\tldr r2, .Lcontestlinkutil_083 @ =0x000060b3\n"
                "\tadds r1, r2, 0\n"
                "\tstrh r1, [r0]\n"
                "\tldr r0, .Lcontestlinkutil_084 @ =Task_ShowTourneyTree\n"
                "\tmovs r1, 0xA\n"
                "\tbl CreateTask\n"
                "\tlsls r0, 24\n"
                "\tlsrs r5, r0, 24\n"
                "\tldr r0, [r4]\n"
                "\tlsls r0, 16\n"
                "\tldrb r1, [r4, 0x9]\n"
                "\tbl __udivsi3\n"
                "\tadds r1, r7, 0x1\n"
                "\tadds r3, r0, 0\n"
                "\tmuls r3, r1\n"
                "\tldr r0, .Lcontestlinkutil_085 @ =0x0000ffff\n"
                "\tands r0, r3\n"
                "\tldr r1, .Lcontestlinkutil_086 @ =0x00007fff\n"
                "\tcmp r0, r1\n"
                "\tbls .Lcontestlinkutil_079\n"
                "\tmovs r0, 0x80\n"
                "\tlsls r0, 9\n"
                "\tadds r3, r0\n"
                ".Lcontestlinkutil_079:\n"
                "\tldr r1, .Lcontestlinkutil_087 @ =gTasks\n"
                "\tlsls r0, r5, 2\n"
                "\tadds r0, r5\n"
                "\tlsls r0, 3\n"
                "\tadds r0, r1\n"
                "\tmov r1, r8\n"
                "\tstrh r1, [r0, 0x8]\n"
                "\tlsrs r1, r3, 16\n"
                "\tstrh r1, [r0, 0xA]\n"
                "\tmov r2, r9\n"
                "\tldrb r0, [r2, 0x14]\n"
                "\tadds r0, 0x1\n"
                "\tstrb r0, [r2, 0x14]\n"
                "\tmov r0, r10\n"
                "\tadds r0, 0x1\n"
                "\tlsls r0, 24\n"
                "\tlsrs r0, 24\n"
                "\tmov r10, r0\n"
                ".Lcontestlinkutil_080:\n"
                "\tadds r4, 0x14\n"
                "\tadds r6, 0x60\n"
                "\tmovs r0, 0x1\n"
                "\tadd r8, r0\n"
                "\tmov r1, r8\n"
                "\tcmp r1, 0x3\n"
                "\tble .Lcontestlinkutil_078\n"
                "\tb .Lcontestlinkutil_105\n"
                "\t.align 2, 0\n"
                ".Lcontestlinkutil_081: .4byte gSharedMem + 0x18018\n"
                ".Lcontestlinkutil_082: .4byte 0x0600bffe\n"
                ".Lcontestlinkutil_083: .4byte 0x000060b3\n"
                ".Lcontestlinkutil_084: .4byte Task_ShowTourneyTree\n"
                ".Lcontestlinkutil_085: .4byte 0x0000ffff\n"
                ".Lcontestlinkutil_086: .4byte 0x00007fff\n"
                ".Lcontestlinkutil_087: .4byte gTasks\n"
                ".Lcontestlinkutil_088:\n"
                "\tmovs r2, 0\n"
                "\tmov r8, r2\n"
                "\tldr r0, .Lcontestlinkutil_092 @ =gSharedMem + 0x18018\n"
                "\tmov r12, r0\n"
                "\tmov r9, r2\n"
                "\tmovs r1, 0xC0\n"
                "\tstr r1, [sp, 0x4]\n"
                ".Lcontestlinkutil_089:\n"
                "\tmov r6, r9\n"
                "\tadd r6, r12\n"
                "\tldrb r1, [r6, 0x12]\n"
                "\tldrb r0, [r6, 0x10]\n"
                "\tldr r2, .Lcontestlinkutil_093 @ =0x000060a3\n"
                "\tcmp r0, 0\n"
                "\tbeq .Lcontestlinkutil_090\n"
                "\tadds r2, 0x2\n"
                ".Lcontestlinkutil_090:\n"
                "\tlsls r0, r1, 24\n"
                "\tasrs r0, 24\n"
                "\tcmp r7, r0\n"
                "\tbge .Lcontestlinkutil_104\n"
                "\tadds r0, 0x13\n"
                "\tldr r1, [sp, 0x4]\n"
                "\tadds r0, r1, r0\n"
                "\tsubs r0, r7\n"
                "\tlsls r0, 1\n"
                "\tldr r1, .Lcontestlinkutil_094 @ =0x0600bffe\n"
                "\tadds r0, r1\n"
                "\tstrh r2, [r0]\n"
                "\tldr r0, .Lcontestlinkutil_095 @ =Task_ShowTourneyTree\n"
                "\tmovs r1, 0xA\n"
                "\tbl CreateTask\n"
                "\tlsls r0, 24\n"
                "\tlsrs r5, r0, 24\n"
                "\tldr r0, [r6, 0xC]\n"
                "\tlsls r0, 16\n"
                "\tldrb r1, [r6, 0x12]\n"
                "\tbl __udivsi3\n"
                "\tadds r1, r7, 0x1\n"
                "\tadds r3, r0, 0\n"
                "\tmuls r3, r1\n"
                "\tldr r0, .Lcontestlinkutil_096 @ =0x0000ffff\n"
                "\tands r0, r3\n"
                "\tldr r1, .Lcontestlinkutil_097 @ =0x00007fff\n"
                "\tcmp r0, r1\n"
                "\tbls .Lcontestlinkutil_091\n"
                "\tmovs r2, 0x80\n"
                "\tlsls r2, 9\n"
                "\tadds r3, r2\n"
                ".Lcontestlinkutil_091:\n"
                "\tldr r1, .Lcontestlinkutil_098 @ =gTasks\n"
                "\tlsls r2, r5, 2\n"
                "\tadds r0, r2, r5\n"
                "\tlsls r0, 3\n"
                "\tadds r4, r0, r1\n"
                "\tmov r0, r8\n"
                "\tstrh r0, [r4, 0x8]\n"
                "\tldrb r0, [r6, 0x10]\n"
                "\tadds r6, r1, 0\n"
                "\tcmp r0, 0\n"
                "\tbeq .Lcontestlinkutil_099\n"
                "\tmovs r0, 0x1\n"
                "\tstrh r0, [r4, 0xC]\n"
                "\tldr r0, [sp]\n"
                "\tadds r0, 0x1\n"
                "\tlsls r0, 24\n"
                "\tlsrs r0, 24\n"
                "\tstr r0, [sp]\n"
                "\tb .Lcontestlinkutil_100\n"
                "\t.align 2, 0\n"
                ".Lcontestlinkutil_092: .4byte gSharedMem + 0x18018\n"
                ".Lcontestlinkutil_093: .4byte 0x000060a3\n"
                ".Lcontestlinkutil_094: .4byte 0x0600bffe\n"
                ".Lcontestlinkutil_095: .4byte Task_ShowTourneyTree\n"
                ".Lcontestlinkutil_096: .4byte 0x0000ffff\n"
                ".Lcontestlinkutil_097: .4byte 0x00007fff\n"
                ".Lcontestlinkutil_098: .4byte gTasks\n"
                ".Lcontestlinkutil_099:\n"
                "\tmov r0, r10\n"
                "\tadds r0, 0x1\n"
                "\tlsls r0, 24\n"
                "\tlsrs r0, 24\n"
                "\tmov r10, r0\n"
                ".Lcontestlinkutil_100:\n"
                "\tldr r0, .Lcontestlinkutil_101 @ =gSharedMem + 0x18018\n"
                "\tmov r1, r9\n"
                "\tadds r4, r1, r0\n"
                "\tldrb r1, [r4, 0x10]\n"
                "\tmov r12, r0\n"
                "\tcmp r1, 0\n"
                "\tbeq .Lcontestlinkutil_102\n"
                "\tadds r0, r2, r5\n"
                "\tlsls r0, 3\n"
                "\tadds r0, r6\n"
                "\tlsrs r2, r3, 16\n"
                "\tldr r1, [r4, 0x8]\n"
                "\tsubs r1, r2\n"
                "\tb .Lcontestlinkutil_103\n"
                "\t.align 2, 0\n"
                ".Lcontestlinkutil_101: .4byte gSharedMem + 0x18018\n"
                ".Lcontestlinkutil_102:\n"
                "\tadds r0, r2, r5\n"
                "\tlsls r0, 3\n"
                "\tadds r0, r6\n"
                "\tlsrs r2, r3, 16\n"
                "\tldr r1, [r4, 0x8]\n"
                "\tadds r1, r2\n"
                ".Lcontestlinkutil_103:\n"
                "\tstrh r1, [r0, 0xA]\n"
                "\tldr r1, .Lcontestlinkutil_108 @ =gSharedMem + 0x18000\n"
                "\tldrb r0, [r1, 0x14]\n"
                "\tadds r0, 0x1\n"
                "\tstrb r0, [r1, 0x14]\n"
                ".Lcontestlinkutil_104:\n"
                "\tmovs r2, 0x14\n"
                "\tadd r9, r2\n"
                "\tldr r0, [sp, 0x4]\n"
                "\tadds r0, 0x60\n"
                "\tstr r0, [sp, 0x4]\n"
                "\tmovs r1, 0x1\n"
                "\tadd r8, r1\n"
                "\tmov r2, r8\n"
                "\tcmp r2, 0x3\n"
                "\tble .Lcontestlinkutil_089\n"
                ".Lcontestlinkutil_105:\n"
                "\tldr r0, [sp]\n"
                "\tcmp r0, 0\n"
                "\tbeq .Lcontestlinkutil_106\n"
                "\tmovs r0, 0x16\n"
                "\tbl PlaySE\n"
                ".Lcontestlinkutil_106:\n"
                "\tmov r1, r10\n"
                "\tcmp r1, 0\n"
                "\tbeq .Lcontestlinkutil_107\n"
                "\tmovs r0, 0x15\n"
                "\tbl PlaySE\n"
                ".Lcontestlinkutil_107:\n"
                "\tadd sp, 0x8\n"
                "\tpop {r3-r5}\n"
                "\tmov r8, r3\n"
                "\tmov r9, r4\n"
                "\tmov r10, r5\n"
                "\tpop {r4-r7}\n"
                "\tpop {r0}\n"
                "\tbx r0\n"
                "\t.align 2, 0\n"
                ".Lcontestlinkutil_108: .4byte gSharedMem + 0x18000");
}
#endif

void Task_ShowTourneyTree(u8 taskId /*r12*/)
{
    bool32 r6 = FALSE;
    bool32 r9 = FALSE;
    u8 r5 = gTasks[taskId].data[0];
    s16 r7 = gTasks[taskId].data[1];
    s16 r1 = gTasks[taskId].data[2];
    s32 i;

    if (r1 != 0)
    {
        if (eContestLink80C2020Struct2018000.unk_0c[r5] <= 0)
            r6 = TRUE;
    }
    else
    {
        if (eContestLink80C2020Struct2018000.unk_0c[r5] >= 88)
            r6 = TRUE;
    }
    if (eContestLink80C2020Struct2018000.unk_0c[r5] == r7)
        r9 = TRUE;

    if (!r9)
    {
        if (r6)
        {
            eContestLink80C2020Struct2018000.unk_0c[r5] = r7;
        }
        else if (r1 != 0)
        {
            eContestLink80C2020Struct2018000.unk_0c[r5]--;
        }
        else
        {
            eContestLink80C2020Struct2018000.unk_0c[r5]++;
        }
    }
    if (!r6)
    {
        if (!r9)
        {
            for (i = 0; i < 11; i++)
            {
                u8 r0;
                u16 tile;
                if (eContestLink80C2020Struct2018000.unk_0c[r5] >= 8 * (i + 1))
                {
                    r0 = 8;
                }
                else if (eContestLink80C2020Struct2018000.unk_0c[r5] >= 8 * i)
                {
                    r0 = eContestLink80C2020Struct2018000.unk_0c[r5] % 8;
                }
                else
                {
                    r0 = 0;
                }
                if (r0 < 4)
                    tile = 0x504C + r0;
                else
                    tile = 0x5057 + r0;
                *(vu16 *)((VRAM + 0xE18E) + 2 * (96 * r5 + i)) = tile;
            }
        }
    }
    if (r9)
    {
        eContestLink80C2020Struct2018000.unk_14--;
        DestroyTask(taskId);
    }
}

void ScrSpecial_CheckSelectedMonAndInitContest(void)
{
    u8 result = CanMonParticipateInContest(&gPlayerParty[gContestMonPartyIndex]);
    if (result != 0)
    {
        Contest_InitAllPokemon(gSpecialVar_ContestCategory, gSpecialVar_ContestRank);
        CalculateRound1Points(gSpecialVar_ContestCategory);
    }
    gSpecialVar_Result = result;
}

u16 ScrSpecial_CanMonParticipateInSelectedLinkContest(void)
{
    u16 result = 0;
    struct Pokemon *mon = &gPlayerParty[gContestMonPartyIndex];
    switch (gSpecialVar_ContestCategory)
    {
    case CONTEST_CATEGORY_COOL:
        if (GetMonData(mon, MON_DATA_COOL_RIBBON) > gSpecialVar_ContestRank)
            result = 1;
        break;
    case CONTEST_CATEGORY_BEAUTY:
        if (GetMonData(mon, MON_DATA_BEAUTY_RIBBON) > gSpecialVar_ContestRank)
            result = 1;
        break;
    case CONTEST_CATEGORY_CUTE:
        if (GetMonData(mon, MON_DATA_CUTE_RIBBON) > gSpecialVar_ContestRank)
            result = 1;
        break;
    case CONTEST_CATEGORY_SMART:
        if (GetMonData(mon, MON_DATA_SMART_RIBBON) > gSpecialVar_ContestRank)
            result = 1;
        break;
    case CONTEST_CATEGORY_TOUGH:
        if (GetMonData(mon, MON_DATA_TOUGH_RIBBON) > gSpecialVar_ContestRank)
            result = 1;
        break;
    }

    return result;
}

void ScrSpecial_GiveContestRibbon(void)
{
    u8 ribbonData;

    if (gContestFinalStandings[gContestPlayerMonIndex] != 0)
        return;

    switch (gSpecialVar_ContestCategory)
    {
    case CONTEST_CATEGORY_COOL:
        ribbonData = GetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_COOL_RIBBON);
        if (ribbonData <= gSpecialVar_ContestRank && ribbonData < 4)
        {
            ribbonData++;
            SetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_COOL_RIBBON, &ribbonData);
        }
        break;
    case CONTEST_CATEGORY_BEAUTY:
        ribbonData = GetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_BEAUTY_RIBBON);
        if (ribbonData <= gSpecialVar_ContestRank && ribbonData < 4)
        {
            ribbonData++;
            SetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_BEAUTY_RIBBON, &ribbonData);
        }
        break;
    case CONTEST_CATEGORY_CUTE:
        ribbonData = GetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_CUTE_RIBBON);
        if (ribbonData <= gSpecialVar_ContestRank && ribbonData < 4)
        {
            ribbonData++;
            SetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_CUTE_RIBBON, &ribbonData);
        }
        break;
    case CONTEST_CATEGORY_SMART:
        ribbonData = GetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_SMART_RIBBON);
        if (ribbonData <= gSpecialVar_ContestRank && ribbonData < 4)
        {
            ribbonData++;
            SetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_SMART_RIBBON, &ribbonData);
        }
        break;
    case CONTEST_CATEGORY_TOUGH:
        ribbonData = GetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_TOUGH_RIBBON);
        if (ribbonData <= gSpecialVar_ContestRank && ribbonData < 4)
        {
            ribbonData++;
            SetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_TOUGH_RIBBON, &ribbonData);
        }
        break;
    }
}

void Contest_GetTrainerNameI_StringVar1(void)
{
    StringCopy(gStringVar1, gContestMons[gSpecialVar_0x8006].trainerName);
}

void Contest_GetNicknameI_StringVar1(void)
{
    StringCopy(gStringVar3, gContestMons[gSpecialVar_0x8006].nickname);
}

void ScrSpecial_CountContestMonsWithBetterCondition(void)
{
    u8 i;
    u8 count;

    for (i = 0, count = 0; i < 4; i++)
    {
        if (gContestMonRound1Points[gSpecialVar_0x8006] < gContestMonRound1Points[i])
            count++;
    }

    gSpecialVar_0x8004 = count;
}

void ScrSpecial_GetMonCondition(void)
{
    gSpecialVar_0x8004 = gContestMonRound1Points[gSpecialVar_0x8006];
}

void ScrSpecial_GetContestWinnerIdx(void)
{
    u8 i;

    for (i = 0; i < 4 && gContestFinalStandings[i] != 0; i++)
        ;

    gSpecialVar_0x8005 = i;
}

void ScrSpecial_GetContestWinnerTrainerName(void)
{
    u8 i;

    for (i = 0; i < 4 && gContestFinalStandings[i] != 0; i++)
        ;

    StringCopy(gStringVar3, gContestMons[i].trainerName);
}

void ScrSpecial_GetContestWinnerNick(void)
{
    u8 i;

    for (i = 0; i < 4 && gContestFinalStandings[i] != 0; i++)
        ;

    StringCopy(gStringVar1, gContestMons[i].nickname);
}

void MainCallbackContestMons(void)
{
    SetMainCallback2(CB2_StartContest);
}

void MainCallbackPaletteFadeInput(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2(MainCallbackContestMons);
    }
}

void HandleLockPlayerFieldControls(void)
{
    LockPlayerFieldControls();
    CreateTask(MainCallbackPaletteFadeInput, 10);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
}

void Contest_GetSpeciesNameI_StringVar1(void)
{
    gSpecialVar_0x8004 = gContestMons[gSpecialVar_0x8006].species;
}

void Task_StartShowContestResults(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2(CB2_StartShowContestResults);
    }
}

void HandleLockPlayerFieldControlsInitialize(void)
{
    LockPlayerFieldControls();
    CreateTask(Task_StartShowContestResults, 10);
    BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB_BLACK);
}

void ScrSpecial_GetContestPlayerMonIdx(void)
{
    gSpecialVar_0x8004 = gContestPlayerMonIndex;
}

void ContestLinkTransfer(u8 category)
{
    u8 taskId;
    LockPlayerFieldControls();
    taskId = CreateTask(Task_LinkContest_Init, 0);
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_Init, Task_StartCommunication);
    gTasks[taskId].data[9] = category;
}

void Task_StartCommunication(u8 taskId)
{
    Contest_CreatePlayerMon(gContestMonPartyIndex);
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_ExchangeMons, Task_StartCommunicateRng);
}

void Task_StartCommunicateRng(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(
        taskId, Task_LinkContest_CommunicateRng, Task_StartCommunicateLeaderIds);
}

void Task_StartCommunicateLeaderIds(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(
        taskId, Task_LinkContest_CommunicateLeaderIds, Task_StartCommunicateCategory);
}

void Task_StartCommunicateCategory(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(
        taskId, Task_LinkContest_CommunicateCategory, Task_LinkContest_SetUpContest);
}

void Task_LinkContest_SetUpContest(u8 taskId)
{
    u8 i;
    u8 sp0[4];
    u8 sp4[4];

    for (i = 0; i < 4; i++)
        sp0[i] = gTasks[taskId].data[i + 1];

    for (i = 0; i < 4; i++)
    {
        if (sp0[0] != sp0[i])
            break;
    }

    if (i == 4)
        gSpecialVar_0x8004 = 0;
    else
        gSpecialVar_0x8004 = 1;

    for (i = 0; i < 4; i++)
        sp4[i] = gTasks[taskId].data[i + 5];

    gContestLinkLeaderIndex = LinkContest_GetLeaderIndex(sp4);
    CalculateRound1Points(gSpecialVar_ContestCategory);
    SetTaskFuncWithFollowupFunc(
        taskId, Task_LinkContest_CommunicateRound1Points, Task_LinkContest_CalculateTurnOrder);
}

void Task_LinkContest_CalculateTurnOrder(u8 taskId)
{
    SortContestants(0);
    SetTaskFuncWithFollowupFunc(
        taskId, Task_LinkContest_CommunicateTurnOrder, Task_LinkContest_FinalizeConnection);
}

u8 LinkContest_GetLeaderIndex(u8 * a0)
{
    s32 i;
    u8 result = 0;

    for (i = 1; i < 4; i++)
    {
        if (a0[result] < a0[i])
            result = i;
    }

    return result;
}

void Task_LinkContest_FinalizeConnection(u8 taskId)
{
    if (gSpecialVar_0x8004 == 1)
    {
        if (IsLinkTaskFinished())
            gTasks[taskId].func = Task_LinkContest_Disconnect;
    }
    else
    {
        DestroyTask(taskId);
        UnlockPlayerFieldControls();
        ScriptContext_Enable();
    }
}

void Task_LinkContest_Disconnect(u8 taskId)
{
    SetCloseLinkCallback();
    gTasks[taskId].func = Task_LinkContest_WaitDisconnect;
}

void Task_LinkContest_WaitDisconnect(u8 taskId)
{
    if (!gReceivedRemoteLinkPlayers)
    {
        DestroyTask(taskId);
        UnlockPlayerFieldControls();
        ScriptContext_Enable();
    }
}

#include "berry.h"
#include "choose_party.h"
#include "constants/items.h"
#include "constants/species.h"
#include "contest_painting.h"
#include "daycare.h"
#include "debug.h"
#include "load_save.h"
#include "pokemon.h"
#include "task.h"
#include "constants/event_objects.h"

#define CONTEST_ENTRY_PIC_LEFT 10
#define CONTEST_ENTRY_PIC_TOP 3

struct ContestMonNameLayout
{
    u8 nickname[POKEMON_NAME_LENGTH + 1];
    u8 trainerName[8];
};

extern struct SpriteTemplate gCreatingSpriteTemplate;

extern u8 gSelectedOrderFromParty[];

extern u16 gSpecialVar_ContestCategory;
extern u16 gSpecialVar_ContestRank;

extern u8 gContestMonPartyIndex;
extern u8 gContestArtistDebugActive;

void SetContestTrainerGfxIds(void)
{
    gSaveBlock1.vars[VAR_OBJ_GFX_ID_0 - VARS_START] = gContestMons[0].trainerGfxId;
    gSaveBlock1.vars[VAR_OBJ_GFX_ID_1 - VARS_START] = gContestMons[1].trainerGfxId;
    gSaveBlock1.vars[VAR_OBJ_GFX_ID_2 - VARS_START] = gContestMons[2].trainerGfxId;
}

void GetNpcContestantLocalId(void)
{
    u16 localId;
    u8 specialVar = gSpecialVar_0x8005;

    switch(specialVar)
    {
    case 0:
        localId = LOCALID_CONTESTANT_1;
        break;
    case 1:
        localId = LOCALID_CONTESTANT_2;
        break;
    case 2:
        localId = LOCALID_CONTESTANT_3;
        break;
    default: // Invalid
        localId = 100;
        break;
    }
    gSpecialVar_0x8004 = localId;
}

void BufferContestTrainerAndMonNames(void)
{
    Contest_GetTrainerNameI_StringVar1();
    Contest_GetNicknameI_StringVar1();
    Contest_GetSpeciesNameI_StringVar1();
}

void DoesContestCategoryHaveMuseumPainting(void)
{
    u16 contestWinner;

    switch(gSpecialVar_ContestCategory)
    {
    case CONTEST_CATEGORY_COOL:
        contestWinner = CONTEST_WINNER_MUSEUM_COOL - 1;
        break;
    case CONTEST_CATEGORY_BEAUTY:
        contestWinner = CONTEST_WINNER_MUSEUM_BEAUTY - 1;
        break;
    case CONTEST_CATEGORY_CUTE:
        contestWinner = CONTEST_WINNER_MUSEUM_CUTE - 1;
        break;
    case CONTEST_CATEGORY_SMART:
        contestWinner = CONTEST_WINNER_MUSEUM_SMART - 1;
        break;
    case CONTEST_CATEGORY_TOUGH:
    default:
        contestWinner = CONTEST_WINNER_MUSEUM_TOUGH - 1;
        break;
    }

    if (gSaveBlock1.contestWinners[contestWinner].species == SPECIES_NONE)
        gSpecialVar_0x8004 = FALSE;
    else
        gSpecialVar_0x8004 = TRUE;
}

void SaveMuseumContestPainting(void)
{
    Contest_SaveWinner(CONTEST_SAVE_FOR_MUSEUM);
}

void ShouldReadyContestArtist(void)
{
    if(!gContestFinalStandings[gContestPlayerMonIndex]
    && gSpecialVar_ContestRank == CONTEST_RANK_MASTER
    && gContestMonTotalPoints[gContestPlayerMonIndex] >= 800)
    {
        gSpecialVar_0x8004 = TRUE;
    }
    else
    {
        gSpecialVar_0x8004 = FALSE;
    }
}

u8 CountPlayerMuseumPaintings(void)
{
    u8 retVar = 0;
    int i;

    for (i = 0; i < 5; i++)
        if (gSaveBlock1.museumPortraits[i].species != 0)
            retVar++;

    return retVar;
}

void GetContestantNamesAtRank(void)
{
    s16 conditions[4];
    s32 i;
    s32 j;
    s16 condition;
    u8 contestantOffset;
    u8 tieRank;
    s8 numAtCondition;
    u8 rank;

    // Get round 1 points
    for (i = 0; i < 4; i++)
        conditions[i] = gContestMonRound1Points[i];

    // Sort round 1 points
    for (i = 0; i < 3; i++)
    {
        for (j = 3; j > i; j--)
        {
            if (conditions[j - 1] < conditions[j])
            {
                int temp;
                SWAP(conditions[j], conditions[j - 1], temp)
            }
        }
    }

    // Get round1 points at specified rank
    condition = conditions[gSpecialVar_0x8006];

    // Count number of contestants with the same number of points
    numAtCondition = 0;
    tieRank = 0;

    for (i = 0; i < 4; i++)
    {
        if (conditions[i] == condition)
        {
            numAtCondition++;
            if (i == gSpecialVar_0x8006)
                tieRank = numAtCondition;
        }
    }

    // Get rank of first contestant with the same number of points
    for (i = 0; i < 4; i++)
    {
        if (conditions[i] == condition)
            break;
    }
    rank = i;

    // Get contestant id of player at rank (taking ties into account)
    contestantOffset = tieRank;
    for (i = 0; i < 4; i++)
    {
        if (condition == gContestMonRound1Points[i])
        {
            if (contestantOffset == 1)
                break;
            contestantOffset--;
        }
    }

    // Use contestant id to get names
    StringCopy(gStringVar1, ((struct ContestMonNameLayout *)((u8 *)gContestMons + 2 + i * sizeof(struct ContestPokemon)))->nickname);
    StringCopy(gStringVar2, ((struct ContestMonNameLayout *)((u8 *)gContestMons + 2 + i * sizeof(struct ContestPokemon)))->trainerName);

    // Return adjusted rank
    if (numAtCondition == 1)
        gSpecialVar_0x8006 = rank;
    else if (tieRank == numAtCondition)
        gSpecialVar_0x8006 = rank;
    else
        gSpecialVar_0x8006 = rank + 4;
}

void ShowContestWinnerCleanup(void)
{
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

// File boundary?

void ShowContestWinner(void)
{
    if(gContestArtistDebugActive)
    {
        HandleContestSaveWinner();
        eCurContestWinnerIsForArtist = TRUE;
        eCurContestWinnerSaveIdx = GetContestWinnerSaveIdx(CONTEST_SAVE_FOR_ARTIST, 0);
        Contest_SaveWinner(3);
        gContestArtistDebugActive = 0;
    }
    SetMainCallback2(CB2_ContestPainting);
    gMain.savedCallback = ShowContestWinnerCleanup;
}

void ScrSpecial_SetLinkContestTrainerGfxIdx(void)
{
    VarSet(VAR_OBJ_GFX_ID_0, gContestMons[0].trainerGfxId);
    VarSet(VAR_OBJ_GFX_ID_1, gContestMons[1].trainerGfxId);
    VarSet(VAR_OBJ_GFX_ID_2, gContestMons[2].trainerGfxId);
    VarSet(VAR_OBJ_GFX_ID_3, gContestMons[3].trainerGfxId);
}

bool8 GiveMonArtistRibbon(void)
{
    u8 ribbon = GetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_ARTIST_RIBBON);

    if(ribbon == FALSE
    && gContestFinalStandings[gContestPlayerMonIndex] == 0
    && gSpecialVar_ContestRank == 3
    && gContestMonTotalPoints[gContestPlayerMonIndex] >= 800)
    {
        ribbon = TRUE;
        SetMonData(&gPlayerParty[gContestMonPartyIndex], MON_DATA_ARTIST_RIBBON, &ribbon);
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

u8 IsContestDebugActive(void)
{
    return gContestArtistDebugActive;
}

void ShowContestEntryMonPic(void)
{
    const struct CompressedSpritePalette *palette;
    u32 var1, var2;
    u16 species;
    u8 spriteId;
    u8 taskId;

    if(FindTaskIdByFunc(Task_ShowContestEntryMonPic) == 0xFF)
    {
        u8 left = CONTEST_ENTRY_PIC_LEFT;
        u8 top = CONTEST_ENTRY_PIC_TOP;

        Menu_DrawStdWindowFrame(left, top, 19, 13);
        species = gContestMons[gSpecialVar_0x8006].species;
        var1 = gContestMons[gSpecialVar_0x8006].personality;
        var2 = gContestMons[gSpecialVar_0x8006].otId;
        taskId = CreateTask(Task_ShowContestEntryMonPic, 0x50);
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].data[1] = species;
        HandleLoadSpecialPokePic(
          &gMonFrontPicTable[species],
          gMonFrontPicCoords[species].coords,
          gMonFrontPicCoords[species].y_offset,
          gMonSpriteGfx_Sprite_ptr[0],
          gMonSpriteGfx_Sprite_ptr[1],
          species,
          var1);
        palette = GetMonSpritePalStructFromOtIdPersonality(species, var2, var1);
        LoadCompressedObjectPalette(palette);
        SetMultiuseSpriteTemplateToPokemon(species, 1);
        gCreatingSpriteTemplate.paletteTag = palette->tag;
        spriteId = CreateSprite(&gCreatingSpriteTemplate, 0x78, 0x40, 0);
        gTasks[taskId].data[2] = spriteId;
        gTasks[taskId].data[3] = left;
        gTasks[taskId].data[4] = top;
        gSprites[spriteId].callback = SpriteCallbackDummy;
        gSprites[spriteId].oam.priority = 0;
    }
}

void HideContestEntryMonPic(void)
{
    u8 taskId = FindTaskIdByFunc(Task_ShowContestEntryMonPic);

    if(taskId != 0xFF)
        gTasks[taskId].data[0]++;
}

void Task_ShowContestEntryMonPic(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    struct Sprite *sprite;

    switch(task->data[0])
    {
    case 2:
        sprite = &gSprites[task->data[2]];
        FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(sprite->oam.paletteNum));

        if(sprite->oam.affineMode)
            FreeOamMatrix(sprite->oam.matrixNum);

        DestroySprite(sprite);
        task->data[0]++;
        break;
    case 0:
        task->data[0]++;
        break;
    case 3:
        Menu_EraseWindowRect(task->data[3], task->data[4], task->data[3] + 9, task->data[4] + 10);
        DestroyTask(taskId);
        break;
    case 1:
    default:
        break;
    }
}

void ScriptGetMultiplayerId(void)
{
    if(gIsLinkContest & 1)
        gSpecialVar_Result = GetMultiplayerId();
    else
        gSpecialVar_Result = 4;
}

void ScriptRandom(void)
{
    u16 random;
    u16 *scriptPtr;

    if(gIsLinkContest & 1)
    {
        gContestRngValue = 1103515245 * gContestRngValue + 24691;
        random = gContestRngValue >> 16;
        scriptPtr = &gSpecialVar_Result;
    }
    else
    {
        scriptPtr = &gSpecialVar_Result;
        random = Random();
    }
    *scriptPtr = random % *scriptPtr;
}

// Localized title tilemaps corresponding to emerald's results_screen/title_*.bin resources.
// Rank maps are 8x2; category and generic title maps are 5x2.
const u16 gContestResultsTitle_Normal_Tilemap[] = INCBIN_U16("graphics/contest/results_title_normal.bin");
const u16 gContestResultsTitle_Super_Tilemap[] = INCBIN_U16("graphics/contest/results_title_super.bin");
const u16 gContestResultsTitle_Hyper_Tilemap[] = INCBIN_U16("graphics/contest/results_title_hyper.bin");
const u16 gContestResultsTitle_Master_Tilemap[] = INCBIN_U16("graphics/contest/results_title_master.bin");
const u16 gContestResultsTitle_Link_Tilemap[] = INCBIN_U16("graphics/contest/results_title_link.bin");
const u16 gContestResultsTitle_Cool_Tilemap[] = INCBIN_U16("graphics/contest/results_title_cool.bin");
const u16 gContestResultsTitle_Beauty_Tilemap[] = INCBIN_U16("graphics/contest/results_title_beauty.bin");
const u16 gContestResultsTitle_Cute_Tilemap[] = INCBIN_U16("graphics/contest/results_title_cute.bin");
const u16 gContestResultsTitle_Smart_Tilemap[] = INCBIN_U16("graphics/contest/results_title_smart.bin");
const u16 gContestResultsTitle_Tough_Tilemap[] = INCBIN_U16("graphics/contest/results_title_tough.bin");
const u16 gContestResultsTitle_Tilemap[] = INCBIN_U16("graphics/contest/results_title.bin");

const u8 gContestText_AnnounceResults[] = _("けっか　はっぴょう！");

const u8 gContestText_PreliminaryResults[] = _("1じしんさの　けっか！");

const u8 gContestText_Round2Results[] = _("2じしんさの　けっか！");

const u8 gContestText_PokeWon[] = _("ゆうしょう！　{STR_VAR_1}の　{STR_VAR_2}！");

const u8 gOtherText_LinkStandby[] = _("つうしんたいきちゅう");

const u8 sText_ContestColorRed[] = _("{COLOR RED}");

const u8 sText_ContestSlash[] = _("／");

const u8 gText_ContestResultsTextWindowStyle[] = _("{SIZE 3}{COLOR_HIGHLIGHT_SHADOW WHITE2 DARK_GREY LIGHT_BLUE}");
