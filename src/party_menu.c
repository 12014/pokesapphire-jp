#include "global.h"
#include "constants/items.h"
#include "constants/item_effects.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "party_menu.h"
#include "player_pc.h"
#include "battle.h"
#include "battle_interface.h"
#include "choose_party.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "evolution_scene.h"
#include "item.h"
#include "item_use.h"
#include "item_menu.h"
#include "link.h"
#include "mail.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_menu.h"
#include "pokemon_summary_screen.h"
#include "battle_anim_internal.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "scanline_effect.h"
#include "util.h"
#include "script_pokemon_80F9.h"
#include "ewram.h"

struct Coords8
{
    u8 x;
    u8 y;
};

struct PartyMenuWindowCoords
{
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
};

struct PartyMenuHandlersStruct
{
    /*0x0*/TaskFunc menuHandler;
    /*0x4*/bool8 (*menuSetup)(void);
    /*0x8*/u8 initialPromptTextId; // element in PartyMenuPromptTexts
};

void PartyMenuTryPrintMaxHP(u8 monIndex, struct Pokemon *pokemon);
void PartyMenuPrintMonsMaxHP(void);
static void TryPrintPartyMenuMonNickname(u8 monIndex, struct Pokemon *pokemon);
static void PartyMenuTryPrintHP(u8 monIndex, struct Pokemon *pokemon);
static void SetMonIndex(u8 taskId);
static void SetTaskIdFinish(u8 taskId);
static void HandlePartyMenuPrintMon(u8 taskId);
static void Task_PartyMenuPrintRun(u8 taskId);
static void DestroyTaskUpdate(u8 taskId);
static void HandleTextEraseWindowRectInitialize(u8 taskId);
static void SetTaskId(u8 taskId);
static void SetTaskIdInitialize(u8 taskId);
static void CB2_InitPartyMenu(void);
static void ReDrawPartyMonBackgrounds(void);
static void DrawTilemapPartyMonCard(s16 a, u16 b, u8 c, u8 d);
static void DrawTilemapPartyMonBackground(s16 a, u16 b, u8 c);
static void Task_CancelChooseMonYesNo(u8 taskId, u8 b);
static void ChangeDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
static void ChangeDefaultPartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
void ChangeLinkDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
static void SpriteCB_MonIconBounce(struct Sprite *sprite);
static void SpriteCB_MonIcon(struct Sprite *sprite);
static void SetPartyMonIconAnimCallback(u8 taskId, u8 monIndex, u8 c);
static u8 DisplayCancelChooseMonYesNo(u8 taskId);
static void SpriteCB_MonIconSlide(struct Sprite *sprite);
static u8 GetMonIconSpriteId(u8 taskId, u8 monIndex);
void SpriteCB_UpdateHeldItemIconPosition(struct Sprite *sprite);
static void ItemUseMoveMenu_HandleMoveSelection(u8 taskId);
static void ItemUseMoveMenu_HandleCancel(u8 taskId);
static bool8 SetupDefaultPartyMenu(void);
/*static*/ void ResetPartyMenu(void);
/*static*/ void VBlankCB_PartyMenu(void);
/*static*/ bool8 LoadPartyMenuGraphics(u8 a);
static void GetPartyBoxPaletteFlags(const u8 *a, u8 monIndex, u8 c, u8 d);
static void RenderPartyMenuBoxes(u8 paletteNum);
static void CreatePartyMonSpritesLoop(u8 paletteNum);

void (*gPokemonItemUseCallback)(u8 taskId, u16 itemId, TaskFunc taskFunc);

extern u16 Random();

EWRAM_DATA u8 gPartyMenuActionState = 0;
EWRAM_DATA u8 gSelectedMonPartyId = 0;
EWRAM_DATA u8 gPartyMenuMessage_IsPrinting = 0;
extern u16 gPartyMenuUnusedWork;
extern u8 gPartyMenuType;

const u16 TMHMMoves[] =
{
    MOVE_FOCUS_PUNCH,
    MOVE_DRAGON_CLAW,
    MOVE_WATER_PULSE,
    MOVE_CALM_MIND,
    MOVE_ROAR,
    MOVE_TOXIC,
    MOVE_HAIL,
    MOVE_BULK_UP,
    MOVE_BULLET_SEED,
    MOVE_HIDDEN_POWER,
    MOVE_SUNNY_DAY,
    MOVE_TAUNT,
    MOVE_ICE_BEAM,
    MOVE_BLIZZARD,
    MOVE_HYPER_BEAM,
    MOVE_LIGHT_SCREEN,
    MOVE_PROTECT,
    MOVE_RAIN_DANCE,
    MOVE_GIGA_DRAIN,
    MOVE_SAFEGUARD,
    MOVE_FRUSTRATION,
    MOVE_SOLAR_BEAM,
    MOVE_IRON_TAIL,
    MOVE_THUNDERBOLT,
    MOVE_THUNDER,
    MOVE_EARTHQUAKE,
    MOVE_RETURN,
    MOVE_DIG,
    MOVE_PSYCHIC,
    MOVE_SHADOW_BALL,
    MOVE_BRICK_BREAK,
    MOVE_DOUBLE_TEAM,
    MOVE_REFLECT,
    MOVE_SHOCK_WAVE,
    MOVE_FLAMETHROWER,
    MOVE_SLUDGE_BOMB,
    MOVE_SANDSTORM,
    MOVE_FIRE_BLAST,
    MOVE_ROCK_TOMB,
    MOVE_AERIAL_ACE,
    MOVE_TORMENT,
    MOVE_FACADE,
    MOVE_SECRET_POWER,
    MOVE_REST,
    MOVE_ATTRACT,
    MOVE_THIEF,
    MOVE_STEEL_WING,
    MOVE_SKILL_SWAP,
    MOVE_SNATCH,
    MOVE_OVERHEAT,
    MOVE_CUT,
    MOVE_FLY,
    MOVE_SURF,
    MOVE_STRENGTH,
    MOVE_FLASH,
    MOVE_ROCK_SMASH,
    MOVE_WATERFALL,
    MOVE_DIVE,
};

static const u8 MenuGfx_HoldIcons[] = INCBIN_U8("graphics/interface/hold_icons.4bpp");
static const u16 MenuPal_HoldIcons[] = INCBIN_U16("graphics/interface/hold_icons.gbapal");

static const struct SpriteSheet HeldItemsSpriteSheet = {
    MenuGfx_HoldIcons,
    sizeof MenuGfx_HoldIcons,
    0xd750
};

static const struct SpritePalette HeldItemsPalette = {
    MenuPal_HoldIcons,
    0xd750
};

const struct OamData gOamData_AffineOff_ObjNormal_8x8_3 =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd gPartyMenuSpriteAnim001[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

static const union AnimCmd gPartyMenuSpriteAnim002[] = {
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END
};

const union AnimCmd *const gPartyMenuSpriteAnimTable001[] = {
    gPartyMenuSpriteAnim001,
    gPartyMenuSpriteAnim002,
};

static const struct SpriteTemplate gPartyMenuSpriteTemplate001 =
{
    55120,
    55120,
    &gOamData_AffineOff_ObjNormal_8x8_3,
    gPartyMenuSpriteAnimTable001,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCB_UpdateHeldItemIconPosition
};

// Texts that can be displayed in the bottom of the party menu.
static const u8 *const PartyMenuPromptTexts[] = {
    OtherText_ChoosePoke,
    OtherText_MovePokeTo,
    OtherText_TeachWhat,
    OtherText_UseWhat,
    OtherText_GiveWhat,
    OtherText_DoWhat,
    OtherText_NothingToCut,
    OtherText_CantSurf,
    OtherText_AlreadySurfing,
    OtherText_CantUseThatHere,
    OtherText_RestoreWhatMove,
    OtherText_BoostPP,
    gText_EmptyString,
    OtherText_DoWhatWithItem,
    OtherText_NoPokeForBattle,
    OtherText_ChoosePoke2,
    OtherText_NotEnoughHP,
    OtherText_ThreePokeNeeded,
    OtherText_PokeCantBeSame,
    OtherText_NoIdenticalHoldItems,
    OtherText_TeachWhichPoke,
};

static const struct Coords8 sPartyMenuMonCoords[4][6] =
{
    {{24, 40}, {112, 18}, {112, 42}, {112, 66}, {112, 90}, {112, 114}},
    {{24, 24}, { 24, 80}, {112, 18}, {112, 50}, {112, 82}, {112, 114}},
    {{24, 24}, { 24, 80}, {112, 26}, {112, 50}, {112, 82}, {112, 106}},
    {{24, 24}, {112, 26}, {112, 50}, {24, 80}, {112, 82}, {112, 106}},
};

static const struct Coords8 sPartyMonNamePositions[4][6] =
{
    {{5, 4}, {16, 1}, {16, 4}, {16, 7}, {16, 10}, {16, 13}},
    {{5, 2}, {5, 9}, {16, 1}, {16, 5}, {16, 9}, {16, 13}},
    {{5, 2}, {5, 9}, {16, 2}, {16, 5}, {16, 9}, {16, 12}},
    {{5, 2}, {16, 2}, {16, 5}, {5, 9}, {16, 9}, {16, 12}},
};

static const struct Coords8 sPartyMonStatusTextCoordinates[4][6] =
{
    {{6, 5}, {17, 2}, {17, 5}, {17, 8}, {17, 11}, {17, 14}},
    {{6, 3}, {6, 10}, {17, 2}, {17, 6}, {17, 10}, {17, 14}},
    {{6, 3}, {6, 10}, {17, 3}, {17, 6}, {17, 10}, {17, 13}},
    {{6, 3}, {17, 3}, {17, 6}, {6, 10}, {17, 10}, {17, 13}},
};

static const struct Coords8 sPartyMonHpPositions[4][6] = {
    {{3, 7}, {22, 2}, {22, 5}, {22, 8}, {22, 11}, {22, 14}},
    {{3, 5}, {3, 12}, {22, 2}, {22, 6}, {22, 10}, {22, 14}},
    {{3, 5}, {3, 12}, {22, 3}, {22, 6}, {22, 10}, {22, 13}},
    {{3, 5}, {22, 3}, {22, 6}, {3, 12}, {22, 10}, {22, 13}},
};

static const struct Coords8 sPartyMonMaxHpPositions[4][6] = {
    {{7, 7}, {26, 2}, {26, 5}, {26, 8}, {26, 11}, {26, 14}},
    {{7, 5}, {7, 12}, {26, 2}, {26, 6}, {26, 10}, {26, 14}},
    {{7, 5}, {7, 12}, {26, 3}, {26, 6}, {26, 10}, {26, 13}},
    {{7, 5}, {26, 3}, {26, 6}, {7, 12}, {26, 10}, {26, 13}},
};

static u16 *const sPartyMonNameVramAddresses[4][6] =
{
    {(u16 *)(BG_VRAM + 0xF1C8), (u16 *)(BG_VRAM + 0xF0AE), (u16 *)(BG_VRAM + 0xF16E), (u16 *)(BG_VRAM + 0xF22E), (u16 *)(BG_VRAM + 0xF2EE), (u16 *)(BG_VRAM + 0xF3AE)},
    {(u16 *)(BG_VRAM + 0xF148), (u16 *)(BG_VRAM + 0xF308), (u16 *)(BG_VRAM + 0xF0AE), (u16 *)(BG_VRAM + 0xF1AE), (u16 *)(BG_VRAM + 0xF2AE), (u16 *)(BG_VRAM + 0xF3AE)},
    {(u16 *)(BG_VRAM + 0xF148), (u16 *)(BG_VRAM + 0xF308), (u16 *)(BG_VRAM + 0xF0EE), (u16 *)(BG_VRAM + 0xF1AE), (u16 *)(BG_VRAM + 0xF2AE), (u16 *)(BG_VRAM + 0xF36E)},
    {(u16 *)(BG_VRAM + 0xF148), (u16 *)(BG_VRAM + 0xF0EE), (u16 *)(BG_VRAM + 0xF1AE), (u16 *)(BG_VRAM + 0xF308), (u16 *)(BG_VRAM + 0xF2AE), (u16 *)(BG_VRAM + 0xF36E)},
};

static const struct Coords8 sPartyMenuLayoutCoords[3][8] = {
    {{8,  44}, {92,  22}, {92,  46}, {92,  70}, {92,  94}, {92, 118}, {196, 136}, {196, 152}}, // PARTY_MENU_LAYOUT_STANDARD
    {{8,  28}, { 8,  84}, {92,  22}, {92,  54}, {92,  86}, {92, 118}, {196, 136}, {196, 152}}, // PARTY_MENU_LAYOUT_DOUBLE_BATTLE
    {{8,  28}, { 8,  84}, {92,  30}, {92,  54}, {92,  86}, {92, 110}, {196, 136}, {196, 152}}, // PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE
};

static u16 *const sPartyMonDescriptorVramAddresses[2][PARTY_SIZE] =
{
    {(u16 *)(BG_VRAM + 0xF1C6), (u16 *)(BG_VRAM + 0xF06C), (u16 *)(BG_VRAM + 0xF12C), (u16 *)(BG_VRAM + 0xF1EC), (u16 *)(BG_VRAM + 0xF2AC), (u16 *)(BG_VRAM + 0xF36C)},
    {(u16 *)(BG_VRAM + 0xF148), (u16 *)(BG_VRAM + 0xF308), (u16 *)(BG_VRAM + 0xF0AE), (u16 *)(BG_VRAM + 0xF1AE), (u16 *)(BG_VRAM + 0xF2AE), (u16 *)(BG_VRAM + 0xF3AE)},
};

static const struct PartyMenuWindowCoords sPartyMenuPrimaryMessageWindowRects[2][6] = {
    {{2, 4, 10, 9}, {16, 1, 29,  3}, {16, 4, 29, 6}, {16, 7, 29, 9}, {16, 10, 29, 12}, {16, 13, 29, 15}},
    {{2, 2, 10, 7}, { 2, 9, 10, 14}, {16, 1, 29, 3}, {16, 5, 29, 7}, {16,  9, 29, 11}, {16, 13, 29, 15}},
};

static const struct PartyMenuWindowCoords sPartyMenuSecondaryMessageWindowRects[2][6] = {
    {{2, 7, 10,  9}, {21, 1, 29,  3}, {21, 4, 29,  6}, {21, 7, 29, 9}, {21, 10, 29, 12}, {21, 13, 29, 15}},
    {{2, 2, 10,  7}, { 2, 9, 10, 14}, {16, 1, 29,  3}, {16, 5, 29, 7}, {16,  9, 29, 11}, {16, 13, 29, 15}},
};

static const u8 sPartyMonBackgroundStandard[12] = {
    1, 3, 12, 1, 12, 4, 12, 7, 12, 10, 12, 13,
};

static const u8 sPartyMonBackgroundDouble[24] = {
    1, 1, 1, 8, 12, 1, 12, 5, 12, 9, 12, 13,
    1, 1, 1, 8, 12, 2, 12, 5, 12, 9, 12, 12,
};

static const u8 sPartyMonBackgroundTiles[7 * 10] = {
    0x24, 0x25, 0x25, 0x25, 0x25, 0x25, 0x25, 0x25, 0x25, 0x27,
    0x34, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x37,
    0x34, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x37,
    0x34, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x35, 0x37,
    0x44, 0x45, 0x45, 0x45, 0x45, 0x45, 0x45, 0x45, 0x45, 0x47,
    0x44, 0x45, 0x45, 0x45, 0x45, 0x45, 0x45, 0x45, 0x45, 0x47,
    0x54, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x57,
};

static const u8 sPartyMonCardFrameTiles[3][18] = {
    {0x50, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x53},
    {0x60, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x61, 0x63},
    {0x70, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x73},
};

static const u8 sPartyMonCardEmptyTiles[3][18] = {
    {0x20, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x21, 0x23},
    {0x30, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x31, 0x33},
    {0x40, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0x43},
};

enum
{
    PARTY_MENU_TILEMAP_BLANK = 0x0F,
};

struct __attribute__((packed)) PartyMenuTilemapFields
{
    u8 prefix[4];
    u8 statusTiles[14];
    u8 remainder[168];
};

union __attribute__((packed)) PartyMenuTilemap
{
    u8 descriptor[6][31];
    struct PartyMenuTilemapFields fields;
};

static const union PartyMenuTilemap sPartyMonDescriptorTilemap = {
    {
    {
        0x0C, 0x0D, 0x0E, PARTY_MENU_TILEMAP_BLANK, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05,
        PARTY_MENU_TILEMAP_BLANK, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, PARTY_MENU_TILEMAP_BLANK,
        0x06, 0x05, 0x01, 0x07, 0x08, 0x09, PARTY_MENU_TILEMAP_BLANK, 0x16, 0x15, 0x11, 0x17,
        0x18, 0x19,
    },
    {
        PARTY_MENU_TILEMAP_BLANK, 0x09, 0x0A, 0x0B, 0x05, 0x0C, PARTY_MENU_TILEMAP_BLANK,
        PARTY_MENU_TILEMAP_BLANK, 0x19, 0x1A, 0x1B, 0x15, 0x1C, PARTY_MENU_TILEMAP_BLANK,
        PARTY_MENU_TILEMAP_BLANK, 0x0D, 0x0B, 0x05, 0x0C, PARTY_MENU_TILEMAP_BLANK,
        PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x1D, 0x1B, 0x15, 0x1C,
        PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x06, 0x05,
    },
    {
        0x0B, 0x05, 0x0C, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x16, 0x15, 0x1B,
        0x15, 0x1C, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK,
        PARTY_MENU_TILEMAP_BLANK, 0x20, 0x0C, 0x09, PARTY_MENU_TILEMAP_BLANK,
        PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x1F, 0x30, 0x1C, 0x19,
        PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x25,
        PARTY_MENU_TILEMAP_BLANK, 0x22, 0x24,
    },
    {
        PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x35, 0x41,
        0x32, 0x34, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK,
        0x26, PARTY_MENU_TILEMAP_BLANK, 0x23, 0x0E, PARTY_MENU_TILEMAP_BLANK,
        PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x36, 0x43, 0x33, 0x1E,
        PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x27, 0x28, 0x29, 0x03, 0x2A,
        PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x37,
    },
    {
        0x38, 0x39, 0x13, 0x3A, PARTY_MENU_TILEMAP_BLANK, PARTY_MENU_TILEMAP_BLANK, 0x27, 0x28,
        0x29, 0x03, 0x04, 0x05, PARTY_MENU_TILEMAP_BLANK, 0x37, 0x38, 0x39, 0x13, 0x14, 0x15,
        PARTY_MENU_TILEMAP_BLANK, 0x2B, 0x2C, 0x02, 0x28, 0x29, 0x2D, 0x21, 0x3B, 0x3C, 0x12,
        0x38,
    },
    {
        0x39, 0x3D, 0x31, 0x2B, 0x2C, 0x02, 0x28, 0x29, 0x08, 0x09, 0x3B, 0x3C, 0x12, 0x38,
        0x39, 0x18, 0x19, 0x2E, 0x2F, 0x2B, 0x2C, 0x02, 0x27, 0x2D, 0x3E, 0x3F, 0x3B, 0x3C,
        0x12, 0x45, 0x3D,
    },
    },
};

static const TaskFunc sItemUseMoveMenuCallbacks[] = {
    ItemUseMoveMenu_HandleMoveSelection,
    ItemUseMoveMenu_HandleCancel,
};

#define sPartyMonStatusTiles (sPartyMonDescriptorTilemap.fields.statusTiles)

static const struct PartyMenuHandlersStruct PartyMenuHandlers[] =
{
    {HandleDefaultPartyMenu,         SetupDefaultPartyMenu,            0}, // PARTY_MENU_TYPE_STANDARD
    {HandleBattlePartyMenu,          SetUpBattlePartyMenu,             0}, // PARTY_MENU_TYPE_BATTLE
    {HandleSelectPartyMenu,          SetupContestPartyMenu,            0}, // PARTY_MENU_TYPE_CONTEST
    {HandleSelectPartyMenu,          SetupDefaultPartyMenu,            0}, // PARTY_MENU_TYPE_IN_GAME_TRADE
    {HandleBattleTowerPartyMenu,     SetupBattleTowerPartyMenu,        0}, // PARTY_MENU_TYPE_BATTLE_TOWER
    {HandleLinkMultiBattlePartyMenu, SetupLinkMultiBattlePartyMenu, 0xFF}, // PARTY_MENU_TYPE_LINK_MULTI_BATTLE
    {HandleDaycarePartyMenu,         SetupDefaultPartyMenu,         0x0F}, // PARTY_MENU_TYPE_DAYCARE
    {HandleMoveTutorPartyMenu,       SetupMoveTutorPartyMenu,          0}, // PARTY_MENU_TYPE_MOVE_TUTOR
};

extern u16 gBattleTypeFlags;
extern u8 gLastFieldPokeMenuOpened;
extern u8 gPlayerPartyCount;
extern s32 gBattleMoveDamage;
extern u16 gMoveToLearn;

extern struct TextPrinterWindow gWindowTemplate_Contest_MoveDescription;

extern const u8 gPartyMenuMisc_Gfx[];
extern const u8 gPartyMenuMisc_Tilemap[];
extern const u8 gPartyMenuMisc_Pal[];
extern const u8 gFontDefaultPalette[];
extern const u8 gPartyMenuHpBar_Gfx[];
extern const u8 gPartyMenuOrderText_Gfx[];
extern const u8 gStatusGfx_Icons[];
extern const u8 gStatusPal_Icons[];

#define WINDOW_LEFT (3)
#define WINDOW_RIGHT (26)

void CB2_PartyMenuMain(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

void VBlankCB_PartyMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ReDrawPartyMonBackgrounds();
}

void SetPartyMenuSettings(u8 menuType, u8 battleTypeFlags, TaskFunc menuHandlerFunc, u8 textId)
{
    if (battleTypeFlags != 0xFF)
    {
        gBattleTypeFlags = battleTypeFlags;
    }

    ePartyMenu2.menuType = menuType;
    ePartyMenu2.menuHandler = menuHandlerFunc;
    ePartyMenu2.promptTextId = textId;
}

void DoOpenPartyMenu(u8 menuType, u8 battleFlags, TaskFunc menuHandlerFunc, u8 textId)
{
    SetPartyMenuSettings(menuType, battleFlags, menuHandlerFunc, textId);
    SetMainCallback2(CB2_InitPartyMenu);
}

void OpenPartyMenu(u8 menuType, u8 battleFlags)
{
    DoOpenPartyMenu(menuType, battleFlags, PartyMenuHandlers[menuType].menuHandler, PartyMenuHandlers[menuType].initialPromptTextId);
}

// This is a Task which is repeatedly called until it eventually returns TRUE when finished.
bool8 SetupDefaultPartyMenu(void)
{
    switch (ePartyMenu2.pmSetupState)
    {
    case 0:
        if (ePartyMenu2.pmMonIndex < gPlayerPartyCount)
        {
            TryCreatePartyMenuMonIcon(ePartyMenu2.menuHandlerTaskId,
                ePartyMenu2.pmMonIndex, &gPlayerParty[ePartyMenu2.pmMonIndex]);
            ePartyMenu2.pmMonIndex++;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 1:
        LoadHeldItemIconGraphics();
        ePartyMenu2.pmSetupState++;
        break;
    case 2:
        CreateHeldItemIconsForParty(ePartyMenu2.menuHandlerTaskId);
        ePartyMenu2.pmSetupState++;
        break;
    case 3:
        if (CreateInvisibleSpriteWithCallbackInitialize(ePartyMenu2.menuHandlerTaskId, ePartyMenu2.pmMonIndex) != 1)
        {
            ePartyMenu2.pmMonIndex++;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 4:
        PartyMenuPrintMonsLevelOrStatus();
        ePartyMenu2.pmSetupState++;
        break;
    case 5:
        PrintPartyMenuMonNicknames();
        ePartyMenu2.pmSetupState++;
        break;
    case 6:
        PartyMenuTryPrintMonsHP();
        ePartyMenu2.pmSetupState++;
        break;
    case 7:
        PartyMenuPrintMonsMaxHP();
        ePartyMenu2.pmSetupState++;
        break;
    case 8:
        PartyMenuDrawHPBars();
        ePartyMenu2.pmSetupState++;
        break;
    case 9:
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) == 1)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState = 0;
            return TRUE;
        }
        else
        {
            ePartyMenu2.pmMonIndex++;
            break;
        }
    }

    return FALSE;
}

bool8 InitPartyMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        DmaFill16Large(3, 0, (void *)(VRAM + 0x0), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        gPaletteFade.bufferTransferDisabled = 1;
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        ResetPartyMenu();
        ePartyMenu2.pmSetupState = 0;
        ePartyMenu2.pmMonIndex = 0;
        ePartyMenu2.pmUnk268 = 0;
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        gMain.state++;
        break;
    case 4:
        if (ePartyMenu2.menuType != PARTY_MENU_TYPE_BATTLE &&
            ePartyMenu2.menuType != PARTY_MENU_TYPE_LINK_MULTI_BATTLE)
            ResetTasks();
        gMain.state++;
        break;
    case 5:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 6:
        ePartyMenu2.menuHandlerTaskId = CreateTask(ePartyMenu2.menuHandler, 0);
        gMain.state++;
        break;
    case 7:
        Text_LoadWindowTemplate(3);
        gMain.state++;
        break;
    case 8:
        Text_InitWindowWithTemplate((struct Window *)&gWindowTemplate_Contest_MoveDescription, 3);
        Text_BeginSplitFontLoad(&gWindowTemplate_Contest_MoveDescription, 1);
        gMain.state++;
        break;
    case 9:
        if (Text_RunSplitFontLoad())
        {
            ePartyMenu2.pmSetupState = 1;
            gMain.state++;
        }
        break;
    case 10:
        if (LoadPartyMenuGraphics(ePartyMenu2.pmSetupState) == TRUE)
        {
            ePartyMenu2.pmSetupState = 0;
            gMain.state++;
        }
        else
        {
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 11:
        LoadMonIconPalettes();
        gMain.state++;
        break;
    case 12:
        if (PartyMenuHandlers[ePartyMenu2.menuType].menuSetup() == TRUE)
            gMain.state++;
        break;
    case 13:
        MultistepInitMenuWindowBegin(7);
        gMain.state++;
        break;
    case 14:
        if (MultistepInitMenuWindowContinue())
            gMain.state++;
        break;
    case 15:
        PrintPartyMenuPromptText(ePartyMenu2.promptTextId, 0);
        gMain.state++;
        break;
    case 16:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        gPaletteFade.bufferTransferDisabled = 0;
        gMain.state++;
        break;
    case 17:
        SetVBlankCallback(VBlankCB_PartyMenu);
        return TRUE;
    }

    return FALSE;
}

void CB2_InitPartyMenu(void)
{
    while (InitPartyMenu() != TRUE)
    {
        if (MenuHelpers_IsLinkActive() == TRUE)
            return;
    }

    if (ePartyMenu2.menuType != PARTY_MENU_TYPE_LINK_MULTI_BATTLE)
        ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);

    SetMainCallback2(CB2_PartyMenuMain);
}

void ResetPartyMenu(void)
{
    SetHBlankCallback(NULL);
    REG_DISPCNT = 8000;
    REG_BG0CNT = 0x1E05;
    REG_BG1CNT = 0x703;
    REG_BG2CNT = 0xF08;
    REG_BG3CNT = 0x602;
    REG_BLDCNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG3VOFS = -1;
}

bool8 IsLinkDoubleBattle()
{
    if ((gBattleTypeFlags & BATTLE_TYPE_LINK_DOUBLE) == BATTLE_TYPE_LINK_DOUBLE)
        return TRUE;
    else
        return FALSE;
}

// Draws the blue rectangular regions surrounding each of the party mons.
void ReDrawPartyMonBackgrounds(void)
{
    if (ePartyMenu2.unk261)
    {
        DmaCopy16Defvars(3, gBGTilemapBuffers[2], (void *)(BG_VRAM + 0x3000), 0x800);

        if (ePartyMenu2.unk261 == 2)
            ePartyMenu2.unk261 = 0;
    }
}

bool8 DrawPartyMonBackground(u8 monIndex)
{
    const u8 *backgroundCoords;

    if (IsDoubleBattle() == FALSE)
    {
        backgroundCoords = sPartyMonBackgroundStandard;
    }
    else
    {
        if (IsLinkDoubleBattle() == TRUE)
            backgroundCoords = sPartyMonBackgroundDouble + 12;
        else
            backgroundCoords = sPartyMonBackgroundDouble;
    }

    switch (monIndex)
    {
    case 0:
        memset(&gBGTilemapBuffers[2], 0, 0x800);
        break;
    case 1:
        DrawTilemapPartyMonBackground(backgroundCoords[0], backgroundCoords[1], 3);
        GetPartyBoxPaletteFlags(&backgroundCoords[0], 0, 3, 0);
        break;
    case 2:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 1)
            {
                DrawTilemapPartyMonCard(backgroundCoords[2], backgroundCoords[3], 0, 3);
                GetPartyBoxPaletteFlags(&backgroundCoords[2], 1, 3, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[2], backgroundCoords[3], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            DrawTilemapPartyMonBackground(backgroundCoords[2], backgroundCoords[3], 4);
            GetPartyBoxPaletteFlags(&backgroundCoords[2], 1, 4, 0);
        }
        else
        {
            DrawTilemapPartyMonBackground(backgroundCoords[2], backgroundCoords[3], 3);
            GetPartyBoxPaletteFlags(&backgroundCoords[2], 1, 3, 0);
        }
        break;
    case 3:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 2)
            {
                DrawTilemapPartyMonCard(backgroundCoords[4], backgroundCoords[5], 0, 3);
                GetPartyBoxPaletteFlags(&backgroundCoords[4], 2, 3, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[4], backgroundCoords[5], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[2], MON_DATA_SPECIES))
            {
                DrawTilemapPartyMonCard(backgroundCoords[4], backgroundCoords[5], 0, 3);
                GetPartyBoxPaletteFlags(&backgroundCoords[4], 2, 3, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[4], backgroundCoords[5], 1, 3);
            }
        }
        else if (gPlayerPartyCount > 2)
        {
            DrawTilemapPartyMonCard(backgroundCoords[4], backgroundCoords[5], 0, 3);
            GetPartyBoxPaletteFlags(&backgroundCoords[4], 2, 3, 0);
        }
        else
        {
            DrawTilemapPartyMonCard(backgroundCoords[4], backgroundCoords[5], 1, 3);
        }
        break;
    case 4:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 3)
            {
                DrawTilemapPartyMonCard(backgroundCoords[6], backgroundCoords[7], 0, 3);
                GetPartyBoxPaletteFlags(&backgroundCoords[6], 3, 3, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[6], backgroundCoords[7], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[3], MON_DATA_SPECIES))
            {
                DrawTilemapPartyMonCard(backgroundCoords[6], backgroundCoords[7], 0, 3);
                GetPartyBoxPaletteFlags(&backgroundCoords[6], 3, 3, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[6], backgroundCoords[7], 1, 3);
            }
        }
        else if (gPlayerPartyCount > 3)
        {
            DrawTilemapPartyMonCard(backgroundCoords[6], backgroundCoords[7], 0, 3);
            GetPartyBoxPaletteFlags(&backgroundCoords[6], 3, 3, 0);
        }
        else
        {
            DrawTilemapPartyMonCard(backgroundCoords[6], backgroundCoords[7], 1, 3);
        }
        break;
    case 5:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 4)
            {
                DrawTilemapPartyMonCard(backgroundCoords[8], backgroundCoords[9], 0, 3);
                GetPartyBoxPaletteFlags(&backgroundCoords[8], 4, 3, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[8], backgroundCoords[9], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[4], MON_DATA_SPECIES))
            {
                DrawTilemapPartyMonCard(backgroundCoords[8], backgroundCoords[9], 0, 4);
                GetPartyBoxPaletteFlags(&backgroundCoords[8], 4, 4, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[8], backgroundCoords[9], 1, 4);
            }
        }
        else if (gPlayerPartyCount > 4)
        {
            DrawTilemapPartyMonCard(backgroundCoords[8], backgroundCoords[9], 0, 3);
            GetPartyBoxPaletteFlags(&backgroundCoords[8], 4, 3, 0);
        }
        else
        {
            DrawTilemapPartyMonCard(backgroundCoords[8], backgroundCoords[9], 1, 3);
        }
        break;
    case 6:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 5)
            {
                DrawTilemapPartyMonCard(backgroundCoords[10], backgroundCoords[11], 0, 3);
                GetPartyBoxPaletteFlags(&backgroundCoords[10], 5, 3, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[10], backgroundCoords[11], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[5], MON_DATA_SPECIES))
            {
                DrawTilemapPartyMonCard(backgroundCoords[10], backgroundCoords[11], 0, 4);
                GetPartyBoxPaletteFlags(&backgroundCoords[10], 5, 4, 0);
            }
            else
            {
                DrawTilemapPartyMonCard(backgroundCoords[10], backgroundCoords[11], 1, 4);
            }
        }
        else if (gPlayerPartyCount > 5)
        {
            DrawTilemapPartyMonCard(backgroundCoords[10], backgroundCoords[11], 0, 3);
            GetPartyBoxPaletteFlags(&backgroundCoords[10], 5, 3, 0);
        }
        else
        {
            DrawTilemapPartyMonCard(backgroundCoords[10], backgroundCoords[11], 1, 3);
        }
        break;
    case 7:
        if (ePartyMenu2.menuType == PARTY_MENU_TYPE_BATTLE_TOWER)
            RenderPartyMenuBoxes(1);
        CreatePartyMonSpritesLoop(1);
        break;
    case 8:
        ePartyMenu2.unk261 = 2;
        return TRUE;
    }

    return FALSE;
}

void DisplayPartyPokemonDescriptionData(void)
{
    const u8 *backgroundCoords;
    struct Pokemon *pokemon;

    memset(&gBGTilemapBuffers[2], 0, 0x800);
    backgroundCoords = sPartyMonBackgroundDouble + 12;
    pokemon = &gPlayerParty[1];
    DrawTilemapPartyMonBackground(1, 1, 3);

    if (GetMonData(pokemon, MON_DATA_SPECIES))
        DrawTilemapPartyMonCard(backgroundCoords[4], backgroundCoords[5], 0, 3);
    else
        DrawTilemapPartyMonCard(backgroundCoords[4], backgroundCoords[5], 1, 3);

    if (GetMonData(pokemon + 1, MON_DATA_SPECIES))
        DrawTilemapPartyMonCard(backgroundCoords[6], backgroundCoords[7], 0, 3);
    else
        DrawTilemapPartyMonCard(backgroundCoords[6], backgroundCoords[7], 1, 3);

    ePartyMenu2.unk261 = 2;
}

void DrawTilemapPartyMonBackground(s16 a, u16 b, u8 c)
{
    u8 i;
    u8 j;
    u16 var1 = b << 5;

    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 10; j++)
        {
            if (a + j >= 32)
                break;
            if (a + j >= 0)
                gBGTilemapBuffers[2][a + var1 + (i << 5) + j] = (c << 12) + sPartyMonBackgroundTiles[i * 10 + j];
        }
    }
}

void ClearPartyMenuTilemapArea(s16 a, u16 b)
{
    u8 i;
    u8 j;
    u16 var1 = b << 5;

    for (i = 0; i < 7; i++)
    {
        for (j = 0; j < 10; j++)
        {
            if (a + j >= 32)
                break;
            if (a + j >= 0)
                gBGTilemapBuffers[2][a + var1 + (i << 5) + j] = 0;
        }
    }
}

void DrawTilemapPartyMonCard(s16 a, u16 b, u8 c, u8 d)
{
    u8 i;
    u8 j;
    u16 var1;
    const u8 *tiles;

    if (c == 0)
        tiles = (const u8 *)sPartyMonCardFrameTiles;
    else
        tiles = (const u8 *)sPartyMonCardEmptyTiles;

    var1 = b << 5;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 18; j++)
        {
            if (a + j >= 32)
                break;
            if (a + j >= 0)
                gBGTilemapBuffers[2][a + var1 + (i << 5) + j] = (d << 12) + tiles[i * 18 + j];
        }
    }
}

void ClearTilemapBGTilemapBuffers(s16 a, u16 b)
{
    u8 i;
    u8 j;
    u16 var1 = b << 5;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 18; j++)
        {
            if (a + j >= 32)
                break;
            if (a + j >= 0)
                gBGTilemapBuffers[2][a + var1 + (i << 5) + j] = 0;
        }
    }
}

void RenderPartyMenuBoxes(u8 paletteNum)
{
    u8 i;
    u16 tiles[12] =
    {
        0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
        0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    };
    u16 *vramPtr = (u16 *)(BG_VRAM + 0x3C30);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        vramPtr[i] = tiles[i] + (paletteNum << 12);
        vramPtr[i + 0x20] = tiles[i + PARTY_SIZE] + (paletteNum << 12);
    }
}

void CreatePartyMonSpritesLoop(u8 paletteNum)
{
    u8 i;
    u16 tiles[12] =
    {
        0x2A, 0x0B, 0x0C, 0x0D, 0x0E, 0x2F,
        0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    };
    u16 *vramPtr = (u16 *)(BG_VRAM + 0x3CB0);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        vramPtr[i] = tiles[i] + (paletteNum << 12);
        vramPtr[i + 0x20] = tiles[i + PARTY_SIZE] + (paletteNum << 12);
    }
}

// Draws the descriptor text in the mon's party bubble.
// Descriptor texts are things like "ABLE", "NOT ABLE", "LEARNED", etc.
void DrawMonDescriptorStatus(u8 monIndex, u8 descriptorOffset)
{
    u8 i;
    u32 offset;
    u16 *vramPtr = sPartyMonDescriptorVramAddresses[IsDoubleBattle()][monIndex];

    for (i = 0; i < 7; i++)
    {
        offset = i + descriptorOffset;
        vramPtr[i] = sPartyMonStatusTiles[offset] + 0x10C;
        vramPtr[i + 0x20] = sPartyMonStatusTiles[offset + 7] + 0x10C;
    }
}

void DrawAllMonDescriptorStatus(u8 descriptorOffset)
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
        DrawMonDescriptorStatus(i, descriptorOffset);
}

// This is ultimately unreferenced, since it's caller is unreferenced.
void AnimatePartySlot()
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            switch (GetMonGender(&gPlayerParty[i]))
            {
            case MON_MALE:
                DrawMonDescriptorStatus(i, 0x54);
                break;
            case MON_FEMALE:
                DrawMonDescriptorStatus(i, 0x62);
                break;
            default:
                DrawMonDescriptorStatus(i, 0x46);
                break;
            }
        }
        else
        {
            DrawMonDescriptorStatus(i, 0x46);
        }
    }
}

u8 CreateInvisibleSpriteWithCallbackInitialize(u8 taskId, u8 b)
{
    u8 spriteId = CreateInvisibleSpriteWithCallback(SpriteCallbackDummy);
    Task_CancelChooseMonYesNo(taskId, spriteId);
    return 1;
}

u16 HandleDefaultPartyMenuInput(u8 taskId)
{
    s8 menuDirectionPressed = 0x0;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        menuDirectionPressed = -1;
        break;
    case DPAD_DOWN:
        menuDirectionPressed = 1;
        break;
    case DPAD_LEFT:
        menuDirectionPressed = -2;
        break;
    case DPAD_RIGHT:
        menuDirectionPressed = 2;
        break;
    }

    if (menuDirectionPressed == 0)
    {
        // Check L/R input
        u8 var1 = MenuHelpers_GetLRKeysRepeated();
        switch (var1)
        {
        case 1:
            menuDirectionPressed = -1;
            break;
        case 2:
            menuDirectionPressed = 1;
            break;
        }
    }

    if (menuDirectionPressed != 0)
    {
        ChangePartyMenuSelection(taskId, menuDirectionPressed);
        return gMain.newAndRepeatedKeys;
    }
    else if (JOY_NEW(A_BUTTON) && gSprites[DisplayCancelChooseMonYesNo(taskId)].data[0] == 7)
    {
        // Selected "CANCEL"
        return B_BUTTON;
    }
    else
    {
        return JOY_NEW(A_BUTTON | B_BUTTON);
    }
}

u16 HandleBattleTowerPartyMenuInput(u8 taskId)
{
    u8 menuDirectionPressed = 0x0;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        menuDirectionPressed = 0xFF;
        break;
    case DPAD_DOWN:
        menuDirectionPressed = 0x1;
        break;
    case DPAD_LEFT:
        menuDirectionPressed = 0xFE;
        break;
    case DPAD_RIGHT:
        menuDirectionPressed = 0x2;
        break;
    }

    if (menuDirectionPressed == 0)
    {
        switch (MenuHelpers_GetLRKeysRepeated())
        {
        case 1:
            menuDirectionPressed = 0xFF;
            break;
        case 2:
            menuDirectionPressed = 0x1;
            break;
        }
    }

    if (JOY_NEW(START_BUTTON))
    {
        SelectBattleTowerOKButton(taskId);
        return START_BUTTON;
    }
    else
    {
        s8 signedMenuDirection = menuDirectionPressed;
        if (signedMenuDirection)
        {
            ChangeBattleTowerPartyMenuSelection(taskId, signedMenuDirection);
            return gMain.newAndRepeatedKeys;
        }
        else
        {
            if (JOY_NEW(A_BUTTON))
            {
                if (gSprites[DisplayCancelChooseMonYesNo(taskId)].data[0] == 7)
                    return B_BUTTON;
            }
        }
    }

    return JOY_NEW(A_BUTTON | B_BUTTON);
}

void task_pc_turn_off(const u8 *a, u8 b)
{
    if (a[0] != 1)
        DrawTilemapPartyMonCard(a[0], a[1], 0, b);
    else
        DrawTilemapPartyMonBackground(a[0], a[1], b);
}

void GetPartyBoxPaletteFlags(const u8 *a, u8 monIndex, u8 c, u8 d)
{
    if (GetMonData(&gPlayerParty[monIndex], MON_DATA_SPECIES) && GetMonData(&gPlayerParty[monIndex], MON_DATA_HP) == 0)
        c = PARTY_SIZE - 1;

    if (d == 1)
        c += 4;

    task_pc_turn_off(a, c);
}

void ChangePartyMenuSelection(u8 taskId, s8 directionPressed)
{
    bool8 isLinkDoubleBattle;
    u8 spriteId = DisplayCancelChooseMonYesNo(taskId);
    u8 menuIndex = gSprites[spriteId].data[0];

    SetPartyMonIconAnimCallback(taskId, menuIndex, 0);

    isLinkDoubleBattle = IsLinkDoubleBattle();
    if (isLinkDoubleBattle == 1)
    {
        if (menuIndex == 0 || menuIndex == 2 || menuIndex == 3)
            GetPartyBoxPaletteFlags(&sPartyMonBackgroundDouble[12 + menuIndex * 2], menuIndex, 3, 0);
        if (menuIndex == 1 || menuIndex == 4 || menuIndex == 5)
            GetPartyBoxPaletteFlags(&sPartyMonBackgroundDouble[12 + menuIndex * 2], menuIndex, 4, 0);
        if (menuIndex == 7)
            CreatePartyMonSpritesLoop(1);

        ChangeLinkDoubleBattlePartyMenuSelection(spriteId, menuIndex, directionPressed);

        if (gSprites[spriteId].data[0] == 0 || gSprites[spriteId].data[0] == 2 || gSprites[spriteId].data[0] == 3)
            GetPartyBoxPaletteFlags(&sPartyMonBackgroundDouble[12 + gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 3, 1);
        if (gSprites[spriteId].data[0] == 1 || gSprites[spriteId].data[0] == 4 || gSprites[spriteId].data[0] == 5)
                GetPartyBoxPaletteFlags(&sPartyMonBackgroundDouble[12 + gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 4, 1);
        if (gSprites[spriteId].data[0] == 7)
            CreatePartyMonSpritesLoop(2);

        ePartyMenu2.unk261 = 2;

        gSprites[spriteId].x = sPartyMenuLayoutCoords[PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE][gSprites[spriteId].data[0]].x;
        gSprites[spriteId].y = sPartyMenuLayoutCoords[PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE][gSprites[spriteId].data[0]].y;
    }
    else
    {
        u8 isDoubleBattle = IsDoubleBattle();

        if (menuIndex < PARTY_SIZE)
            GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[isDoubleBattle * 12 + menuIndex * 2], menuIndex, 3, 0);
        else
            CreatePartyMonSpritesLoop(1);

        if (!isDoubleBattle)
            ChangeDefaultPartyMenuSelection(spriteId, menuIndex, directionPressed);
        else
            ChangeDoubleBattlePartyMenuSelection(spriteId, menuIndex, directionPressed);

        if (gSprites[spriteId].data[0] < PARTY_SIZE)
            GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[isDoubleBattle * 12 + gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 3, 1);
        else
            CreatePartyMonSpritesLoop(2);

        ePartyMenu2.unk261 = 2;

        gSprites[spriteId].x = sPartyMenuLayoutCoords[isDoubleBattle][gSprites[spriteId].data[0]].x;
        gSprites[spriteId].y = sPartyMenuLayoutCoords[isDoubleBattle][gSprites[spriteId].data[0]].y;
    }

    SetPartyMonIconAnimCallback(taskId, gSprites[spriteId].data[0], 1);

    if (menuIndex != gSprites[spriteId].data[0])
        PlaySE(SE_SELECT);
}

void ChangeDefaultPartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    u8 nextIndex;
    s8 menuMovement = directionPressed + 2;

    switch (menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case 1: // moving up
        if (menuIndex == 0)
        {
            gSprites[spriteId].data[0] = 7;
        }
        else if (menuIndex == 7)
        {
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case 3: // moving down
        if (menuIndex == gPlayerPartyCount - 1)
        {
            gSprites[spriteId].data[0] = 7;
        }
        else if (menuIndex == 7)
        {
            gSprites[spriteId].data[0] = 0;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case 4: // moving right
        if (gPlayerPartyCount > 1 && menuIndex == 0)
        {
            if (gSprites[spriteId].data[1] == 0)
                gSprites[spriteId].data[1] = 1;
            gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
        }
        break;
    case 0: // moving left
        // Only move the selection to the left side if one of the mons in the right-hand column are currently selected
        nextIndex = menuIndex - 1;
        if (nextIndex <= 4)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        break;
    }
}

void ChangeDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    u8 var1;
    s8 menuMovement = directionPressed + 2;

    switch(menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case 3: // moving down
        if (menuIndex == 7)
        {
            gSprites[spriteId].data[0] = 0;
        }
        else if (menuIndex == gPlayerPartyCount - 1)
        {
            gSprites[spriteId].data[0] = 7;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case 1: // moving up
        if (menuIndex == 0)
        {
            gSprites[spriteId].data[0] = 7;
        }
        else if (menuIndex == 7)
        {
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case 4: // moving right
        if (menuIndex == 0)
        {
            if (gPlayerPartyCount > 2)
            {
                u16 var1 = gSprites[spriteId].data[1] - 2;
                if (var1 > 1)
                    gSprites[spriteId].data[0] = 2;
                else
                    gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            }
        }
        else if (menuIndex == 1)
        {
            if (gPlayerPartyCount > 4)
            {
                u16 var1 = gSprites[spriteId].data[1] - 4;
                if (var1 <= 1)
                    gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
                else
                    gSprites[spriteId].data[0] = 4;
            }
        }
        break;
    case 0: // moving left
        var1 = menuIndex - 2;
        if (var1 <= 1)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        else
        {
            u8 var2 = menuIndex - 4;
            if (var2 <= 1)
            {
                gSprites[spriteId].data[0] = 1;
                gSprites[spriteId].data[1] = menuIndex;
            }
        }
        break;
    }
}

void ChangeLinkDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    switch (directionPressed)
    {
    case 0: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case 1: // moving down
        if (menuIndex == 7) {
            gSprites[spriteId].data[0] = 0;
        }
        else
        {
            while (1)
            {
                if (menuIndex == PARTY_SIZE - 1)
                {
                    gSprites[spriteId].data[0] = 7;
                    break;
                }
                menuIndex++;
                if (GetMonData(&gPlayerParty[menuIndex], MON_DATA_SPECIES) != SPECIES_NONE)
                {
                    gSprites[spriteId].data[0] = menuIndex;
                    break;
                }
            }
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case -1: // moving up
        while (1)
        {
            if (menuIndex == 0)
            {
                gSprites[spriteId].data[0] = 7;
                break;
            }
            menuIndex--;
            if (menuIndex != PARTY_SIZE && GetMonData(&gPlayerParty[menuIndex], MON_DATA_SPECIES) != SPECIES_NONE)
            {
                gSprites[spriteId].data[0] = menuIndex;
                break;
            }
        }

        gSprites[spriteId].data[1] = 0;
        break;
    case 2: // moving right
        if (menuIndex == 0) {
            if (gSprites[spriteId].data[1] < 2 || gSprites[spriteId].data[1] > 3) {
                if (GetMonData(&gPlayerParty[2], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 2;
                } else if (GetMonData(&gPlayerParty[3], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 3;
                }
            } else {
                gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            }
        } else if (menuIndex == 1) {
            if (gSprites[spriteId].data[1] >= 4 && gSprites[spriteId].data[1] <= 5) {
                gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            } else {
                if (GetMonData(&gPlayerParty[4], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 4;
                } else if (GetMonData(&gPlayerParty[5], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 5;
                }
            }
        }
        break;
    case -2: // moving left
        if (menuIndex > 1 && menuIndex < 4) {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        } else {
            if (menuIndex > 3 && menuIndex < 6) {
                gSprites[spriteId].data[0] = 1;
                gSprites[spriteId].data[1] = menuIndex;
            }
        }
        break;
    }
}

void ChangeBattleTowerPartyMenuSelection(u8 taskId, s8 directionPressed)
{
    u16 newMenuIndex;
    u8 newMenuIndex2;
    u8 newMenuIndex3;
    s8 menuMovement;
    u8 spriteId = DisplayCancelChooseMonYesNo(taskId);
    u8 menuIndex = gSprites[spriteId].data[0];

    SetPartyMonIconAnimCallback(taskId, menuIndex, 0);

    if (menuIndex < PARTY_SIZE)
        GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[menuIndex * 2], menuIndex, 3, 0);
    else if (menuIndex == PARTY_SIZE)
        RenderPartyMenuBoxes(1);
    else
        CreatePartyMonSpritesLoop(1);

    menuMovement = directionPressed + 2;
    switch (menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case 1: // moving up
        if (menuIndex == 0)
            gSprites[spriteId].data[0] = 7;
        else if (menuIndex == PARTY_SIZE)
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        else
            gSprites[spriteId].data[0] += directionPressed;
        gSprites[spriteId].data[1] = 0;
        break;
    case 3: // moving down
        if (menuIndex == gPlayerPartyCount - 1)
            gSprites[spriteId].data[0] = 6;
        else if (menuIndex == 7)
            gSprites[spriteId].data[0] = 0;
        else
            gSprites[spriteId].data[0] += directionPressed;
        gSprites[spriteId].data[1] = 0;
        break;
    case 4: // moving right
        if (gPlayerPartyCount > 1 && menuIndex == 0)
        {
            if (gSprites[spriteId].data[1] == 0)
                gSprites[spriteId].data[1] = 1;
            gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
        }
        break;
    case 0: // moving left
        newMenuIndex3 = menuIndex - 1;
        if (newMenuIndex3 <= 4)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        break;
    }

    gSprites[spriteId].x = sPartyMenuLayoutCoords[PARTY_MENU_LAYOUT_STANDARD][gSprites[spriteId].data[0]].x;
    gSprites[spriteId].y = sPartyMenuLayoutCoords[PARTY_MENU_LAYOUT_STANDARD][gSprites[spriteId].data[0]].y;


    newMenuIndex = gSprites[spriteId].data[0];
    if (gSprites[spriteId].data[0] < PARTY_SIZE)
        GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[gSprites[spriteId].data[0] * 2], newMenuIndex, 3, 1);
    else if (gSprites[spriteId].data[0] == PARTY_SIZE)
        RenderPartyMenuBoxes(2);
    else
        CreatePartyMonSpritesLoop(2);

    ePartyMenu2.unk261 = 2;

    newMenuIndex2 = gSprites[spriteId].data[0];
    SetPartyMonIconAnimCallback(taskId, newMenuIndex2, 1);

    if (menuIndex != gSprites[spriteId].data[0])
        PlaySE(SE_SELECT);
}

// Selects the "OK" button in the Battle Tower party menu.
void SelectBattleTowerOKButton(u8 taskId)
{
    u8 spriteId = DisplayCancelChooseMonYesNo(taskId);

    u8 menuIndex = gSprites[spriteId].data[0];
    if (menuIndex != 6)
    {
        SetPartyMonIconAnimCallback(taskId, menuIndex, 0);

        if (menuIndex < PARTY_SIZE)
            GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[menuIndex * 2], menuIndex, 3, 0);
        else
            CreatePartyMonSpritesLoop(1);

        gSprites[spriteId].data[1] = 0;
        gSprites[spriteId].data[0] = 6;
        gSprites[spriteId].x = sPartyMenuLayoutCoords[PARTY_MENU_LAYOUT_STANDARD][6].x;
        gSprites[spriteId].y = sPartyMenuLayoutCoords[PARTY_MENU_LAYOUT_STANDARD][6].y;

        RenderPartyMenuBoxes(2);

        ePartyMenu2.unk261 = 2;
        PlaySE(SE_SELECT);
    }
}

void IsDoubleBattleFinish(u8 spriteId)
{
    u8 menuIndex1 = gSprites[spriteId].data[0];
    u8 menuIndex2 = gSprites[spriteId].data[1];

    if (!IsDoubleBattle())
    {
        if (menuIndex1 < 1)
        {
            if (menuIndex2 < 1)
                menuIndex2 = 1;
        }
        else
        {
            if (menuIndex2 >= 1)
                menuIndex2 = 0;
        }
    }
    else
    {
        if (menuIndex1 < 2)
        {
            if (menuIndex2 < 2)
                menuIndex2 = 2;
        }
        else
        {
            if (menuIndex2 >= 2)
                menuIndex2 = 0;
        }
    }

    gSprites[spriteId].data[1] = menuIndex2;
}

void InitMenuIndex(u8 taskId, u8 b)
{
    u8 spriteId = DisplayCancelChooseMonYesNo(taskId);

    gSprites[spriteId].data[0] = b;
    IsDoubleBattleFinish(spriteId);
}

void SetSpriteId(u8 taskId, u8 spriteId)
{
    u8 spriteId2 = DisplayCancelChooseMonYesNo(taskId);

    gSprites[spriteId].x = gSprites[spriteId2].x;
    gSprites[spriteId].y = gSprites[spriteId2].y;
    gSprites[spriteId].data[0] = gSprites[spriteId2].data[0];
}

u8 DisplayCancelChooseMonYesNo(u8 taskId)
{
    return gTasks[taskId].data[3] >> 8;
}

void Task_CancelChooseMonYesNo(u8 taskId, u8 b)
{
    u8 var1 = gTasks[taskId].data[3];
    gTasks[taskId].data[3] = var1 | (b << 8);
}

u8 InitLastFieldPokeMenu(u8 taskId)
{
    u8 spriteId = DisplayCancelChooseMonYesNo(taskId);
    return gSprites[spriteId].data[0];
}

void SetupDefaultPartyMenuSwitchPokemon(u8 taskId)
{
    gTasks[taskId].func = TaskDummy;
    ePartyMenu.unk0 = taskId;

    CreateTask(HandlePartyMenuSwitchPokemonInput, 0);
    ePartyMenu.slotId = CreateInvisibleSpriteWithCallback(SpriteCallbackDummy);

    SetSpriteId(taskId, ePartyMenu.slotId);
    ePartyMenu.slotId2 = DisplayCancelChooseMonYesNo(taskId);

    PrintPartyMenuPromptText(ePartyMenu2.pmUnk272, 0);

    GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[gSprites[ePartyMenu.slotId].data[0] * 2], gSprites[ePartyMenu.slotId].data[0], 6, 0);
    ePartyMenu2.unk261 = 2;
}

// Handles changing the the current mon selection when choosing mons to swap places.
void ChangePartyMenuSwitchPokemonSelection(u8 taskId, s16 menuDirectionPressed)
{
    struct Sprite *sprite1 = &gSprites[ePartyMenu.slotId];
    struct Sprite *sprite2 = &gSprites[ePartyMenu.slotId2];

    ChangePartyMenuSelection(taskId, menuDirectionPressed);

    if (sprite1->data[0] != sprite2->data[0])
        GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[sprite1->data[0] * 2], sprite1->data[0], 6, 1);
    else
        GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[sprite1->data[0] * 2], sprite1->data[0], 6, 0);
}

void HandlePartyMenuSwitchPokemonInput(u8 taskId)
{
    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.unk0, -1);
        break;
    case DPAD_DOWN:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.unk0, 1);
        break;
    case DPAD_LEFT:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.unk0, -2);
        break;
    case DPAD_RIGHT:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.unk0, 2);
        break;
    }

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(5);
        gTasks[taskId].func = ePartyMenu.unkC;
        gTasks[taskId].func(taskId);
    }
    else if (gMain.newKeys == B_BUTTON)
    {
        PlaySE(5);
        HandleStateTaskId(taskId);
    }
}

void HandleSwitchTaskToFollowupInitialize(u8 taskId)
{
    DestroySprite(&gSprites[ePartyMenu.slotId]);
    PrintPartyMenuPromptText(0, 0);

    ePartyMenu2.unk261 = 2;
    SwitchTaskToFollowupFunc(ePartyMenu.unk0);
    DestroyTask(taskId);
}

void HandlePartyMonBackgroundStandard(u8 taskId)
{
    GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[gSprites[ePartyMenu.slotId2].data[0] * 2], gSprites[ePartyMenu.slotId2].data[0], 3, 1);
    GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[gSprites[ePartyMenu.slotId].data[0] * 2], gSprites[ePartyMenu.slotId].data[0], 3, 0);
    HandleSwitchTaskToFollowupInitialize(taskId);
}

void InitPartyMonBackgroundStandard()
{
    u8 monIndex1 = gSprites[ePartyMenu.slotId].data[0];
    u8 monIndex2 = gSprites[ePartyMenu.slotId2].data[0];

    if (monIndex1 <= 5)
        GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[monIndex1 * 2], monIndex1, 3, 0);
    if (monIndex2 <= 5)
        GetPartyBoxPaletteFlags(&sPartyMonBackgroundStandard[monIndex2 * 2], monIndex2, 3, 1);
}

void HandleStateTaskId(u8 taskId)
{
    InitPartyMonBackgroundStandard();
    HandleSwitchTaskToFollowupInitialize(taskId);
}

void CreateHeldItemSpriteForTrade(u8 taskId)
{
    u8 monIndex1 = gSprites[ePartyMenu.slotId].data[0];
    u8 monIndex2 = gSprites[ePartyMenu.slotId2].data[0];

    if (monIndex1 == monIndex2 || monIndex1 == 7 || monIndex2 == 7)
    {
        HandleStateTaskId(taskId);
    }
    else
    {
        u8 var1;

        HandleTextEraseWindowRectInitialize(monIndex1);
        HandleTextEraseWindowRectInitialize(monIndex2);

        if (monIndex1 > monIndex2)
        {
            ePartyMenu.unk5 = monIndex2;
            ePartyMenu.unk6 = monIndex1;
        }
        else
        {
            ePartyMenu.unk5 = monIndex1;
            ePartyMenu.unk6 = monIndex2;
        }

        ePartyMenu.unk3 = GetMonIconSpriteId(ePartyMenu.unk0, ePartyMenu.unk5);
        ePartyMenu.unk4 = GetMonIconSpriteId(ePartyMenu.unk0, ePartyMenu.unk6);

        var1 = ePartyMenu.unk5;
        if (!var1)
        {
            gSprites[ePartyMenu.unk3].data[0] = -8;
            gSprites[ePartyMenu.unk3].data[2] = -0xA8;
            ePartyMenu.unk8 = 1;
            ePartyMenu.unkA = 12;

            gTasks[taskId].func = SetTaskId;
            ePartyMenu2.unk261 = 1;
        }
        else
        {
            gSprites[ePartyMenu.unk3].data[0] = 8;
            gSprites[ePartyMenu.unk3].data[2] = 0xA8;
            ePartyMenu.unk8 = 12;
            ePartyMenu.unkA = 12;

            gTasks[taskId].func = SetTaskIdInitialize;
            ePartyMenu2.unk261 = 1;
        }

        gSprites[ePartyMenu.unk3].callback = SpriteCB_MonIconSlide;

        gSprites[ePartyMenu.unk4].data[0] = 8;
        gSprites[ePartyMenu.unk4].data[2] = 0xA8;
        gSprites[ePartyMenu.unk4].callback = SpriteCB_MonIconSlide;

        gSprites[ePartyMenu.unk3].callback(&gSprites[ePartyMenu.unk3]);
        gSprites[ePartyMenu.unk4].callback(&gSprites[ePartyMenu.unk4]);
    }
}

void SwapValues_s16(s16 *a, s16 *b)
{
    s16 temp = *a;
    *a = *b;
    *b = temp;
}

void SwapValues16(void)
{
    SwapValues_s16(&gSprites[ePartyMenu.unk3].x, &gSprites[ePartyMenu.unk4].x);
    SwapValues_s16(&gSprites[ePartyMenu.unk3].y, &gSprites[ePartyMenu.unk4].y);
    SwapValues_s16(&gSprites[ePartyMenu.unk3].x2, &gSprites[ePartyMenu.unk4].x2);
    SwapValues_s16(&gSprites[ePartyMenu.unk3].data[0], &gSprites[ePartyMenu.unk4].data[0]);

    gSprites[ePartyMenu.unk3].callback = SpriteCB_MonIconSlide;
    gSprites[ePartyMenu.unk4].callback = SpriteCB_MonIconSlide;
}

void HandleStatePartyMenu(u8 taskId, u8 b)
{
    u8 var1 = ((ePartyMenu.unk6 - 1) * 3) + 1;

    ClearPartyMenuTilemapArea(ePartyMenu.unk8, 3);
    ClearTilemapBGTilemapBuffers(ePartyMenu.unkA, var1);

    if (!b)
    {
        ePartyMenu.unk8--;
        ePartyMenu.unkA++;
    }
    else
    {
        ePartyMenu.unk8++;
        ePartyMenu.unkA--;
    }

    DrawTilemapPartyMonBackground(ePartyMenu.unk8, 3, 10);
    DrawTilemapPartyMonCard(ePartyMenu.unkA, var1, 0, 10);
}

void SetTaskId(u8 taskId)
{
    HandleStatePartyMenu(taskId, 0);

    if (ePartyMenu.unk8 < -12 && ePartyMenu.unkA > 32)
    {
        SwapValues16();
        gTasks[taskId].func = SetMonIndex;
    }
}

void SetMonIndex(u8 taskId)
{
    HandleStatePartyMenu(taskId, 1);

    if (ePartyMenu.unk8 == 1 && ePartyMenu.unkA == 12)
        gTasks[taskId].func = HandlePartyMenuPrintMon;
}

void HandleStateTaskIdInitialize(u8 a, u8 b)
{
    u8 var1 = ((ePartyMenu.unk5 - 1) * 3) + 1;
    u8 var2 = ((ePartyMenu.unk6 - 1) * 3) + 1;

    ClearTilemapBGTilemapBuffers(ePartyMenu.unk8, var1);
    ClearTilemapBGTilemapBuffers(ePartyMenu.unkA, var2);

    if (!b)
    {
        ePartyMenu.unk8++;
        ePartyMenu.unkA++;
    }
    else
    {
        ePartyMenu.unk8--;
        ePartyMenu.unkA--;
    }

    DrawTilemapPartyMonCard(ePartyMenu.unk8, var1, 0, 10);
    DrawTilemapPartyMonCard(ePartyMenu.unkA, var2, 0, 10);
}

void SetTaskIdInitialize(u8 taskId)
{
    HandleStateTaskIdInitialize(taskId, 0);

    if (ePartyMenu.unk8 > 32 && ePartyMenu.unkA > 32)
    {
        SwapValues16();
        gTasks[taskId].func = SetTaskIdFinish;
    }
}

void SetTaskIdFinish(u8 taskId)
{
    HandleStateTaskIdInitialize(taskId, 1);

    if (ePartyMenu.unk8 == 12 && ePartyMenu.unkA == 12)
        gTasks[taskId].func = HandlePartyMenuPrintMon;
}

void HandlePartyMenuPrintMon(u8 taskId)
{
    u8 spriteId;

    SetMonIconSpriteId(ePartyMenu.unk0, ePartyMenu.unk5, ePartyMenu.unk4);
    SetMonIconSpriteId(ePartyMenu.unk0, ePartyMenu.unk6, ePartyMenu.unk3);

    gSprites[ePartyMenu.unk3].x = sPartyMenuMonCoords[IsDoubleBattle()][ePartyMenu.unk6].x;
    gSprites[ePartyMenu.unk3].y = sPartyMenuMonCoords[IsDoubleBattle()][ePartyMenu.unk6].y;
    gSprites[ePartyMenu.unk3].x2 = 0;
    gSprites[ePartyMenu.unk3].y2 = 0;
    gSprites[ePartyMenu.unk3].callback = SpriteCB_MonIcon;

    gSprites[ePartyMenu.unk4].x = sPartyMenuMonCoords[IsDoubleBattle()][ePartyMenu.unk5].x;
    gSprites[ePartyMenu.unk4].y = sPartyMenuMonCoords[IsDoubleBattle()][ePartyMenu.unk5].y;
    gSprites[ePartyMenu.unk4].x2 = 0;
    gSprites[ePartyMenu.unk4].y2 = 0;
    gSprites[ePartyMenu.unk4].callback = SpriteCB_MonIcon;

    spriteId = GetMonIconSpriteId(ePartyMenu.unk0, gSprites[ePartyMenu.slotId2].data[0]);
    gSprites[spriteId].callback = SpriteCB_MonIconBounce;

    SwapPokemon(&gPlayerParty[ePartyMenu.unk5], &gPlayerParty[ePartyMenu.unk6]);

    PartyMenuPrintMonLevelOrStatus(ePartyMenu.unk5, &gPlayerParty[ePartyMenu.unk5]);
    TryPrintPartyMenuMonNickname(ePartyMenu.unk5, &gPlayerParty[ePartyMenu.unk5]);
    PartyMenuTryPrintHP(ePartyMenu.unk5, &gPlayerParty[ePartyMenu.unk5]);
    PartyMenuTryPrintMaxHP(ePartyMenu.unk5, &gPlayerParty[ePartyMenu.unk5]);

    PartyMenuPrintMonLevelOrStatus(ePartyMenu.unk6, &gPlayerParty[ePartyMenu.unk6]);
    TryPrintPartyMenuMonNickname(ePartyMenu.unk6, &gPlayerParty[ePartyMenu.unk6]);
    PartyMenuTryPrintHP(ePartyMenu.unk6, &gPlayerParty[ePartyMenu.unk6]);
    PartyMenuTryPrintMaxHP(ePartyMenu.unk6, &gPlayerParty[ePartyMenu.unk6]);

    PartyMenuDrawHPBars();
    HandlePartyMonBackgroundStandard(taskId);
}

void SpriteCB_MonIconSlide(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);

    if (sprite->x2 == sprite->data[2])
    {
        sprite->data[0] *= -1;
        sprite->data[2] = 0;
        sprite->callback = SpriteCB_MonIcon;
    }
    else
    {
        sprite->x2 += sprite->data[0];
    }
}

void InitPartyMonBackgroundDouble(u8 taskId, u16 species1, u16 species2)
{
    const u8 *var1 = sPartyMonBackgroundDouble + 12;

    ClearPartyMenuTilemapArea(var1[2] + gTasks[taskId].data[0], var1[3]);
    ClearTilemapBGTilemapBuffers(var1[8] + gTasks[taskId].data[0], var1[9]);
    ClearTilemapBGTilemapBuffers(var1[10] + gTasks[taskId].data[0], var1[11]);

    gTasks[taskId].data[0]--;

    DrawTilemapPartyMonBackground(var1[2] + gTasks[taskId].data[0], var1[3], 4);

    if (species1)
        DrawTilemapPartyMonCard(var1[8] + gTasks[taskId].data[0], var1[9], 0, 4);
    else
        DrawTilemapPartyMonCard(var1[8] + gTasks[taskId].data[0], var1[9], 1, 4);

    if (species2)
        DrawTilemapPartyMonCard(var1[10] + gTasks[taskId].data[0], var1[11], 0, 4);
    else
        DrawTilemapPartyMonCard(var1[10] + gTasks[taskId].data[0], var1[11], 1, 4);
}

void GetMonIconSpriteIdInitialize(u8 taskId, u16 species, u8 c)
{
    if (species)
    {
        u8 monIndex = c + 3;
        u8 spriteId = GetMonIconSpriteId(taskId, monIndex);

        gSprites[spriteId].data[0] = -8;
        gSprites[spriteId].data[2] = gTasks[taskId].data[0] * -8;
        gSprites[spriteId].callback = SpriteCB_MonIconSlide;
    }
}

void GetMonIconSpriteIdUpdate(u8 taskId, u8 monIndex)
{
    gSprites[GetMonIconSpriteId(taskId, monIndex)].x += 0xF0;
}

void PrintPartyMenuPromptText(u8 textId, u8 b)
{
    if (textId != 0xFF)
    {
        if (b == 0)
            Menu_DrawStdWindowFrame(0, 16, 23, 19);
        if (b == 1)
            Menu_DrawStdWindowFrame(0, 16, 19, 19);
        if (b == 2)
            Menu_DrawStdWindowFrame(0, 16, 22, 19);

        Menu_PrintText(PartyMenuPromptTexts[textId], 1, 17);
    }
}

void PartyMenuEraseMsgBoxAndFrame(void)
{
    Menu_EraseWindowRect(0, 16, 29, 19);
}

void HandleTextEraseWindowRectInitialize(u8 monIndex)
{
    u8 left = sPartyMenuPrimaryMessageWindowRects[IsDoubleBattle()][monIndex].left;
    u8 top = sPartyMenuPrimaryMessageWindowRects[IsDoubleBattle()][monIndex].top;
    u8 right = sPartyMenuPrimaryMessageWindowRects[IsDoubleBattle()][monIndex].right;
    u8 bottom = sPartyMenuPrimaryMessageWindowRects[IsDoubleBattle()][monIndex].bottom;

    Text_EraseWindowRect((struct Window *)&gWindowTemplate_Contest_MoveDescription, left, top, right, bottom);
}

void HandleTextEraseWindowRect(u8 monIndex)
{
    u8 left = sPartyMenuSecondaryMessageWindowRects[IsDoubleBattle()][monIndex].left;
    u8 top = sPartyMenuSecondaryMessageWindowRects[IsDoubleBattle()][monIndex].top;
    u8 right = sPartyMenuSecondaryMessageWindowRects[IsDoubleBattle()][monIndex].right;
    u8 bottom = sPartyMenuSecondaryMessageWindowRects[IsDoubleBattle()][monIndex].bottom;

    Text_EraseWindowRect((struct Window *)&gWindowTemplate_Contest_MoveDescription, left, top, right, bottom);
}

bool8 LoadPartyMenuGraphics(u8 a)
{
    u16 palette = 0x7FFF;
    bool8 retVal = FALSE;

    if (a < 2)
        LZDecompressVram(gPartyMenuMisc_Gfx, (void *)BG_VRAM);

    if (a == 2 || a == 0)
        LZDecompressVram(gPartyMenuMisc_Tilemap, (void *)(BG_VRAM + 0x3800));

    if (a == 3 || a == 0)
        LoadCompressedPalette(gPartyMenuMisc_Pal, 0, 0x160);

    if (a == 4 || a == 0)
    {
        LoadPalette(&palette, 0, 2);
    }

    if (a == 5 || a == 0)
        LZDecompressVram(gPartyMenuHpBar_Gfx, (void *)(BG_VRAM + 0x6000));

    if (a == 6 || a == 0)
        LZDecompressVram(gPartyMenuOrderText_Gfx, (void *)(BG_VRAM + 0x6180));

    if (a == 7 || a == 0)
        LZDecompressVram(gStatusGfx_Icons, (void *)(BG_VRAM + 0x6A40));

    if (a == 8 || a == 0)
    {
        LoadCompressedPalette(gStatusPal_Icons, 0xB0, 0x20);
        retVal = TRUE;
    }

    return retVal;
}

void SetMonIconAnimByHP(u8 spriteId, u16 currentHP, u16 maxHP)
{
    u8 hpBarLevel = GetHPBarLevel(currentHP, maxHP);
    u8 animNum = 0;

    if (currentHP != maxHP)
    {
        if (hpBarLevel == 3)
            animNum = 1;
        else if (hpBarLevel == 2)
            animNum = 2;
        else if (hpBarLevel == 1)
            animNum = 3;
        else
            animNum = 4;
    }

    SetPartyHPBarSprite(&gSprites[spriteId], animNum);
}

void SetMonIconAnim(u8 spriteId, struct Pokemon *pokemon)
{
    u16 currentHP = GetMonData(pokemon, MON_DATA_HP);
    u16 maxHP = GetMonData(pokemon, MON_DATA_MAX_HP);

    SetMonIconAnimByHP(spriteId, currentHP, maxHP);
}

void CreatePartyMenuMonIcon(u8 taskId, u8 monIndex, u8 menuType, struct Pokemon *pokemon)
{
    u8 x = sPartyMenuMonCoords[menuType][monIndex].x;
    u8 y = sPartyMenuMonCoords[menuType][monIndex].y;

    u16 species2 = GetMonData(pokemon, MON_DATA_SPECIES2);
    u32 personality = GetMonData(pokemon, MON_DATA_PERSONALITY);

    u8 spriteId = CreateMonIcon(species2, SpriteCB_PokemonIcon, x, y, 5, personality);
    SetMonIconSpriteId(taskId, monIndex, spriteId);
    SetMonIconAnim(spriteId, pokemon);
}

void TryCreatePartyMenuMonIcon(u8 taskId, u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES))
    {
        if (IsLinkDoubleBattle() == TRUE)
            CreatePartyMenuMonIcon(taskId, monIndex, PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE, pokemon);
        else
            CreatePartyMenuMonIcon(taskId, monIndex, IsDoubleBattle(), pokemon);
    }
}

void CreateAllPartyMenuMonIcons(u8 taskId)
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
        TryCreatePartyMenuMonIcon(taskId, i, &gPlayerParty[i]);
}

void CreateMonIcon_LinkMultiBattle(u8 taskId, u8 monIndex, u8 menuType, struct MultiBattlePokemonTx *pokemon)
{
    u8 x = sPartyMenuMonCoords[menuType][monIndex].x;
    u8 y = sPartyMenuMonCoords[menuType][monIndex].y;

    u8 spriteId = CreateMonIcon(pokemon->species, SpriteCB_PokemonIcon, x, y, 5, pokemon->personality);
    SetMonIconSpriteId(taskId, monIndex, spriteId);
    SetMonIconAnimByHP(spriteId, pokemon->hp, pokemon->maxhp);
}

void SpriteCB_MonIconBounce(struct Sprite *sprite)
{
    u8 var1 = UpdateMonIconFrame(sprite);

    if (var1)
    {
        if (var1 & 1)
            sprite->y2 = -3;
        else
            sprite->y2 = 1;
    }
}

void SpriteCB_MonIcon(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
}

void SetPartyMonIconAnimCallback(u8 taskId, u8 monIndex, u8 c)
{
    u8 spriteId;

    if (monIndex < PARTY_SIZE)
    {
        spriteId = GetMonIconSpriteId(taskId, monIndex);
        gSprites[spriteId].y2 = 0;
        gSprites[spriteId].data[0] = 0;

        if (!c)
            gSprites[spriteId].callback = SpriteCB_MonIcon;
        else
            gSprites[spriteId].callback = SpriteCB_MonIconBounce;
    }
}

void LoadHeldItemIconGraphics(void)
{
    LoadSpriteSheet(&HeldItemsSpriteSheet);
    LoadSpritePalette(&HeldItemsPalette);
}

void SpriteCB_HeldItemIcon(struct Sprite *sprite)
{
    u8 data7 = sprite->data[7];

    if (gSprites[data7].invisible)
    {
        sprite->invisible = TRUE;
    }
    else
    {
        sprite->invisible = FALSE;
        sprite->x = gSprites[data7].x + gSprites[data7].x2;
        sprite->y = gSprites[data7].y + gSprites[data7].y2;
    }
}

void CreateHeldItemIcon(u8 a, u8 b)
{
    u8 subPriority;
    u8 spriteId;

    subPriority = gSprites[a].subpriority;
    spriteId = CreateSprite(&gPartyMenuSpriteTemplate001, 0xFA, 0xAA, subPriority - 1);

    gSprites[spriteId].x2 = 4;
    gSprites[spriteId].y2 = 10;
    gSprites[spriteId].callback = SpriteCB_HeldItemIcon;
    gSprites[spriteId].data[7] = a;

    StartSpriteAnim(&gSprites[spriteId], b);
    gSprites[spriteId].callback(&gSprites[spriteId]);
}

void CreateHeldItemIcons(u8 *a, u8 *b, u8 c)
{
    u16 i;
    u16 heldItem;

    switch (c)
    {
    case 0:
        for (i = 0; i < a[0]; i++)
        {
            heldItem = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
            if (heldItem)
                CreateHeldItemIcon(b[i], ItemIsMail(heldItem));
        }
        break;
    case 1:
        for (i = 0; i < a[1]; i++)
        {
            heldItem = GetMonData(&gEnemyParty[i], MON_DATA_HELD_ITEM);
            if (heldItem)
                CreateHeldItemIcon(b[i + 6], ItemIsMail(heldItem));
        }
        break;
    }
}

void CreateHeldItemIconsForParty(u8 taskId)
{
    u8 i;
    u8 monIconSpriteId;
    u8 heldItemSpriteId;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            monIconSpriteId = GetMonIconSpriteId(taskId, i);
            heldItemSpriteId = CreateSprite(&gPartyMenuSpriteTemplate001, 0xFA, 0xAA, 4);

            gSprites[heldItemSpriteId].x2 = 4;
            gSprites[heldItemSpriteId].y2 = 10;
            gSprites[heldItemSpriteId].data[7] = monIconSpriteId;
            gSprites[monIconSpriteId].data[7] = heldItemSpriteId;

            SetHeldItemIconVisibility(taskId, i);
            gSprites[heldItemSpriteId].callback(&gSprites[heldItemSpriteId]);
        }
    }
}

void CreateHeldItemIconForMon(u8 taskId, u8 monIndex, u16 item)
{
    u8 monIconSpriteId;
    u8 heldItemSpriteId;
    struct Sprite * r1;
    struct Sprite * heldItemSprite;

    monIconSpriteId = GetMonIconSpriteId(taskId, monIndex);
    heldItemSpriteId = CreateSprite(&gPartyMenuSpriteTemplate001, 0xFA, 0xAA, 4);

    r1 = gSprites;
    heldItemSprite = r1 + heldItemSpriteId;
    heldItemSprite->x2 = 4;
    heldItemSprite->y2 = 10;
    heldItemSprite->data[7] = monIconSpriteId;
    gSprites[monIconSpriteId].data[7] = heldItemSpriteId;

    if (item == ITEM_NONE)
    {
        heldItemSprite->invisible = TRUE;
    }
    else if (ItemIsMail(item))
    {
        StartSpriteAnim(heldItemSprite, 1);
        heldItemSprite->invisible = FALSE;
    }
    else
    {
        StartSpriteAnim(heldItemSprite, 0);
        heldItemSprite->invisible = FALSE;
    }

    gSprites[heldItemSpriteId].callback(&gSprites[heldItemSpriteId]);
}

void SpriteCB_UpdateHeldItemIconPosition(struct Sprite *sprite)
{
    u8 spriteId = sprite->data[7];

    sprite->x = gSprites[spriteId].x + gSprites[spriteId].x2;
    sprite->y = gSprites[spriteId].y;
}

static void PrintPartyMenuNumber(u16 value, u8 unused, u8 alignMode, u8 x, u8 y) __attribute__((unused));
static void PrintPartyMenuNumber(u16 value, u8 unused, u8 alignMode, u8 x, u8 y)
{
    u8 digitIndex;
    u8 buffer[4];
    u16 *tilemap;

    if (alignMode == 0)
        ConvertIntToDecimalStringN(buffer, value, STR_CONV_MODE_LEFT_ALIGN, 3);
    else
        ConvertIntToDecimalStringN(buffer, value, STR_CONV_MODE_RIGHT_ALIGN, 3);

    tilemap = (u16 *)(BG_VRAM + 0xF000 + (x << 1) + ((y + 1) << 6));

    for (digitIndex = 0; buffer[digitIndex] != EOS; digitIndex++)
    {
        u8 tile;

        if (buffer[digitIndex] == CHAR_SPACE)
            tile = 0xD4;
        else
            tile = buffer[digitIndex] - 0x2B;

        tilemap[digitIndex] = 0xF001 + tile;
    }
}

// Soft casting of gTasks[taskId].data to u8* but big-endian.
u8 GetMonIconSpriteId(u8 taskId, u8 monIndex)
{
    switch (monIndex)
    {
    case 1:
        return gTasks[taskId].data[0];
        break;
    case 2:
        return gTasks[taskId].data[1] >> 8;
        break;
    case 3:
        return gTasks[taskId].data[1];
        break;
    case 4:
        return gTasks[taskId].data[2] >> 8;
        break;
    case 5:
        return gTasks[taskId].data[2];
        break;
    case 0:
    default:
        return gTasks[taskId].data[0] >> 8;
        break;
    }
}

void SetMonIconSpriteId(u8 taskId, u8 monIndex, u8 spriteId)
{
    switch (monIndex)
    {
    case 0:
        gTasks[taskId].data[0] = (u8)gTasks[taskId].data[0] | (spriteId << 8);
        break;
    case 1:
        gTasks[taskId].data[0] = (gTasks[taskId].data[0] & ~0xFF) | spriteId;
        break;
    case 2:
        gTasks[taskId].data[1] = (u8)gTasks[taskId].data[1] | (spriteId << 8);
        break;
    case 3:
        gTasks[taskId].data[1] = (gTasks[taskId].data[1] & ~0xFF) | spriteId;
        break;
    case 4:
        gTasks[taskId].data[2] = (u8)gTasks[taskId].data[2] | (spriteId << 8);
        break;
    case 5:
        gTasks[taskId].data[2] = (gTasks[taskId].data[2] & ~0xFF) | spriteId;
        break;
    }
}

u16 GetMonHeldItemIconSpriteId(u8 taskId, u8 monIndex)
{
    u8 spriteId = GetMonIconSpriteId(taskId, monIndex);
    u8 retVal = gSprites[spriteId].data[7];
    return retVal;
}

void SetHeldItemIconVisibility(u8 taskId, u8 monIndex)
{
    u8 spriteId;
    u8 animNum;
    struct Pokemon *pokemon;
    register struct Sprite *sprite asm("r4");
    register struct Sprite *sprite2 asm("r0");

    spriteId = GetMonHeldItemIconSpriteId(taskId, monIndex);
    pokemon = &gPlayerParty[monIndex];

    if (!GetMonData(pokemon, MON_DATA_HELD_ITEM))
    {
        gSprites[spriteId].invisible = TRUE;
    }
    else
    {
        if (MonHasMail(pokemon))
        {
            sprite = &gSprites[spriteId];
            sprite2 = sprite;
            animNum = 1;
        }
        else
        {
            sprite = &gSprites[spriteId];
            sprite2 = sprite;
            animNum = 0;
        }

        StartSpriteAnim(sprite2, animNum);
        sprite->invisible = FALSE;
    }
}

void PartyMenuDoPrintMonNickname(u8 monIndex, u8 b, const u8 *nameBuffer)
{
    u8 x = sPartyMonNamePositions[b][monIndex].x;
    u8 y = sPartyMonNamePositions[b][monIndex].y;

    Text_SetMessage(&gWindowTemplate_Contest_MoveDescription, nameBuffer, 1, x, y);
    Text_PutMessage(&gWindowTemplate_Contest_MoveDescription);
}

void PrintPartyMenuMonNickname(u8 monIndex, u8 b, struct Pokemon *pokemon)
{
    u8 nameBuffer[12];
    GetMonNickname(pokemon, nameBuffer);
    PartyMenuDoPrintMonNickname(monIndex, b, nameBuffer);
}

void TryPrintPartyMenuMonNickname(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PrintPartyMenuMonNickname(monIndex, PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE, pokemon);
        else
            PrintPartyMenuMonNickname(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PrintPartyMenuMonNicknames(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        TryPrintPartyMenuMonNickname(i, &gPlayerParty[i]);
}

u8 *GetMonNickname(struct Pokemon *pokemon, u8 *stringBuffer)
{
    GetMonData(pokemon, MON_DATA_NICKNAME, stringBuffer);
    return StringGetEnd10(stringBuffer);
}

void PartyMenuPutStatusTilemap(u8 monIndex, u8 menuLayout, u8 status)
{
    u8 i;
    u8 x = sPartyMonStatusTextCoordinates[menuLayout][monIndex].x - 1;
    u8 y = sPartyMonStatusTextCoordinates[menuLayout][monIndex].y + 1;
    u16 *vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    u8 var1 = status * 4;

    for (i = 0; i < 4; i++)
        vramPtr[i] = (0x152 + var1 + i) | -0x5000;
}

static void PartyMenuClearLevelStatusTilemap(u8 monIndex)
{
    u8 menuLayout;
    u8 x;
    u8 y;
    u16 *vramPtr;
    u8 i;

    if (IsLinkDoubleBattle() == TRUE)
        menuLayout = PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE;
    else
        menuLayout = IsDoubleBattle();

    x = sPartyMonStatusTextCoordinates[menuLayout][monIndex].x - 1;
    y = sPartyMonStatusTextCoordinates[menuLayout][monIndex].y + 1;

    vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    for (i = 0; i < 4; i++)
        vramPtr[i] = 0;
}

static void PartyMenuWriteTilemap(u8 a, u8 x, u8 y)
{
    u16 *vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    *vramPtr = a + 0x10C;
}

void PartyMenuDoPrintLevel(u8 monIndex, u8 menuLayout, u8 level)
{
    u8 x = sPartyMonStatusTextCoordinates[menuLayout][monIndex].x;
    u8 y = sPartyMonStatusTextCoordinates[menuLayout][monIndex].y;

    PartyMenuWriteTilemap(0x40, x - 1, y + 1);
    PrintPartyMenuNumber(level, 0x4A + monIndex * 8, 0, x, y);
}

void PartyMenuPrintLevel(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 level = GetMonData(pokemon, MON_DATA_LEVEL);
    PartyMenuDoPrintLevel(monIndex, menuLayout, level);
}

void PartyMenuPrintMonLevelOrStatus(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        u8 statusAndPkrs = GetMonStatusAndPokerus(pokemon);
        u8 menuLayout;

        if (IsLinkDoubleBattle() == TRUE)
            menuLayout = PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE;
        else
            menuLayout = IsDoubleBattle();

        if (statusAndPkrs && statusAndPkrs != STATUS_PRIMARY_POKERUS)
            PartyMenuPutStatusTilemap(monIndex, menuLayout, statusAndPkrs - 1);
        else
            PartyMenuPrintLevel(monIndex, menuLayout, pokemon);

        PartyMenuPrintGenderIcon(monIndex, menuLayout, pokemon);
    }
}

void PartyMenuPrintMonsLevelOrStatus(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuPrintMonLevelOrStatus(i, &gPlayerParty[i]);
}

void PartyMenuDoPrintGenderIcon(u16 species, u8 gender, u8 menuLayout, u8 monIndex, u8 *nickname)
{
    u8 x;
    u8 y;

    if ((species == SPECIES_NIDORAN_M || species == SPECIES_NIDORAN_F)
     && StringCompare(nickname, gSpeciesNames[species]) == 0)
    {
        return;
    }

    x = sPartyMonStatusTextCoordinates[menuLayout][monIndex].x + 3;
    y = sPartyMonStatusTextCoordinates[menuLayout][monIndex].y + 1;

    switch (gender)
    {
    case MON_MALE:
        PartyMenuWriteTilemap(0x42, x, y);
        break;
    case MON_FEMALE:
        PartyMenuWriteTilemap(0x44, x, y);
        break;
    }
}

void PartyMenuPrintGenderIcon(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 species2;
    u8 gender;

    GetMonNickname(pokemon, gStringVar1);
    species2 = GetMonData(pokemon, MON_DATA_SPECIES2);
    gender = GetMonGender(pokemon);
    PartyMenuDoPrintGenderIcon(species2, gender, menuLayout, monIndex, gStringVar1);
}

void PartyMenuDoPrintHP(u8 monIndex, u8 b, u16 currentHP)
{
    u8 x = sPartyMonHpPositions[b][monIndex].x;
    u8 y = sPartyMonHpPositions[b][monIndex].y;

    PrintPartyMenuNumber(currentHP, 0x7A + monIndex * 8, 1, x, y);
}

void PartyMenuPrintHP(u8 monIndex, u8 b, struct Pokemon *pokemon)
{
    u16 currentHP = GetMonData(pokemon, MON_DATA_HP);

    PartyMenuDoPrintHP(monIndex, b, currentHP);
}

void PartyMenuTryPrintHP(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PartyMenuPrintHP(monIndex, PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE, pokemon);
        else
            PartyMenuPrintHP(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PartyMenuTryPrintMonsHP(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuTryPrintHP(i, &gPlayerParty[i]);
}

void PartyMenuDoPrintMaxHP(u8 monIndex, u8 menuLayout, u16 maxHP)
{
    u8 x = sPartyMonMaxHpPositions[menuLayout][monIndex].x;
    u8 y = sPartyMonMaxHpPositions[menuLayout][monIndex].y;

    Text_SetMessage(&gWindowTemplate_Contest_MoveDescription, gOtherText_Slash, 1, x - 1, y);
    Text_PutMessage(&gWindowTemplate_Contest_MoveDescription);
    PrintPartyMenuNumber(maxHP, 0xAA + monIndex * 8, 1, x, y);
}

void PartyMenuPrintMaxHP(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 maxHP = GetMonData(pokemon, MON_DATA_MAX_HP);

    PartyMenuDoPrintMaxHP(monIndex, menuLayout, maxHP);
}

void PartyMenuTryPrintMaxHP(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PartyMenuPrintMaxHP(monIndex, PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE, pokemon);
        else
            PartyMenuPrintMaxHP(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PartyMenuPrintMonsMaxHP(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuTryPrintMaxHP(i, &gPlayerParty[i]);
}

void PartyMenuDoDrawHPBar(u8 monIndex, u8 menuLayout, u16 currentHP, u16 maxHP)
{
    u8 hpBarLevel;
    u16 *vramPtr;
    int var = -32768;
    struct BattleInterfaceStruct1 battleInterface;
    battleInterface.unk0 = maxHP;
    battleInterface.unk4 = currentHP;
    battleInterface.unk8 = 0;

    hpBarLevel = GetHPBarLevel(currentHP, maxHP);
    if (hpBarLevel > 2)
        battleInterface.unkC_0 = 4;
    if (hpBarLevel == 2)
        battleInterface.unkC_0 = 5;
    if (hpBarLevel < 2)
        battleInterface.unkC_0 = 6;

    battleInterface.unk10 = 0x100;

    vramPtr = sPartyMonNameVramAddresses[menuLayout][monIndex];
    HandleDoNothing(&battleInterface, &var, vramPtr, 0);

    vramPtr -= 2;

    vramPtr[0] = 0x3109;
    vramPtr[1] = 0x310A;
    vramPtr[8] = 0x310B;
}

void PartyMenuDrawHPBar(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 currentHP = GetMonData(pokemon, MON_DATA_HP);
    u16 maxHP = GetMonData(pokemon, MON_DATA_MAX_HP);

    PartyMenuDoDrawHPBar(monIndex, menuLayout, currentHP, maxHP);
}

void PartyMenuTryDrawHPBar(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PartyMenuDrawHPBar(monIndex, PARTY_MENU_LAYOUT_LINK_DOUBLE_BATTLE, pokemon);
        else
            PartyMenuDrawHPBar(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PartyMenuDrawHPBars(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuTryDrawHPBar(i, &gPlayerParty[i]);
}

void SwapPokemon(struct Pokemon *a, struct Pokemon *b)
{
    struct Pokemon temp = *a;
    *a = *b;
    *b = temp;
}

void SetPartyPopupMenuOffsets(u8 menuIndex, u8 *left, u8 *top, const struct PartyPopupMenu *menu)
{
    u8 bottomOffset = (2 * menu[menuIndex].numChoices) + 2;
    u8 rightOffset = menu[menuIndex].width + 1;

    *left = 30 - rightOffset;
    *top = 20 - bottomOffset;
}

void ShowPartyPopupMenu(u8 menuIndex, const struct PartyPopupMenu *menu, const struct MenuAction2 *menuActions, u8 cursorPos)
{
    u8 left;
    u8 top;

    SetPartyPopupMenuOffsets(menuIndex, &left, &top, menu);
    PokemonMenu_DrawActionWindow(left, top, menu[menuIndex].width, menu[menuIndex].numChoices, menuActions, menu[menuIndex].items);

    InitMenu(left + 1, top + 1, menu[menuIndex].numChoices, cursorPos);
}

void ClosePartyPopupMenu(u8 index, const struct PartyPopupMenu *menu)
{
    u8 left;
    u8 top;

    SetPartyPopupMenuOffsets(index, &left, &top, menu);

    Menu_EraseWindowRect(left, top, left + menu[index].width, menu[index].numChoices * 2 + top + 1);
}

TaskFunc PartyMenuGetPopupMenuFunc(u8 menuIndex, const struct PartyPopupMenu *menus, const struct MenuAction2 *menuActions, u8 itemIndex)
{
    u8 action = menus[menuIndex].items[itemIndex];
    return menuActions[action].func;
}

u8 DisplayPartyMenuMessage(const u8 *message, u8 noClearAfter)
{
    u8 taskId;

    gPartyMenuMessage_IsPrinting = 1;

    Menu_DrawStdWindowFrame(WINDOW_LEFT, 14, WINDOW_RIGHT, 19);
    MenuPrintMessage(message, WINDOW_LEFT + 1, 15);

    taskId = CreateTask(Task_PartyMenuPrintRun, 1);
    gTasks[taskId].data[0] = noClearAfter;

    return taskId;
}

static void Task_PartyMenuPrintRun(u8 taskId)
{
    if (Menu_UpdateWindowText())
    {
        gPartyMenuMessage_IsPrinting = 0;
        if (gTasks[taskId].data[0] == 0)
            Menu_EraseWindowRect(WINDOW_LEFT, 14, WINDOW_RIGHT, 19);
        DestroyTask(taskId);
    }
}

void SetPlayerParty(u8 taskId, u16 b, TaskFunc c)
{
    gPartyMenu.unk10 = c;
    gPartyMenu.unk4 = taskId;
    gPartyMenu.primarySelectedMonIndex = InitLastFieldPokeMenu(taskId);
    gPartyMenu.secondarySelectedIndex = b;
    gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
}

bool8 PartyMenuUpdateMonHeldItem(struct Pokemon *pkmn, u16 item)
{
    u8 itemData[2];

    if (ItemIsMail(item) == TRUE)
    {
        if (GiveMailToMon(pkmn, item) == 0xFF)
            return TRUE;
        gPartyMenuActionState = 2;
    }
    else
    {
        gPartyMenuActionState = 1;
    }

    itemData[0] = item;
    itemData[1] = item >> 8;
    SetMonData(pkmn, MON_DATA_HELD_ITEM, itemData);
    return FALSE;
}

void PartyMenuTryGiveMonHeldItem(u8 taskId, u16 newItem, TaskFunc c)
{
    u16 currentItem;

    gTasks[taskId].func = TaskDummy;
    SetPlayerParty(taskId, newItem, c);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    gPartyMenuActionState = 0;
    if (currentItem != 0)
    {
        if (ItemIsMail(currentItem) == TRUE)
        {
            DisplayPartyMenuMessage(gOtherText_MailMustBeRemoved, 1);
            CreateTask(party_menu_link_mon_held_item_object, 5);
        }
        else
        {
            GetMonNickname(gPartyMenu.pokemon, gStringVar1);
            CopyItemName(currentItem, gStringVar2);
            StringExpandPlaceholders(gStringVar4, gOtherText_AlreadyHolding);
            DisplayPartyMenuMessage(gStringVar4, 1);
            CreateTask(Task_ConfirmGiveHeldItem, 5);
        }
    }
    else
    {
        PartyMenuUpdateMonHeldItem(gPartyMenu.pokemon, newItem);
        RemoveBagItem(newItem, 1);
        if (ItemIsMail(newItem))
        {
            gTasks[taskId].func = c;
        }
        else
        {
            DisplayGiveHeldItemMessage(gPartyMenu.primarySelectedMonIndex, newItem, 1);
            CreateTask(party_menu_link_mon_held_item_object, 5);
        }
    }
}

void party_menu_link_mon_held_item_object(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        SetHeldItemIconVisibility(gPartyMenu.unk4, gPartyMenu.primarySelectedMonIndex);
        gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
        DestroyTask(taskId);
    }
}

void Task_ConfirmTakeHeldItem(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        u16 currentItem;

        Menu_EraseWindowRect(23, 8, 29, 13);
        currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        if (AddBagItem(currentItem, 1) == TRUE)
        {
            PartyMenuUpdateMonHeldItem(gPartyMenu.pokemon, gPartyMenu.secondarySelectedIndex);
            if (ItemIsMail(gPartyMenu.secondarySelectedIndex))
            {
                DisplayTakeHeldItemMessage(gPartyMenu.primarySelectedMonIndex, currentItem, 1);
            }
            else
            {
                CopyItemName(gPartyMenu.secondarySelectedIndex, gStringVar1);
                StringExpandPlaceholders(gStringVar4, gOtherText_TakenAndReplaced);
                DisplayPartyMenuMessage(gStringVar4, 1);
            }
        }
        else
        {
            DisplayPartyMenuMessage(gOtherText_BagFullCannotRemoveItem, 0);
            AddBagItem(gPartyMenu.secondarySelectedIndex, 1);
        }
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, 29, 13);
    }
    gTasks[taskId].func = party_menu_link_mon_held_item_object;
}

void Task_ConfirmGiveHeldItem(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        DisplayYesNoMenu(23, 8);
        gTasks[taskId].func = Task_ConfirmTakeHeldItem;
    }
}

void DisplayGiveHeldItemMessage(u8 a, u16 b, u8 c)
{
    GetMonNickname(&gPlayerParty[a], gStringVar1);
    CopyItemName(b, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gOtherText_WasGivenToHold);
    DisplayPartyMenuMessage(gStringVar4, c);
}

void PartyMenuTryGiveMonMail(u8 taskId, TaskFunc func)
{
    u32 var1;
    u16 currentItem;
    struct MailStruct *mail;

    gTasks[taskId].func = TaskDummy;
    SetPlayerParty(taskId, 0, func);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    gPartyMenuActionState = 0;
    var1 = eMailboxInfo.cursorPos + 6;
    mail = &gSaveBlock1.mail[var1 + eMailboxInfo.itemsAbove];

    if (currentItem != 0)
    {
        DisplayPartyMenuMessage(gOtherText_PokeHoldingItemCantMail, 1);
        CreateTask(party_menu_link_mon_held_item_object, 5);
    }
    else
    {
        GiveMailToMon2(gPartyMenu.pokemon, mail);
        ClearMailStruct(mail);
        DisplayPartyMenuMessage(gOtherText_MailTransferredMailbox, 1);
        CreateTask(party_menu_link_mon_held_item_object, 5);
    }
}

void Task_GiveMailToMon(u8 taskId, TaskFunc func)
{
    u16 currentItem;

    gTasks[taskId].func = TaskDummy;
    SetPlayerParty(taskId, 0, func);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    if (currentItem == 0)
    {
        StringExpandPlaceholders(gStringVar4, gOtherText_NotHoldingAnything);
        DisplayPartyMenuMessage(gStringVar4, 0);
        CreateTask(party_menu_link_mon_held_item_object, 5);
    }
    else
    {
        u8 itemData[2];

        itemData[0] = 0;
        itemData[1] = 0;
        if (AddBagItem(currentItem, 1) == TRUE)
        {
            if (ItemIsMail(currentItem) == TRUE)
                TakeMailFromMon(gPartyMenu.pokemon);
            DisplayTakeHeldItemMessage(gPartyMenu.primarySelectedMonIndex, currentItem, 0);
            SetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM, itemData);
        }
        else
        {
            DisplayPartyMenuMessage(gOtherText_BagFullCannotRemoveItem, 0);
        }
        CreateTask(party_menu_link_mon_held_item_object, 5);
    }
}

void DisplayTakeHeldItemMessage(u8 a, u16 b, u8 c)
{
    GetMonNickname(&gPlayerParty[a], gStringVar1);
    CopyItemName(b, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gOtherText_ReceivedTheThingFrom);
    DisplayPartyMenuMessage(gStringVar4, c);
}

void DoTakeMail(u8 taskId, TaskFunc func)
{
    gTasks[taskId].func = TaskDummy;
    SetPlayerParty(taskId, 0, func);
    gPartyMenu.secondarySelectedIndex = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    DisplayPartyMenuMessage(gOtherText_SendRemovedMailPrompt, 1);
    CreateTask(Task_ConfirmTakeHeldMail, 5);
}

void Task_LoseMailMessage(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        if (AddBagItem(gPartyMenu.secondarySelectedIndex, 1) == TRUE)
        {
            TakeMailFromMon(gPartyMenu.pokemon);
            DisplayPartyMenuMessage(gOtherText_MailTaken, 0);
        }
        else
        {
            DisplayPartyMenuMessage(gOtherText_BagFullCannotRemoveItem, 0);
        }
        Menu_EraseWindowRect(23, 8, 29, 13);
        gTasks[taskId].func = party_menu_link_mon_held_item_object;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, 29, 13);
        Menu_EraseWindowRect(0, 14, 29, 19);
        gTasks[taskId].func = party_menu_link_mon_held_item_object;
    }
}

void Task_ConfirmLoseMailMessage(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        DisplayYesNoMenu(23, 8);
        gTasks[taskId].func = Task_LoseMailMessage;
    }
}

void Task_TakeHeldMail(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, 29, 13);
        if (TakeMailFromMon2(gPartyMenu.pokemon) != 0xFF)
            DisplayPartyMenuMessage(gOtherText_MailWasSent, 0);
        else
            DisplayPartyMenuMessage(gOtherText_MailboxIsFull, 0);
        gTasks[taskId].func = party_menu_link_mon_held_item_object;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, 29, 13);
        DisplayPartyMenuMessage(gOtherText_MailRemovedMessageLost, 1);
        gTasks[taskId].func = Task_ConfirmLoseMailMessage;
    }
}

void Task_ConfirmTakeHeldMail(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        DisplayYesNoMenu(23, 8);
        gTasks[taskId].func = Task_TakeHeldMail;
    }
}

u16 ItemIdToBattleMoveId(u16 item)
{
    u16 machineNumber = item - ITEM_TM01_FOCUS_PUNCH;
    return TMHMMoves[machineNumber];
}

bool8 pokemon_has_move(struct Pokemon *pkmn, u16 move)
{
    u8 i;

    for (i = 0; i < 4; i++)
    {
        if (GetMonData(pkmn, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

void TeachMonTMMove(u8 taskId, u16 move, TaskFunc func)
{
    PlaySE(SE_SELECT);
    gTasks[taskId].func = TaskDummy;
    SetPlayerParty(taskId, move, func);
    CreateTask(Task_TeamMonTMMove, 5);
}


void Task_TeamMonTMMove(u8 taskId)
{
    GetMonNickname(gPartyMenu.pokemon, gStringVar1);
    gPartyMenu.unk8 = ItemIdToBattleMoveId(gPartyMenu.secondarySelectedIndex);
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
    ePartyMenu2.pmUnk282 = 0;
    if (pokemon_has_move(gPartyMenu.pokemon, gPartyMenu.unk8))
    {
        StringExpandPlaceholders(gStringVar4, gOtherText_AlreadyKnows);
        DisplayPartyMenuMessage(gStringVar4, 1);
        gTasks[taskId].func = party_menu_link_mon_held_item_object;
    }
    else
    {
        if (
         !CanMonLearnTMHM(gPartyMenu.pokemon, gPartyMenu.secondarySelectedIndex - 33))
        {
            StringExpandPlaceholders(gStringVar4, gOtherText_NotCompatible);
            DisplayPartyMenuMessage(gStringVar4, 1);
            gTasks[taskId].func = party_menu_link_mon_held_item_object;
        }
        else
        {
            if (GiveMoveToMon(gPartyMenu.pokemon, gPartyMenu.unk8) != 0xFFFF)
            {
                Task_TeamMonTMMove2(taskId);
            }
            else
            {
                StringExpandPlaceholders(gStringVar4, gOtherText_WantsToLearn);
                DisplayPartyMenuMessage(gStringVar4, 1);
                gTasks[taskId].func = DisplayNoMenu;
            }
        }
    }
}

void Task_TeamMonTMMove2(u8 taskId)
{
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
    StringExpandPlaceholders(gStringVar4, gOtherText_LearnedMove);
    DisplayPartyMenuMessage(gStringVar4, 1);
    AdjustFriendship(gPartyMenu.pokemon, FRIENDSHIP_EVENT_LEARN_TMHM);
    if (ePartyMenu2.pmUnk282 == 0 && gPartyMenu.secondarySelectedIndex < ITEM_HM01_CUT)
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
    gTasks[taskId].func = Task_TeamMonTMMove3;
}

void Task_TeamMonTMMove3(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        PlayFanfare(MUS_LEVEL_UP);
        gTasks[taskId].func = Task_TeamMonTMMove4;
    }
}

void Task_TeamMonTMMove4(u8 taskId)
{
    if (IsFanfareTaskInactive())
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            SetHeldItemIconVisibility(gPartyMenu.unk4, gPartyMenu.primarySelectedMonIndex);
            if (ePartyMenu2.pmUnk282 == 1)
            {
                TeachMonMoveInPartyMenu(taskId);
            }
            else
            {
                gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
                DestroyTask(taskId);
            }
        }
    }
}

void CB2_ReadHeldMail(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        SetHeldItemIconVisibility(gPartyMenu.unk4, gPartyMenu.primarySelectedMonIndex);
        if (ePartyMenu2.pmUnk282 == 1)
        {
            TeachMonMoveInPartyMenu(taskId);
        }
        else
        {
            gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
            DestroyTask(taskId);
        }
    }
}

void DisplayNoMenu(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        DisplayYesNoMenu(23, 8);
        gTasks[taskId].func = CursorCb_TakeMail;
    }
}

void CursorCb_TakeMail(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, 29, 13);
        DisplayPartyMenuMessage(gOtherText_WhichMoveToForget2, 1);
        gTasks[taskId].func = Task_ClosePartyMenu;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Task_ConfirmStopLearningMove(taskId);
    }
}

void CursorCb_Cancel2(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        ShowSelectMovePokemonSummaryScreen(gPlayerParty, gPartyMenu.primarySelectedMonIndex, gPlayerPartyCount - 1, MainCallbackPaletteFadeInitialize, gPartyMenu.unk8);
        DestroyTask(taskId);
    }
}

void Task_ClosePartyMenu(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gTasks[taskId].func = CursorCb_Cancel2;
    }
}

void TaughtMove(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 moveIndex;
        u16 r4;

        gTasks[taskId].func = TaskDummy;
        SetPlayerParty(taskId, gSpecialVar_ItemId, HandleStateTaskID);
        moveIndex = GetMoveIndex();
        r4 = GetMonData(gPartyMenu.pokemon, MON_DATA_MOVE1 + moveIndex);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[r4]);
        StringExpandPlaceholders(gStringVar4, gOtherText_ForgetMove123_2);
        DisplayPartyMenuMessage(gStringVar4, 1);
        CreateTask(TMMoveUpdateMoveSlot, 5);
    }
}

void TMMoveUpdateMoveSlot(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        RemoveMonPPBonus(gPartyMenu.pokemon, GetMoveIndex());
        SetMonMoveSlot(gPartyMenu.pokemon, gPartyMenu.unk8, GetMoveIndex());
        Task_TeamMonTMMove2(taskId);
    }
}

void Task_HandleTMMoveLearnResult(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gTasks[taskId].func = TaskDummy;
        SetPlayerParty(taskId, gSpecialVar_ItemId, HandleStateTaskID);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
        StringExpandPlaceholders(gStringVar4, gOtherText_StopTryingTo);
        DisplayPartyMenuMessage(gStringVar4, 1);
        CreateTask(Task_ShowStopLearningMovePrompt, 5);
    }
}

void Task_ConfirmStopLearningMove(u8 taskId)
{
    Menu_EraseWindowRect(23, 8, 29, 13);
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
    StringExpandPlaceholders(gStringVar4, gOtherText_StopTryingTo);
    DisplayPartyMenuMessage(gStringVar4, 1);
    gTasks[taskId].func = Task_ShowStopLearningMovePrompt;
}

void Task_ShowStopLearningMovePrompt(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        DisplayYesNoMenu(23, 8);
        gTasks[taskId].func = Task_ProcessStopLearningMoveChoice;
    }
}

void Task_ProcessStopLearningMoveChoice(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, 29, 13);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
        StringExpandPlaceholders(gStringVar4, gOtherText_DidNotLearnMove2);
        DisplayPartyMenuMessage(gStringVar4, 1);
        gTasks[taskId].func = CB2_ReadHeldMail;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, 29, 13);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.unk8]);
        StringExpandPlaceholders(gStringVar4, gOtherText_WantsToLearn);
        DisplayPartyMenuMessage(gStringVar4, 1);
        gTasks[taskId].func = DisplayNoMenu;
    }
}

bool8 IsHMMove(u16 move)
{
    u8 i;

    for (i = 0; i < NUM_HIDDEN_MACHINES; i++)
    {
        if (TMHMMoves[NUM_TECHNICAL_MACHINES + i] == move)
            return TRUE;
    }

    return FALSE;
}

s16 UpdateHPBar(u8 taskId, struct BattleInterfaceStruct1 *b, s8 c)
{
    s16 *taskData;
    u8 hpBarLevel;
    void *vramPtr;

    taskData = gTasks[taskId].data;

    b->unk0 = taskData[10];
    b->unk4 = taskData[11];
    b->unk8 = taskData[12] * c;
    b->unk10 = 0x100;
    hpBarLevel = GetHPBarLevel(ePartyMenu2.pmUnk282, b->unk0);
    if (hpBarLevel > 2)
        b->unkC_0 = 4;
    if (hpBarLevel == 2)
        b->unkC_0 = 5;
    if (hpBarLevel < 2)
        b->unkC_0 = 6;
    vramPtr = sPartyMonNameVramAddresses[IsDoubleBattle()][gPartyMenu.primarySelectedMonIndex];
    return HandleDoNothing(b, (int *)&gPartyMenu.unkC, vramPtr, 0);
}

void UpdatePartyMonHPBar(u8 taskId)
{
    struct BattleInterfaceStruct1 sp0;
    u16 sp14;
    u8 x;
    u8 y;

    ePartyMenu2.pmUnk282 = UpdateHPBar(taskId, &sp0, -1);
    if (ePartyMenu2.pmUnk282 == -1)
    {
        gPartyMenu.unkC = 0;
        if (-sp0.unk8 + sp0.unk4 > sp0.unk0)
            sp14 = sp0.unk0 - sp0.unk4;
        else
            sp14 = -sp0.unk8;
        gBattleMoveDamage = -sp14;
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        ConvertIntToDecimalStringN(gStringVar2, sp14, 0, 3);
        if (gTasks[taskId].data[14] == 0)
            StringExpandPlaceholders(gStringVar4, gOtherText_HPRestoredBy);
        else
            StringExpandPlaceholders(gStringVar4, gOtherText_RegainedHealth);
        SetMonIconAnim(GetMonIconSpriteId(gPartyMenu.unk4, gPartyMenu.primarySelectedMonIndex), gPartyMenu.pokemon);
        task_pc_turn_off(&sPartyMonBackgroundStandard[IsDoubleBattle() * 12 + gPartyMenu.primarySelectedMonIndex * 2], 7);
        ePartyMenu2.unk261 = 2;
        DisplayPartyMenuMessage(gStringVar4, 1);
        sp14 += sp0.unk4;
        SetMonData(gPartyMenu.pokemon, MON_DATA_HP, &sp14);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        HandleBattleLowHpMusicChange();
        gTasks[taskId].func = Task_SetSacredAshCB;
    }
    else
    {
        x = sPartyMonHpPositions[IsDoubleBattle()][gPartyMenu.primarySelectedMonIndex].x;
        y = sPartyMonHpPositions[IsDoubleBattle()][gPartyMenu.primarySelectedMonIndex].y;
        PrintPartyMenuNumber(ePartyMenu2.pmUnk282, 0x7A + gPartyMenu.primarySelectedMonIndex * 8, 1, x, y);
    }
}

void CB2_ShowPartyMenuForItemUse(u8 taskId)
{
    struct BattleInterfaceStruct1 sp0;
    u8 x;
    u8 y;

    ePartyMenu2.pmUnk282 = UpdateHPBar(taskId, &sp0, 1);
    if (ePartyMenu2.pmUnk282 == -1)
    {
        PlaySE(SE_USE_ITEM);
        gPartyMenu.unkC = 0;
        gTasks[taskId].data[11] -= gTasks[taskId].data[12];
        SetMonData(gPartyMenu.pokemon, MON_DATA_HP, &gTasks[taskId].data[11]);
        SetMonIconAnim(GetMonIconSpriteId(gPartyMenu.unk4, ePartyMenu.slotId), gPartyMenu.pokemon);
        gPartyMenu.primarySelectedMonIndex = gSprites[ePartyMenu.slotId2].data[0];
        gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
        gTasks[taskId].data[10] = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
        gTasks[taskId].data[11] = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
        gPartyMenu.unkC = -32768;
        gPartyMenu.unk14 = gPartyMenu.unk10;
        gTasks[taskId].func = UpdatePartyMonHPBar;
        ePartyMenu2.pmUnk282 = gTasks[taskId].data[11];
    }
    else
    {
        x = sPartyMonHpPositions[IsDoubleBattle()][gPartyMenu.primarySelectedMonIndex].x;
        y = sPartyMonHpPositions[IsDoubleBattle()][gPartyMenu.primarySelectedMonIndex].y;
        PrintPartyMenuNumber(ePartyMenu2.pmUnk282, 0x7A + gPartyMenu.primarySelectedMonIndex * 8, 1, x, y);
    }
}

void PartyMenuTryEvolution(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
        DestroyTask(taskId);
    }
}

void Task_SetSacredAshCB(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == 0)
    {
        gTasks[gPartyMenu.unk4].func = gPartyMenu.unk14;
        DestroyTask(taskId);
    }
}

bool8 IsHPRecoveryItem(u16 item)
{
    const u8 *itemEffect;

    if (item == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[item - ITEM_POTION];

    if (itemEffect[4] & 4)
        return TRUE;
    else
        return FALSE;
}

void PartyMenuUpdateLevelOrStatus(struct Pokemon *pkmn, u8 monIndex)
{
    PartyMenuClearLevelStatusTilemap(monIndex);
    PartyMenuPrintMonLevelOrStatus(monIndex, pkmn);
}

void GetMedicineItemEffectMessage(u16 item)
{
    switch (GetItemEffectType(item))
    {
    case 3:
        StringExpandPlaceholders(gStringVar4, gOtherText_CuredPoisoning);
        break;
    case 4:
        StringExpandPlaceholders(gStringVar4, gOtherText_WokeUp);
        break;
    case 5:
        StringExpandPlaceholders(gStringVar4, gOtherText_BurnHealed);
        break;
    case 6:
        StringExpandPlaceholders(gStringVar4, gOtherText_ThawedOut);
        break;
    case 7:
        StringExpandPlaceholders(gStringVar4, gOtherText_CuredParalysis);
        break;
    case 8:
        StringExpandPlaceholders(gStringVar4, gOtherText_SnapConfusion);
        break;
    case 9:
        StringExpandPlaceholders(gStringVar4, gOtherText_GotOverLove);
        break;
    case 11:
        StringExpandPlaceholders(gStringVar4, gOtherText_BecameHealthy);
        break;
    case 13:
        StringCopy(gStringVar2, gOtherText_Hp2);
        StringExpandPlaceholders(gStringVar4, gOtherText_WasRaised);
        break;
    case 12:
        StringCopy(gStringVar2, gOtherText_Attack);
        StringExpandPlaceholders(gStringVar4, gOtherText_WasRaised);
        break;
    case 17:
        StringCopy(gStringVar2, gOtherText_Defense);
        StringExpandPlaceholders(gStringVar4, gOtherText_WasRaised);
        break;
    case 16:
        StringCopy(gStringVar2, gOtherText_Speed);
        StringExpandPlaceholders(gStringVar4, gOtherText_WasRaised);
        break;
    case 14:
        StringCopy(gStringVar2, gOtherText_SpAtk2);
        StringExpandPlaceholders(gStringVar4, gOtherText_WasRaised);
        break;
    case 15:
        StringCopy(gStringVar2, gOtherText_SpDef2);
        StringExpandPlaceholders(gStringVar4, gOtherText_WasRaised);
        break;
    case 19:
    case 20:
        StringExpandPlaceholders(gStringVar4, gOtherText_PPIncreased);
        break;
    case 21:
        StringExpandPlaceholders(gStringVar4, gOtherText_PPRestored);
        break;
    default:
        StringExpandPlaceholders(gStringVar4, gOtherText_WontHaveAnyEffect);
        break;
    }
}

bool8 IsMedicineIneffective(struct Pokemon *pkmn, u16 item)
{
    if (GetItemEffectType(item) == 13
     && GetMonData(pkmn, MON_DATA_SPECIES) == SPECIES_SHEDINJA)
        return TRUE;
    else
        return FALSE;
}

bool8 ExecuteTableBasedItemEffect__(u8 monIndex, u16 item, u8 moveIndex)
{
    if (gMain.inBattle)
        return ExecuteTableBasedItemEffect_(&gPlayerParty[monIndex], item, InitBattlePartyCurrentOrder(monIndex), moveIndex);
    else
        return ExecuteTableBasedItemEffect_(&gPlayerParty[monIndex], item, monIndex, moveIndex);
}

void UseMedicine(u8 taskId, u16 item, TaskFunc func)
{
    u8 r7;
    bool8 r9 = FALSE;
    bool8 r0;

    gTasks[taskId].func = TaskDummy;
    r7 = CreateTask(TaskDummy, 5);
    SetPlayerParty(taskId, item, func);
    if (!IsMedicineIneffective(gPartyMenu.pokemon, item))
    {
        r9 = IsHPRecoveryItem(item);
        if (r9 == TRUE)
        {
            gTasks[r7].data[10] = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
            gTasks[r7].data[11] = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
            if (gTasks[r7].data[10] == gTasks[r7].data[11])
            {
                r9 = FALSE;
                gTasks[r7].data[10] = 0;
                gTasks[r7].data[11] = 0;
            }
        }
        r0 = ExecuteTableBasedItemEffect__(gPartyMenu.primarySelectedMonIndex, item, 0);
    }
    else
    {
        r0 = TRUE;
    }

    if (r0)
    {
        gPartyMenuActionState = 0;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gOtherText_WontHaveAnyEffect, 1);
        gTasks[r7].func = PartyMenuTryEvolution;
    }
    else
    {
        u8 statusAndPkrs;

        gPartyMenuActionState = 1;
        if (!IsBlueYellowRedFlute(item))
            PlaySE(SE_USE_ITEM);
        else
            PlaySE(SE_GLASS_FLUTE);
        statusAndPkrs = GetMonStatusAndPokerus(gPartyMenu.pokemon);
        if (statusAndPkrs == STATUS_PRIMARY_POKERUS || statusAndPkrs == STATUS_PRIMARY_NONE)
            PartyMenuUpdateLevelOrStatus(gPartyMenu.pokemon, gPartyMenu.primarySelectedMonIndex);
        if (r9 == TRUE)
        {
            gTasks[r7].data[12] = GetMonData(gPartyMenu.pokemon, MON_DATA_HP) - gTasks[r7].data[11];
            gPartyMenu.unkC = -32768;
            if (gTasks[r7].data[11] == 0)
                gTasks[r7].data[14] = 1;
            else
                gTasks[r7].data[14] = 0;
            gPartyMenu.unk14 = gPartyMenu.unk10;
            gTasks[r7].func = UpdatePartyMonHPBar;
            ePartyMenu2.pmUnk282 = gTasks[r7].data[11];
        }
        else
        {
            GetMonNickname(gPartyMenu.pokemon, gStringVar1);
            if (!IsBlueYellowRedFlute(item))
                RemoveBagItem(item, 1);
            GetMedicineItemEffectMessage(item);
            DisplayPartyMenuMessage(gStringVar4, 1);
            TryPrintPartyMenuMonNickname(gPartyMenu.primarySelectedMonIndex, gPartyMenu.pokemon);
            gTasks[r7].func = PartyMenuTryEvolution;
        }
    }
}

bool8 IsBlueYellowRedFlute(u16 item)
{
    if (item == ITEM_BLUE_FLUTE
     || item == ITEM_RED_FLUTE
     || item == ITEM_YELLOW_FLUTE)
        return TRUE;
    else
        return FALSE;
}

void DoSacredAshItemEffect(u8 taskId, u16 item, TaskFunc func)
{
    gPartyMenu.unk10 = func;
    gPartyMenu.unk4 = taskId;
    gPartyMenu.secondarySelectedIndex = item;
    gPartyMenu.primarySelectedMonIndex = 0;
    gPartyMenu.unk14 = ItemEffectToMonEv;
    ePartyMenu2.pmUnk27E = 0;
    ePartyMenu2.pmUnk280 = 0;
    ItemUseCB_ReduceEV(taskId);
}

void ItemUseCB_ReduceEV(u8 taskId)
{
    u8 taskId2;

    gTasks[taskId].func = TaskDummy;
    if (GetMonData(&gPlayerParty[gPartyMenu.primarySelectedMonIndex], MON_DATA_SPECIES) == SPECIES_NONE)
    {
        gTasks[taskId].func = ItemEffectToMonEv;
    }
    else
    {
        s16 *taskData;

        taskId2 = CreateTask(TaskDummy, 5);
        taskData = gTasks[taskId2].data;
        gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
        taskData[10] = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
        taskData[11] = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
        if (ExecuteTableBasedItemEffect__(gPartyMenu.primarySelectedMonIndex, gPartyMenu.secondarySelectedIndex, 0))
        {
            DestroyTask(taskId2);
            gTasks[taskId].func = ItemEffectToMonEv;
        }
        else
        {
            gPartyMenuActionState = 1;
            Menu_EraseWindowRect(WINDOW_LEFT, 14, WINDOW_RIGHT, 19);
            PlaySE(SE_USE_ITEM);
            PartyMenuUpdateLevelOrStatus(gPartyMenu.pokemon, gPartyMenu.primarySelectedMonIndex);
            task_pc_turn_off(&sPartyMonBackgroundStandard[IsDoubleBattle() * 12 + gPartyMenu.primarySelectedMonIndex * 2], 9);
            ePartyMenu2.unk261 = 2;
            taskData[12] = GetMonData(gPartyMenu.pokemon, MON_DATA_HP) - taskData[11];
            taskData[14] = 1;
            ePartyMenu2.pmUnk27E = 1;
            ePartyMenu2.pmUnk280 = 1;
            ePartyMenu2.pmUnk282 = taskData[11];
            gPartyMenu.unkC = -32768;
            gTasks[taskId2].func = UpdatePartyMonHPBar;
        }
    }
}

void ItemEffectToMonEv(u8 taskId)
{
    if (ePartyMenu2.pmUnk27E == 1)
    {
        AddBagItem(gPartyMenu.secondarySelectedIndex, 1);
        if (GetMonData(&gPlayerParty[gPartyMenu.primarySelectedMonIndex], MON_DATA_SPECIES) != 0)
        {
            task_pc_turn_off(&sPartyMonBackgroundStandard[IsDoubleBattle() * 12 + gPartyMenu.primarySelectedMonIndex * 2], 3);
            ePartyMenu2.unk261 = 2;
        }
        ePartyMenu2.pmUnk27E = 0;
    }
    gPartyMenu.primarySelectedMonIndex++;
    if (gPartyMenu.primarySelectedMonIndex == 6)
    {
        gPartyMenuActionState = 0;
        if (ePartyMenu2.pmUnk280 == 0)
        {
            gTasks[taskId].func = TaskDummy;
            DisplayPartyMenuMessage(gOtherText_WontHaveAnyEffect, 1);
            CreateTask(PartyMenuTryEvolution, 8);
        }
        else
        {
            RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
            gTasks[taskId].func = gPartyMenu.unk10;
        }
        gLastFieldPokeMenuOpened = 0;
    }
    else
    {
        ItemUseCB_ReduceEV(taskId);
    }
}

void CreateItemUseMoveMenu(u8 partyMonIndex)
{
    u8 r6;
    u8 i;

    r6 = 0;
    Menu_DrawStdWindowFrame(20, 10, 29, 19);
    for (i = 0; i < 4; i++)
    {
        u16 move = GetMonData(&gPlayerParty[partyMonIndex], MON_DATA_MOVE1 + i);

        Menu_PrintText(gMoveNames[move], 22, i * 2 + 11);
        if (move != 0)
            r6++;
    }
    InitMenu(21, 11, r6, 0);
}

void Task_HandleItemUseMoveMenuInput(u8 taskId)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(-1);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(1);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        sItemUseMoveMenuCallbacks[0](taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sItemUseMoveMenuCallbacks[1](taskId);
    }
}

void DoPPRecoveryItemEffect(u8 taskId, u16 item, TaskFunc c)
{
    const u8 *itemEffect;
    u8 taskId2;

    if (item == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[item - ITEM_POTION];
    gTasks[taskId].func = TaskDummy;
    taskId2 = CreateTask(TaskDummy, 5);
    SetPlayerParty(taskId, item, c);
    if (!(itemEffect[4] & 0x10))
    {
        gTasks[taskId2].data[11] = 0;
        DoRecoverPP(taskId2);
    }
    else
    {
        PlaySE(SE_SELECT);
        PrintPartyMenuPromptText(10, 1);
        CreateItemUseMoveMenu(gPartyMenu.primarySelectedMonIndex);
        gTasks[taskId2].func = Task_HandleItemUseMoveMenuInput;
        gMain.newKeys = 0;
    }
}

void ItemUseMoveMenu_HandleMoveSelection(u8 taskId)
{
    Menu_EraseWindowRect(19, 10, 29, 19);
    PartyMenuEraseMsgBoxAndFrame();
    gTasks[taskId].data[11] = Menu_GetCursorPos();
    DoRecoverPP(taskId);
}

void ItemUseMoveMenu_HandleCancel(u8 taskId)
{
    Menu_EraseWindowRect(19, 10, 29, 19);
    if (gMain.inBattle)
        gTasks[gPartyMenu.unk4].func = HandleBattlePartyMenu;
    else
        gTasks[gPartyMenu.unk4].func = HandlePartyMenuEraseMsg;
    PrintPartyMenuPromptText(3, 0);
    DestroyTask(taskId);
}

void DoRecoverPP(u8 taskId)
{
    u16 moveId;

    if (ExecuteTableBasedItemEffect__(gPartyMenu.primarySelectedMonIndex, gPartyMenu.secondarySelectedIndex, gTasks[taskId].data[11]))
    {
        gPartyMenuActionState = 0;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gOtherText_WontHaveAnyEffect, 1);
    }
    else
    {
        gPartyMenuActionState = 1;
        PlaySE(SE_USE_ITEM);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        moveId = GetMonData(gPartyMenu.pokemon, MON_DATA_MOVE1 + gTasks[taskId].data[11]);
        StringCopy(gStringVar1, gMoveNames[moveId]);
        GetMedicineItemEffectMessage(gPartyMenu.secondarySelectedIndex);
        DisplayPartyMenuMessage(gStringVar4, 1);
    }
    gTasks[taskId].func = PartyMenuTryEvolution;
}

void DoPPUpItemEffect(u8 taskId, u16 b, TaskFunc c)
{
    gTasks[taskId].func = TaskDummy;
    SetPlayerParty(taskId, b, c);
    PlaySE(SE_SELECT);
    PrintPartyMenuPromptText(11, 1);
    CreateItemUseMoveMenu(gPartyMenu.primarySelectedMonIndex);
    CreateTask(Task_HandleItemUseMoveMenuInput, 5);
    gMain.newKeys = 0;
}

static const u8 *const StatNames[] =
{
    gOtherText_HP,
    gOtherText_Attack,
    gOtherText_Defense,
    gOtherText_SpAtk,
    gOtherText_SpDef,
    gOtherText_Speed,
};

const u8 StatDataTypes[] =
{
    MON_DATA_MAX_HP,
    MON_DATA_ATK,
    MON_DATA_DEF,
    MON_DATA_SPATK,
    MON_DATA_SPDEF,
    MON_DATA_SPEED,
};


void DoRareCandyItemEffect(u8 taskId, u16 item, TaskFunc c)
{
    u8 i;
    bool8 noEffect;

    gTasks[taskId].func = TaskDummy;
    SetPlayerParty(taskId, item, c);

    if (GetMonData(gPartyMenu.pokemon, MON_DATA_LEVEL) != 100)
    {
        for (i = 0; i < NUM_STATS; i++)
            ePartyMenu2.pmStatGrowths[i] = GetMonData(gPartyMenu.pokemon, StatDataTypes[i]);
        noEffect = ExecuteTableBasedItemEffect__(gPartyMenu.primarySelectedMonIndex, item, 0);
    }
    else
        noEffect = TRUE;

    if (noEffect)
    {
        gPartyMenuActionState = 0;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gOtherText_WontHaveAnyEffect, 1);
        CreateTask(PartyMenuTryEvolution, 5);
    }
    else
    {
        u8 level;

        gPartyMenuActionState = 1;
        PlayFanfareByFanfareNum(0);
        RedrawPokemonInfoInMenu(gPartyMenu.primarySelectedMonIndex, gPartyMenu.pokemon);
        RemoveBagItem(item, 1);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        level = GetMonData(gPartyMenu.pokemon, MON_DATA_LEVEL);
        ConvertIntToDecimalStringN(gStringVar2, level, 0, 3);
        StringExpandPlaceholders(gStringVar4, gOtherText_ElevatedTo);
        DisplayPartyMenuMessage(gStringVar4, 1);
        CreateTask(Task_RareCandy1, 5);
    }
}

void Task_RareCandy1(u8 taskId)
{
    if (WaitFanfare(0) && gPartyMenuMessage_IsPrinting == 0)
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            PrintStatGrowthsInLevelUpWindow(taskId);
            gTasks[taskId].func = Task_RareCandy2;
        }
    }
}

void Task_RareCandy2(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        PrintNewStatsInLevelUpWindow(taskId);
        gTasks[taskId].func = Task_RareCandy3;
    }
}

void PrintStatGrowthsInLevelUpWindow(u8 taskId)
{
    u8 i;

    Menu_DrawStdWindowFrame(11, 0, 29, 7);

    for (i = 0; i < NUM_STATS; i++)
    {
        u8 x;
        u8 y;
        u32 stat;

        stat = GetMonData(gPartyMenu.pokemon, StatDataTypes[i]);

        ePartyMenu2.pmStatGrowths[i + NUM_STATS] = stat;
        ePartyMenu2.pmStatGrowths[i] = stat - ePartyMenu2.pmStatGrowths[i];

        x = (i / 3) * 9 + 11;
        y = ((i % 3) << 1) + 1;

        Menu_PrintText(StatNames[i], x + 1, y);
        Menu_PrintText(gOtherText_TallPlusAndRightArrow, x + 6, y);
        ConvertIntToDecimalStringN(gStringVar1, ePartyMenu2.pmStatGrowths[i], 1, 2);
        Menu_PrintText(gStringVar1, x + 7, y);
    }
}

void PrintNewStatsInLevelUpWindow(u8 taskId)
{
    u8 i;

    for (i = 0; i < NUM_STATS; i++)
    {
        u8 x;
        u8 y;
        u32 stat;
        u32 newStatIndex;

        stat = GetMonData(gPartyMenu.pokemon, StatDataTypes[i]);
        newStatIndex = i + 6;
        ePartyMenu2.pmStatGrowths[newStatIndex] = stat;

        x = ((i / 3) * 9) + 11;
        y = ((i % 3) << 1) + 1;

        ConvertIntToDecimalStringN(gStringVar1, ePartyMenu2.pmStatGrowths[newStatIndex], 1, 3);
        Menu_BlankWindowRect(x + 6, y, x + 8, y + 1);
        Menu_PrintText(gStringVar1, x + 6, y);
    }
}

void RedrawPokemonInfoInMenu(u8 monIndex, struct Pokemon *pokemon)
{
    u8 statusAndPkrs = GetMonStatusAndPokerus(pokemon);
    u8 icon;
    u8 x;
    u8 y;

    if (statusAndPkrs == STATUS_PRIMARY_NONE || statusAndPkrs == STATUS_PRIMARY_POKERUS)
        PartyMenuUpdateLevelOrStatus(pokemon, monIndex);

    x = sPartyMonHpPositions[IsDoubleBattle()][monIndex].x;
    y = sPartyMonHpPositions[IsDoubleBattle()][monIndex].y;
    PrintPartyMenuNumber(GetMonData(pokemon, MON_DATA_HP), 0x7A + monIndex * 8, 1, x, y);

    x = sPartyMonMaxHpPositions[IsDoubleBattle()][monIndex].x;
    y = sPartyMonMaxHpPositions[IsDoubleBattle()][monIndex].y;
    PrintPartyMenuNumber(GetMonData(pokemon, MON_DATA_MAX_HP), 0xAA + monIndex * 8, 1, x, y);

    PartyMenuTryDrawHPBar(monIndex, pokemon);

    icon = GetMonIconSpriteId(gPartyMenu.unk4, monIndex);
    SetMonIconAnim(icon, pokemon);

    task_pc_turn_off(&sPartyMonBackgroundStandard[IsDoubleBattle() * 12 + monIndex * 2], 7);
    ePartyMenu2.unk261 = 2;
}

void Task_RareCandy3(u8 taskId)
{
    if (WaitFanfare(0))
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            u16 learnedMove;
            u16 evolutionSpecies;

            Menu_EraseWindowRect(11, 0, 29, 7);

            learnedMove = MonTryLearningNewMove(gPartyMenu.pokemon, TRUE);
            ePartyMenu2.pmUnk282 = 1;

            switch (learnedMove)
            {
            case 0:
                // No move is learned.
                evolutionSpecies = GetEvolutionTargetSpecies(gPartyMenu.pokemon, 0, 0);
                if (evolutionSpecies != 0)
                {
                    gCB2_AfterEvolution = CB2_OpenBagMenu;
                    BeginEvolutionScene(gPartyMenu.pokemon, evolutionSpecies, TRUE, gPartyMenu.primarySelectedMonIndex);
                    DestroyTask(taskId);
                }
                else
                {
                    DestroyTaskUpdate(taskId);
                }
                break;
            case 0xFFFF:
                // Mon already knows 4 moves.
                GetMonNickname(gPartyMenu.pokemon, gStringVar1);
                StringCopy(gStringVar2, gMoveNames[gMoveToLearn]);

                StringExpandPlaceholders(gStringVar4, gOtherText_WantsToLearn);
                DisplayPartyMenuMessage(gStringVar4, 1);

                gPartyMenu.unk8 = gMoveToLearn;
                gTasks[taskId].func = DisplayNoMenu;
                break;
            case 0xFFFE:
                // Move was already known by the mon.
                gTasks[taskId].func = TeachMonMoveInPartyMenu;
                break;
            default:
                // Mon automatically learned a move because it knew less than four moves.
                GetMonNickname(gPartyMenu.pokemon, gStringVar1);
                StringCopy(gStringVar2, gMoveNames[learnedMove]);

                StringExpandPlaceholders(gStringVar4, gOtherText_LearnedMove);
                DisplayPartyMenuMessage(gStringVar4, 1);

                gTasks[taskId].func = Task_TeamMonTMMove3;
                break;
            }
        }
    }
}

void TeachMonMoveInPartyMenu(u8 taskId)
{
    u16 learnedMove;
    u16 evolutionSpecies;

    learnedMove = MonTryLearningNewMove(gPartyMenu.pokemon, FALSE);
    switch (learnedMove)
    {
    case 0:
        // No move is learned.
        evolutionSpecies = GetEvolutionTargetSpecies(gPartyMenu.pokemon, 0, 0);
        if (evolutionSpecies != 0)
        {
            gCB2_AfterEvolution = CB2_OpenBagMenu;
            BeginEvolutionScene(gPartyMenu.pokemon, evolutionSpecies, TRUE, gPartyMenu.primarySelectedMonIndex);
            DestroyTask(taskId);
        }
        else
        {
            DestroyTaskUpdate(taskId);
        }
        break;
    case 0xFFFF:
        // Mon already knows 4 moves.
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gMoveToLearn]);

        StringExpandPlaceholders(gStringVar4, gOtherText_WantsToLearn);
        DisplayPartyMenuMessage(gStringVar4, 1);

        gPartyMenu.unk8 = gMoveToLearn;
        gTasks[taskId].func = DisplayNoMenu;
        break;
    case 0xFFFE:
        // Move was already known by the mon. Go on the the next move to be learned.
        TeachMonMoveInPartyMenu(taskId);
        break;
    default:
        // Mon automatically learned a move because it knew less than four moves.
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[learnedMove]);

        StringExpandPlaceholders(gStringVar4, gOtherText_LearnedMove);
        DisplayPartyMenuMessage(gStringVar4, 1);

        gTasks[taskId].func = Task_TeamMonTMMove3;
        break;
    }
}

static void DestroyTaskUpdate(u8 taskId)
{
    gTasks[gPartyMenu.unk4].func = gPartyMenu.unk10;
    DestroyTask(taskId);
}

void DoEvolutionStoneItemEffect(u8 taskId, u16 evolutionStoneItem, TaskFunc c)
{
    PlaySE(SE_SELECT);

    gTasks[taskId].func = TaskDummy;
    SetPlayerParty(taskId, evolutionStoneItem, c);

    gCB2_AfterEvolution = CB2_OpenBagMenu;

    if (ExecuteTableBasedItemEffect__(gPartyMenu.primarySelectedMonIndex, evolutionStoneItem, 0))
    {
        gPartyMenuActionState = 0;
        DisplayPartyMenuMessage(gOtherText_WontHaveAnyEffect, 1);

        CreateTask(PartyMenuTryEvolution, 5);
    }
    else
    {
        RemoveBagItem(evolutionStoneItem, 1);
    }
}

u8 GetItemEffectType(u16 item)
{
    const u8 *itemEffect;
    u32 statusCure;

#ifdef UBFIX
    // Enforces that the item ID is within the bounds of gItemEffectTable.
    // In the reference ROM, the otherwise situation will never arise.
    // Nevertheless, GameFreak added this sanity check in FireRed.
    if (!ITEM_HAS_EFFECT(item))
        return ITEM_EFFECT_NONE;
#endif

    // Read the item's effect properties.
    if (item == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[item - ITEM_POTION];

    if ((itemEffect[0] & (ITEM0_DIRE_HIT | ITEM0_X_ATTACK)) || itemEffect[1] || itemEffect[2] || (itemEffect[3] & ITEM3_GUARD_SPEC))
        return ITEM_EFFECT_X_ITEM;
    else if (itemEffect[0] & ITEM0_SACRED_ASH)
        return ITEM_EFFECT_SACRED_ASH;
    else if (itemEffect[3] & ITEM3_LEVEL_UP)
        return ITEM_EFFECT_RAISE_LEVEL;

    statusCure = itemEffect[3] & ITEM3_STATUS_ALL;
    if (statusCure || (itemEffect[0] >> 7))
    {
        if (statusCure == ITEM3_SLEEP)
            return ITEM_EFFECT_CURE_SLEEP;
        else if (statusCure == ITEM3_POISON)
            return ITEM_EFFECT_CURE_POISON;
        else if (statusCure == ITEM3_BURN)
            return ITEM_EFFECT_CURE_BURN;
        else if (statusCure == ITEM3_FREEZE)
            return ITEM_EFFECT_CURE_FREEZE;
        else if (statusCure == ITEM3_PARALYSIS)
            return ITEM_EFFECT_CURE_PARALYSIS;
        else if (statusCure == ITEM3_CONFUSION)
            return ITEM_EFFECT_CURE_CONFUSION;
        else if (itemEffect[0] >> 7 && !statusCure)
            return ITEM_EFFECT_CURE_INFATUATION;
        else
            return ITEM_EFFECT_CURE_ALL_STATUS;
    }

    if (itemEffect[4] & (ITEM4_REVIVE | ITEM4_HEAL_HP))
        return ITEM_EFFECT_HEAL_HP;
    else if (itemEffect[4] & ITEM4_EV_ATK)
        return ITEM_EFFECT_ATK_EV;
    else if (itemEffect[4] & ITEM4_EV_HP)
        return ITEM_EFFECT_HP_EV;
    else if (itemEffect[5] & ITEM5_EV_SPATK)
        return ITEM_EFFECT_SPATK_EV;
    else if (itemEffect[5] & ITEM5_EV_SPDEF)
        return ITEM_EFFECT_SPDEF_EV;
    else if (itemEffect[5] & ITEM5_EV_SPEED)
        return ITEM_EFFECT_SPEED_EV;
    else if (itemEffect[5] & ITEM5_EV_DEF)
        return ITEM_EFFECT_DEF_EV;
    else if (itemEffect[4] & ITEM4_EVO_STONE)
        return ITEM_EFFECT_EVO_STONE;
    else if (itemEffect[4] & ITEM4_PP_UP)
        return ITEM_EFFECT_PP_UP;
    else if (itemEffect[5] & ITEM5_PP_MAX)
        return ITEM_EFFECT_PP_MAX;
    else if (itemEffect[4] & (ITEM4_HEAL_PP | ITEM4_HEAL_PP_ONE))
        return ITEM_EFFECT_HEAL_PP;
    else
        return ITEM_EFFECT_NONE;
}

// Maybe this goes in start_menu.c
void SetDexPokemonPokenavFlags(void)
{
    FlagSet(FLAG_SYS_POKEDEX_GET);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_SYS_POKENAV_GET);
}

