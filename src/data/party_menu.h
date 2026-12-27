/* Expands to:
 * static const u16 sTMHMMoves[] =
 * {
 *     MOVE_FOCUS_PUNCH,
 *     ...
 *     MOVE_CUT,
 *     ...
 * }; */
#define TMHM_MOVE(id) CAT(MOVE_, id),
static const u16 sTMHMMoves[] =
{
    FOREACH_TMHM(TMHM_MOVE)
};
#undef TMHM_MOVE

static const u32 sHeldItemGfx[] = INCGFX_U32("graphics/party_menu/hold_icons.png", ".4bpp");
static const u16 sHeldItemPalette[] = INCGFX_U16("graphics/party_menu/hold_icons.png", ".gbapal");

static const struct SpriteSheet sSpriteSheet_HeldItem =
{
    .data = sHeldItemGfx, .size = sizeof(sHeldItemGfx), .tag = TAG_HELD_ITEM
};

static const struct SpritePalette sSpritePalette_HeldItem =
{
    .data = sHeldItemPalette, .tag = TAG_HELD_ITEM
};

static const struct OamData sOamData_HeldItem =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sSpriteAnim_HeldItem[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HeldMail[] =
{
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_HeldItem[] =
{
    sSpriteAnim_HeldItem,
    sSpriteAnim_HeldMail,
};

static const struct SpriteTemplate sSpriteTemplate_HeldItem =
{
    .tileTag = TAG_HELD_ITEM,
    .paletteTag = TAG_HELD_ITEM,
    .oam = &sOamData_HeldItem,
    .anims = sSpriteAnimTable_HeldItem,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_UpdateHeldItemIconPosition
};

// Texts that can be displayed in the bottom of the party menu.
static const u8 *const sActionStringTable[] =
{
    [PARTY_MSG_CHOOSE_MON]             = gText_ChoosePokemon,
    [PARTY_MSG_MOVE_TO_WHERE]          = gText_MoveToWhere,
    [PARTY_MSG_TEACH_WHICH_MON_2]      = gText_TeachWhichPokemon2,
    [PARTY_MSG_USE_ON_WHICH_MON]       = gText_UseOnWhichPokemon,
    [PARTY_MSG_GIVE_TO_WHICH_MON]      = gText_GiveToWhichPokemon,
    [PARTY_MSG_DO_WHAT_WITH_MON]       = gText_DoWhatWithPokemon,
    [PARTY_MSG_NOTHING_TO_CUT]         = gText_NothingToCut,
    [PARTY_MSG_CANT_SURF_HERE]         = gText_CantSurfHere,
    [PARTY_MSG_ALREADY_SURFING]        = gText_AlreadySurfing,
    [PARTY_MSG_CANT_USE_HERE]          = gText_CantUseHere,
    [PARTY_MSG_RESTORE_WHICH_MOVE]     = gText_RestoreWhichMove,
    [PARTY_MSG_BOOST_PP_WHICH_MOVE]    = gText_BoostPP,
    [PARTY_MSG_EMPTY]                  = gText_EmptyString,
    [PARTY_MSG_DO_WHAT_WITH_ITEM]      = gText_DoWhatWithItem,
    [PARTY_MSG_NO_MON_FOR_BATTLE]      = gText_NoPokemonForBattle,
    [PARTY_MSG_CHOOSE_MON_2]           = gText_ChoosePokemon2,
    [PARTY_MSG_NOT_ENOUGH_HP]          = gText_NotEnoughHp,
    [PARTY_MSG_THREE_MONS_ARE_NEEDED]  = gText_ThreePokemonAreNeeded,
    [PARTY_MSG_MONS_CANT_BE_SAME]      = gText_PokemonCantBeSame,
    [PARTY_MSG_NO_SAME_HOLD_ITEMS]     = gText_NoIdenticalHoldItems,
    [PARTY_MSG_TEACH_WHICH_MON]        = gText_TeachWhichPokemon,
};

static const struct UCoords8 sPartyMenuMonIconCoords[PARTY_LAYOUT_COUNT][PARTY_SIZE] = {
    {{24, 40}, {112, 18}, {112, 42}, {112, 66}, {112, 90}, {112, 114}}, // PARTY_LAYOUT_SINGLE
    {{24, 24}, { 24, 80}, {112, 18}, {112, 50}, {112, 82}, {112, 114}}, // PARTY_LAYOUT_DOUBLE
    {{24, 24}, { 24, 80}, {112, 26}, {112, 50}, {112, 82}, {112, 106}}, // PARTY_LAYOUT_MULTI
    {{24, 24}, {112, 26}, {112, 50}, { 24, 80}, {112, 82}, {112, 106}}, // PARTY_LAYOUT_MULTI_SHOWCASE
};

static const struct UCoords8 sPartyMenuMonNameCoords[PARTY_LAYOUT_COUNT][PARTY_SIZE] = {
    {{ 5,  4}, { 16,  1}, { 16,  4}, { 16,  7}, { 16, 10}, { 16,  13}},
    {{ 5,  2}, {  5,  9}, { 16,  1}, { 16,  5}, { 16,  9}, { 16,  13}},
    {{ 5,  2}, {  5,  9}, { 16,  2}, { 16,  5}, { 16,  9}, { 16,  12}},
    {{ 5,  2}, { 16,  2}, { 16,  5}, {  5,  9}, { 16,  9}, { 16,  12}},
};

static const struct UCoords8 sPartyMenuMonTextTileCoords[PARTY_LAYOUT_COUNT][PARTY_SIZE] = {
    {{6,  5}, {17,  2}, {17,  5}, {17,  8}, {17, 11}, {17, 14}},
    {{6,  3}, { 6, 10}, {17,  2}, {17,  6}, {17, 10}, {17, 14}},
    {{6,  3}, { 6, 10}, {17,  3}, {17,  6}, {17, 10}, {17, 13}},
    {{6,  3}, {17,  3}, {17,  6}, { 6, 10}, {17, 10}, {17, 13}},
};

static const struct UCoords8 sPartyMenuMonHPCoords[PARTY_LAYOUT_COUNT][PARTY_SIZE] = {
    {{3,  7}, {22,  2}, {22,  5}, {22,  8}, {22, 11}, {22, 14}},
    {{3,  5}, { 3, 12}, {22,  2}, {22,  6}, {22, 10}, {22, 14}},
    {{3,  5}, { 3, 12}, {22,  3}, {22,  6}, {22, 10}, {22, 13}},
    {{3,  5}, {22,  3}, {22,  6}, { 3, 12}, {22, 10}, {22, 13}},
};

static const struct UCoords8 sPartyMenuMonMaxHPCoords[PARTY_LAYOUT_COUNT][PARTY_SIZE] = {
    {{7,  7}, {26,  2}, {26,  5}, {26,  8}, {26, 11}, {26, 14}},
    {{7,  5}, { 7, 12}, {26,  2}, {26,  6}, {26, 10}, {26, 14}},
    {{7,  5}, { 7, 12}, {26,  3}, {26,  6}, {26, 10}, {26, 13}},
    {{7,  5}, {26,  3}, {26,  6}, { 7, 12}, {26, 10}, {26, 13}},
};

#define PARTY_TILEMAP(x, y) ((u16 *)BG_SCREEN_ADDR(30) + ((x) + (y) * 32))

static u16 *const sPartyMenuHpBarTilemapPtrs[PARTY_LAYOUT_COUNT][PARTY_SIZE] = {
    {PARTY_TILEMAP( 4,  7), PARTY_TILEMAP(23,  2), PARTY_TILEMAP(23,  5), PARTY_TILEMAP(23,  8), PARTY_TILEMAP(23, 11), PARTY_TILEMAP(23, 14)}, // PARTY_LAYOUT_SINGLE
    {PARTY_TILEMAP( 4,  5), PARTY_TILEMAP( 4, 12), PARTY_TILEMAP(23,  2), PARTY_TILEMAP(23,  6), PARTY_TILEMAP(23, 10), PARTY_TILEMAP(23, 14)}, // PARTY_LAYOUT_DOUBLE
    {PARTY_TILEMAP( 4,  5), PARTY_TILEMAP( 4, 12), PARTY_TILEMAP(23,  3), PARTY_TILEMAP(23,  6), PARTY_TILEMAP(23, 10), PARTY_TILEMAP(23, 13)}, // PARTY_LAYOUT_MULTI
    {PARTY_TILEMAP( 4,  5), PARTY_TILEMAP(23,  3), PARTY_TILEMAP(23,  6), PARTY_TILEMAP( 4, 12), PARTY_TILEMAP(23, 10), PARTY_TILEMAP(23, 13)}, // PARTY_LAYOUT_MULTI_SHOWCASE
};

static const struct UCoords8 sPartyMenuCursorCoords[3][PARTY_SIZE + 2] = {
    {{8,  44}, {92,  22}, {92,  46}, {92,  70}, {92,  94}, {92, 118}, {196, 136}, {196, 152}}, // PARTY_LAYOUT_SINGLE
    {{8,  28}, { 8,  84}, {92,  22}, {92,  54}, {92,  86}, {92, 118}, {196, 136}, {196, 152}}, // PARTY_LAYOUT_DOUBLE
    {{8,  28}, { 8,  84}, {92,  30}, {92,  54}, {92,  86}, {92, 110}, {196, 136}, {196, 152}}, // PARTY_LAYOUT_MULTI
};

static u16 *const sPartyMenuDescriptorStatusTilemapPtrs[2][PARTY_SIZE] = {
    {PARTY_TILEMAP( 3,  7), PARTY_TILEMAP(22,  1), PARTY_TILEMAP(22,  4), PARTY_TILEMAP(22,  7), PARTY_TILEMAP(22, 10), PARTY_TILEMAP(22, 13)},
    {PARTY_TILEMAP( 4,  5), PARTY_TILEMAP( 4, 12), PARTY_TILEMAP(23,  2), PARTY_TILEMAP(23,  6), PARTY_TILEMAP(23, 10), PARTY_TILEMAP(23, 14)},
};

static const struct PartyMenuWindowCoords sPartyMenuMonTextWindowCoords[2][PARTY_SIZE] = {
    {{2, 4, 10, 9}, {16, 1, 29,  3}, {16, 4, 29, 6}, {16, 7, 29, 9}, {16, 10, 29, 12}, {16, 13, 29, 15}},
    {{2, 2, 10, 7}, { 2, 9, 10, 14}, {16, 1, 29, 3}, {16, 5, 29, 7}, {16,  9, 29, 11}, {16, 13, 29, 15}},
};

static const struct PartyMenuWindowCoords sPartyMenuDescriptorStatusWindowCoords[2][PARTY_SIZE] = {
    {{2, 7, 10,  9}, {21, 1, 29,  3}, {21, 4, 29,  6}, {21, 7, 29, 9}, {21, 10, 29, 12}, {21, 13, 29, 15}},
    {{2, 2, 10,  7}, { 2, 9, 10, 14}, {16, 1, 29,  3}, {16, 5, 29, 7}, {16,  9, 29, 11}, {16, 13, 29, 15}},
};

// Six pairs of background tile coordinates per party layout.
static const u8 sPartyMenuMonBackgroundCoords[3 * PARTY_SIZE * 2] = {
    [PARTY_LAYOUT_SINGLE * PARTY_SIZE * 2] = 1, 3,   12, 1,   12, 4,   12, 7,   12, 10,   12, 13,
    [PARTY_LAYOUT_DOUBLE * PARTY_SIZE * 2] = 1, 1,    1, 8,   12, 1,   12, 5,   12,  9,   12, 13,
    [PARTY_LAYOUT_MULTI * PARTY_SIZE * 2]  = 1, 1,    1, 8,   12, 2,   12, 5,   12,  9,   12, 12,
};

static const u8 sSlotTilemap_Main[] = {
    0x24,0x25,0x25,0x25,0x25,0x25,0x25,0x25,0x25,0x27,
    0x34,0x35,0x35,0x35,0x35,0x35,0x35,0x35,0x35,0x37,
    0x34,0x35,0x35,0x35,0x35,0x35,0x35,0x35,0x35,0x37,
    0x34,0x35,0x35,0x35,0x35,0x35,0x35,0x35,0x35,0x37,
    0x44,0x45,0x45,0x45,0x45,0x45,0x45,0x45,0x45,0x47,
    0x44,0x45,0x45,0x45,0x45,0x45,0x45,0x45,0x45,0x47,
    0x54,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x55,0x57,
};

static const u8 sSlotTilemap_Wide[] = {
    0x50,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x51,0x53,
    0x60,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x61,0x63,
    0x70,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x71,0x73,
};

static const u8 sSlotTilemap_WideEmpty[] = {
    0x20,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x23,
    0x30,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x31,0x33,
    0x40,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x41,0x43,
};

static const u8 sUnusedDescriptorTiles[] = {0x0C,0x0D,0x0E,0x0F};

static const u8 sPartyMenuDescriptorStatusTiles[] = {
    0x00,0x01,0x02,0x03,0x04,0x05,0x0F,
    0x10,0x11,0x12,0x13,0x14,0x15,0x0F,0x06,0x05,0x01,0x07,
    0x08,0x09,0x0F,0x16,0x15,0x11,0x17,0x18,0x19,0x0F,0x09,
    0x0A,0x0B,0x05,0x0C,0x0F,0x0F,0x19,0x1A,0x1B,0x15,0x1C,
    0x0F,0x0F,0x0D,0x0B,0x05,0x0C,0x0F,0x0F,0x0F,0x1D,0x1B,
    0x15,0x1C,0x0F,0x0F,0x0F,0x06,0x05,0x0B,0x05,0x0C,0x0F,
    0x0F,0x16,0x15,0x1B,0x15,0x1C,0x0F,0x0F,0x0F,0x0F,0x20,
    0x0C,0x09,0x0F,0x0F,0x0F,0x1F,0x30,0x1C,0x19,0x0F,0x0F,
    0x0F,0x25,0x0F,0x22,0x24,0x0F,0x0F,0x0F,0x35,0x41,0x32,
    0x34,0x0F,0x0F,0x0F,0x26,0x0F,0x23,0x0E,0x0F,0x0F,0x0F,
    0x36,0x43,0x33,0x1E,0x0F,0x0F,0x27,0x28,0x29,0x03,0x2A,
    0x0F,0x0F,0x37,0x38,0x39,0x13,0x3A,0x0F,0x0F,0x27,0x28,
    0x29,0x03,0x04,0x05,0x0F,0x37,0x38,0x39,0x13,0x14,0x15,
    0x0F,0x2B,0x2C,0x02,0x28,0x29,0x2D,0x21,0x3B,0x3C,0x12,
    0x38,0x39,0x3D,0x31,0x2B,0x2C,0x02,0x28,0x29,0x08,0x09,
    0x3B,0x3C,0x12,0x38,0x39,0x18,0x19,0x2E,0x2F,0x2B,0x2C,
    0x02,0x27,0x2D,0x3E,0x3F,0x3B,0x3C,0x12,0x45,0x3D,
};

static const TaskFunc sPartyMenuPPItemMoveMenuCallbacks[] = {
    SetSelectedMoveForPPItem,
    ReturnToUseOnWhichMon,
};

static const struct PartyMenuHandlersStruct sPartyMenuHandlers[] =
{
    [PARTY_MENU_TYPE_FIELD]            = {HandleDefaultPartyMenu,             SetupDefaultPartyMenu,          PARTY_MSG_CHOOSE_MON},
    [PARTY_MENU_TYPE_IN_BATTLE]        = {HandleBattlePartyMenu,              SetUpBattlePartyMenu,           PARTY_MSG_CHOOSE_MON},
    [PARTY_MENU_TYPE_CONTEST]          = {HandleSelectPartyMenu,              SetupContestPartyMenu,          PARTY_MSG_CHOOSE_MON},
    [PARTY_MENU_TYPE_CHOOSE_MON]       = {HandleSelectPartyMenu,              SetupDefaultPartyMenu,          PARTY_MSG_CHOOSE_MON},
    [PARTY_MENU_TYPE_CHOOSE_HALF]     = {HandleBattleTowerPartyMenu,         SetupBattleTowerPartyMenu,      PARTY_MSG_CHOOSE_MON},
    [PARTY_MENU_TYPE_MULTI_SHOWCASE]   = {Task_InitMultiPartnerPartySlideIn,  SetupLinkMultiBattlePartyMenu,  PARTY_MSG_NONE},
    [PARTY_MENU_TYPE_DAYCARE]          = {HandleDaycarePartyMenu,             SetupDefaultPartyMenu,          PARTY_MSG_CHOOSE_MON_2},
    [PARTY_MENU_TYPE_MOVE_RELEARNER]   = {HandleMoveRelearnerPartyMenu,       SetupMoveRelearnerPartyMenu,    PARTY_MSG_CHOOSE_MON},
};
