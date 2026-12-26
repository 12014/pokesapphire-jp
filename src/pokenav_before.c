#include "global.h"
#include "main.h"
#include "pokenav.h"
#include "ewram.h"
#include "battle.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "constants/flags.h"
#include "landmark.h"
#include "link.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "region_map.h"
#include "constants/songs.h"
#include "string_util.h"
#include "strings.h"
#include "sound.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "scanline_effect.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "pokeblock.h"
#include "constants/game_stat.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "pokemon.h"

struct UnknownPokenav0
{
    /* 0x0000 */ u8 var0[0x0300];
    /* 0x0300 */ void (*var300)(void);
    /* 0x0304 */ u16 var304;
    /* 0x0306 */ u16 var306;
    /* 0x0308 */ u32 var308;
    /* 0x030C */ u8 fill030C[0x6a9f];
    /* 0x6dab */ u8 var6dab;
    /* 0x6dac */ u8 var6dac;
    /* 0x6dad */ u8 var6dad;
    /* 0x6dae */ u8 var6dae;
    /* 0x6daf */ u8 fill6daf[0x3];
    /* 0x6db2 */ u8 var6db2[5];
    /* 0x6db7 */ u8 fill6db7[0x25];
    /* 0x6ddc */ s8 var6ddc;
    /* 0x6ddd */ u8 fill6ddd[0x13];
    /* 0x6df0 */ s8 var6df0;
    /* 0x6df1 */ u8 fill6df1[0xB];
    /* 0x6dfc */ u8 var6dfc;
    /* 0x6dfd */ u8 fill6dfd[0x17];
    /* 0x6e14 */ u8 var6e14;
    /* 0x6e15 */ u8 var6e15;
    /* 0x6e16 */ u8 var6e16;
    /* 0x6e17 */ u8 var6e17;
    /* 0x6e18 */ u8 fill6e18[0x78];
    /* 0x6e90 */ u8 var6e90;
    /* 0x6e91 */ u8 fill6e91[0x4];
    /* 0x6e95 */ u8 var6e95;
    /* 0x6e96 */ u8 var6e96[0x814];
    /* 0x76AA */ u8 var76aa;
    /* 0x76AB */ u8 fill76AB[0x10BD];
    /* 0x8768 */ u32 var8768;
    /* 0x876C */ u8 fill876C[0x2];
    /* 0x876E */ u8 var876E;
    /* 0x876F */ u8 fill876F[0x5];
    /* 0x8774 */ s16 var8774;
    /* 0x8776 */ u8 fill8776[0x55];
    /* 0x87CB */ u8 var87CB;
    /* 0x87CC */ u8 fill87CC[0xC];
    /* 0x87D8 */ u8 var87D8;
    /* 0x87D9 */ u8 fill87D9[0x1];
    /* 0x87DA */ s16 var87DA;
    /* 0x87DC */ s16 var87DC;
    /* 0x87DE */ u8 fill87DE[0x4a];
    /* 0x8828 */ u8 playerPartyCount;
    /* 0x8829 */ u8 fill8829[0x07bf];
    /* 0x8FE8 */ s8 var8fe8;
    /* 0x8FE9 */ u8 fill8FE9[0x16];
    /* 0x8FFF */ u8 var8fff[5];
    /* 0x9004 */ u8 fill9004[0x340];
    /* 0x9344 */ u8 var9344;
    /* 0x9345 */ u8 fill9345[0x3b8b];
    /* 0xced0 */ u32 varCED0;
    /* 0xced4 */ u8 fillCED4[0x284];
    /* 0xD158 */ u16 varD158;
    /* 0xD15A */ u8 fillD15A[0x8];
    /* 0xD162 */ u8 varD162;
};

struct UnknownPokenav0_1 {
    u8 fill6dad[0x6dad];
    s8 var6dad;
    s8 var6dae;
};

struct PokenavRibbonIconGfx {
    u16 baseTile;
    u8 paletteNum;
};

struct PokenavConditionMenuState
{
    u8 filler0[0x8778];
    s16 unk8778;
    u8 filler1[0x87CF - 0x877A];
    u8 unk87CF;
    u8 filler2[0x87DC - 0x87D0];
    u8 conditionDataId;
    s16 unk87DE;
    s16 currIndex;
};

#define gPokenavConditionMenuView ((struct PokenavConditionMenuState *)gSharedMem)

extern struct UnkPokenavStruct *const gPokenavStructPtr;

extern u16 gKeyRepeatStartDelay;

struct UnkPokenavStruct *const gPokenavStructPtr = (struct UnkPokenavStruct *)gSharedMem;

// JASC PAL cannot represent the highlighted palette alpha bit.
const u16 gPokenavHoennMap1_Pal[] =
{
    RGB2(0, 12, 0),
    RGB2(31, 31, 31),
    RGB2(30, 24, 6),
    RGB2(31, 29, 12),
    RGB2(23, 18, 0),
    RGB2(24, 24, 25),
    RGB2(29, 29, 28),
    RGB2(30, 18, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(31, 31, 31),
    RGB2(18, 18, 18) | RGB_ALPHA,
};

const u8 gPokenavHoennMapMisc_Gfx[] = INCBIN_U8("graphics/pokenav/map_misc2.4bpp.lz");

const u8 sPokenavHoennMapData[] = {
    0x10, 0x00, 0x06, 0x00, 0x00, 0x00, 0x10, 0x01, 0x10, 0x02, 0x10, 0x03, 0x10, 0x01, 0x04, 0x10,
    0x05, 0x10, 0x06, 0x10, 0x07, 0x00, 0x07, 0x18, 0x03, 0x10, 0x00, 0x00, 0x01, 0x10, 0x11, 0x08,
    0x10, 0x09, 0x2D, 0x10, 0x0A, 0x00, 0x07, 0x0B, 0x60, 0x15, 0xB0, 0x01, 0x0C, 0x00, 0x01, 0x00,
    0x00, 0x10, 0x0D, 0x10, 0x0E, 0x10, 0x0F, 0x10, 0x01, 0x10, 0x10, 0x11, 0x10, 0x12, 0x10, 0x13,
    0x00, 0x07, 0x40, 0x13, 0x20, 0x1B, 0x13, 0x10, 0x14, 0x10, 0x15, 0x10, 0x15, 0x16, 0x10, 0x17,
    0x00, 0x07, 0x18, 0x00, 0x15, 0x19, 0xF0, 0x3F, 0xBE, 0x20, 0x3F, 0x1A, 0xF0, 0x01, 0xF0, 0x01,
    0xF0, 0x01, 0x20, 0x01, 0x10, 0x3F, 0x1B, 0xFF, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0x20, 0x01,
    0x10, 0x3F, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xFF, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0,
    0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xFF, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01,
    0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xFF, 0xF0, 0x01, 0xF0, 0x01, 0xF0,
    0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xFF, 0xF0, 0x01, 0xF0, 0x01,
    0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xFF, 0xF0, 0x01, 0xF0,
    0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xFF, 0xF0, 0x01,
    0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xFF, 0xF0,
    0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF8,
    0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0xF0, 0x01, 0x1C, 0x10, 0x1D, 0x34, 0x10, 0x1E,
    0xF0, 0x01, 0x00, 0x17, 0x1F, 0x40, 0x09, 0x20, 0x10, 0x00, 0x21, 0x10, 0x22, 0x10, 0x23, 0x10,
    0x24, 0x10, 0x00, 0x25, 0x10, 0x26, 0x10, 0x27, 0x10, 0x28, 0x10, 0x06, 0x29, 0x10, 0x2A, 0x10,
    0x2B, 0x00, 0x19, 0x10, 0x3F, 0x2C, 0x31, 0x10, 0x2D, 0xF5, 0x59, 0x00, 0x01, 0x2E, 0x10, 0x2F,
    0x40, 0x09, 0x00, 0x30, 0x10, 0x31, 0x10, 0x32, 0x10, 0x33, 0x10, 0x00, 0x34, 0x10, 0x35, 0x10,
    0x36, 0x10, 0x37, 0x10, 0x01, 0x38, 0x10, 0x39, 0x10, 0x3A, 0x10, 0x3B, 0x45, 0x7F, 0x00, 0x00,
};

const u8 gPokenavBottomToolbarTilemapTop[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_top.bin");

const u8 gPokenavBottomToolbarPanelATilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_a.bin");

const u8 gPokenavBottomToolbarPanelBTilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_b.bin");

const u8 gPokenavBottomToolbarPanelCTilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_c.bin");

const u8 gPokenavBottomToolbarPanelDTilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_d.bin");

const u8 gPokenavBottomToolbarPanelETilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_e.bin");

const u8 gPokenavBottomToolbarPanelFTilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_f.bin");

const u8 gPokenavBottomToolbarPanelGTilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_g.bin");

const u8 gPokenavBottomToolbarPanelHTilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_h.bin");

const u8 gPokenavBottomToolbarPanelITilemap[] = INCBIN_U8("graphics/pokenav/bottom_toolbar_panel_i.bin");

const u8 gPokenavExtraPalette01[] = INCBIN_U8("graphics/pokenav/83DFECC.gbapal");

const u8 gPokenavExtraGfx01[] = INCBIN_U8("graphics/pokenav/83DFEEC.4bpp");

const u8 gPokenavExtraTilemap01[] = INCBIN_U8("graphics/pokenav/83DFF8C.bin.lz");

const u16 gPokenavExtraPalette02[] = INCBIN_U16("graphics/pokenav/83E003C.gbapal");

const u8 gPokenavExtraGfx02[] = INCBIN_U8("graphics/pokenav/83E005C.4bpp");

const u8 gPokenavExtraTilemap02[] = INCBIN_U8("graphics/pokenav/83E007C.bin.lz");

const u16 gPokenavExtraPalette03[] = INCBIN_U16("graphics/pokenav/83E0124_pal.bin");

const u16 gPokenavExtraPalette04[] = INCBIN_U16("graphics/pokenav/83E0144_pal.bin");

const u8 gPokenavRibbonPokeView_Gfx[] =
    INCBIN_U8("graphics/pokenav/ribbon_pokeview.4bpp");

const u8 gUiExtraTilemap27[] =
    INCBIN_U8("graphics/pokenav/ui_extra_tilemap27.bin");

const u16 gPokenavConditionMenu2_Pal[] =
    INCBIN_U16("graphics/pokenav/condition_menu2.gbapal");

const u16 gPokenavConditionInterface_Pal[] =
    INCBIN_U16("graphics/pokenav/condition_interface.gbapal");

const u16 gPokenavConditionOverlay_Pal[] =
    INCBIN_U16("graphics/pokenav/condition_overlay.gbapal");

const u8 gPokenavConditionView_Gfx[] = INCBIN_U8("graphics/pokenav/condition_view.4bpp.lz");

const u8 gPokenavConditionScreenTilemap[] =
    INCBIN_U8("graphics/pokenav/condition_screen_tilemap.bin");

const u8 gPokenavExtraTilemap04[] = INCBIN_U8("graphics/pokenav/83E01AC.bin");

const u8 sPokenavSummaryTilemap[] = INCBIN_U8("graphics/pokenav/summary_tilemap.bin");

const u8 gPokenavExtraPalette05[] = INCBIN_U8("graphics/pokenav/condition_menu_palette.gbapal");

const u8 gUiExtraTilemap26[] = INCBIN_U8("graphics/pokenav/condition_menu_tilemap.bin.lz");

const u16 gPokenavExtraPalette06[] = INCBIN_U16("graphics/pokenav/83E0274.gbapal");

const u16 gPokenavConditionSearch2_Pal[] =
    INCBIN_U16("graphics/pokenav/condition_search2.gbapal");

const u16 gUiExtraPalette04[] = INCBIN_U16("graphics/pokenav/ui_extra_palette_04.gbapal");

const u16 gPokenavExtraPalette07[] = INCBIN_U16("graphics/pokenav/condition_palette_07.gbapal");

const u16 gPokenavConditionSearch_Pal[] = INCBIN_U16("graphics/pokenav/condition_search_palette.gbapal");

const u8 gPokenavConditionPaletteA[] = INCBIN_U8("graphics/pokenav/condition_palette_a.gbapal");

const u8 gPokenavExtraPalette08[] = INCBIN_U8("graphics/pokenav/condition_search_palette_08.gbapal");

const u8 gPokenavConditionSearch2_Gfx[] =
    INCBIN_U8("graphics/pokenav/condition_search2.4bpp.lz");

const u8 gUiExtraTilemap22[] =
    INCBIN_U8("graphics/pokenav/condition_search_22.bin");

const u8 gUiExtraTilemap23[] =
    INCBIN_U8("graphics/pokenav/condition_search_23_main.bin");

const u8 gUiExtraTilemap24[] =
    INCBIN_U8("graphics/pokenav/condition_search_24.bin");

const u8 gUiExtraTilemap25[] =
    INCBIN_U8("graphics/pokenav/condition_search_25.bin");

const u8 gPokenavExtraPalette09[] = INCBIN_U8("graphics/pokenav/trainereyes_misc_pal.bin");

const u8 gPokenavExtraGfx03[] = INCBIN_U8("graphics/pokenav/trainereyes_misc.4bpp.lz");

const u8 sPokenavSmallBlitSource[][4] =
{
    {0x80, 0x42, 0x82, 0x42},
};

const u8 sPokenavLargeBlitSource[][8] =
{
    { 0x00, 0x40, 0x00, 0x40, 0x81, 0x42, 0x83, 0x42 },
};

// JASC PAL cannot represent the highlighted palette alpha bit.
const u16 gPokenavRibbonView_Pal[] =
{
    RGB2(0, 19, 0) | RGB_ALPHA,
    RGB2(0, 0, 0),
    RGB2(10, 10, 9),
    RGB2(31, 21, 20),
    RGB2(30, 13, 13),
    RGB2(25, 9, 8),
    RGB2(10, 4, 5),
    RGB2(16, 6, 7),
    RGB2(26, 26, 21),
    RGB2(31, 30, 26),
    RGB2(7, 8, 9),
    RGB2(10, 13, 13),
    RGB2(24, 18, 12),
    RGB2(31, 31, 31),
    RGB2(31, 28, 27) | RGB_ALPHA,
    RGB2(31, 25, 27),
};

const u16 gPokenavExtraPalette10[] =
    INCBIN_U16("graphics/pokenav/ribbon_extra_palette10.gbapal");

const u16 gPokenavRibbonInterface_Pal[] =
    INCBIN_U16("graphics/pokenav/ribbon_interface_pal.gbapal");

const u16 gPokenavRibbonPaletteTail[] =
    INCBIN_U16("graphics/pokenav/ribbon_palette_tail.gbapal");

const u8 gPokenavRibbonView_Gfx[] =
    INCBIN_U8("graphics/pokenav/ribbon_view.4bpp.lz");

const u8 gUiExtraTilemap21[] =
    INCBIN_U8("graphics/pokenav/ribbon_view_tilemap21.bin.lz");

const u16 gPokenavRibbonNameTilemap[] =
    INCBIN_U16("graphics/pokenav/ribbon_name_tilemap.bin");

const u8 gPokenavRibbonsHalfGfx[] = INCBIN_U8("graphics/misc/ribbons_half.4bpp.lz");

const u8 gPokenavOutlinePalette[] = INCBIN_U8("graphics/pokenav/outline.gbapal");

const u8 gPokenavOutlineTiles[] = INCBIN_U8("graphics/pokenav/outline.4bpp.lz");

const u8 gPokenavOutlineTilemap[] =
    INCBIN_U8("graphics/pokenav/outline_map.bin.lz");

const u8 gUiExtraTilemap17[] =
    INCBIN_U8("graphics/pokenav/hoenn_map_squares_17.bin");

const u8 gUiExtraTilemap18[] =
    INCBIN_U8("graphics/pokenav/hoenn_map_squares_18.bin");

const u16 gPokenavHoennMapSquares_Pal[] =
    INCBIN_U16("graphics/pokenav/hoenn_map_squares.gbapal");

const u8 gPokenavHoennMapSquares_Gfx[] = INCBIN_U8("graphics/pokenav/zoom_tiles.4bpp.lz");

const u32 gPokenavCityMap_Lavaridge_0[] = INCBIN_U32("graphics/pokenav/city_maps/lavaridge_0.bin.lz");

const u32 gPokenavCityMap_Fallarbor_0[] = INCBIN_U32("graphics/pokenav/city_maps/fallarbor_0.bin.lz");

const u32 gPokenavCityMap_Fortree_0[] = INCBIN_U32("graphics/pokenav/city_maps/fortree_0.bin.lz");

const u32 gPokenavCityMap_Slateport_0[] = INCBIN_U32("graphics/pokenav/city_maps/slateport_0.bin.lz");

const u32 gPokenavCityMap_Slateport_1[] = INCBIN_U32("graphics/pokenav/city_maps/slateport_1.bin.lz");

const u32 gPokenavCityMap_Rustboro_0[] = INCBIN_U32("graphics/pokenav/city_maps/rustboro_0.bin.lz");

const u32 gPokenavCityMap_Rustboro_1[] = INCBIN_U32("graphics/pokenav/city_maps/rustboro_1.bin.lz");

const u32 gPokenavCityMap_Pacifidlog_0[] = INCBIN_U32("graphics/pokenav/city_maps/pacifidlog_0.bin.lz");

const u32 gPokenavCityMap_Mauville_1[] = INCBIN_U32("graphics/pokenav/city_maps/mauville_1.bin.lz");

const u32 gPokenavCityMap_Mauville_0[] = INCBIN_U32("graphics/pokenav/city_maps/mauville_0.bin.lz");

const u32 gPokenavCityMap_Oldale_0[] = INCBIN_U32("graphics/pokenav/city_maps/oldale_0.bin.lz");

const u32 gPokenavCityMap_Lilycove_1[] = INCBIN_U32("graphics/pokenav/city_maps/lilycove_1.bin.lz");

const u32 gPokenavCityMap_Lilycove_0[] = INCBIN_U32("graphics/pokenav/city_maps/lilycove_0.bin.lz");

const u32 gPokenavCityMap_Littleroot_0[] = INCBIN_U32("graphics/pokenav/city_maps/littleroot_0.bin.lz");

const u32 gPokenavCityMap_Dewford_0[] = INCBIN_U32("graphics/pokenav/city_maps/dewford_0.bin.lz");

const u32 gPokenavCityMap_Sootopolis_0[] = INCBIN_U32("graphics/pokenav/city_maps/sootopolis_0.bin.lz");

const u32 gPokenavCityMap_EverGrande_0[] = INCBIN_U32("graphics/pokenav/city_maps/ever_grande_0.bin.lz");

const u32 gPokenavCityMap_EverGrande_1[] = INCBIN_U32("graphics/pokenav/city_maps/ever_grande_1.bin.lz");

const u32 gPokenavCityMap_Verdanturf_0[] = INCBIN_U32("graphics/pokenav/city_maps/verdanturf_0.bin.lz");

const u32 gPokenavCityMap_Mossdeep_1[] = INCBIN_U32("graphics/pokenav/city_maps/mossdeep_1.bin.lz");

const u32 gPokenavCityMap_Mossdeep_0[] = INCBIN_U32("graphics/pokenav/city_maps/mossdeep_0.bin.lz");

const u32 gPokenavCityMap_Petalburg_0[] = INCBIN_U32("graphics/pokenav/city_maps/petalburg_0.bin.lz");

const u8 gRibbonDescriptionPart1_Champion[] = _("チャンピオンを　たおして");
extern const u8 MatsudaDebugMenuText_CoolContest[];
extern const u8 MatsudaDebugMenuText_BeautyContest[];

extern const u8 gGiftRibbonDescriptionPart1_100StraightWin[];

extern const u8 gGiftRibbonDescriptionPart1_2003GlobalCup[];

extern const u8 gGiftRibbonDescriptionPart1_2003NationalTourney[];

extern const u8 gGiftRibbonDescriptionPart1_2003RegionalTourney[];

extern const u8 gGiftRibbonDescriptionPart1_2004GlobalCup[];

extern const u8 gGiftRibbonDescriptionPart1_2004NationalTourney[];

extern const u8 gGiftRibbonDescriptionPart1_2004RegionalTourney[];

extern const u8 gGiftRibbonDescriptionPart1_2005GlobalCup[];

extern const u8 gGiftRibbonDescriptionPart1_2005NationalTourney[];

extern const u8 gGiftRibbonDescriptionPart1_2005RegionalTourney[];

extern const u8 gGiftRibbonDescriptionPart1_AdvanceCup[];

extern const u8 gGiftRibbonDescriptionPart1_BlackironTower[];

extern const u8 gGiftRibbonDescriptionPart1_ClearingAllDifficulties[];

extern const u8 gGiftRibbonDescriptionPart1_DarknessTower[];

extern const u8 gGiftRibbonDescriptionPart1_DifficultyClearing[];

extern const u8 gGiftRibbonDescriptionPart1_Evergreen[];

extern const u8 gGiftRibbonDescriptionPart1_FinalTower[];

extern const u8 gGiftRibbonDescriptionPart1_FullOfEnergy[];

extern const u8 gGiftRibbonDescriptionPart1_HardWorker[];

extern const u8 gGiftRibbonDescriptionPart1_LegendMaking[];

extern const u8 gGiftRibbonDescriptionPart1_LotsOfFriends[];

extern const u8 gGiftRibbonDescriptionPart1_LoveForPokemon[];

extern const u8 gGiftRibbonDescriptionPart1_LovedPokemon[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonBattleCup[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonCenterNY[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonCenterNagoya[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonCenterOsaka[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonCenterTokyo[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonEvent[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonFestival[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonLeague[];

extern const u8 gGiftRibbonDescriptionPart1_PokemonTournament[];

extern const u8 gGiftRibbonDescriptionPart1_RedTower[];

extern const u8 gGiftRibbonDescriptionPart1_SpecialHoliday[];

extern const u8 gGiftRibbonDescriptionPart1_SpringHolidays[];

extern const u8 gGiftRibbonDescriptionPart1_SummerHolidays[];

extern const u8 gGiftRibbonDescriptionPart1_WinterHolidays[];

extern const u8 gGiftRibbonDescriptionPart2_Champion[];

extern const u8 gGiftRibbonDescriptionPart2_ClearingAllDifficulties[];

extern const u8 gGiftRibbonDescriptionPart2_Commemorative[];

extern const u8 gGiftRibbonDescriptionPart2_EmptyString[];

extern const u8 gGiftRibbonDescriptionPart2_LoveForPokemon[];

extern const u8 gGiftRibbonDescriptionPart2_LovedPokemon[];

extern const u8 gGiftRibbonDescriptionPart2_Participation[];

extern const u8 gGiftRibbonDescriptionPart2_Participation2[];

extern const u8 gGiftRibbonDescriptionPart2_RunnerUp[];

extern const u8 gGiftRibbonDescriptionPart2_Semifinalist[];

extern const u8 gRibbonDescriptionPart1_Artist[];

extern const u8 gRibbonDescriptionPart1_Champion[];

extern const u8 gRibbonDescriptionPart1_CuteContest[];

extern const u8 gRibbonDescriptionPart1_Effort[];

extern const u8 gRibbonDescriptionPart1_SmartContest[];

extern const u8 gRibbonDescriptionPart1_ToughContest[];

extern const u8 gRibbonDescriptionPart1_Victory[];

extern const u8 gRibbonDescriptionPart1_Winning[];

extern const u8 gRibbonDescriptionPart2_Artist[];

extern const u8 gRibbonDescriptionPart2_Champion[];

extern const u8 gRibbonDescriptionPart2_Effort[];

extern const u8 gRibbonDescriptionPart2_HyperRank[];

extern const u8 gRibbonDescriptionPart2_MasterRank[];

extern const u8 gRibbonDescriptionPart2_NormalRank[];

extern const u8 gRibbonDescriptionPart2_SuperRank[];

extern const u8 gRibbonDescriptionPart2_Victory[];

extern const u8 gRibbonDescriptionPart2_Winning[];


extern const u8 sTrainerEyeDescriptionText000[];

extern const u8 sTrainerEyeDescriptionText001[];

extern const u8 sTrainerEyeDescriptionText002[];

extern const u8 sTrainerEyeDescriptionText003[];

extern const u8 sTrainerEyeDescriptionText004[];

extern const u8 sTrainerEyeDescriptionText005[];

extern const u8 sTrainerEyeDescriptionText006[];

extern const u8 sTrainerEyeDescriptionText007[];

extern const u8 sTrainerEyeDescriptionText008[];

extern const u8 sTrainerEyeDescriptionText009[];

extern const u8 sTrainerEyeDescriptionText010[];

extern const u8 sTrainerEyeDescriptionText011[];

extern const u8 sTrainerEyeDescriptionText012[];

extern const u8 sTrainerEyeDescriptionText013[];

extern const u8 sTrainerEyeDescriptionText014[];

extern const u8 sTrainerEyeDescriptionText015[];

extern const u8 sTrainerEyeDescriptionText016[];

extern const u8 sTrainerEyeDescriptionText017[];

extern const u8 sTrainerEyeDescriptionText018[];

extern const u8 sTrainerEyeDescriptionText019[];

extern const u8 sTrainerEyeDescriptionText020[];

extern const u8 sTrainerEyeDescriptionText021[];

extern const u8 sTrainerEyeDescriptionText022[];

extern const u8 sTrainerEyeDescriptionText023[];

extern const u8 sTrainerEyeDescriptionText024[];

extern const u8 sTrainerEyeDescriptionText025[];

extern const u8 sTrainerEyeDescriptionText026[];

extern const u8 sTrainerEyeDescriptionText027[];

extern const u8 sTrainerEyeDescriptionText028[];

extern const u8 sTrainerEyeDescriptionText029[];

extern const u8 sTrainerEyeDescriptionText030[];

extern const u8 sTrainerEyeDescriptionText031[];

extern const u8 sTrainerEyeDescriptionText032[];

extern const u8 sTrainerEyeDescriptionText033[];

extern const u8 sTrainerEyeDescriptionText034[];

extern const u8 sTrainerEyeDescriptionText035[];

extern const u8 sTrainerEyeDescriptionText036[];

extern const u8 sTrainerEyeDescriptionText037[];

extern const u8 sTrainerEyeDescriptionText038[];

extern const u8 sTrainerEyeDescriptionText039[];

extern const u8 sTrainerEyeDescriptionText040[];

extern const u8 sTrainerEyeDescriptionText041[];

extern const u8 sTrainerEyeDescriptionText042[];

extern const u8 sTrainerEyeDescriptionText043[];

extern const u8 sTrainerEyeDescriptionText044[];

extern const u8 sTrainerEyeDescriptionText045[];

extern const u8 sTrainerEyeDescriptionText046[];

extern const u8 sTrainerEyeDescriptionText047[];

extern const u8 sTrainerEyeDescriptionText048[];

extern const u8 sTrainerEyeDescriptionText049[];

extern const u8 sTrainerEyeDescriptionText050[];

extern const u8 sTrainerEyeDescriptionText051[];

extern const u8 sTrainerEyeDescriptionText052[];

extern const u8 sTrainerEyeDescriptionText053[];

extern const u8 sTrainerEyeDescriptionText054[];

extern const u8 sTrainerEyeDescriptionText055[];

extern const u8 sTrainerEyeDescriptionText056[];

extern const u8 sTrainerEyeDescriptionText057[];

extern const u8 sTrainerEyeDescriptionText058[];

extern const u8 sTrainerEyeDescriptionText059[];

extern const u8 sTrainerEyeDescriptionText060[];

extern const u8 sTrainerEyeDescriptionText061[];

extern const u8 sTrainerEyeDescriptionText062[];

extern const u8 sTrainerEyeDescriptionText063[];

extern const u8 sTrainerEyeDescriptionText064[];

extern const u8 sTrainerEyeDescriptionText065[];

extern const u8 sTrainerEyeDescriptionText066[];

extern const u8 sTrainerEyeDescriptionText067[];

extern const u8 sTrainerEyeDescriptionText068[];

extern const u8 sTrainerEyeDescriptionText069[];

extern const u8 sTrainerEyeDescriptionText070[];

extern const u8 sTrainerEyeDescriptionText071[];

extern const u8 sTrainerEyeDescriptionText072[];

extern const u8 sTrainerEyeDescriptionText073[];

extern const u8 sTrainerEyeDescriptionText074[];

extern const u8 sTrainerEyeDescriptionText075[];

extern const u8 sTrainerEyeDescriptionText076[];

extern const u8 sTrainerEyeDescriptionText077[];

extern const u8 sTrainerEyeDescriptionText078[];

extern const u8 sTrainerEyeDescriptionText079[];

extern const u8 sTrainerEyeDescriptionText080[];

extern const u8 sTrainerEyeDescriptionText081[];

extern const u8 sTrainerEyeDescriptionText082[];

extern const u8 sTrainerEyeDescriptionText083[];

extern const u8 sTrainerEyeDescriptionText084[];

extern const u8 sTrainerEyeDescriptionText085[];

extern const u8 sTrainerEyeDescriptionText086[];

extern const u8 sTrainerEyeDescriptionText087[];

extern const u8 sTrainerEyeDescriptionText088[];

extern const u8 sTrainerEyeDescriptionText089[];

extern const u8 sTrainerEyeDescriptionText090[];

extern const u8 sTrainerEyeDescriptionText091[];

extern const u8 sTrainerEyeDescriptionText092[];

extern const u8 sTrainerEyeDescriptionText093[];

extern const u8 sTrainerEyeDescriptionText094[];

extern const u8 sTrainerEyeDescriptionText095[];

extern const u8 sTrainerEyeDescriptionText096[];

extern const u8 sTrainerEyeDescriptionText097[];

extern const u8 sTrainerEyeDescriptionText098[];

extern const u8 sTrainerEyeDescriptionText099[];

extern const u8 sTrainerEyeDescriptionText100[];

extern const u8 sTrainerEyeDescriptionText101[];

extern const u8 sTrainerEyeDescriptionText102[];

extern const u8 sTrainerEyeDescriptionText103[];

extern const u8 sTrainerEyeDescriptionText104[];

extern const u8 sTrainerEyeDescriptionText105[];

extern const u8 sTrainerEyeDescriptionText106[];

extern const u8 sTrainerEyeDescriptionText107[];

extern const u8 sTrainerEyeDescriptionText108[];

extern const u8 sTrainerEyeDescriptionText109[];

extern const u8 sTrainerEyeDescriptionText110[];

extern const u8 sTrainerEyeDescriptionText111[];

extern const u8 sTrainerEyeDescriptionText112[];

extern const u8 sTrainerEyeDescriptionText113[];

extern const u8 sTrainerEyeDescriptionText114[];

extern const u8 sTrainerEyeDescriptionText115[];

extern const u8 sTrainerEyeDescriptionText116[];

extern const u8 sTrainerEyeDescriptionText117[];

extern const u8 sTrainerEyeDescriptionText118[];

extern const u8 sTrainerEyeDescriptionText119[];

extern const u8 sTrainerEyeDescriptionText120[];

extern const u8 sTrainerEyeDescriptionText121[];

extern const u8 sTrainerEyeDescriptionText122[];

extern const u8 sTrainerEyeDescriptionText123[];

extern const u8 sTrainerEyeDescriptionText124[];

extern const u8 sTrainerEyeDescriptionText125[];

extern const u8 sTrainerEyeDescriptionText126[];

extern const u8 sTrainerEyeDescriptionText127[];

extern const u8 sTrainerEyeDescriptionText128[];

extern const u8 sTrainerEyeDescriptionText129[];

extern const u8 sTrainerEyeDescriptionText130[];

extern const u8 sTrainerEyeDescriptionText131[];

extern const u8 sTrainerEyeDescriptionText132[];

extern const u8 sTrainerEyeDescriptionText133[];

extern const u8 sTrainerEyeDescriptionText134[];

extern const u8 sTrainerEyeDescriptionText135[];

extern const u8 sTrainerEyeDescriptionText136[];

extern const u8 sTrainerEyeDescriptionText137[];

extern const u8 sTrainerEyeDescriptionText138[];

extern const u8 sTrainerEyeDescriptionText139[];

extern const u8 sTrainerEyeDescriptionText140[];

extern const u8 sTrainerEyeDescriptionText141[];

extern const u8 sTrainerEyeDescriptionText142[];

extern const u8 sTrainerEyeDescriptionText143[];

extern const u8 sTrainerEyeDescriptionText144[];

extern const u8 sTrainerEyeDescriptionText145[];

extern const u8 sTrainerEyeDescriptionText146[];

extern const u8 sTrainerEyeDescriptionText147[];

extern const u8 sTrainerEyeDescriptionText148[];

extern const u8 sTrainerEyeDescriptionText149[];

extern const u8 sTrainerEyeDescriptionText150[];

extern const u8 sTrainerEyeDescriptionText151[];

extern const u8 sTrainerEyeDescriptionText152[];

extern const u8 sTrainerEyeDescriptionText153[];

extern const u8 sTrainerEyeDescriptionText154[];

extern const u8 sTrainerEyeDescriptionText155[];

extern const u8 sTrainerEyeDescriptionText156[];

extern const u8 sTrainerEyeDescriptionText157[];

extern const u8 sTrainerEyeDescriptionText158[];

extern const u8 sTrainerEyeDescriptionText159[];

extern const u8 sTrainerEyeDescriptionText160[];

extern const u8 sTrainerEyeDescriptionText161[];

extern const u8 sTrainerEyeDescriptionText162[];

extern const u8 sTrainerEyeDescriptionText163[];

extern const u8 sTrainerEyeDescriptionText164[];

extern const u8 sTrainerEyeDescriptionText165[];

extern const u8 sTrainerEyeDescriptionText166[];

extern const u8 sTrainerEyeDescriptionText167[];

extern const u8 sTrainerEyeDescriptionText168[];

extern const u8 sTrainerEyeDescriptionText169[];

extern const u8 sTrainerEyeDescriptionText170[];

extern const u8 sTrainerEyeDescriptionText171[];

extern const u8 sTrainerEyeDescriptionText172[];

extern const u8 sTrainerEyeDescriptionText173[];

extern const u8 sTrainerEyeDescriptionText174[];

extern const u8 sTrainerEyeDescriptionText175[];

extern const u8 sTrainerEyeDescriptionText176[];

extern const u8 sTrainerEyeDescriptionText177[];

extern const u8 sTrainerEyeDescriptionText178[];

extern const u8 sTrainerEyeDescriptionText179[];

extern const u8 sTrainerEyeDescriptionText180[];

extern const u8 sTrainerEyeDescriptionText181[];

extern const u8 sTrainerEyeDescriptionText182[];

extern const u8 sTrainerEyeDescriptionText183[];

extern const u8 sTrainerEyeDescriptionText184[];

extern const u8 sTrainerEyeDescriptionText185[];

extern const u8 sTrainerEyeDescriptionText186[];

extern const u8 sTrainerEyeDescriptionText187[];

extern const u8 sTrainerEyeDescriptionText188[];

extern const u8 sTrainerEyeDescriptionText189[];

extern const u8 sTrainerEyeDescriptionText190[];

extern const u8 sTrainerEyeDescriptionText191[];

extern const u8 sTrainerEyeDescriptionText192[];

extern const u8 sTrainerEyeDescriptionText193[];

extern const u8 sTrainerEyeDescriptionText194[];

extern const u8 sTrainerEyeDescriptionText195[];

extern const u8 sTrainerEyeDescriptionText196[];

extern const u8 sTrainerEyeDescriptionText197[];

extern const u8 sTrainerEyeDescriptionText198[];

extern const u8 sTrainerEyeDescriptionText199[];

extern const u8 sTrainerEyeDescriptionText200[];

extern const u8 sTrainerEyeDescriptionText201[];

extern const u8 sTrainerEyeDescriptionText202[];

extern const u8 sTrainerEyeDescriptionText203[];

extern const u8 sTrainerEyeDescriptionText204[];

extern const u8 sTrainerEyeDescriptionText205[];

extern const u8 sTrainerEyeDescriptionText206[];

extern const u8 sTrainerEyeDescriptionText207[];

extern const u8 sTrainerEyeDescriptionText208[];

extern const u8 sTrainerEyeDescriptionText209[];

extern const u8 sTrainerEyeDescriptionText210[];

extern const u8 sTrainerEyeDescriptionText211[];

extern const u8 sTrainerEyeDescriptionText212[];

extern const u8 sTrainerEyeDescriptionText213[];

extern const u8 sTrainerEyeDescriptionText214[];

extern const u8 sTrainerEyeDescriptionText215[];

extern const u8 sTrainerEyeDescriptionText216[];

extern const u8 sTrainerEyeDescriptionText217[];

extern const u8 sTrainerEyeDescriptionText218[];

extern const u8 sTrainerEyeDescriptionText219[];

extern const u8 sTrainerEyeDescriptionText220[];

extern const u8 sTrainerEyeDescriptionText221[];

extern const u8 sTrainerEyeDescriptionText222[];

extern const u8 sTrainerEyeDescriptionText223[];

extern const u8 sTrainerEyeDescriptionText224[];

extern const u8 sTrainerEyeDescriptionText225[];

extern const u8 sTrainerEyeDescriptionText226[];

extern const u8 sTrainerEyeDescriptionText227[];

extern const u8 sTrainerEyeDescriptionText228[];

extern const u8 sTrainerEyeDescriptionText229[];

extern const u8 sTrainerEyeDescriptionText230[];

extern const u8 sTrainerEyeDescriptionText231[];

extern const u8 sTrainerEyeDescriptionText232[];

extern const u8 sTrainerEyeDescriptionText233[];

extern const u8 sTrainerEyeDescriptionText234[];

extern const u8 sTrainerEyeDescriptionText235[];

extern const u8 sTrainerEyeDescriptionText236[];

extern const u8 sTrainerEyeDescriptionText237[];

extern const u8 sTrainerEyeDescriptionText238[];

extern const u8 sTrainerEyeDescriptionText239[];

extern const u8 sTrainerEyeDescriptionText240[];

extern const u8 sTrainerEyeDescriptionText241[];

extern const u8 sTrainerEyeDescriptionText242[];

extern const u8 sTrainerEyeDescriptionText243[];

extern const u8 sTrainerEyeDescriptionText244[];

extern const u8 sTrainerEyeDescriptionText245[];

extern const u8 sTrainerEyeDescriptionText246[];

extern const u8 sTrainerEyeDescriptionText247[];

extern const u8 sTrainerEyeDescriptionText248[];

extern const u8 sTrainerEyeDescriptionText249[];

extern const u8 sTrainerEyeDescriptionText250[];

extern const u8 sTrainerEyeDescriptionText251[];

extern const u8 sTrainerEyeDescriptionText252[];

extern const u8 sTrainerEyeDescriptionText253[];

extern const u8 sTrainerEyeDescriptionText254[];

extern const u8 sTrainerEyeDescriptionText255[];

extern const u8 sTrainerEyeDescriptionText256[];

extern const u8 sTrainerEyeDescriptionText257[];

extern const u8 sTrainerEyeDescriptionText258[];

extern const u8 sTrainerEyeDescriptionText259[];

extern const u8 sTrainerEyeDescriptionText260[];

extern const u8 sTrainerEyeDescriptionText261[];

extern const u8 sTrainerEyeDescriptionText262[];

extern const u8 sTrainerEyeDescriptionText263[];

extern const u8 sTrainerEyeDescriptionText264[];

extern const u8 sTrainerEyeDescriptionText265[];

extern const u8 sTrainerEyeDescriptionText266[];

extern const u8 sTrainerEyeDescriptionText267[];

extern const u8 sTrainerEyeDescriptionText268[];

extern const u8 sTrainerEyeDescriptionText269[];

extern const u8 sTrainerEyeDescriptionText270[];

extern const u8 sTrainerEyeDescriptionText271[];

extern const u8 sTrainerEyeDescriptionText272[];

extern const u8 sTrainerEyeDescriptionText273[];

extern const u8 sTrainerEyeDescriptionText274[];

extern const u8 sTrainerEyeDescriptionText275[];

extern const u8 sTrainerEyeDescriptionPadding[3];


extern const u8 *const gTrainerEyeDescriptions[];


extern const u8 *const gRibbonDescriptions[][2];


extern const u8 *const gGiftRibbonDescriptions[][2];



extern const u8 gPokenavExtraGfx04[];

extern const u8 gPokenavExtraPalette05[];

extern const u8 gPokenavConditionPaletteA[];
extern const u8 gPokenavExtraPalette08[];

extern const u16 gPokenavExtraPalette10[];

extern const u8 gPokenavIconGfx[];


extern const u8 gPokenavConditionSearch2_Gfx[];


extern const u16 gPokenavCondition6_Pal[];


extern const u16 gPokenavCondition7_Pal[];


extern const u16 gPokenavConditionMenu_Pal[];


extern const u16 gPokenavConditionMenu2_Pal[];


extern const u16 gPokenavConditionInterface_Pal[];


extern const u16 gPokenavCondition5_Pal[];


extern const u16 gPokenavCondition4_Pal[];


extern const u8 gPokenavConditionMenu_Gfx[];


extern const u8 gPokenavConditionMenuHeader_Gfx[];


extern const u16 gPokenavConditionPokeball_Pal[];

extern const u8 gPokenavOutlineTilemap[];

extern const u8 gPokenavSparkle_Gfx[];

extern const u8 sPokenavSummaryTilemap[];

extern const u8 sPokenavUiAssets[];

extern const u8 gPokenavConditionScreenTilemap[];

extern const u8 gPokenavBottomToolbarTilemapTop[];

extern const u8 gPokenavBottomToolbarPanelATilemap[];

extern const u8 gPokenavBottomToolbarPanelBTilemap[];

extern const u8 gPokenavBottomToolbarPanelCTilemap[];

extern const u8 gPokenavBottomToolbarPanelDTilemap[];

extern const u8 gPokenavBottomToolbarPanelETilemap[];

extern const u8 gPokenavBottomToolbarPanelFTilemap[];

extern const u8 gPokenavBottomToolbarPanelGTilemap[];

extern const u8 gPokenavBottomToolbarPanelHTilemap[];

extern const u8 gPokenavBottomToolbarPanelITilemap[];


extern const u8 sPokenavLargeBlitSource[][8];
const u8 gRibbonDescriptionPart2_Champion[] = _("でんどういり　した　きねんリボン");

const u8 MatsudaDebugMenuText_CoolContest[] =
    _("かっこよさコンテスト");

const u8 MatsudaDebugMenuText_BeautyContest[] =
    _("うつくしさコンテスト");

const u8 gRibbonDescriptionPart1_CuteContest[] = _("かわいさコンテスト");

const u8 gRibbonDescriptionPart1_SmartContest[] = _("かしこさコンテスト");

const u8 gRibbonDescriptionPart1_ToughContest[] = _("たくましさコンテスト");

const u8 gRibbonDescriptionPart2_NormalRank[] = _("ノーマルランク　ゆうしょう！");

const u8 gRibbonDescriptionPart2_SuperRank[] = _("スーパーランク　ゆうしょう！");

const u8 gRibbonDescriptionPart2_HyperRank[] = _("ハイパーランク　ゆうしょう！");

const u8 gRibbonDescriptionPart2_MasterRank[] = _("マスターランク　ゆうしょう！");

const u8 gRibbonDescriptionPart1_Winning[] = _("バトルタワー　レベル50を");

const u8 gRibbonDescriptionPart2_Winning[] = _("かちぬいた　きねんのリボン");

const u8 gRibbonDescriptionPart1_Victory[] = _("バトルタワー　レベル100を");

const u8 gRibbonDescriptionPart2_Victory[] = _("かちぬいた　きねんのリボン");

const u8 gRibbonDescriptionPart1_Artist[] = _("ごうかな　にがおえの　モデルに");

const u8 gRibbonDescriptionPart2_Artist[] = _("なった　きねんの　リボン");

const u8 gRibbonDescriptionPart1_Effort[] = _("たくさん　どりょく　している");

const u8 gRibbonDescriptionPart2_Effort[] = _("ポケモンに　おくられる　リボン");

const u8 *const gRibbonDescriptions[][2] =
{
    { gRibbonDescriptionPart1_Champion, gRibbonDescriptionPart2_Champion },
    { MatsudaDebugMenuText_CoolContest, gRibbonDescriptionPart2_NormalRank },
    { MatsudaDebugMenuText_CoolContest, gRibbonDescriptionPart2_SuperRank },
    { MatsudaDebugMenuText_CoolContest, gRibbonDescriptionPart2_HyperRank },
    { MatsudaDebugMenuText_CoolContest, gRibbonDescriptionPart2_MasterRank },
    { MatsudaDebugMenuText_BeautyContest, gRibbonDescriptionPart2_NormalRank },
    { MatsudaDebugMenuText_BeautyContest, gRibbonDescriptionPart2_SuperRank },
    { MatsudaDebugMenuText_BeautyContest, gRibbonDescriptionPart2_HyperRank },
    { MatsudaDebugMenuText_BeautyContest, gRibbonDescriptionPart2_MasterRank },
    { gRibbonDescriptionPart1_CuteContest, gRibbonDescriptionPart2_NormalRank },
    { gRibbonDescriptionPart1_CuteContest, gRibbonDescriptionPart2_SuperRank },
    { gRibbonDescriptionPart1_CuteContest, gRibbonDescriptionPart2_HyperRank },
    { gRibbonDescriptionPart1_CuteContest, gRibbonDescriptionPart2_MasterRank },
    { gRibbonDescriptionPart1_SmartContest, gRibbonDescriptionPart2_NormalRank },
    { gRibbonDescriptionPart1_SmartContest, gRibbonDescriptionPart2_SuperRank },
    { gRibbonDescriptionPart1_SmartContest, gRibbonDescriptionPart2_HyperRank },
    { gRibbonDescriptionPart1_SmartContest, gRibbonDescriptionPart2_MasterRank },
    { gRibbonDescriptionPart1_ToughContest, gRibbonDescriptionPart2_NormalRank },
    { gRibbonDescriptionPart1_ToughContest, gRibbonDescriptionPart2_SuperRank },
    { gRibbonDescriptionPart1_ToughContest, gRibbonDescriptionPart2_HyperRank },
    { gRibbonDescriptionPart1_ToughContest, gRibbonDescriptionPart2_MasterRank },
    { gRibbonDescriptionPart1_Winning, gRibbonDescriptionPart2_Winning },
    { gRibbonDescriptionPart1_Victory, gRibbonDescriptionPart2_Victory },
    { gRibbonDescriptionPart1_Artist, gRibbonDescriptionPart2_Artist },
    { gRibbonDescriptionPart1_Effort, gRibbonDescriptionPart2_Effort },
};

const u8 gGiftRibbonDescriptionPart1_2003RegionalTourney[] = _("2003ねん　ちほう　たいかい");

const u8 gGiftRibbonDescriptionPart2_Champion[] = _("ゆうしょう　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_2003NationalTourney[] = _("2003ねん　ぜんこく　たいかい");

const u8 gGiftRibbonDescriptionPart1_2003GlobalCup[] = _("2003ねん　ワールドカップ");

const u8 gGiftRibbonDescriptionPart2_RunnerUp[] = _("じゅんゆうしょう　きねんリボン");

const u8 gGiftRibbonDescriptionPart2_Semifinalist[] = _("ベスト4　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_2004RegionalTourney[] = _("2004ねん　ちほう　たいかい");

const u8 gGiftRibbonDescriptionPart1_2004NationalTourney[] = _("2004ねん　ぜんこく　たいかい");

const u8 gGiftRibbonDescriptionPart1_2004GlobalCup[] = _("2004ねん　ワールドカップ");

const u8 gGiftRibbonDescriptionPart1_2005RegionalTourney[] = _("2005ねん　ちほう　たいかい");

const u8 gGiftRibbonDescriptionPart1_2005NationalTourney[] = _("2005ねん　ぜんこく　たいかい");

const u8 gGiftRibbonDescriptionPart1_2005GlobalCup[] = _("2005ねん　ワールドカップ");

const u8 gGiftRibbonDescriptionPart1_PokemonBattleCup[] = _("ポケモン　バトル　カップ");

const u8 gGiftRibbonDescriptionPart2_Participation[] = _("さんか　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_PokemonLeague[] = _("ポケモン　リーグ");

const u8 gGiftRibbonDescriptionPart1_AdvanceCup[] = _("アドバンス　カップ");

const u8 gGiftRibbonDescriptionPart1_PokemonTournament[] = _("ポケモンの　たいかいに");

const u8 gGiftRibbonDescriptionPart2_Participation2[] = _("さんかした　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_PokemonEvent[] = _("ポケモンの　イベントに");

const u8 gGiftRibbonDescriptionPart1_PokemonFestival[] = _("ポケモンの　おまつりに");

const u8 gGiftRibbonDescriptionPart1_DifficultyClearing[] = _("こんなんに　うちかった");

const u8 gGiftRibbonDescriptionPart2_Commemorative[] = _("きねんリボン");

const u8 gGiftRibbonDescriptionPart1_ClearingAllDifficulties[] = _("すべての　こんなんを");

const u8 gGiftRibbonDescriptionPart2_ClearingAllDifficulties[] = _("のりこえた　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_100StraightWin[] = _("100にんぬき　たっせい");

const u8 gGiftRibbonDescriptionPart1_DarknessTower[] = _("くらやみのとう　クリア");

const u8 gGiftRibbonDescriptionPart1_RedTower[] = _("くれないのとう　クリア");

const u8 gGiftRibbonDescriptionPart1_BlackironTower[] = _("くろがねのとう　クリア");

const u8 gGiftRibbonDescriptionPart1_FinalTower[] = _("さいごのとう　クリア");

const u8 gGiftRibbonDescriptionPart1_LegendMaking[] = _("でんせつを　つくった");

const u8 gGiftRibbonDescriptionPart1_PokemonCenterTokyo[] = _("ポケモンセンタートウキョー");

const u8 gGiftRibbonDescriptionPart1_PokemonCenterOsaka[] = _("ポケモンセンターオーサカ");

const u8 gGiftRibbonDescriptionPart1_PokemonCenterNagoya[] = _("ポケモンセンターナゴヤ");

const u8 gGiftRibbonDescriptionPart1_PokemonCenterNY[] = _("ポケモンセンターニューヨーク");

const u8 gGiftRibbonDescriptionPart1_SummerHolidays[] = _("なつやすみ　きねんリボン");

const u8 gGiftRibbonDescriptionPart2_EmptyString[] = _("");

const u8 gGiftRibbonDescriptionPart1_WinterHolidays[] = _("ふゆやすみ　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_SpringHolidays[] = _("はるやすみ　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_Evergreen[] = _("クリスマス　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_SpecialHoliday[] = _("きねんび　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_HardWorker[] = _("がんばった　きねんの　リボン");

const u8 gGiftRibbonDescriptionPart1_LotsOfFriends[] = _("ともだち　いっぱい　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_FullOfEnergy[] = _("げんき　いっぱい　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_LovedPokemon[] = _("だいすきな　ポケモンに");

const u8 gGiftRibbonDescriptionPart2_LovedPokemon[] = _("つけてあげる　きねんリボン");

const u8 gGiftRibbonDescriptionPart1_LoveForPokemon[] = _("ポケモンが　だいすきな　ことを");

const u8 gGiftRibbonDescriptionPart2_LoveForPokemon[] = _("しょうめいする　リボン");

const u8 *const gGiftRibbonDescriptions[][2] =
{
    { gGiftRibbonDescriptionPart1_2003RegionalTourney, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2003NationalTourney, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2003GlobalCup, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2003RegionalTourney, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2003NationalTourney, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2003GlobalCup, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2003RegionalTourney, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_2003NationalTourney, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_2003GlobalCup, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_2004RegionalTourney, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2004NationalTourney, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2004GlobalCup, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2004RegionalTourney, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2004NationalTourney, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2004GlobalCup, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2004RegionalTourney, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_2004NationalTourney, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_2004GlobalCup, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_2005RegionalTourney, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2005NationalTourney, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2005GlobalCup, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_2005RegionalTourney, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2005NationalTourney, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2005GlobalCup, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_2005RegionalTourney, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_2005NationalTourney, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_2005GlobalCup, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_PokemonBattleCup, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_PokemonBattleCup, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_PokemonBattleCup, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_PokemonBattleCup, gGiftRibbonDescriptionPart2_Participation },
    { gGiftRibbonDescriptionPart1_PokemonLeague, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_PokemonLeague, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_PokemonLeague, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_PokemonLeague, gGiftRibbonDescriptionPart2_Participation },
    { gGiftRibbonDescriptionPart1_AdvanceCup, gGiftRibbonDescriptionPart2_Champion },
    { gGiftRibbonDescriptionPart1_AdvanceCup, gGiftRibbonDescriptionPart2_RunnerUp },
    { gGiftRibbonDescriptionPart1_AdvanceCup, gGiftRibbonDescriptionPart2_Semifinalist },
    { gGiftRibbonDescriptionPart1_AdvanceCup, gGiftRibbonDescriptionPart2_Participation },
    { gGiftRibbonDescriptionPart1_PokemonTournament, gGiftRibbonDescriptionPart2_Participation2 },
    { gGiftRibbonDescriptionPart1_PokemonEvent, gGiftRibbonDescriptionPart2_Participation2 },
    { gGiftRibbonDescriptionPart1_PokemonFestival, gGiftRibbonDescriptionPart2_Participation2 },
    { gGiftRibbonDescriptionPart1_DifficultyClearing, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_ClearingAllDifficulties, gGiftRibbonDescriptionPart2_ClearingAllDifficulties },
    { gGiftRibbonDescriptionPart1_100StraightWin, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_DarknessTower, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_RedTower, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_BlackironTower, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_FinalTower, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_LegendMaking, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_PokemonCenterTokyo, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_PokemonCenterOsaka, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_PokemonCenterNagoya, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_PokemonCenterNY, gGiftRibbonDescriptionPart2_Commemorative },
    { gGiftRibbonDescriptionPart1_SummerHolidays, gGiftRibbonDescriptionPart2_EmptyString },
    { gGiftRibbonDescriptionPart1_WinterHolidays, gGiftRibbonDescriptionPart2_EmptyString },
    { gGiftRibbonDescriptionPart1_SpringHolidays, gGiftRibbonDescriptionPart2_EmptyString },
    { gGiftRibbonDescriptionPart1_Evergreen, gGiftRibbonDescriptionPart2_EmptyString },
    { gGiftRibbonDescriptionPart1_SpecialHoliday, gGiftRibbonDescriptionPart2_EmptyString },
    { gGiftRibbonDescriptionPart1_HardWorker, gGiftRibbonDescriptionPart2_EmptyString },
    { gGiftRibbonDescriptionPart1_LotsOfFriends, gGiftRibbonDescriptionPart2_EmptyString },
    { gGiftRibbonDescriptionPart1_FullOfEnergy, gGiftRibbonDescriptionPart2_EmptyString },
    { gGiftRibbonDescriptionPart1_LovedPokemon, gGiftRibbonDescriptionPart2_LovedPokemon },
    { gGiftRibbonDescriptionPart1_LoveForPokemon, gGiftRibbonDescriptionPart2_LoveForPokemon },
};

const u8 sTrainerEyeDescriptionText000[] = _("やさしい　きもちに　しちゃう");

const u8 sTrainerEyeDescriptionText001[] = _("いい　においの　くさポケモン");

const u8 sTrainerEyeDescriptionText002[] = _("よい　かおりが　こころと");

const u8 sTrainerEyeDescriptionText003[] = _("からだを　けんこうに　します！");

const u8 sTrainerEyeDescriptionText004[] = _("ちからおしが　しんじょう！");

const u8 sTrainerEyeDescriptionText005[] = _("ごっつい　いわポケモン！");

const u8 sTrainerEyeDescriptionText006[] = _("こだいの　ロマンを　もとめて");

const u8 sTrainerEyeDescriptionText007[] = _("とうざいなんぼく　どこへでも！");

const u8 sTrainerEyeDescriptionText008[] = _("がんばりまーす！");

const u8 sTrainerEyeDescriptionText009[] = _("およぎが　じょうずな　ポケモン");

const u8 sTrainerEyeDescriptionText010[] = _("うきわが　なくても");

const u8 sTrainerEyeDescriptionText011[] = _("およげるように　なりたいなー");

const u8 sTrainerEyeDescriptionText012[] = _("よく　わからないけど　がんばる");

const u8 sTrainerEyeDescriptionText013[] = _("みずポケモンは　ともだち！");

const u8 sTrainerEyeDescriptionText014[] = _("およげない　わけじゃ　ないよ！");

const u8 sTrainerEyeDescriptionText015[] = _("うきわが　すき　なんだよ！");

const u8 sTrainerEyeDescriptionText016[] = _("やくわり　ぶんたん　してるわ");

const u8 sTrainerEyeDescriptionText017[] = _("なかの　いい　ポケモンよ！");

const u8 sTrainerEyeDescriptionText018[] = _("きょうだい　なかよく");

const u8 sTrainerEyeDescriptionText019[] = _("ポケモン　たのしく　ねっ！");

const u8 sTrainerEyeDescriptionText020[] = _("あいての　じゃくてんを　せめる");

const u8 sTrainerEyeDescriptionText021[] = _("バランスが　いのちよ！");

const u8 sTrainerEyeDescriptionText022[] = _("めざすは　ポケモンチャンピオン");

const u8 sTrainerEyeDescriptionText023[] = _("あきらめないわよ！");

const u8 sTrainerEyeDescriptionText024[] = _("あいてが　いやがる　たたかい");

const u8 sTrainerEyeDescriptionText025[] = _("タイプに　こだわらず　なんでも");

const u8 sTrainerEyeDescriptionText026[] = _("トレーナーズ　スクールの");

const u8 sTrainerEyeDescriptionText027[] = _("ゆうとうせい　なんだよ");

const u8 sTrainerEyeDescriptionText028[] = _("じわりじわりと　くるしめます");

const u8 sTrainerEyeDescriptionText029[] = _("よるに　であうと　こわいです");

const u8 sTrainerEyeDescriptionText030[] = _("ほかの　ひとには　みえない");

const u8 sTrainerEyeDescriptionText031[] = _("モノが　みえてしまうの……");

const u8 sTrainerEyeDescriptionText032[] = _("かてば　いいのでしょう？");

const u8 sTrainerEyeDescriptionText033[] = _("ゴージャスタイプよ！");

const u8 sTrainerEyeDescriptionText034[] = _("いえには　ポケモンせんようの");

const u8 sTrainerEyeDescriptionText035[] = _("プールが　ありますのよ");

const u8 sTrainerEyeDescriptionText036[] = _("まどわせちゃうわよ");

const u8 sTrainerEyeDescriptionText037[] = _("かわいいわよ");

const u8 sTrainerEyeDescriptionText038[] = _("サファリゾーン　だいすき！");

const u8 sTrainerEyeDescriptionText039[] = _("つい　あしを　はこんじゃう");

const u8 sTrainerEyeDescriptionText040[] = _("さくせんなんて　ひつようないぜ");

const u8 sTrainerEyeDescriptionText041[] = _("おかねを　かけて　そだてたよ！");

const u8 sTrainerEyeDescriptionText042[] = _("おかねもちの　ボクだから");

const u8 sTrainerEyeDescriptionText043[] = _("ポケモン　ベッドで　ねてるのさ");

const u8 sTrainerEyeDescriptionText044[] = _("パワーで　ねじふせる……");

const u8 sTrainerEyeDescriptionText045[] = _("てつやして　てにいれた……");

const u8 sTrainerEyeDescriptionText046[] = _("おおきくて　たくましい");

const u8 sTrainerEyeDescriptionText047[] = _("ポケモンが　さいこう……");

const u8 sTrainerEyeDescriptionText048[] = _("ぜんりょくで　ぶつかる！");

const u8 sTrainerEyeDescriptionText049[] = _("いかした　みずタイプ");

const u8 sTrainerEyeDescriptionText050[] = _("およげない　ときには");

const u8 sTrainerEyeDescriptionText051[] = _("きんトレ　やってるぜ！");

const u8 sTrainerEyeDescriptionText052[] = _("だげきワザで　がんがん！");

const u8 sTrainerEyeDescriptionText053[] = _("かくとうタイプ");

const u8 sTrainerEyeDescriptionText054[] = _("じまん　じゃないけど");

const u8 sTrainerEyeDescriptionText055[] = _("かわら10まい　われるぜ！");

const u8 sTrainerEyeDescriptionText056[] = _("ビリビリ　しびれさせるゼ！");

const u8 sTrainerEyeDescriptionText057[] = _("でんきの　ちからを　みせるゼ！");

const u8 sTrainerEyeDescriptionText058[] = _("ぼくの　こころの　メロディで");

const u8 sTrainerEyeDescriptionText059[] = _("みんなを　なかせてみたいよ");

const u8 sTrainerEyeDescriptionText060[] = _("ほのおで　すべて　やきつくす！");

const u8 sTrainerEyeDescriptionText061[] = _("やけどしそうな　ポケモン");

const u8 sTrainerEyeDescriptionText062[] = _("キャンプファイヤーの　ときは");

const u8 sTrainerEyeDescriptionText063[] = _("ひを　けす　みずを　わすれるな");

const u8 sTrainerEyeDescriptionText064[] = _("ねばって　ねばって　ねばる！");

const u8 sTrainerEyeDescriptionText065[] = _("どんな　ポケモンでも　そだてる");

const u8 sTrainerEyeDescriptionText066[] = _("しぜんの　なかで　そだてた");

const u8 sTrainerEyeDescriptionText067[] = _("ポケモンは　つよくなるよ！");

const u8 sTrainerEyeDescriptionText068[] = _("ふうふの　あいで　かつのよ");

const u8 sTrainerEyeDescriptionText069[] = _("ながねん　いっしょの　ポケモン");

const u8 sTrainerEyeDescriptionText070[] = _("けっこんして　50ねん");

const u8 sTrainerEyeDescriptionText071[] = _("ポケモン　そだてまくりじゃよ");

const u8 sTrainerEyeDescriptionText072[] = _("たたみかける　ような　こうげき");

const u8 sTrainerEyeDescriptionText073[] = _("むしポケモンって　かっこいいぜ");

const u8 sTrainerEyeDescriptionText074[] = _("まいにち……　もりに　はいって");

const u8 sTrainerEyeDescriptionText075[] = _("むしポケモン　つかまえる……");

const u8 sTrainerEyeDescriptionText076[] = _("あいてを　ほんろう　させる");

const u8 sTrainerEyeDescriptionText077[] = _("ふしぎな　ちからを　もつ　ヤツ");

const u8 sTrainerEyeDescriptionText078[] = _("おまえの　かんがえは");

const u8 sTrainerEyeDescriptionText079[] = _("すべて　おみとおしだ！");

const u8 sTrainerEyeDescriptionText080[] = _("フルパワーで　たたかう");

const u8 sTrainerEyeDescriptionText081[] = _("ナゾの　おおい　ポケモン");

const u8 sTrainerEyeDescriptionText082[] = _("ほんと　いうと　わたし");

const u8 sTrainerEyeDescriptionText083[] = _("テレパシーで　はなしてたの");

const u8 sTrainerEyeDescriptionText084[] = _("あわてず　さわがず");

const u8 sTrainerEyeDescriptionText085[] = _("きひん　あふれる　ポケモン");

const u8 sTrainerEyeDescriptionText086[] = _("がいこくの　おみやげで");

const u8 sTrainerEyeDescriptionText087[] = _("まいにちの　ティータイムです");

const u8 sTrainerEyeDescriptionText088[] = _("あたまを　つかって　たたかうよ");

const u8 sTrainerEyeDescriptionText089[] = _("ポケモンは　なんでも　すき！");

const u8 sTrainerEyeDescriptionText090[] = _("テストで　いいてん　とると");

const u8 sTrainerEyeDescriptionText091[] = _("パパが　おこづかい　くれるの！");

const u8 sTrainerEyeDescriptionText092[] = _("ちしきなら　まけないぜ！");

const u8 sTrainerEyeDescriptionText093[] = _("かしこそうな　ポケモン！");

const u8 sTrainerEyeDescriptionText094[] = _("しょうらいは　ポケモンの");

const u8 sTrainerEyeDescriptionText095[] = _("けんきゅうしゃに　なりたい！");

const u8 sTrainerEyeDescriptionText096[] = _("ふたりで　そうだん！");

const u8 sTrainerEyeDescriptionText097[] = _("ふたりが　すきな　ポケモン！");

const u8 sTrainerEyeDescriptionText098[] = _("わたしたち　ポケモンクラブの");

const u8 sTrainerEyeDescriptionText099[] = _("センパイと　コウハイでーす！");

const u8 sTrainerEyeDescriptionText100[] = _("がんばれ　ポケモンちゃん！");

const u8 sTrainerEyeDescriptionText101[] = _("すき　きらいは　なしよ");

const u8 sTrainerEyeDescriptionText102[] = _("ゆうはんの　かいもの　ついでに");

const u8 sTrainerEyeDescriptionText103[] = _("ひとしょうぶ　してますの");

const u8 sTrainerEyeDescriptionText104[] = _("あいじょうで　しょうぶ！");

const u8 sTrainerEyeDescriptionText105[] = _("あいを　そそいだ　ポケモン");

const u8 sTrainerEyeDescriptionText106[] = _("ポケモンと　しんらいかんけいを");

const u8 sTrainerEyeDescriptionText107[] = _("きずく　ことが　だいじだよ！");

const u8 sTrainerEyeDescriptionText108[] = _("おぬしの　こうげきは　みきった");

const u8 sTrainerEyeDescriptionText109[] = _("かくとうの　おうぎを　みよ！　");

const u8 sTrainerEyeDescriptionText110[] = _("わかいもんには　まだまだ");

const u8 sTrainerEyeDescriptionText111[] = _("まけてられんわ！");

const u8 sTrainerEyeDescriptionText112[] = _("ぼうぎょ　しつつ　こうげき！");

const u8 sTrainerEyeDescriptionText113[] = _("かくとうタイプ　じゃよ");

const u8 sTrainerEyeDescriptionText114[] = _("としよりには　としよりなりの");

const u8 sTrainerEyeDescriptionText115[] = _("たたかいかたが　あるのじゃ");

const u8 sTrainerEyeDescriptionText116[] = _("できること　やってやるぜ！");

const u8 sTrainerEyeDescriptionText117[] = _("いろんな　タイプで　しょうぶ");

const u8 sTrainerEyeDescriptionText118[] = _("ジムリーダーに　かつまで");

const u8 sTrainerEyeDescriptionText119[] = _("がんばるぜ！");

const u8 sTrainerEyeDescriptionText120[] = _("じっくり　たたかう！");

const u8 sTrainerEyeDescriptionText121[] = _("みずポケモンで　しょうぶ！");

const u8 sTrainerEyeDescriptionText122[] = _("あんなに　でっかい　ポケモンを");

const u8 sTrainerEyeDescriptionText123[] = _("つったのは　せかいで　オレだけ");

const u8 sTrainerEyeDescriptionText124[] = _("ぼうぎょを　だいじに");

const u8 sTrainerEyeDescriptionText125[] = _("わたしの　ポケモンは　カチカチ");

const u8 sTrainerEyeDescriptionText126[] = _("ダイエットの　つもりだったのに");

const u8 sTrainerEyeDescriptionText127[] = _("たのしくて　のめりこんじゃった");

const u8 sTrainerEyeDescriptionText128[] = _("おして　おしまくる　さくせん！");

const u8 sTrainerEyeDescriptionText129[] = _("はがねの　つよさを　みせてやる");

const u8 sTrainerEyeDescriptionText130[] = _("あせを　かいたら　こまめに");

const u8 sTrainerEyeDescriptionText131[] = _("すいぶんを　ほきゅうしよう！");

const u8 sTrainerEyeDescriptionText132[] = _("ちのりを　りようする");

const u8 sTrainerEyeDescriptionText133[] = _("みずタイプ　ばんざい！");

const u8 sTrainerEyeDescriptionText134[] = _("みずあそび　している");

const u8 sTrainerEyeDescriptionText135[] = _("かいパンやろうには　まけないぜ");

const u8 sTrainerEyeDescriptionText136[] = _("がんがん　せめまくる！");

const u8 sTrainerEyeDescriptionText137[] = _("みずポケモン　さいこう！");

const u8 sTrainerEyeDescriptionText138[] = _("まいにち　10キロは");

const u8 sTrainerEyeDescriptionText139[] = _("およいでいるわね！");

const u8 sTrainerEyeDescriptionText140[] = _("スピード　いのち！");

const u8 sTrainerEyeDescriptionText141[] = _("すばやい　ポケモンを　つかう");

const u8 sTrainerEyeDescriptionText142[] = _("マラソンは　じぶんとの");

const u8 sTrainerEyeDescriptionText143[] = _("たたかい　なのよ！");

const u8 sTrainerEyeDescriptionText144[] = _("あいてより　さきに　こうげき！");

const u8 sTrainerEyeDescriptionText145[] = _("いい　はしりをする　ポケモン");

const u8 sTrainerEyeDescriptionText146[] = _("はしりつづけていると");

const u8 sTrainerEyeDescriptionText147[] = _("かぜに　なれるのさ……！");

const u8 sTrainerEyeDescriptionText148[] = _("ポケモンの　パワーが　すべて！");

const u8 sTrainerEyeDescriptionText149[] = _("ドラゴンの　つよさを　みろ！");

const u8 sTrainerEyeDescriptionText150[] = _("いつか　さいきょうでんせつを");

const u8 sTrainerEyeDescriptionText151[] = _("つくってやるぜ！");

const u8 sTrainerEyeDescriptionText152[] = _("おれの　テクニック　みせてやる");

const u8 sTrainerEyeDescriptionText153[] = _("とりポケの　かれいなる　まい！");

const u8 sTrainerEyeDescriptionText154[] = _("とりポケよ　おれの　きもち");

const u8 sTrainerEyeDescriptionText155[] = _("あのこに　とどけておくれ");

const u8 sTrainerEyeDescriptionText156[] = _("どく　こうげきで　くるしめる");

const u8 sTrainerEyeDescriptionText157[] = _("どくどくしい　ポケモン");

const u8 sTrainerEyeDescriptionText158[] = _("にんじゃに　なるため");

const u8 sTrainerEyeDescriptionText159[] = _("まいにち　しゅぎょうで　ござる");

const u8 sTrainerEyeDescriptionText160[] = _("せんてひっしょうよ！");

const u8 sTrainerEyeDescriptionText161[] = _("すばやい　かくとうタイプ");

const u8 sTrainerEyeDescriptionText162[] = _("ポケモンで　まけたら");

const u8 sTrainerEyeDescriptionText163[] = _("あたしが　たたかっちゃう！");

const u8 sTrainerEyeDescriptionText164[] = _("がんばれ　わたしの　ポケモン！");

const u8 sTrainerEyeDescriptionText165[] = _("なんでも　そだてるわよ！");

const u8 sTrainerEyeDescriptionText166[] = _("しがいせんは　おはだの　てき");

const u8 sTrainerEyeDescriptionText167[] = _("ようじん　しなくちゃね！");

const u8 sTrainerEyeDescriptionText168[] = _("ようしゃ　しないわよ！");

const u8 sTrainerEyeDescriptionText169[] = _("かわいい　みずポケモン");

const u8 sTrainerEyeDescriptionText170[] = _("ファンが　おおくて　こまるわ");

const u8 sTrainerEyeDescriptionText171[] = _("テレビの　しゅざいも　うけたし");

const u8 sTrainerEyeDescriptionText172[] = _("いろいろ　かんがえてるのよ");

const u8 sTrainerEyeDescriptionText173[] = _("ポケモンは　みんな　すき");

const u8 sTrainerEyeDescriptionText174[] = _("あの　おかの　むこうには");

const u8 sTrainerEyeDescriptionText175[] = _("なにが　あるのかしら……？");

const u8 sTrainerEyeDescriptionText176[] = _("いっしょに　たたかうの！");

const u8 sTrainerEyeDescriptionText177[] = _("いっしょに　そだててるの！");

const u8 sTrainerEyeDescriptionText178[] = _("すきな　ポケモンは　おなじでも");

const u8 sTrainerEyeDescriptionText179[] = _("デザートの　このみは　ちがうよ");

const u8 sTrainerEyeDescriptionText180[] = _("ちからで　おしまくるぜ");

const u8 sTrainerEyeDescriptionText181[] = _("みずと　かくとうタイプ");

const u8 sTrainerEyeDescriptionText182[] = _("うみの　おとこは　きが　あらい");

const u8 sTrainerEyeDescriptionText183[] = _("もんく　あるか　こらー！");

const u8 sTrainerEyeDescriptionText184[] = _("ポケモンを　キズつけないように");

const u8 sTrainerEyeDescriptionText185[] = _("めずらしい　ポケモン　だいすき");

const u8 sTrainerEyeDescriptionText186[] = _("せかいじゅうの　めずらしい");

const u8 sTrainerEyeDescriptionText187[] = _("ポケモンを　てにいれたい！");

const u8 sTrainerEyeDescriptionText188[] = _("つよきで　たたかいます");

const u8 sTrainerEyeDescriptionText189[] = _("ポケモンは　じぶんの　こども");

const u8 sTrainerEyeDescriptionText190[] = _("ポケモンを　そだてる　コツは");

const u8 sTrainerEyeDescriptionText191[] = _("ちしきと　あいじょうよ！");

const u8 sTrainerEyeDescriptionText192[] = _("がんがん　おします！");

const u8 sTrainerEyeDescriptionText193[] = _("なんでも　そだてる");

const u8 sTrainerEyeDescriptionText194[] = _("ポロックを　たくさん　あたえて");

const u8 sTrainerEyeDescriptionText195[] = _("コンテストも　ねらってます");

const u8 sTrainerEyeDescriptionText196[] = _("ポケモンの　ちからを　しんじる");

const u8 sTrainerEyeDescriptionText197[] = _("つよい　ポケモンが　すき");

const u8 sTrainerEyeDescriptionText198[] = _("ポケモンと　いっしょに");

const u8 sTrainerEyeDescriptionText199[] = _("きゅうじょくんれんを　してるの");

const u8 sTrainerEyeDescriptionText200[] = _("たたみかける　ような　こうげき");

const u8 sTrainerEyeDescriptionText201[] = _("いろんな　タイプで　しょうぶ");

const u8 sTrainerEyeDescriptionText202[] = _("しぜんを　こわす　やからは");

const u8 sTrainerEyeDescriptionText203[] = _("ぜったいに　ゆるさない！");

const u8 sTrainerEyeDescriptionText204[] = _("こんじょう　みせちゃう！");

const u8 sTrainerEyeDescriptionText205[] = _("かわいい　ポケモン　だいすき！");

const u8 sTrainerEyeDescriptionText206[] = _("たたかった　あとは　ポケモンと");

const u8 sTrainerEyeDescriptionText207[] = _("おふろに　はいりまーす");

const u8 sTrainerEyeDescriptionText208[] = _("すばやく　こうげきだ！");

const u8 sTrainerEyeDescriptionText209[] = _("むしタイプが　いちばん！");

const u8 sTrainerEyeDescriptionText210[] = _("むしポケモンを　つかまえるなら");

const u8 sTrainerEyeDescriptionText211[] = _("あさはやく　おきないとね");

const u8 sTrainerEyeDescriptionText212[] = _("パワーで　しょうぶ！");

const u8 sTrainerEyeDescriptionText213[] = _("かたい　からだの　ポケモン！");

const u8 sTrainerEyeDescriptionText214[] = _("きょうの　とざんの　ために");

const u8 sTrainerEyeDescriptionText215[] = _("ひとつきまえから　けいかく");

const u8 sTrainerEyeDescriptionText216[] = _("ラブラブさくせん！");

const u8 sTrainerEyeDescriptionText217[] = _("ラブラブ　ポケモン！");

const u8 sTrainerEyeDescriptionText218[] = _("わたしたち　ラブラブ！");

const u8 sTrainerEyeDescriptionText219[] = _("えいえんに　ラブラブ！");

const u8 sTrainerEyeDescriptionText220[] = _("きもちを　すべて　だしきります");

const u8 sTrainerEyeDescriptionText221[] = _("はじめて　つかまえた　ポケモン");

const u8 sTrainerEyeDescriptionText222[] = _("ぼくと　ポケモンは");

const u8 sTrainerEyeDescriptionText223[] = _("いっしょに　つよくなったんです");

const u8 sTrainerEyeDescriptionText224[] = _("いわタイプ　パワーで　こうげき");

const u8 sTrainerEyeDescriptionText225[] = _("がっしり　タイプが　いいですね");

const u8 sTrainerEyeDescriptionText226[] = _("たたかうことで　ポケモンの");

const u8 sTrainerEyeDescriptionText227[] = _("すべてを　しりたいのです");

const u8 sTrainerEyeDescriptionText228[] = _("ちょくせつ　だげきが　とくい");

const u8 sTrainerEyeDescriptionText229[] = _("かくとう　ポケモン　いのち！");

const u8 sTrainerEyeDescriptionText230[] = _("せかいの　ビッグウェーブが");

const u8 sTrainerEyeDescriptionText231[] = _("オレを　よんでいるぜ！");

const u8 sTrainerEyeDescriptionText232[] = _("ビリビリ　しびれ　させる");

const u8 sTrainerEyeDescriptionText233[] = _("でんきの　パワーを　くらえ！");

const u8 sTrainerEyeDescriptionText234[] = _("わっはははは！　けんこうの");

const u8 sTrainerEyeDescriptionText235[] = _("ひけつは　とにかく　わらうこと");

const u8 sTrainerEyeDescriptionText236[] = _("つよきに　せめる");

const u8 sTrainerEyeDescriptionText237[] = _("もえろ　じょうねつの　ほのお！");

const u8 sTrainerEyeDescriptionText238[] = _("いちにちの　つかれは");

const u8 sTrainerEyeDescriptionText239[] = _("おんせんで　スッキリ！");

const u8 sTrainerEyeDescriptionText240[] = _("りんきおうへんに　たたかう");

const u8 sTrainerEyeDescriptionText241[] = _("バランスよく　そだてている");

const u8 sTrainerEyeDescriptionText242[] = _("ポケモン　ひとすじ……");

const u8 sTrainerEyeDescriptionText243[] = _("この　みちは　きびしい……");

const u8 sTrainerEyeDescriptionText244[] = _("スピードを　いかして　たたかう");

const u8 sTrainerEyeDescriptionText245[] = _("かれいに　そらを　まう！");

const u8 sTrainerEyeDescriptionText246[] = _("わたしには　かぜの");

const u8 sTrainerEyeDescriptionText247[] = _("ながれが　みえるのよ");

const u8 sTrainerEyeDescriptionText248[] = _("ふたりで　きょうりょく！");

const u8 sTrainerEyeDescriptionText249[] = _("いつも　なかよしの　ポケモン！");

const u8 sTrainerEyeDescriptionText250[] = _("おたがいの　こころが　わかる");

const u8 sTrainerEyeDescriptionText251[] = _("あいての　こころも　わかる");

const u8 sTrainerEyeDescriptionText252[] = _("つつしんで　おあいて　します");

const u8 sTrainerEyeDescriptionText253[] = _("ゆうがな　ポケモンが　すき");

const u8 sTrainerEyeDescriptionText254[] = _("みずの　イリュージョン");

const u8 sTrainerEyeDescriptionText255[] = _("かれいな　わたしに　ふさわしい");

const u8 sTrainerEyeDescriptionText256[] = _("ぼうぎょ　よりも　こうげき！");

const u8 sTrainerEyeDescriptionText257[] = _("あくの　びがく！");

const u8 sTrainerEyeDescriptionText258[] = _("なんだ　かんだ　いっても");

const u8 sTrainerEyeDescriptionText259[] = _("つよけりゃ　いいだろ？");

const u8 sTrainerEyeDescriptionText260[] = _("あいてを　まどわせて　たたかう");

const u8 sTrainerEyeDescriptionText261[] = _("つかみどころ　ありません");

const u8 sTrainerEyeDescriptionText262[] = _("おくりびやまの　おばあちゃん");

const u8 sTrainerEyeDescriptionText263[] = _("げんきに　している　かしら？");

const u8 sTrainerEyeDescriptionText264[] = _("どうぐを　くしして　たたかう");

const u8 sTrainerEyeDescriptionText265[] = _("ひょうてんかの　じょうねつ！");

const u8 sTrainerEyeDescriptionText266[] = _("あたたかい　とち　だからこそ");

const u8 sTrainerEyeDescriptionText267[] = _("こおりタイプが　きたえられる！");

const u8 sTrainerEyeDescriptionText268[] = _("たかい　のうりょくで　せめる！");

const u8 sTrainerEyeDescriptionText269[] = _("ドラゴンタイプの　そこぢから！");

const u8 sTrainerEyeDescriptionText270[] = _("ポケモンと　わかりあうために");

const u8 sTrainerEyeDescriptionText271[] = _("きょうも　たたかいつづける……");

const u8 sTrainerEyeDescriptionText272[] = _("あいての　じゃくてんを　つく！");

const u8 sTrainerEyeDescriptionText273[] = _("さいきょうの　はがねポケモン");

const u8 sTrainerEyeDescriptionText274[] = _("けっきょく　ボクが　いちばん");

const u8 sTrainerEyeDescriptionText275[] = _("つよくて　すごいんだよね");

const u8 sTrainerEyeDescriptionPadding[3] = { 0 };

const u8 *const gTrainerEyeDescriptions[] =
{
    sTrainerEyeDescriptionText000,
    sTrainerEyeDescriptionText004,
    sTrainerEyeDescriptionText008,
    sTrainerEyeDescriptionText012,
    sTrainerEyeDescriptionText016,
    sTrainerEyeDescriptionText020,
    sTrainerEyeDescriptionText024,
    sTrainerEyeDescriptionText028,
    sTrainerEyeDescriptionText032,
    sTrainerEyeDescriptionText036,
    sTrainerEyeDescriptionText040,
    sTrainerEyeDescriptionText044,
    sTrainerEyeDescriptionText048,
    sTrainerEyeDescriptionText052,
    sTrainerEyeDescriptionText056,
    sTrainerEyeDescriptionText060,
    sTrainerEyeDescriptionText064,
    sTrainerEyeDescriptionText068,
    sTrainerEyeDescriptionText072,
    sTrainerEyeDescriptionText076,
    sTrainerEyeDescriptionText080,
    sTrainerEyeDescriptionText084,
    sTrainerEyeDescriptionText088,
    sTrainerEyeDescriptionText092,
    sTrainerEyeDescriptionText096,
    sTrainerEyeDescriptionText100,
    sTrainerEyeDescriptionText104,
    sTrainerEyeDescriptionText108,
    sTrainerEyeDescriptionText112,
    sTrainerEyeDescriptionText116,
    sTrainerEyeDescriptionText120,
    sTrainerEyeDescriptionText124,
    sTrainerEyeDescriptionText128,
    sTrainerEyeDescriptionText132,
    sTrainerEyeDescriptionText136,
    sTrainerEyeDescriptionText140,
    sTrainerEyeDescriptionText144,
    sTrainerEyeDescriptionText148,
    sTrainerEyeDescriptionText152,
    sTrainerEyeDescriptionText156,
    sTrainerEyeDescriptionText160,
    sTrainerEyeDescriptionText164,
    sTrainerEyeDescriptionText168,
    sTrainerEyeDescriptionText172,
    sTrainerEyeDescriptionText176,
    sTrainerEyeDescriptionText180,
    sTrainerEyeDescriptionText184,
    sTrainerEyeDescriptionText188,
    sTrainerEyeDescriptionText192,
    sTrainerEyeDescriptionText196,
    sTrainerEyeDescriptionText200,
    sTrainerEyeDescriptionText204,
    sTrainerEyeDescriptionText208,
    sTrainerEyeDescriptionText212,
    sTrainerEyeDescriptionText216,
    sTrainerEyeDescriptionText220,
    sTrainerEyeDescriptionText224,
    sTrainerEyeDescriptionText228,
    sTrainerEyeDescriptionText232,
    sTrainerEyeDescriptionText236,
    sTrainerEyeDescriptionText240,
    sTrainerEyeDescriptionText244,
    sTrainerEyeDescriptionText248,
    sTrainerEyeDescriptionText252,
    sTrainerEyeDescriptionText256,
    sTrainerEyeDescriptionText260,
    sTrainerEyeDescriptionText264,
    sTrainerEyeDescriptionText268,
    sTrainerEyeDescriptionText272,
};

struct PokenavInit
{
    u8 filler0[0x6DDC];
    s8 mainMenuCursorPos;
    u8 filler1[0x6E95 - 0x6DDD];
    u8 needUpdateVideoRegs;
    u8 filler2[0x876C - 0x6E96];
    void *portraitSprite;
    u8 filler3[0x882C - 0x8770];
    u8 playerPartyCount;
    u8 filler4[0x8FF4 - 0x882D];
    u8 conditions[4][5];
    struct UnkPokenav11 savedPositions[4][5];
    u8 filler5[0x9348 - 0x9058];
    u8 needsDraw;
    u8 filler6[0xCED4 - 0x9349];
    void *trainerEyesPortraitSprite;
};

#define gPokenavInit ((struct PokenavInit *)gSharedMem)

extern const struct OamData gOamData_AffineOff_ObjNormal_64x32;
extern const struct OamData gOamData_AffineOff_ObjNormal_16x16_8;
extern const u8 gTVRecentHappeningsTextGroup[];
#define sPokenavMenuOptionOam gOamData_AffineOff_ObjNormal_64x32

extern const u8 *const gPokenavTileBufferPtr;

extern const u8 gPokenavExtraPalette01[];

extern const u8 gPokenavExtraGfx01[];

extern const u8 gPokenavExtraTilemap01[];

extern const u16 gPokenavExtraPalette02[];

extern const u8 gPokenavExtraGfx02[];

extern const u8 gPokenavExtraTilemap02[];

extern const u16 gPokenavExtraPalette03[];

extern const u16 gPokenavExtraPalette04[];

extern const u16 gPokenavExtraTilemap03[];

extern const u8 gPokenavExtraTilemap04[];

extern const u8 sPokenavSummaryTilemap[];

extern const u16 gPokenavExtraPalette06[];

extern const u16 gPokenavExtraTilemap05[];

extern const u8 gPokenavExtraPalette09[];

extern const u8 gPokenavExtraGfx03[];

extern const u8 sPokenavSmallBlitSource[][4];

extern const u16 gPokenavExtraTilemap06[];
extern const u8 gPokenavRibbonsHalfGfx[];

extern const u8 gPokenavOutlinePalette[];

extern const u8 gPokenavOutlineTiles[];

#include "data/region_map/city_map_tilemaps.h"

extern const u8 *const gPokenavMainMenuTextPointers[];

extern const u8 *const gPokenavPartyMenuTextPointers[];

extern const u8 *const gPokenavConditionMenuTextPointers[];

#include "data/region_map/city_map_entries.h"

void Pokenav_StateFunc052(u16, u16);
void Pokenav_StateFunc053(u16, u16);

extern void (*const gPokenavMenuActionFunctions[])(u16, u16);

extern const u16 gPokenavIconPalette[];

extern const u8 gPokenavPokeballTiles[];

extern const u16 gPokenavSparkle_Pal[];

extern const u8 gPokenavUpDownArrows_Gfx[];

extern const u8 gPokenavExtraTilemap07[];
extern const u8 gPokenavMiscIconGfx[];

extern const u16 gPokenavRibbonPalettes[][16];

extern const u8 gPokenavRibbonsFullGfx[];

extern const u16 PokenavBlueLightPalette[];

extern const u8 PokenavBlueLightTiles[];

extern const u16 gPokenavTrainerEyesPalette[];

extern const u16 gPokenavWindowBlendAlphaTable[];

extern const struct OamData sPokenavSpinningOam;

extern const union AnimCmd *const sPokenavSpinningAnimTable[];

extern const union AffineAnimCmd sPokenavSpinningAffineAnim[];

extern const union AffineAnimCmd *const sPokenavSpinningAffineAnimTable[];

extern const struct SpriteTemplate sPokenavSpinningSpriteTemplate;

// sizeof(PokenavBlueLightTiles) ?
extern const struct SpriteSheet gSpriteSheet_PokenavBlueLight;

extern const struct SpritePalette gSpritePalette_PokenavBlueLight;

extern const struct OamData sPokenavMainMenuNavOam;

void Pokenav_StateFunc105(struct Sprite *);

extern const struct SpriteTemplate sPokenavMainMenuNavSpriteTemplate;

extern const u16 gPokenavMenuOptions3_Pal[];
extern const u16 gPokenavCondition5_Pal[];

extern const struct SpritePalette gPokenavMenuOptionsSpritePalettes[];

extern const union AnimCmd sPokenavMenuOptionFrame00[];

extern const union AnimCmd sPokenavMenuOptionFrame01[];

extern const union AnimCmd sPokenavMenuOptionFrame02[];

extern const union AnimCmd *const sPokenavMenuOptionAnimTable[];

void Pokenav_StateFunc110(struct Sprite *);

extern const struct SpriteTemplate sPokenavMenuOptionSpriteTemplate;

extern const struct SpriteTemplate sPokenavMenuOptionAltSpriteTemplate;

extern const struct OamData sPokenavConditionTabOam;

extern const union AnimCmd sPokenavConditionTabFrame00[];

extern const union AnimCmd sPokenavConditionTabFrame01[];

extern const union AnimCmd *const sPokenavConditionTabAnimTable[];

extern const struct SpriteTemplate sPokenavConditionTabSpriteTemplate;

extern const struct SpriteTemplate sPokenavConditionTabAltSpriteTemplate;

extern const struct OamData sPokenavScrollIndicatorOam;

extern const struct SpriteSheet gPokenavScrollIndicatorSpriteSheet;

void Pokenav_StateFunc119(struct Sprite *);

extern const struct SpriteTemplate sPokenavScrollIndicatorSpriteTemplate;

extern const struct SpritePalette gPokenavScrollIndicatorSpritePalette;

extern const u8 gPokenavArrow_Gfx[];

extern const struct SpriteSheet gPokenavArrowSpriteSheets[];

extern const u16 gPokenavArrowsPalette[];

extern const struct SpritePalette gPokenavArrowSpritePalette;

extern const struct OamData sPokenavSmallArrowOam;

void Pokenav_StateFunc127(struct Sprite *);

extern const struct SpriteTemplate sPokenavSmallArrowSpriteTemplate;

extern const union AnimCmd sPokenavSmallArrowFrame00[];

extern const union AnimCmd sPokenavSmallArrowFrame01[];

extern const union AnimCmd *const sPokenavSmallArrowAnimTable[];

extern const struct OamData sPokenavUpDownArrowOam;

void Pokenav_StateFunc128(struct Sprite *);

extern const struct SpriteTemplate sPokenavUpDownArrowSpriteTemplate;

extern const union AnimCmd sPokenavConditionBallFrame00[];

extern const union AnimCmd sPokenavConditionBallFrame01[];

extern const union AnimCmd *const sPokenavConditionBallAnimTable[];

extern const u8 gPokenavConditionMenuCancel_Gfx[];

extern const struct SpriteSheet gPokenavConditionSpriteSheets[];

extern const u16 gPokenavConditionPokeball_Pal[];
extern const u16 gPokenavCondition4_Pal[];

extern const struct SpritePalette gPokenavConditionSpritePalettes[];

void Pokenav_StateFunc131(struct Sprite *);

extern const struct SpriteTemplate sPokenavConditionBallSpriteTemplate;

extern const u16 gPokenavExtraPalette11[];

extern const u16 gPokenavRibbonsIconGfx[][2];

extern const struct OamData sPokenavRibbonSparkleOam;

extern const union AffineAnimCmd sPokenavRibbonSparkleAffineAnim[];

extern const union AffineAnimCmd sPokenavRibbonIconAffineAnim[];

extern const union AffineAnimCmd sPokenavRibbonIconShrinkAffineAnim[];

extern const union AffineAnimCmd *const sPokenavRibbonAffineAnimTable[];

extern const struct SpriteTemplate sPokenavRibbonSparkleSpriteTemplate;

extern const struct SpriteSheet gPokenavSparkleSpriteSheet;

extern const struct SpritePalette gPokenavSparkleSpritePalette;

extern const s16 gPokenavConditionSparkleOffsets[][2];

extern const struct OamData sPokenavConditionSparkleOam;

extern const union AnimCmd sPokenavConditionSparkleFrames[];

// sparkles around pokemon on condition page of pokenav
extern const union AnimCmd *const sPokenavConditionSparkleAnimTable[];

void Pokenav_StateFunc165(struct Sprite *sprite);

extern const struct SpriteTemplate sPokenavConditionSparkleSpriteTemplate;

extern const struct SpritePalette gPokenavIconSpritePalette;

extern const union AnimCmd sPokenavMonIconFrames[];

extern const union AnimCmd *const sPokenavMonIconAnimTable[];

extern const struct OamData sPokenavMonIconOam;

void Pokenav_StateFunc169(struct Sprite *);

extern const struct SpriteTemplate sPokenavMonIconSpriteTemplate;

extern const struct SpritePalette gPokenavTrainerEyesSpritePalette;

extern const struct OamData sPokenavTrainerEyesOam;

extern const struct SpriteTemplate sPokenavTrainerEyesSpriteTemplate;

extern const u8 gPokenavRadarPointRadii[];

extern const struct ScanlineEffectParams gPokenavScanlineEffectParams;

extern const u16 gPokenavRibbonMonDataFields[];

void Pokenav_StateFunc173()
{
    switch (gMain.state)
    {
    default:
        gMain.state = 0;
    case 0:
        gPokenavStructPtr->unk6DAC = is_c1_link_related_active();
        if (!gPokenavStructPtr->unk6DAC)
        {
            gPokenavStructPtr->unk6DAB = 0;
            gMain.state++;
            SetMainCallback2(&Pokenav_StateFunc174);
        }
        break;
    case 1:
        SetVBlankCallback(NULL);
        break;
    case 2:
        ResetPaletteFade();
        break;
    case 3:
        ResetSpriteData();
        break;
    case 4:
        FreeAllSpritePalettes();
        break;
    case 5:
        ResetTasks();
        break;
    case 6:
        ScanlineEffect_Stop();
        break;
    case 7:
        Pokenav_StateFunc077();
        gMain.state++;
    case 8:
        if (Pokenav_StateFunc078())
            return;
        break;
    case 9:
        Pokenav_StateFunc106();
        gMain.state++;
        // fall through
    case 10:
        if (Pokenav_StateFunc107())
            return;
        break;
    case 11:
        Pokenav_StateFunc144();
        gMain.state++;
    case 12:
        if (Pokenav_StateFunc145())
            return;
        break;
    case 13:
        Pokenav_StateFunc175();
        Pokenav_StateFunc176(&Pokenav_StateFunc177);
        break;
    case 14:
        gPokenavStructPtr->unk6DAB = 1;
        PlaySE(SE_POKENAV_ON);
        SetMainCallback2(&Pokenav_StateFunc178);
        SetVBlankCallback(&Pokenav_StateFunc179);
        break;
    }

    gMain.state++;
}

void Pokenav_StateFunc174()
{
    while (!gPokenavStructPtr->unk6DAB)
        Pokenav_StateFunc173();
}

void Pokenav_StateFunc175()
{
    u8 partyCount;
    u16 i;

    gKeyRepeatStartDelay = 0x14;
    partyCount = CalculatePlayerPartyCount();
    gPokenavInit->playerPartyCount = partyCount;
    gPokenavInit->mainMenuCursorPos = 0;
    gPokenavInit->needsDraw = FALSE;
    gPokenavInit->portraitSprite = NULL;
    gPokenavInit->trainerEyesPortraitSprite = NULL;

    for (i = 0; i < 5; ++i)
    {
        gPokenavInit->conditions[3][i] = 0;
        gPokenavInit->savedPositions[3][i].unk0 = 0x9B;
        gPokenavInit->savedPositions[3][i].unk2 = 0x5B;
    }

    gPokenavInit->needUpdateVideoRegs = FALSE;
    Pokenav_StateFunc180();
}

void Pokenav_StateFunc180()
{
    gPokenavStructPtr->unk6DB2[0] = 1;
    gPokenavStructPtr->unk6DB2[1] = 2;
    gPokenavStructPtr->unk6DB2[2] = 3;

    if (FlagGet(FLAG_SYS_RIBBON_GET))
        gPokenavStructPtr->unk6DB2[3] = 4;
    else
        gPokenavStructPtr->unk6DB2[3] = 0;

    gPokenavStructPtr->unk6DB2[4] = 5;
}

void Pokenav_StateFunc179()
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    Pokenav_StateFunc097();
}

void Pokenav_StateFunc181()
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    UpdateRegionMapVideoRegs();
    Pokenav_StateFunc031();
}

void Pokenav_StateFunc182()
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    Pokenav_DrawConditionScanlines();
    ScanlineEffect_InitHBlankDmaTransfer();
}

void Pokenav_StateFunc183()
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    SetPokenavStructPtr();
}

void Pokenav_StateFunc185()
{
    LoadOam();
    ProcessSpriteCopyRequests();
}

void Pokenav_StateFunc178()
{
    gPokenavStructPtr->unk300();
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

void Pokenav_StateFunc176(void (*func)(void))
{
    gPokenavStructPtr->unk300 = func;
    gPokenavStructPtr->unk304 = 0;
}

void Pokenav_StateFunc177()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        SetVBlankCallback(NULL);
        REG_DISPCNT = 0;
        gPokenavStructPtr->unk6DAD = gPokenavStructPtr->unk6DDC;
        gPokenavStructPtr->unk6DAE = 5;
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        Pokenav_StateFunc167();
        gPokenavStructPtr->unk304++;
        // fall through
    case 2:
        if (!Pokenav_StateFunc168())
			gPokenavStructPtr->unk304++;
        break;
    case 3:
        Pokenav_StateFunc103();
        gPokenavStructPtr->unk304++;
        break;
    case 4:
        Pokenav_StateFunc002();
        gPokenavStructPtr->unk304++;
        // fall through
    case 5:
        if (!Pokenav_StateFunc003())
		{
			Pokenav_StateFunc001();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 6:
        Pokenav_StateFunc008(0);
        gPokenavStructPtr->unk304++;
        // fall through
    case 7:
        if (!Pokenav_StateFunc009(0))
			gPokenavStructPtr->unk304++;
        break;
    case 8:
        Pokenav_StateFunc079(0);
        gPokenavStructPtr->unk304++;
		// fall through
    case 9:
        if (!Pokenav_StateFunc080(0))
			gPokenavStructPtr->unk304++;
        break;
    case 10:
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 11:
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 16, 0, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 12:
        Pokenav_StateFunc186(0);
        gPokenavStructPtr->unk304++;
        break;
    case 13:
        if (!gPaletteFade.active)
			gPokenavStructPtr->unk304++;
        break;
    case 14:
        Pokenav_StateFunc113(0);
        gPokenavStructPtr->unk304++;
        // fall through
    case 15:
        if (!Pokenav_StateFunc114(0))
			gPokenavStructPtr->unk304++;
        break;
    case 16:
        Pokenav_StateFunc083();
        gPokenavStructPtr->unk304++;
        break;
    case 17:
        if (!Pokenav_StateFunc085())
        {
            Pokenav_StateFunc012(0, 0);
            Pokenav_StateFunc176(&Pokenav_StateFunc187);
        }
        break;
    }
}

void Pokenav_StateFunc188()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        if (!Pokenav_StateFunc006())
        {
            SetVBlankCallback(&Pokenav_StateFunc185);
            Pokenav_StateFunc189();
            gPokenavStructPtr->unk6DAD = gPokenavStructPtr->unk6DDC;
            gPokenavStructPtr->unk6DAE = 5;
            Pokenav_StateFunc001();
            gPokenavStructPtr->unk304++;
        }
        break;
    case 1:
        Pokenav_StateFunc008(0);
        gPokenavStructPtr->unk304++;
        // fall through
    case 2:
        if (!Pokenav_StateFunc009(0))
			gPokenavStructPtr->unk304++;
        break;
    case 3:
        Pokenav_StateFunc079(0);
        gPokenavStructPtr->unk304++;
        // fall through
    case 4:
        if (!Pokenav_StateFunc080(0))
			gPokenavStructPtr->unk304++;
        break;
    case 5:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 6:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 7:
        Pokenav_StateFunc186(0);
        gPokenavStructPtr->unk304++;
        break;
    case 8:
        if (!gPaletteFade.active)
			gPokenavStructPtr->unk304++;
        break;
    case 9:
        Pokenav_StateFunc103();
        gPokenavStructPtr->unk304++;
        break;
    case 10:
        Pokenav_StateFunc113(0);
        gPokenavStructPtr->unk304++;
        // fall through
    case 11:
        if (!Pokenav_StateFunc114(0))
			gPokenavStructPtr->unk304++;
        break;
    case 12:
        Pokenav_StateFunc083();
        gPokenavStructPtr->unk304++;
        break;
    case 13:
        if (!Pokenav_StateFunc085())
        {
            Pokenav_StateFunc012(0, gPokenavStructPtr->unk6DAD);
			Pokenav_StateFunc176(&Pokenav_StateFunc187);
		}
		break;
    }
}

void Pokenav_StateFunc191()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc115(1);
        Pokenav_StateFunc192(0, gPokenavStructPtr->unk6DDC, 0);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc193())
			Pokenav_StateFunc176(&Pokenav_StateFunc187);
		break;
    }
}

void Pokenav_StateFunc187()
{
    u8 var1;

    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        if (Pokenav_StateFunc194() != 0)
        {
            PlaySE(SE_SELECT);
            Pokenav_StateFunc012(0, gPokenavStructPtr->unk6DAD);
        }
        else
        {
            if (JOY_NEW(A_BUTTON))
            {
                gPokenavStructPtr->unk6DDC = gPokenavStructPtr->unk6DAD;
                switch (gPokenavStructPtr->unk6DB2[gPokenavStructPtr->unk6DDC] - 1)
                {
                case 0:
                    PlaySE(SE_SELECT);
                    Pokenav_StateFunc176(&Pokenav_StateFunc195);
                    break;
                case 1:
                    PlaySE(SE_SELECT);
                    Pokenav_StateFunc176(&Pokenav_StateFunc196);
                    break;
                case 4:
                    gPokenavStructPtr->unk304 = 1;
                    break;
                case 3:
                    gPokenavStructPtr->unk304 = 2;
                    break;
                case 2:
                    gPokenavStructPtr->unk304 = 6;
                    break;
                }
            }
            else if (JOY_NEW(B_BUTTON))
            {
                gPokenavStructPtr->unk304 = 1;
            }
        }
        break;
    case 1:
        Pokenav_StateFunc098();
        Pokenav_StateFunc176(&Pokenav_StateFunc197);
        break;
    case 2:
        Pokenav_FindRibbonMon();
        gPokenavStructPtr->unk304++;
        // fall through
    case 3:
        if (!Pokenav_FindRibbonMonStep())
			gPokenavStructPtr->unk304++;
        break;
    case 4:
        if (!Overworld_IsRecvQueueAtMax())
        {
			if (gPokenavStructPtr->unk8FEC != 0)
			{
				PlaySE(SE_SELECT);
				Pokenav_StateFunc176(&Pokenav_StateFunc198);
			}
			else
			{
				PlaySE(0x20);
				Pokenav_StateFunc012(0, 5);
				gPokenavStructPtr->unk304 = 0xFF;
			}
		}
		break;
    case 6:
        HandleHasTrainerAlreadyBeen();
        if (gPokenavStructPtr->unkD158 != 0)
        {
            PlaySE(SE_SELECT);
            Pokenav_StateFunc176(&Pokenav_StateFunc200);
        }
        else
        {
            PlaySE(0x20);
            Pokenav_StateFunc012(0, 6);
            gPokenavStructPtr->unk304 = 0xFF;
        }
        break;
    case 0xFF:
        if ((var1 = Pokenav_StateFunc194()) != 0)
        {
            PlaySE(SE_SELECT);
            Pokenav_StateFunc012(0, gPokenavStructPtr->unk6DAD);
            gPokenavStructPtr->unk304 = 0;
        }
        else if (JOY_NEW(A_BUTTON | B_BUTTON))
		{
			Pokenav_StateFunc012(0, gPokenavStructPtr->unk6DAD);
			gPokenavStructPtr->unk304 = var1;
		}
        break;
    }
}

void Pokenav_StateFunc195()
{
    u32 var1;

    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc089();
        Pokenav_StateFunc115(0);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc092())
        {
            if (gSaveBlock2.regionMapZoom)
                var1 = 0x7;
            else
				var1 = 0x8;
            Pokenav_StateFunc007(var1);
            gPokenavStructPtr->unk304++;
        }
        break;
    case 2:
        if (!Pokenav_StateFunc005())
        {
            BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
            gPokenavStructPtr->unk304++;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			Pokenav_StateFunc201();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 4:
        Pokenav_StateFunc104();
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        Pokenav_StateFunc018();
        gPokenavStructPtr->unk304++;
        break;
    case 6:
        Pokenav_StateFunc019();
        gPokenavStructPtr->unk304++;
        // fall through
    case 7:
        if (!Pokenav_StateFunc020())
			gPokenavStructPtr->unk304++;
        break;
    case 8:
        Pokenav_StateFunc113(0x4);
        gPokenavStructPtr->unk304++;
        // fall through
    case 9:
        if (!Pokenav_StateFunc114(0x4))
			gPokenavStructPtr->unk304++;
        break;
    case 0xA:
        Pokenav_StateFunc117();
        SetVBlankCallback(&Pokenav_StateFunc181);
        gPokenavStructPtr->unk304++;
        break;
    case 0xB:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 0xC:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 0xD:
        Pokenav_StateFunc186(0x1);
        gPokenavStructPtr->unk304++;
        break;
    case 0xE:
        if (!gPaletteFade.active)
			Pokenav_StateFunc176(&Pokenav_StateFunc202);
		break;
    }
}

void Pokenav_StateFunc202()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        switch (DoRegionMapInputCallback())
        {
        case 1:
            break;
        case 3:
            Pokenav_StateFunc025();
            break;
        case 4:
            PlaySE(SE_SELECT);
            gPokenavStructPtr->unk304 = 1;
            break;
        case 5:
            PlaySE(SE_SELECT);
            gPokenavStructPtr->unk304 = 4;
            break;
        }
        break;
    case 1:
        if (!gPokenavStructPtr->regionMap.zoomed)
        {
            SetRegionMapDataForZoom();
            gPokenavStructPtr->unk304++;
        }
        else if (!Pokenav_StateFunc029(1))
        {
			SetRegionMapDataForZoom();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!UpdateRegionMapZoom())
        {
			if (!gPokenavStructPtr->regionMap.zoomed)
			{
				Pokenav_StateFunc028();
				gPokenavStructPtr->unk304 = 0;
			}
			else
			{
				gPokenavStructPtr->unk304++;
			}
		}
        break;
    case 3:
        if (!Pokenav_StateFunc029(0))
        {
			Pokenav_StateFunc028();
			gPokenavStructPtr->unk304 = 0;
		}
        break;
    case 4:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        if (!gPaletteFade.active)
        {
			Pokenav_StateFunc118();
			Pokenav_StateFunc115(0x4);
			gSaveBlock2.regionMapZoom = (gPokenavStructPtr->regionMap.zoomed == 1) ? 1 : 0;
			Pokenav_StateFunc176(&Pokenav_StateFunc188);
		}
		break;
    }
}

void Pokenav_StateFunc196()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc115(0);
        Pokenav_StateFunc192(1, 0, 1);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc193())
			Pokenav_StateFunc176(&Pokenav_StateFunc205);
		break;
    }
}

void Pokenav_StateFunc205()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        if (Pokenav_StateFunc206())
        {
            PlaySE(SE_SELECT);
            Pokenav_StateFunc012(1, gPokenavStructPtr->unk6DAD);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            gPokenavStructPtr->unk6DF0 = gPokenavStructPtr->unk6DAD;
            switch (gPokenavStructPtr->unk6DF0)
            {
            case 0:
                Pokenav_StateFunc176(&Pokenav_StateFunc207);
                break;
            case 1:
                Pokenav_StateFunc176(&Pokenav_StateFunc208);
                break;
            case 2:
                Pokenav_StateFunc176(&Pokenav_StateFunc191);
                break;
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gPokenavStructPtr->unk6DF0 = 0x2;
            gPokenavStructPtr->unk6DAD = 0x2;
            gPokenavStructPtr->unk304++;
        }
        break;
    case 1:
        if (!Pokenav_StateFunc088())
			Pokenav_StateFunc176(&Pokenav_StateFunc191);
		break;
    }
}

void Pokenav_StateFunc208()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc192(2, 0, 5);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc193())
			Pokenav_StateFunc176(&Pokenav_StateFunc209);
		break;
    }
}

void Pokenav_StateFunc210()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc115(5);
        Pokenav_StateFunc192(1, gPokenavStructPtr->unk6DF0, 0xC);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc193())
        {
			Pokenav_StateFunc176(&Pokenav_StateFunc205);
			Pokenav_StateFunc012(1, gPokenavStructPtr->unk6DAD);
		}
		break;
    }
}

void Pokenav_StateFunc211()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        if (!Pokenav_StateFunc006())
        {
			SetVBlankCallback(&Pokenav_StateFunc185);
			Pokenav_StateFunc189();
			gPokenavStructPtr->unk6DAD = gPokenavStructPtr->unk6DF0;
			gPokenavStructPtr->unk6DAE = 3;
			Pokenav_StateFunc001();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 1:
        Pokenav_StateFunc008(1);
        gPokenavStructPtr->unk304++;
    case 2:
        if (!Pokenav_StateFunc009(1))
			gPokenavStructPtr->unk304++;
        break;
    case 3:
        Pokenav_StateFunc079(1);
        gPokenavStructPtr->unk304++;
    case 4:
        if (!Pokenav_StateFunc080(1))
			gPokenavStructPtr->unk304++;
        break;
    case 5:
        if (Overworld_IsRecvQueueAtMax()) return;
        gPokenavStructPtr->unk304++;
        break;
    case 6:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 7:
        Pokenav_StateFunc186(0);
        gPokenavStructPtr->unk304++;
        break;
    case 8:
        Pokenav_StateFunc103();
        gPokenavStructPtr->unk304++;
        break;
    case 9:
        if (!gPaletteFade.active)
			gPokenavStructPtr->unk304++;
        break;
    case 10:
        Pokenav_StateFunc113(1);
        gPokenavStructPtr->unk304++;
		// fall through
    case 11:
        if (!Pokenav_StateFunc114(1))
			gPokenavStructPtr->unk304++;
        break;
    case 12:
        Pokenav_StateFunc083();
        gPokenavStructPtr->unk304++;
        break;
    case 13:
        if (!Pokenav_StateFunc085())
        {
			Pokenav_StateFunc012(1, gPokenavStructPtr->unk6DAD);
			Pokenav_StateFunc176(&Pokenav_StateFunc205);
		}
		break;
    }
}

void Pokenav_StateFunc209()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        if (Pokenav_StateFunc206())
        {
            PlaySE(SE_SELECT);
            Pokenav_StateFunc012(2, gPokenavStructPtr->unk6DAD);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            switch ((s8)gPokenavStructPtr->unk6DAD)
            {
            case 0:
                gPokenavConditionMenuView->conditionDataId = MON_DATA_COOL;
                break;
            case 1:
                gPokenavConditionMenuView->conditionDataId = MON_DATA_BEAUTY;
                break;
            case 2:
                gPokenavConditionMenuView->conditionDataId = MON_DATA_CUTE;
                break;
            case 3:
                gPokenavConditionMenuView->conditionDataId = MON_DATA_SMART;
                break;
            case 4:
                gPokenavConditionMenuView->conditionDataId = MON_DATA_TOUGH;
                break;
            case 5:
                Pokenav_StateFunc176(&Pokenav_StateFunc210);
                return;
            }

            gPokenavStructPtr->unk6DFC = gPokenavStructPtr->unk6DAD;
            gPokenavStructPtr->unk76AA = 1;
            Pokenav_StateFunc176(&Pokenav_StateFunc212);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gPokenavStructPtr->unk6DAD = 0x5;
            gPokenavStructPtr->unk304++;
        }
        break;
    case 1:
        if (!Pokenav_StateFunc088())
			Pokenav_StateFunc176(&Pokenav_StateFunc210);
        break;
    }
}

void Pokenav_StateFunc213()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!gPaletteFade.active)
			gPokenavStructPtr->unk304++;
        break;
    case 2:
        if (!Pokenav_StateFunc006())
        {
			SetVBlankCallback(&Pokenav_StateFunc185);
			gPokenavStructPtr->unk304++;
		}
        break;
    case 3:
        Pokenav_StateFunc189();
        Pokenav_StateFunc126();
        gPokenavStructPtr->unk304++;
        break;
    case 4:
        Pokenav_StateFunc116(0x1);
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        Pokenav_StateFunc116(0x5);
        gPokenavStructPtr->unk304++;
        break;
    case 6:
        gPokenavStructPtr->unk6DAD = gPokenavStructPtr->unk6DFC;
        gPokenavStructPtr->unk6DAE = 0x6;
        Pokenav_StateFunc001();
        gPokenavStructPtr->unk304++;
        break;
    case 7:
        Pokenav_StateFunc008(0x2);
        gPokenavStructPtr->unk304++;
        // fall through
    case 8:
        if (!Pokenav_StateFunc009(0x2))
			gPokenavStructPtr->unk304++;
        break;
    case 9:
        Pokenav_StateFunc079(2);
        gPokenavStructPtr->unk304++;
        // fall through
    case 10:
        if (!Pokenav_StateFunc080(2))
			gPokenavStructPtr->unk304++;
        break;
    case 11:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 12:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 13:
        Pokenav_StateFunc186(0);
        gPokenavStructPtr->unk304++;
        break;
    case 14:
        Pokenav_StateFunc103();
        gPokenavStructPtr->unk304++;
        break;
    case 15:
        if (!gPaletteFade.active)
			gPokenavStructPtr->unk304++;
        break;
    case 16:
        Pokenav_StateFunc113(0x1);
        gPokenavStructPtr->unk304++;
        // fall through
    case 17:
        if (!Pokenav_StateFunc114(0x1))
        {
			gPokenavStructPtr->unk306 = 0;
			gPokenavStructPtr->unk304++;
		}
        break;
    case 18:
        Pokenav_StateFunc113(0x5);
        gPokenavStructPtr->unk304++;
        // fall through
    case 19:
        if (!Pokenav_StateFunc114(0x5))
        {
			Pokenav_StateFunc083();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 20:
        if (!Pokenav_StateFunc085())
		{
			Pokenav_StateFunc012(2, gPokenavStructPtr->unk6DAD);
			Pokenav_StateFunc176(&Pokenav_StateFunc209);
		}
		break;
    }
}

void Pokenav_StateFunc212()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc089();
        Pokenav_StateFunc115(0x1);
        Pokenav_StateFunc115(0x5);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc092())
        {
			Pokenav_StateFunc007(0);
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!Pokenav_StateFunc005())
        {
			BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
			gPokenavStructPtr->unk304++;
		}
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			Pokenav_StateFunc201();
			Pokenav_StateFunc018();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 4:
        Pokenav_StateFunc104();
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        Pokenav_BeginMonSort();
        gPokenavStructPtr->unk304++;
        // fall through
    case 6:
        if (!Pokenav_UpdateMonSort())
            gPokenavStructPtr->unk304 += 2;
        else
			gPokenavStructPtr->unk304 += 1;
        break;
    case 7:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304--;
        break;
    case 8:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 9:
        Pokenav_StateFunc040(0);
        gPokenavStructPtr->unk304++;
        // fall through
    case 10:
        if (!Pokenav_StateFunc041())
			gPokenavStructPtr->unk304++;
        break;
    case 11:
        Pokenav_StateFunc125(0);
        gPokenavStructPtr->unk304++;
        break;
    case 12:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 13:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 14:
        Pokenav_StateFunc186(0x4);
        gPokenavStructPtr->unk304++;
        break;
    case 15:
        if (!gPaletteFade.active)
        {
			gPokenavStructPtr->unk306 = 0;
			gPokenavStructPtr->unk304++;
		}
        break;
    case 16:
        Pokenav_StateFunc113(0x1);
        gPokenavStructPtr->unk304++;
        // fall through
    case 17:
        if (!Pokenav_StateFunc114(0x1))
        {
			gPokenavStructPtr->unk306 = 0;
			gPokenavStructPtr->unk304++;
		}
        break;
    case 18:
        Pokenav_StateFunc113(gPokenavStructPtr->unk6DFC + 7);
        gPokenavStructPtr->unk304++;
        // fall through
    case 19:
        if (!Pokenav_StateFunc114(gPokenavStructPtr->unk6DFC + 7))
		{
			Pokenav_StateFunc176(&Pokenav_StateFunc214);
		}
        break;
    }
}

void Pokenav_StateFunc214()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        switch (Pokenav_HandleConditionInput())
        {
        case 1:
            PlaySE(SE_SELECT);
            ShowMapNamePopUpWindow();
            return;
        case 2:
            PlaySE(SE_SELECT);
            gPokenavStructPtr->unk304++;
            return;
        default:
            if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                Pokenav_StateFunc176(&Pokenav_StateFunc215);
				return;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                Pokenav_StateFunc176(&Pokenav_StateFunc213);
				return;
            }
            break;
        }
        break;
    case 1:
        if (!Pokenav_StateFunc048())
        {
			ShowMapNamePopUpWindow();
			Pokenav_StateFunc129();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304 = 0;
        break;
    }
}

void Pokenav_StateFunc216()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        SetVBlankCallback(NULL);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        Pokenav_StateFunc201();
        Pokenav_SetScrollPosition();
        gPokenavStructPtr->unk304++;
        break;
    case 2:
        Pokenav_StateFunc007(0);
        gPokenavStructPtr->unk304++;
        break;
    case 3:
        Pokenav_StateFunc040(0);
        gPokenavStructPtr->unk304++;
        // fall through
    case 4:
        if (!Pokenav_StateFunc041())
			gPokenavStructPtr->unk304++;
        break;
    case 5:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 6:
        Pokenav_StateFunc125(0);
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 7:
        Pokenav_StateFunc186(0x4);
        gPokenavStructPtr->unk304++;
        break;
    case 8:
        if (!gPaletteFade.active)
			Pokenav_StateFunc176(&Pokenav_StateFunc214);
		break;
    }
}

void Pokenav_StateFunc215()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			Pokenav_StateFunc201();
			Pokenav_StateFunc126();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 3:
        Pokenav_SyncSortCursor();
        gPokenavStructPtr->unk304++;
        break;
    case 4:
        Pokenav_StateFunc032();
        gPokenavStructPtr->unk304++;
        // fall through
    case 5:
        if (!Pokenav_StateFunc033())
			gPokenavStructPtr->unk304++;
        break;
    case 6:
        Pokenav_StateFunc135();
        Pokenav_StateFunc007(0x2);
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(Pokenav_StateFunc182);
        gPokenavStructPtr->unk304++;
        break;
    case 7:
        Pokenav_StateFunc186(0x2);
        gPokenavStructPtr->unk304++;
        break;
    case 8:
        if (!gPaletteFade.active)
			Pokenav_StateFunc176(&Pokenav_StateFunc217);
        break;
    }
}

void Pokenav_StateFunc207()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc089();
        Pokenav_StateFunc115(0x1);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc092())
        {
			Pokenav_StateFunc007(0x1);
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!Pokenav_StateFunc005())
        {
            BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0x0, 16, RGB(0, 0, 0));
            gPokenavStructPtr->unk304++;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			Pokenav_StateFunc201();
			Pokenav_StateFunc018();
			gPokenavStructPtr->unk76AA = 0;
			gPokenavStructPtr->unk304++;
		}
        break;
    case 4:
        Pokenav_StateFunc104();
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        gPokenavStructPtr->unkD162 = 0x2;
        Pokenav_LoadPartyMonSort();
        gPokenavStructPtr->unk304++;
        break;
    case 6:
        Pokenav_StateFunc032();
        gPokenavStructPtr->unk304++;
        // fall through
    case 7:
        if (!Pokenav_StateFunc033())
			gPokenavStructPtr->unk304++;
        break;
    case 8:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 9:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 10:
        Pokenav_StateFunc133();
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc182);
        gPokenavStructPtr->unk304++;
        break;
    case 11:
        Pokenav_StateFunc186(0x2);
        gPokenavStructPtr->unk304++;
        break;
    case 12:
        if (!gPaletteFade.active)
			gPokenavStructPtr->unk304++;
        break;
    case 13:
        Pokenav_StateFunc113(0x1);
        gPokenavStructPtr->unk304++;
    case 14:
        if (!Pokenav_StateFunc114(0x1))
			gPokenavStructPtr->unk304++;
        break;
    case 15:
        Pokenav_StateFunc113(0x6);
        gPokenavStructPtr->unk304++;
        // fall through
    case 16:
        if (!Pokenav_StateFunc114(0x6))
		{
			Pokenav_StateFunc176(&Pokenav_StateFunc217);
		}
        break;
    }
}

void Pokenav_BeginConditionSlideIn(void);
void Pokenav_StateFunc038(bool8);
bool8 Pokenav_IsConditionSlideInDone(void);
void Pokenav_StateFunc140(void);
bool8 HandleMonMarkingsMenuInput(void);
void Pokenav_StateFunc142(void);
bool8 Pokenav_IsConditionSlideOutDone(void);
void Pokenav_StateFunc121(void);
void Pokenav_StateFunc159(void);
void Pokenav_StateFunc139(void);
void Pokenav_StateFunc134(void);
void Pokenav_BeginConditionSlideOut(void);

void Pokenav_StateFunc217(void)
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_BeginConditionSlideIn();
        Pokenav_InitScanlineEffect();
        gPokenavStructPtr->unk304 = 1;
        break;
    case 1:
        if (!Pokenav_UpdateScanlineEffect())
            gPokenavStructPtr->unk304 = 2;
        break;
    case 2:
        Pokenav_StateFunc038(1);
        gPokenavStructPtr->unk304 = 3;
        break;
    case 3:
        if (!Pokenav_IsConditionSlideInDone())
        {
            Pokenav_StateFunc158();
            Pokenav_StateFunc160();
            gPokenavStructPtr->unk304 = 4;
        }
        break;
    case 4:
        if (JOY_HELD(DPAD_UP))
        {
            if (gPokenavConditionMenuView->unk87CF && (
                gPokenavStructPtr->unk76AA == 0
                || gPokenavConditionMenuView->currIndex != 0
            ))
            {
                PlaySE(SE_SELECT);
                Pokenav_MoveMonSelection(1);
                move_anim_execute();
                gPokenavStructPtr->unk304 = 5;
                break;
            }
        }
        if (JOY_HELD(DPAD_DOWN))
        {
            if (gPokenavConditionMenuView->unk87CF && (
                gPokenavStructPtr->unk76AA == 0
                || gPokenavConditionMenuView->currIndex < gPokenavConditionMenuView->unk8778
            ))
            {
                PlaySE(SE_SELECT);
                Pokenav_MoveMonSelection(0);
                move_anim_execute();
                gPokenavStructPtr->unk304 = 5;
                break;
            }
        }
        if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            Pokenav_BeginConditionSlideOut();
            move_anim_execute();
            gPokenavStructPtr->unk304 = 9;
            break;
        }
        if (JOY_NEW(A_BUTTON))
        {
            if (gPokenavStructPtr->unk76AA == 0)
            {
                if (gPokenavConditionMenuView->currIndex == gPokenavConditionMenuView->unk87DE - 1)
                {
                    PlaySE(SE_SELECT);
                    gPokenavStructPtr->unk304 = 9;
                }
            }
            else
            {
                if (gPokenavStructPtr->unk6DAC == 0)
                {
                    PlaySE(SE_SELECT);
                    gPokenavStructPtr->unk304 = 7;
                }
            }
            break;
        }
        break;
    case 5:
        if (!Pokenav_UpdateActiveTransition())
        {
            Pokenav_StateFunc160();
            gPokenavStructPtr->unk304 = 6;
        }
        break;
    case 6:
        if (!Overworld_IsRecvQueueAtMax())
            gPokenavStructPtr->unk304 = 4;
        break;
    case 7:
        Pokenav_StateFunc007(3);
        Pokenav_StateFunc140();
        gPokenavStructPtr->unk304 = 8;
        break;
    case 8:
        if (!HandleMonMarkingsMenuInput())
        {
            Pokenav_StateFunc007(2);
            Pokenav_StateFunc142();
            gPokenavStructPtr->unk304 = 4;
        }
        break;
    case 9:
        if (!Pokenav_IsConditionSlideOutDone())
        {
            Pokenav_StateFunc038(0);
            Pokenav_StateFunc121();
            BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB_BLACK);
            gPokenavStructPtr->unk304 = 11;
        }
        break;
    case 10:
        break;
    case 11:
        if (!gPaletteFade.active)
        {
            Pokenav_StateFunc159();
            Pokenav_SetScanlineState();
            if (!gPokenavStructPtr->unk76AA)
            {
                Pokenav_StateFunc134();
                Pokenav_StateFunc116(1);
                Pokenav_StateFunc116(6);
                Pokenav_StateFunc176(Pokenav_StateFunc211);
            }
            else
            {
                Pokenav_StateFunc139();
                Pokenav_StateFunc176(Pokenav_StateFunc216);
            }
        }
        break;
    }

}

void Pokenav_StateFunc198()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc089();
        Pokenav_StateFunc115(0);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc092())
        {
			Pokenav_StateFunc007(0x4);
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!Pokenav_StateFunc005())
        {
            BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
            gPokenavStructPtr->unk304++;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			Pokenav_StateFunc201();
			Pokenav_StateFunc018();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 4:
        Pokenav_StateFunc104();
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        Pokenav_SortRibbonMon();
        gPokenavStructPtr->unk304++;
    case 6:
        if (!Pokenav_SortRibbonMonStep())
            gPokenavStructPtr->unk304 += 2;
        else
			gPokenavStructPtr->unk304 += 1;
        break;
    case 7:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304--;
        break;
    case 8:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 9:
        Pokenav_StateFunc040(0x1);
        gPokenavStructPtr->unk304++;
    case 10:
        if (!Pokenav_StateFunc041())
			gPokenavStructPtr->unk304++;
        break;
    case 11:
        Pokenav_StateFunc113(0x2);
        gPokenavStructPtr->unk304++;
    case 12:
        if (!Pokenav_StateFunc114(0x2))
			gPokenavStructPtr->unk304++;
        break;
    case 13:
        Pokenav_StateFunc125(0x1);
        gPokenavStructPtr->unk304++;
        break;
    case 14:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 15:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 16:
        Pokenav_StateFunc186(0x4);
        gPokenavStructPtr->unk304++;
        break;
    case 17:
        if (!gPaletteFade.active)
			Pokenav_StateFunc176(&Pokenav_StateFunc219);
        break;
    }
}

void Pokenav_StateFunc219()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        switch (Pokenav_HandleConditionInput())
        {
        case 1:
            PlaySE(SE_SELECT);
            ShowMapNamePopUpWindow();
            return;
        case 2:
            PlaySE(SE_SELECT);
            gPokenavStructPtr->unk304++;
            return;
        default:
            if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                Pokenav_StateFunc176(&Pokenav_StateFunc220);
				return;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                Pokenav_StateFunc176(&Pokenav_StateFunc221);
				return;
            }
            break;
        }
        break;
    case 1:
        if (!Pokenav_StateFunc048())
        {
			ShowMapNamePopUpWindow();
			Pokenav_StateFunc129();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304 = 0;
        break;
    }
}

void Pokenav_StateFunc221()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			Pokenav_StateFunc126();
			Pokenav_StateFunc116(0x2);
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        Pokenav_StateFunc176(&Pokenav_StateFunc188);
        break;
    }

}

void Pokenav_StateFunc220()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			Pokenav_StateFunc201();
			Pokenav_StateFunc126();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        Pokenav_SetMonRibbonData();
        Pokenav_StateFunc001();
        gPokenavStructPtr->unk304++;
        break;
    case 3:
        if (!Pokenav_StateFunc066())
			gPokenavStructPtr->unk304++;
        break;
    case 4:
        Pokenav_StateFunc007(0x5);
        Pokenav_StateFunc148();
        gPokenavStructPtr->unk304++;
    case 5:
        if (!Pokenav_StateFunc149())
			gPokenavStructPtr->unk304++;
        break;
    case 6:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 7:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 8:
        Pokenav_StateFunc186(0x3);
        gPokenavStructPtr->unk304++;
        break;
    case 9:
        if (!gPaletteFade.active)
			gPokenavStructPtr->unk304++;
        break;
    case 10:
        if (!Pokenav_StateFunc072())
			Pokenav_StateFunc176(&Pokenav_StateFunc222);
        break;
    }
}

void Pokenav_StateFunc222()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc071();
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (JOY_REPT(0x40) && gPokenavConditionMenuView->currIndex)
        {
			PlaySE(SE_SELECT);
			Pokenav_StartRibbonSlide(-1);
			gPokenavStructPtr->unk304++;
        }
		else if (JOY_REPT(0x80) && gPokenavConditionMenuView->currIndex < gPokenavConditionMenuView->unk8778)
		{
            PlaySE(SE_SELECT);
            Pokenav_StartRibbonSlide(1);
            gPokenavStructPtr->unk304++;
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            Pokenav_StateFunc007(0xB);
            gPokenavStructPtr->unk304 = 0x4;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            Pokenav_StateFunc176(&Pokenav_StateFunc223);
        }
        break;
    case 2:
        if (!Pokenav_UpdateRibbonSlide())
			gPokenavStructPtr->unk304++;
        break;
    case 3:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304 = 0;
        break;
    case 4:
        Pokenav_StateFunc153();
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        if (!Pokenav_StateFunc154())
		{
			Pokenav_StateFunc070();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 6:
        switch (Pokenav_UpdateRibbonCursor())
        {
        case 1:
            PlaySE(SE_SELECT);
            Pokenav_StateFunc155();
            gPokenavStructPtr->unk304 = 0x7;
            return;
        default:
        case 0:
            if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                Pokenav_StateFunc155();
                gPokenavStructPtr->unk304 = 0x8;
            }
            break;
        }
        break;
    case 7:
        if (!Pokenav_StateFunc156())
			gPokenavStructPtr->unk304 = 0x4;
        break;
    case 8:
        if (!Pokenav_StateFunc156())
		{
			Pokenav_StateFunc007(0x5);
			gPokenavStructPtr->unk304 = 0;
		}
        break;
    }
}

void Pokenav_StateFunc223()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			Pokenav_StateFunc201();
			Pokenav_StateFunc157();
			Pokenav_StateFunc001();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        Pokenav_SetScrollPosition();
        Pokenav_StateFunc040(0x1);
        gPokenavStructPtr->unk304++;
    case 3:
        if (!Pokenav_StateFunc041())
			gPokenavStructPtr->unk304++;
        break;
    case 4:
        Pokenav_StateFunc007(0x4);
        Pokenav_StateFunc125(0x1);
        SetVBlankCallback(&Pokenav_StateFunc179);
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 6:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 7:
        Pokenav_StateFunc186(0x4);
        gPokenavStructPtr->unk304++;
        break;
    case 8:
        if (!gPaletteFade.active)
			Pokenav_StateFunc176(&Pokenav_StateFunc219);
        break;
    }
}

void Pokenav_StateFunc200()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc089();
        Pokenav_StateFunc115(0);
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc092())
        {
			Pokenav_StateFunc007(0x9);
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!Pokenav_StateFunc005())
        {
            BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
            gPokenavStructPtr->unk304++;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			Pokenav_StateFunc201();
			Pokenav_StateFunc018();
			Pokenav_StateFunc001();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 4:
        Pokenav_StateFunc104();
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        Pokenav_StateFunc040(0x2);
        gPokenavStructPtr->unk304++;
    case 6:
        if (!Pokenav_StateFunc041())
			gPokenavStructPtr->unk304++;
        break;
    case 7:
        Pokenav_StateFunc113(0x3);
        gPokenavStructPtr->unk304++;
    case 8:
        if (!Pokenav_StateFunc114(0x3))
			gPokenavStructPtr->unk304++;
        break;
    case 9:
        Pokenav_StateFunc125(0x2);
        gPokenavStructPtr->unk304++;
        break;
    case 10:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304++;
        break;
    case 11:
        VBlankCB_WhiteBarsFade_Blend();
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 16, 0, RGB(0, 0, 0));
        SetVBlankCallback(&Pokenav_StateFunc183);
        gPokenavStructPtr->unk304++;
        break;
    case 12:
        Pokenav_StateFunc186(0x5);
        gPokenavStructPtr->unk304++;
        break;
    case 13:
        if (!gPaletteFade.active)
			Pokenav_StateFunc176(&Pokenav_StateFunc225);
        break;
    }
}

void Pokenav_StateFunc225()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        switch (Pokenav_HandleConditionInput())
        {
        case 1:
            PlaySE(SE_SELECT);
            Pokenav_StateFunc045(gPokenavStructPtr->unk8772);
            return;
        case 2:
            PlaySE(SE_SELECT);
            gPokenavStructPtr->unk304++;
            return;
        default:
            if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                Pokenav_StateFunc176(&Pokenav_StateFunc226);
				return;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                Pokenav_StateFunc176(&Pokenav_StateFunc227);
				return;
            }
            break;
        }
        break;
    case 1:
        if (!Pokenav_StateFunc048())
        {
			Pokenav_StateFunc045(gPokenavStructPtr->unk8772);
			Pokenav_StateFunc129();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304 = 0;
        break;
    }
}

void Pokenav_StateFunc226()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        Pokenav_StateFunc130(0x1);
        Pokenav_StateFunc007(0xA);
        Pokenav_StateFunc055();
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!Pokenav_StateFunc056())
			gPokenavStructPtr->unk304++;
        break;
    case 2:
        Pokenav_StateFunc062();
        gPokenavStructPtr->unk304++;
        break;
    case 3:
        if (!Pokenav_StateFunc064())
        {
			HandleStateStateInitialize(0x1);
			gPokenavStructPtr->unk304++;
		}
        break;
    case 4:
        HandlePokenavStateFunc122();
        gPokenavStructPtr->unk304++;
        break;
    case 5:
        HandleStringFillInitialize((u8 *)(gSharedMem + 0x878C), *(u16 *)(gSharedMem + 0x878C - 0x1A));
        Pokenav_StateFunc170((u8 *)(gSharedMem + 0x878C));
        gPokenavStructPtr->unk304++;
        break;
    case 6:
        LoadTrainerEyesDescriptionLines();
        gPokenavStructPtr->unk304++;
    case 7:
        if (!IsPokenavStructPtr() && !Pokenav_StateFunc059())
			gPokenavStructPtr->unk304++;
        break;
    case 8:
        if (JOY_HELD(0x40) && gPokenavConditionMenuView->currIndex)
        {
			PlaySE(SE_SELECT);
			SetPokenavScroll(-1);
			gPokenavStructPtr->unk304 = 0x10;
        }
        else if (JOY_HELD(0x80) && gPokenavConditionMenuView->currIndex < gPokenavConditionMenuView->unk8778)
        {
			PlaySE(SE_SELECT);
			SetPokenavScroll(1);
			gPokenavStructPtr->unk304 = 0x10;
        }
		else if (JOY_NEW(B_BUTTON))
		{
            PlaySE(SE_SELECT);
            Pokenav_StateFunc171();
            Pokenav_StateFunc060();
            gPokenavStructPtr->unk304++;
        }
        break;
    case 9:
        if (!IsPokenavStructPtrInitialize() && !Pokenav_StateFunc061())
        {
			HandleStateStateInitialize(0);
			Pokenav_StateFunc124();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 10:
        Pokenav_SetScrollPosition();
        gPokenavStructPtr->unk304++;
        break;
    case 11:
        Pokenav_StateFunc063();
        gPokenavStructPtr->unk304++;
        break;
    case 12:
        if (!Pokenav_StateFunc064())
			gPokenavStructPtr->unk304++;
        break;
    case 13:
        Pokenav_StateFunc057();
        gPokenavStructPtr->unk304++;
        break;
    case 14:
        if (!Pokenav_StateFunc058())
			gPokenavStructPtr->unk304++;
        break;
    case 15:
        Pokenav_StateFunc007(0x9);
        Pokenav_StateFunc130(0);
        Pokenav_StateFunc176(&Pokenav_StateFunc225);
        break;
    case 16:
        if (!IsPokenavScroll())
			gPokenavStructPtr->unk304++;
        break;
    case 17:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavStructPtr->unk304 = 0x8;
        break;
    }
}

void Pokenav_StateFunc227()
{
    switch (gPokenavStructPtr->unk304)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavStructPtr->unk308, -1, 0, 16, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			Pokenav_StateFunc126();
			Pokenav_StateFunc116(0x2);
			HandleStateStateUpdate();
			gPokenavStructPtr->unk304++;
		}
        break;
    case 2:
        Pokenav_StateFunc176(&Pokenav_StateFunc188);
        break;
    }
}

void Pokenav_StateFunc197()
{
    if (!gPokenavStructPtr->unk304)
    {
        PlaySE(0x6F);
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        gPokenavStructPtr->unk304++;
    }
    else
    {
        if (!gPaletteFade.active)
        {
			Pokenav_SetScanlineState();
			CB2_ReturnToFieldContinueScriptPlayMapMusicCompat();
		}
    }
}

void Pokenav_StateFunc192(u8 param1, u8 param2, u8 param3)
{
    Pokenav_StateFunc089();
    gPokenavStructPtr->unk6E14 = param1;
    gPokenavStructPtr->unk6E15 = param2;
    gPokenavStructPtr->unk6E16 = 0;
    gPokenavStructPtr->unk6E17 = param3;
}

bool8 Pokenav_StateFunc014(void);
void Pokenav_StateFunc013(u8);

bool8 Pokenav_StateFunc193(void)
{
    switch (gPokenavStructPtr->unk6E16)
    {
    case 0:
        if (!Pokenav_StateFunc092())
        {
            if (gPokenavStructPtr->unk6E17 != 12)
                gPokenavStructPtr->unk6E16 = 1;
            else
                gPokenavStructPtr->unk6E16 = 3;
        }
        break;
    case 1:
        Pokenav_StateFunc113(gPokenavStructPtr->unk6E17);
        gPokenavStructPtr->unk6E16++;
        // fallthrough
    case 2:
        if (!Pokenav_StateFunc114(gPokenavStructPtr->unk6E17))
            gPokenavStructPtr->unk6E16++;
        break;
    case 3:
        gPokenavStructPtr->unk6DAD = gPokenavStructPtr->unk6E15;
        switch (gPokenavStructPtr->unk6E14)
        {
        case 0:
            gPokenavStructPtr->unk6DAE = 5;
            break;
        case 1:
            gPokenavStructPtr->unk6DAE = 3;
            break;
        case 2:
            gPokenavStructPtr->unk6DAE = 6;
            break;
        }
        Pokenav_StateFunc079(gPokenavStructPtr->unk6E14);
        gPokenavStructPtr->unk6E16++;
        // fallthrough
    case 4:
        if (!Pokenav_StateFunc080(gPokenavStructPtr->unk6E14))
            gPokenavStructPtr->unk6E16++;
        break;
    case 5:
        if (!Overworld_IsRecvQueueAtMax())
            gPokenavStructPtr->unk6E16++;
        break;
    case 6:
        Pokenav_StateFunc083();
        Pokenav_StateFunc013(gPokenavStructPtr->unk6E14);
        gPokenavStructPtr->unk6E16++;
        break;
    case 7:
        if (!Pokenav_StateFunc085())
        {
            Pokenav_StateFunc012(gPokenavStructPtr->unk6E14, gPokenavStructPtr->unk6DAD);
            gPokenavStructPtr->unk6E16++;
        }
        break;
    case 8:
        if (!Pokenav_StateFunc014())
        {
            gPokenavStructPtr->unk6E16++;
            return FALSE;
        }
        break;
    default:
        return FALSE;
    }

    return TRUE;
}

// var6dad and var6dae must be s8 in this func
bool8 Pokenav_StateFunc194()
{
    if (JOY_NEW(DPAD_UP))
    {
        do
        {
            if (--gPokenavStructPtr->unk6DAD < 0)
                gPokenavStructPtr->unk6DAD = gPokenavStructPtr->unk6DAE - 1;
        } while (!gPokenavStructPtr->unk6DB2[gPokenavStructPtr->unk6DAD]);
        return TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        do
        {
            if (++gPokenavStructPtr->unk6DAD >= gPokenavStructPtr->unk6DAE)
                gPokenavStructPtr->unk6DAD = 0;
        } while (!gPokenavStructPtr->unk6DB2[gPokenavStructPtr->unk6DAD]);
        return TRUE;
    }
    return FALSE;
}

bool8 Pokenav_StateFunc206()
{
    if (JOY_NEW(DPAD_UP))
    {
        if (--gPokenavStructPtr->unk6DAD < 0)
            gPokenavStructPtr->unk6DAD = gPokenavStructPtr->unk6DAE - 1;
        return TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        if (++gPokenavStructPtr->unk6DAD >= gPokenavStructPtr->unk6DAE)
            gPokenavStructPtr->unk6DAD = 0;
        return TRUE;
    }
    return FALSE;
}

void Pokenav_StateFunc201()
{
    REG_DISPCNT = 512;
}

void Pokenav_StateFunc189()
{
    REG_DISPCNT = 0x92 << 5;
}

void Pokenav_StateFunc186(u8 param1)
{
    switch (param1) {
    case 0:
        REG_DISPCNT = 0xFA << 5;
        break;
    case 1:
        REG_DISPCNT = 0x1741;
        break;
    case 3:
    case 4:
        REG_DISPCNT = 0xFA << 5;
        break;
    case 2:
        REG_DISPCNT = 0x7b40;
        break;
    case 5:
        REG_DISPCNT = 0xFD << 6;
        break;
    }
}

const u8 *const gPokenavMainMenuTextPointers[] =
{
    PCText_CheckMap,
    PCText_CheckPoke,
    PCText_CheckTrainer,
    PCText_CheckRibbons,
    PCText_PutAwayNav,
    PCText_NoRibbonWin,
    PCText_NoTrainers,
};

const u8 *const gPokenavPartyMenuTextPointers[] =
{
    PCText_CheckParty,
    PCText_CheckPokeAll,
    PCText_ReturnToNav,
};

const u8 *const gPokenavConditionMenuTextPointers[] =
{
    PCText_FindCool,
    PCText_FindBeauty,
    PCText_FindCute,
    PCText_FindSmart,
    PCText_FindTough,
    PCText_ReturnToCondition,
};

const u32 *const gPokenavCityMaps[][2] =
{
    {gPokenavCityMap_Littleroot_0, NULL},
    {gPokenavCityMap_Oldale_0, NULL},
    {gPokenavCityMap_Dewford_0, NULL},
    {gPokenavCityMap_Lavaridge_0, NULL},
    {gPokenavCityMap_Fallarbor_0, NULL},
    {gPokenavCityMap_Verdanturf_0, NULL},
    {gPokenavCityMap_Pacifidlog_0, NULL},
    {gPokenavCityMap_Petalburg_0, NULL},
    {gPokenavCityMap_Slateport_0, gPokenavCityMap_Slateport_1},
    {gPokenavCityMap_Mauville_0, gPokenavCityMap_Mauville_1},
    {gPokenavCityMap_Rustboro_0, gPokenavCityMap_Rustboro_1},
    {gPokenavCityMap_Fortree_0, NULL},
    {gPokenavCityMap_Lilycove_0, gPokenavCityMap_Lilycove_1},
    {gPokenavCityMap_Mossdeep_0, gPokenavCityMap_Mossdeep_1},
    {gPokenavCityMap_Sootopolis_0, NULL},
    {gPokenavCityMap_EverGrande_0, gPokenavCityMap_EverGrande_1},
};

void (*const gPokenavMenuActionFunctions[])(u16, u16) =
{
    Pokenav_StateFunc052,
    Pokenav_StateFunc052,
    Pokenav_StateFunc053,
};

const u16 gPokenavIconPalette[] = INCBIN_U16("graphics/pokenav/icon.gbapal");

const u8 gPokenavIconGfx[] =
    INCBIN_U8("graphics/pokenav/pokenav_icon.4bpp.lz");

const u16 gPokenavMenuOptions1_Pal[] = INCBIN_U16("graphics/pokenav/pokenav1.gbapal");

const u16 gPokenavMenuOptions2_Pal[] = INCBIN_U16("graphics/pokenav/pokenav2.gbapal");

const u8 gPokenavMenuOptions_Gfx[] = INCBIN_U8("graphics/pokenav/menu_options.4bpp.lz");

const u16 gPokenavConditionMenu_Pal[] =
    INCBIN_U16("graphics/pokenav/condition_menu.gbapal");

const u8 gPokenavConditionMenu_Gfx[] =
    INCBIN_U8("graphics/pokenav/condition_menu.4bpp.lz");

// JASC PAL cannot represent the GBA palette alpha bit.
const u16 gPokenavCondition6_Pal[] =
{
    RGB2(0, 28, 0) | RGB_ALPHA,
    RGB2(31, 31, 31) | RGB_ALPHA,
    RGB2(10, 10, 9),
    RGB2(31, 18, 11),
    RGB2(31, 8, 4),
    RGB2(22, 0, 0),
    RGB2(24, 22, 31),
    RGB2(13, 10, 27),
    RGB2(10, 8, 20),
    RGB2(31, 21, 20),
    RGB2(30, 13, 13),
    RGB2(25, 9, 8),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
};

const u16 gPokenavCondition7_Pal[] =
{
    RGB2(30, 24, 6),
    RGB2(31, 31, 31) | RGB_ALPHA,
    RGB2(10, 10, 9),
    RGB2(18, 31, 12),
    RGB2(4, 24, 13),
    RGB2(9, 17, 7),
    RGB2(30, 24, 6),
    RGB2(31, 29, 12),
    RGB2(28, 18, 0),
    RGB2(25, 25, 24),
    RGB2(19, 19, 19),
    RGB2(15, 15, 16),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
    RGB2(0, 0, 0),
};

const u8 gPokenavConditionSearch_Gfx[] = INCBIN_U8("graphics/pokenav/condition_search.4bpp.lz");

const u16 gPokenavMenuOptions3_Pal[] = INCBIN_U16("graphics/pokenav/pokenav3.gbapal");

const u16 gPokenavCondition5_Pal[] =
    INCBIN_U16("graphics/pokenav/condition5.gbapal");

const u8 gPokenavMainMenu_Gfx[] = INCBIN_U8("graphics/pokenav/mainmenu.4bpp.lz");

const u8 gPokenavConditionMenuHeader_Gfx[] =
    INCBIN_U8("graphics/pokenav/condition_menu_header.4bpp.lz");

const u8 gPokenavRibbonsHeader_Gfx[] = INCBIN_U8("graphics/pokenav/ribbons.4bpp.lz");

const u8 gPokenavTrainersEyesHeader_Gfx[] = INCBIN_U8("graphics/pokenav/trainereyes.4bpp.lz");

const u8 gPokenavHoennMapHeader_Gfx[] = INCBIN_U8("graphics/pokenav/map_header.4bpp.lz");

const u8 gPokenavConditionMenuOptions_Gfx[] = INCBIN_U8("graphics/pokenav/condition_menu_options.4bpp.lz");

const u8 gPokenavConditionMenuOptions2_Gfx[] = INCBIN_U8("graphics/pokenav/condition_menu_options2.4bpp.lz");

const u16 gPokenavConditionPokeball_Pal[] =
    INCBIN_U16("graphics/pokenav/condition_pokeball.gbapal");

const u16 gPokenavCondition4_Pal[] =
    INCBIN_U16("graphics/pokenav/condition4.gbapal");

const u8 gPokenavPokeballTiles[] = INCBIN_U8("graphics/pokenav/pokeball.4bpp");

const u8 gPokenavExtraGfx04[] =
    INCBIN_U8("graphics/pokenav/pokenav_extra_gfx04.4bpp");

const u8 gPokenavConditionMenuCancel_Gfx[] = INCBIN_U8("graphics/pokenav/condition_cancel.4bpp");

const u16 gPokenavSparkle_Pal[] = INCBIN_U16("graphics/pokenav/sparkle.gbapal");

const u8 gPokenavSparkle_Gfx[] = INCBIN_U8("graphics/pokenav/sparkle_gfx.4bpp");

const u16 gPokenavArrowsPalette[] = INCBIN_U16("graphics/pokenav/arrows.gbapal");

const u16 sPokenavArrowsAlternatePalette[] =
    INCBIN_U16("graphics/unknown/unknown_E9F988.gbapal");

const u8 gPokenavArrow_Gfx[] = INCBIN_U8("graphics/pokenav/arrow2.4bpp");

const u8 gPokenavUpDownArrows_Gfx[] = INCBIN_U8("graphics/pokenav/arrows.4bpp");

const u8 sPokenavRibbonData[] = {
    0x00, 0x54, 0xFF, 0x7F, 0xFF, 0x7F, 0xFF, 0x73, 0xFF, 0x63, 0xFF, 0x53, 0xFF, 0x43, 0xFF, 0x33,
    0xFF, 0x23, 0xFF, 0x13, 0xFF, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x11, 0x11, 0x11, 0x11, 0x11, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x11, 0x11, 0x11, 0x11, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10,
    0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00, 0x11, 0x11, 0x11, 0x11,
    0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10,
    0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x11, 0x11, 0x11, 0x11, 0x11,
};

const u16 gPokenavRibbonPalettes[][16] =
{
    INCBIN_U16("graphics/misc/ribbons_cool.gbapal"),
    INCBIN_U16("graphics/misc/ribbons_beauty.gbapal"),
    INCBIN_U16("graphics/misc/ribbons_cute.gbapal"),
    INCBIN_U16("graphics/misc/ribbons_smart.gbapal"),
    INCBIN_U16("graphics/misc/ribbons_tough.gbapal"),
};

const u8 gPokenavRibbonsFullGfx[] = INCBIN_U8("graphics/misc/ribbons_full.4bpp.lz");

const u16 PokenavBlueLightPalette[] = INCBIN_U16("graphics/pokenav/blue_light.gbapal");

const u8 PokenavBlueLightTiles[] = INCBIN_U8("graphics/pokenav/blue_light.4bpp");

const u16 gPokenavTrainerEyesPalette[] = INCBIN_U16("graphics/pokenav/83E42D8.gbapal");

const u16 gPokenavWindowBlendAlphaTable[] =
{
    BLDALPHA_BLEND(8, 4),
    BLDALPHA_BLEND(8, 4),
    BLDALPHA_BLEND(7, 5),
    BLDALPHA_BLEND(7, 5),
    BLDALPHA_BLEND(6, 6),
    BLDALPHA_BLEND(6, 6),
    BLDALPHA_BLEND(5, 8),
    BLDALPHA_BLEND(5, 8),
    BLDALPHA_BLEND(4, 10),
    BLDALPHA_BLEND(4, 10),
    BLDALPHA_BLEND(3, 12),
    BLDALPHA_BLEND(3, 12),
    BLDALPHA_BLEND(2, 14),
    BLDALPHA_BLEND(2, 14),
    BLDALPHA_BLEND(0, 16),
    BLDALPHA_BLEND(0, 16),
};

const struct OamData sPokenavSpinningOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 1,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd sPokenavSpinningFrame00[] = { ANIMCMD_FRAME(0, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame01[] = { ANIMCMD_FRAME(8, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame02[] = { ANIMCMD_FRAME(16, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame03[] = { ANIMCMD_FRAME(24, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame04[] = { ANIMCMD_FRAME(32, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame05[] = { ANIMCMD_FRAME(40, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame06[] = { ANIMCMD_FRAME(48, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame07[] = { ANIMCMD_FRAME(56, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame08[] = { ANIMCMD_FRAME(64, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame09[] = { ANIMCMD_FRAME(72, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame10[] = { ANIMCMD_FRAME(80, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame11[] = { ANIMCMD_FRAME(88, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame12[] = { ANIMCMD_FRAME(96, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame13[] = { ANIMCMD_FRAME(104, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame14[] = { ANIMCMD_FRAME(112, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame15[] = { ANIMCMD_FRAME(120, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame16[] = { ANIMCMD_FRAME(128, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame17[] = { ANIMCMD_FRAME(136, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame18[] = { ANIMCMD_FRAME(144, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame19[] = { ANIMCMD_FRAME(152, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame20[] = { ANIMCMD_FRAME(160, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame21[] = { ANIMCMD_FRAME(168, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame22[] = { ANIMCMD_FRAME(176, 5), ANIMCMD_END };
const union AnimCmd sPokenavSpinningFrame23[] = { ANIMCMD_FRAME(184, 5), ANIMCMD_END };

const union AnimCmd *const sPokenavSpinningAnimTable[] =
{
    sPokenavSpinningFrame00,
    sPokenavSpinningFrame01,
    sPokenavSpinningFrame02,
    sPokenavSpinningFrame03,
    sPokenavSpinningFrame04,
    sPokenavSpinningFrame05,
    sPokenavSpinningFrame06,
    sPokenavSpinningFrame07,
    sPokenavSpinningFrame08,
    sPokenavSpinningFrame09,
    sPokenavSpinningFrame10,
    sPokenavSpinningFrame11,
    sPokenavSpinningFrame12,
    sPokenavSpinningFrame13,
    sPokenavSpinningFrame14,
    sPokenavSpinningFrame15,
    sPokenavSpinningFrame16,
    sPokenavSpinningFrame17,
    sPokenavSpinningFrame18,
    sPokenavSpinningFrame19,
    sPokenavSpinningFrame20,
    sPokenavSpinningFrame21,
    sPokenavSpinningFrame22,
    sPokenavSpinningFrame23,
};

const union AffineAnimCmd sPokenavSpinningAffineAnim[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 16),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sPokenavSpinningAffineAnimTable[] =
{
    sPokenavSpinningAffineAnim,
};

const struct SpriteTemplate sPokenavSpinningSpriteTemplate =
{
    .tileTag = 0,
    .paletteTag = 0,
    .oam = &sPokenavSpinningOam,
    .anims = sPokenavSpinningAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

const struct SpriteSheet gSpriteSheet_PokenavBlueLight = {PokenavBlueLightTiles, 0x100, 25};

const struct SpritePalette gSpritePalette_PokenavBlueLight = {PokenavBlueLightPalette, 17};

const struct OamData sPokenavMainMenuNavOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 1,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate sPokenavMainMenuNavSpriteTemplate =
{
    .tileTag = 25,
    .paletteTag = 17,
    .oam = &sPokenavMainMenuNavOam,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc105,
};

const struct SpritePalette gPokenavMenuOptionsSpritePalettes[] =
{
    {gPokenavMenuOptions3_Pal, 2},
    {gPokenavCondition5_Pal, 3},
    {0x0, 0},
};

const struct OamData gOamData_AffineOff_ObjNormal_64x32 =
{
    .shape = 1,
    .size = 3,
    .priority = 1,
};

const union AnimCmd sPokenavMenuOptionFrame00[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd sPokenavMenuOptionFrame01[] =
{
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END,
};

const union AnimCmd sPokenavMenuOptionFrame02[] =
{
    ANIMCMD_FRAME(64, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sPokenavMenuOptionAnimTable[] =
{
    sPokenavMenuOptionFrame00,
    sPokenavMenuOptionFrame01,
    sPokenavMenuOptionFrame02,
};

const struct SpriteTemplate sPokenavMenuOptionSpriteTemplate =
{
    .tileTag = 1,
    .paletteTag = 2,
    .oam = &sPokenavMenuOptionOam,
    .anims = sPokenavMenuOptionAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc110,
};

const struct SpriteTemplate sPokenavMenuOptionAltSpriteTemplate =
{
    .tileTag = 1,
    .paletteTag = 3,
    .oam = &sPokenavMenuOptionOam,
    .anims = sPokenavMenuOptionAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc110,
};

const struct OamData sPokenavConditionTabOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = ST_OAM_H_RECTANGLE,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd sPokenavConditionTabFrame00[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd sPokenavConditionTabFrame01[] =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sPokenavConditionTabAnimTable[] =
{
    sPokenavConditionTabFrame00,
    sPokenavConditionTabFrame01,
};

const struct SpriteTemplate sPokenavConditionTabSpriteTemplate =
{
    .tileTag = 2,
    .paletteTag = 2,
    .oam = &sPokenavConditionTabOam,
    .anims = sPokenavConditionTabAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc110,
};

const struct SpriteTemplate sPokenavConditionTabAltSpriteTemplate =
{
    .tileTag = 2,
    .paletteTag = 3,
    .oam = &sPokenavConditionTabOam,
    .anims = sPokenavConditionTabAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc110,
};

const struct OamData sPokenavScrollIndicatorOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = ST_OAM_SQUARE,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteSheet gPokenavScrollIndicatorSpriteSheet = {NULL, 0x800, 6};

const struct SpriteTemplate sPokenavScrollIndicatorSpriteTemplate =
{
    .tileTag = 6,
    .paletteTag = 6,
    .oam = &sPokenavScrollIndicatorOam,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc119,
};

const struct SpritePalette gPokenavScrollIndicatorSpritePalette = {NULL, 6};

const struct SpriteSheet gPokenavArrowSpriteSheets[] =
{
    {gPokenavArrow_Gfx, 0x40, 9},
    {gPokenavUpDownArrows_Gfx, 0x80, 10},
    {},
};

const struct SpritePalette gPokenavArrowSpritePalette = {gPokenavArrowsPalette, 9};

const struct OamData sPokenavSmallArrowOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = ST_OAM_V_RECTANGLE,
    .x = 0,
    .matrixNum = 0,
    .size = 0,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate sPokenavSmallArrowSpriteTemplate =
{
    .tileTag = 9,
    .paletteTag = 9,
    .oam = &sPokenavSmallArrowOam,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc127,
};

const union AnimCmd sPokenavSmallArrowFrame00[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_END,
};

const union AnimCmd sPokenavSmallArrowFrame01[] =
{
    ANIMCMD_FRAME(2, 3),
    ANIMCMD_END,
};

const union AnimCmd *const sPokenavSmallArrowAnimTable[] =
{
    sPokenavSmallArrowFrame00,
    sPokenavSmallArrowFrame01,
};

const struct OamData sPokenavUpDownArrowOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = ST_OAM_H_RECTANGLE,
    .x = 0,
    .matrixNum = 0,
    .size = 0,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate sPokenavUpDownArrowSpriteTemplate =
{
    .tileTag = 10,
    .paletteTag = 9,
    .oam = &sPokenavUpDownArrowOam,
    .anims = sPokenavSmallArrowAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc128,
};

const struct OamData gOamData_AffineOff_ObjNormal_16x16_8 =
{
    .size = 1,
    .priority = 2,
};

const union AnimCmd sPokenavConditionBallFrame00[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd sPokenavConditionBallFrame01[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sPokenavConditionBallAnimTable[] =
{
    sPokenavConditionBallFrame00,
    sPokenavConditionBallFrame01,
};

const struct SpriteSheet gPokenavConditionSpriteSheets[] =
{
    {gPokenavPokeballTiles, 0x100, 3},
    {gPokenavExtraGfx04, 0x20, 4},
    {gPokenavConditionMenuCancel_Gfx, 0x100, 5},
    {},
};

const struct SpritePalette gPokenavConditionSpritePalettes[] =
{
    {gPokenavConditionPokeball_Pal, 4},
    {gPokenavCondition4_Pal, 5},
    {NULL, 0},
};

const struct SpriteTemplate sPokenavConditionBallSpriteTemplate =
{
    .tileTag = 3,
    .paletteTag = 4,
    .oam = &gOamData_AffineOff_ObjNormal_16x16_8,
    .anims = sPokenavConditionBallAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc131,
};

const u16 gPokenavExtraPalette11[] = INCBIN_U16("graphics/pokenav/83E4678.gbapal");

const u16 gPokenavRibbonsIconGfx[][2] =
{
    {0, 0},
    {1, 0},
    {2, 0},
    {3, 0},
    {4, 0},
    {1, 1},
    {2, 1},
    {3, 1},
    {4, 1},
    {1, 2},
    {2, 2},
    {3, 2},
    {4, 2},
    {1, 3},
    {2, 3},
    {3, 3},
    {4, 3},
    {1, 4},
    {2, 4},
    {3, 4},
    {4, 4},
    {5, 0},
    {6, 0},
    {7, 1},
    {8, 2},
    {9, 1},
    {9, 3},
    {9, 4},
    {10, 3},
    {10, 4},
    {11, 0},
    {11, 1},
};

const struct OamData sPokenavRibbonSparkleOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_NORMAL,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = ST_OAM_SQUARE,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AffineAnimCmd sPokenavRibbonSparkleAffineAnim[] =
{
    AFFINEANIMCMD_FRAME(0x80, 0x80, 0, 0),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd sPokenavRibbonIconAffineAnim[] =
{
    AFFINEANIMCMD_FRAME(0x80, 0x80, 0, 0),
    AFFINEANIMCMD_FRAME(0x20, 0x20, 0, 4),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd sPokenavRibbonIconShrinkAffineAnim[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0xFFE0, 0xFFE0, 0, 4),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const sPokenavRibbonAffineAnimTable[] =
{
    sPokenavRibbonSparkleAffineAnim,
    sPokenavRibbonIconAffineAnim,
    sPokenavRibbonIconShrinkAffineAnim,
};

const struct SpriteTemplate sPokenavRibbonSparkleSpriteTemplate =
{
    .tileTag = 11,
    .paletteTag = 10,
    .oam = &sPokenavRibbonSparkleOam,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sPokenavRibbonAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

const struct SpriteSheet gPokenavSparkleSpriteSheet = {gPokenavSparkle_Gfx, 0x0380, 0x0017};

const struct SpritePalette gPokenavSparkleSpritePalette = {gPokenavSparkle_Pal, 0x000f};

const s16 gPokenavConditionSparkleOffsets[][2] =
{
    { 0 , -35},
    { 20, -28},
    { 33, -10},
    { 33,  10},
    { 20,  28},
    { 0 ,  35},
    {-20,  28},
    {-33,  10},
    {-33, -10},
    {-20, -28},
};

const struct OamData sPokenavConditionSparkleOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = ST_OAM_SQUARE,
    .x = 0,
    .matrixNum = 0,
    .size = 1,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd sPokenavConditionSparkleFrames[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_FRAME(12, 5),
    ANIMCMD_FRAME(16, 5),
    ANIMCMD_FRAME(20, 5),
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sPokenavConditionSparkleAnimTable[] =
{
    &sPokenavConditionSparkleFrames[0],
    &sPokenavConditionSparkleFrames[2],
    &sPokenavConditionSparkleFrames[4],
    &sPokenavConditionSparkleFrames[6],
    &sPokenavConditionSparkleFrames[8],
    &sPokenavConditionSparkleFrames[10],
    &sPokenavConditionSparkleFrames[12],
};

const struct SpriteTemplate sPokenavConditionSparkleSpriteTemplate =
{
    .tileTag = 23,
    .paletteTag = 15,
    .oam = &sPokenavConditionSparkleOam,
    .anims = sPokenavConditionSparkleAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc165,
};

const struct SpritePalette gPokenavIconSpritePalette = {gPokenavIconPalette, 16};

const union AnimCmd sPokenavMonIconFrames[] =
{
    ANIMCMD_FRAME(0, 12),
    ANIMCMD_FRAME(16, 12),
    ANIMCMD_FRAME(32, 12),
    ANIMCMD_FRAME(48, 12),
    ANIMCMD_FRAME(64, 12),
    ANIMCMD_FRAME(80, 12),
    ANIMCMD_FRAME(96, 12),
    ANIMCMD_FRAME(112, 12),
    ANIMCMD_JUMP(0),
};

const union AnimCmd *const sPokenavMonIconAnimTable[] =
{
    sPokenavMonIconFrames,
};

const struct OamData sPokenavMonIconOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = ST_OAM_SQUARE,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate sPokenavMonIconSpriteTemplate =
{
    .tileTag = 24,
    .paletteTag = 16,
    .oam = &sPokenavMonIconOam,
    .anims = sPokenavMonIconAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = Pokenav_StateFunc169,
};

const struct SpritePalette gPokenavTrainerEyesSpritePalette = {gPokenavTrainerEyesPalette, 18};

const struct OamData sPokenavTrainerEyesOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = ST_OAM_H_RECTANGLE,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 3,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate sPokenavTrainerEyesSpriteTemplate =
{
    .tileTag = 26,
    .paletteTag = 18,
    .oam = &sPokenavTrainerEyesOam,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

const u8 gPokenavRadarPointRadii[] =
{
    4,   5,  6,  7,  8,  9,  9, 10, 10, 11, 11, 12, 12, 13, 13, 13,
    13, 14, 14, 14, 14, 15, 15, 15, 15, 16, 16, 16, 16, 16, 16, 17,
    17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 18, 19, 19, 19, 19, 19,
    19, 19, 19, 20, 20, 20, 20, 20, 20, 20, 20, 21, 21, 21, 21, 21,
    21, 21, 21, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 23, 23, 23,
    23, 23, 23, 23, 23, 23, 23, 24, 24, 24, 24, 24, 24, 24, 24, 24,
    24, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 26, 26, 26,
    26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 27, 27, 27, 27, 27, 27,
    27, 27, 27, 27, 27, 27, 27, 28, 28, 28, 28, 28, 28, 28, 28, 28,
    28, 28, 28, 28, 28, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
    29, 29, 29, 29, 29, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31,
    31, 31, 31, 31, 31, 31, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33,
    33, 33, 33, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34, 34,
    34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 35,
};

const struct ScanlineEffectParams gPokenavScanlineEffectParams =
{
    (void *)REG_ADDR_WIN0H,
    ((DMA_ENABLE | DMA_START_HBLANK | DMA_32BIT | DMA_REPEAT | DMA_DEST_RELOAD) << 16) | 1,
    1,
    0,
};

const u16 gPokenavRibbonMonDataFields[] =
{
    MON_DATA_CHAMPION_RIBBON,
    MON_DATA_COOL_RIBBON,
    MON_DATA_BEAUTY_RIBBON,
    MON_DATA_CUTE_RIBBON,
    MON_DATA_SMART_RIBBON,
    MON_DATA_TOUGH_RIBBON,
    MON_DATA_WINNING_RIBBON,
    MON_DATA_VICTORY_RIBBON,
    MON_DATA_ARTIST_RIBBON,
    MON_DATA_EFFORT_RIBBON,
    MON_DATA_MARINE_RIBBON,
    MON_DATA_LAND_RIBBON,
    MON_DATA_SKY_RIBBON,
    MON_DATA_COUNTRY_RIBBON,
    MON_DATA_NATIONAL_RIBBON,
    MON_DATA_EARTH_RIBBON,
    MON_DATA_WORLD_RIBBON,
};

const struct TrainersEyeGymLeadersAndE4 sGymLeaderTrainersEye[13] = {
    {TRAINER_ROXANNE,       MAPSEC_RUSTBORO_CITY},
    {TRAINER_BRAWLY,        MAPSEC_DEWFORD_TOWN},
    {TRAINER_WATTSON,       MAPSEC_MAUVILLE_CITY},
    {TRAINER_FLANNERY,      MAPSEC_LAVARIDGE_TOWN},
    {TRAINER_NORMAN,        MAPSEC_PETALBURG_CITY},
    {TRAINER_WINONA,        MAPSEC_FORTREE_CITY},
    {TRAINER_TATE_AND_LIZA, MAPSEC_MOSSDEEP_CITY},
    {TRAINER_WALLACE,       MAPSEC_SOOTOPOLIS_CITY},
    {TRAINER_SIDNEY,        MAPSEC_EVER_GRANDE_CITY},
    {TRAINER_PHOEBE,        MAPSEC_EVER_GRANDE_CITY},
    {TRAINER_GLACIA,        MAPSEC_EVER_GRANDE_CITY},
    {TRAINER_DRAKE,         MAPSEC_EVER_GRANDE_CITY},
    {TRAINER_STEVEN,        MAPSEC_EVER_GRANDE_CITY}
};

const u8 sPokenavConditionMenuData[] = {
    0x00, 0x50, 0xFF, 0x7F, 0x00, 0x00, 0x5B, 0x6F, 0x00, 0x00, 0xF6, 0x5A, 0x9D, 0x77, 0xEF, 0x3D,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

const u8 gPokenavConditionMenuMisc_Gfx[] = INCBIN_U8("graphics/pokenav/condition_menu_misc.4bpp");
