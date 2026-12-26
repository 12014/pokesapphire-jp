#ifndef GUARD_DECORATION_H
#define GUARD_DECORATION_H

#include "task.h"
#include "menu.h"
#include "menu_helpers.h"

enum DecorPerm {
    /*
     * The nomenclature here describes collision and placement permissions, in that order.
     */
    DECORPERM_SOLID_FLOOR,
    DECORPERM_PASS_FLOOR,
    DECORPERM_BEHIND_FLOOR,
    DECORPERM_NA_WALL,
    DECORPERM_SOLID_MAT
};

enum DecorShape {
    /*
     * Width-x-height
     */
    DECORSHAPE_1x1,
    DECORSHAPE_2x1,
    DECORSHAPE_3x1, // unused
    DECORSHAPE_4x2,
    DECORSHAPE_2x2,
    DECORSHAPE_1x2,
    DECORSHAPE_1x3, // unused
    DECORSHAPE_2x4,
    DECORSHAPE_3x3,
    DECORSHAPE_3x2
};

enum DecoCat {
    /*
     * In which category you can find the decoration in the PC.
     */
    /*0*/ DECORCAT_DESK,
    /*1*/ DECORCAT_CHAIR,
    /*2*/ DECORCAT_PLANT,
    /*3*/ DECORCAT_ORNAMENT,
    /*4*/ DECORCAT_MAT,
    /*5*/ DECORCAT_POSTER,
    /*6*/ DECORCAT_DOLL,
    /*7*/ DECORCAT_CUSHION
};

struct Decoration
{
    /*0x00*/ u8 id;
    /*0x01*/ u8 name[11];
    /*0x0C*/ u8 permission;
    /*0x0D*/ u8 shape;
    /*0x0E*/ u8 category;
    /*0x10*/ u16 price;
    /*0x14*/ const u8 *description;
    /*0x18*/ const u16 *tiles;
};

struct DecoPCPointers
{
    /* 0x00 */ u8 *items;
    /* 0x04 */ u8 *pos;
    /* 0x08 */ u8 size;
    /* 0x09 */ u8 isPlayerRoom;
};

struct DecorationInventory
{
    u8 *items;
    u8 size;
};

struct sDecorationData003
{
    const u8 *tiles;
    const u8 *y;
    const u8 *x;
    u8 size;
};

extern const struct sDecorationData003 gDecorationShapeGraphics[];

struct sDecorationData001
{
    /*0x000; 0x02038900*/ const struct Decoration *decoration;
    /*0x004; 0x02038904*/ u16 tiles[0x40];
    /*0x084; 0x02038984*/ u8 image[0x800];
    /*0x884; 0x02039184*/ u16 palette[16];
};

struct sDecorationsData001
{
    u8 shape;
    u8 size;
    u8 x;
    u8 y;
};

struct sDecorationData002
{
    u8 decorId;
    u8 width;
    u8 height;
    u16 flagId;
};

extern const struct sDecorationsData001 gDecorationShapeInfo[];
extern const struct SpritePalette gDecorationCameraSpritePalette;
extern const struct SpritePalette gDecorationMaleSpritePalette;
extern const struct SpritePalette gDecorationFemaleSpritePalette;
extern const struct SpriteTemplate sDecorationPlacementCursorSpriteTemplate;
extern const struct SpriteTemplate sDecorationPutAwayCursorSpriteTemplate;
extern const struct OamData sDecorationPutAwayCursorOamData;
extern const union AnimCmd sDecorationPutAwayCursorAnim[];

extern const struct Decoration gDecorations[];
extern struct sDecorationData001 sPlaceDecorationGraphicsDataBuffer;
extern u8 *gCurDecorationItems;
extern u8 gDecorationData005[];
extern u8 gDecorationData006[];
extern struct OamData gDecorationOamData;

extern u8 sDecorationActionsCursorPos;
extern u8 sNumOwnedDecorationsInCurCategory;
extern u8 sDecorationItemsCursorPos;
extern u8 sDecorationItemsVisibleRows;
extern u8 sDecorationItemsScrollOffset;
extern u8 gCurDecorationIndex;
extern u8 sCurDecorationCategory;
extern u8 sSecretBaseItemsIndicesBuffer[16];
extern u8 sPlayerRoomItemsIndicesBuffer[12];
extern u16 sCurDecorMapX;
extern u16 sCurDecorMapY;
extern u8 sDecor_CameraSpriteObjectIdx1;
extern u8 sDecorCameraObjectId;
extern u8 sDecorationLastDirectionMoved;
extern u8 sDecorRearrangementCount;
extern const struct YesNoFuncTable sPlacePutAwayYesNoFunctions[];
extern struct sDecorationData002 sDecorRearrangementDataBuffer[16];

extern const u16 gDecorationData007[3];
extern const struct DecorationInventory gDecorationInventories[];
extern const u8 *const gDecorationCategoryNames[];
extern const u8 *const gDecorationStorageActions[];
extern u8 sDecorMenuWindowIds[];
extern const struct MenuAction2 gDecorationCategoryActions[];
extern const struct YesNoFuncTable gDecorationYesNoFunctions[];
extern const u8 gDecorationData001[];
extern const u8 sDecorationStandElevations[];
extern const u8 sDecorationSlideElevation[];
extern const struct YesNoFuncTable sPlaceDecorationYesNoFunctions;
extern const struct YesNoFuncTable sCancelDecoratingYesNoFunctions;
extern const struct YesNoFuncTable sReturnDecorationYesNoFunctions;
extern const struct YesNoFuncTable sStopPuttingAwayDecorationsYesNoFunctions;
extern const struct YesNoFuncTable sTossDecorationYesNoFunctions;

extern void ExitTraderMenu(u8); // src/trader
extern void ReshowPlayerPC(u8); // src/player_pc
void Task_SecretBasePC_Decoration(u8);

void Task_SecretBasePC_Decoration(u8 taskId);
void LoadPaletteInitialize(void);
void Task_DecorationPCProcessMenuInput(u8);
void PrintCurMainMenuDescription(void);
void gpu_pal_decompress_alloc_tag_and_upload(u8);
void ReinitDecorationCategoriesWindow(u8);
void SelectDecorationCategory(u8);
void ExitDecorationCategoriesMenu(u8);
void ReturnToActionsMenuFromCategories(u8);
void ShowDecorationCategoriesWindow(u8);
void CopyDecorationCategoryName(u8 *, u8);
void SetTaskIdUpdate(u8);
void HandleFunc(u8);
void PrintDecorationItemMenuItems(u8, u8);
void AddDecorationItemsWindow(u8);
void HandleMenuDrawStdWindowUpdate(u8);
void PrintDecorationItemDescription(u8);
void InitDecorationItemsCursorPos(u8);
bool8 IsSelectedDecorInThePC(void);
void ShowDecorationOnMap(u16, u16, u16);
void Task_PlaceDecoration(u8);
void SetUpDecorationShape(u8);
void AddDecorationIconObjectFromObjectEvent(struct sDecorationData001 *, u8);
void SetUpPlacingDecorationPlayerAvatar(u8, struct sDecorationData001 *);
void AttemptPlaceDecoration_(u8);
void PlaceDecorationPrompt(u8);
void PlaceDecoration_(u8);
void CancelDecoratingPrompt(u8);
void CancelDecorating_(u8);
void c1_overworld_prev_quest(u8);
void FieldCB_InitDecorationItemsWindow(void);
void ResetCursorMovement(void);
void ContinueDecorating(u8);
void CantPlaceDecorationPrompt(u8);
void InitTaskIdInitialize(struct sDecorationData001 *);
void InitMapHeader(u16 *, u16);
void InitTiles(struct sDecorationData001 *);
void InitDecorationShapeGraphics(struct sDecorationData001 *);
void SetDecorationShapeInfo(u8);
void InitializePuttingAwayCursorSprite(struct Sprite *);
void InitializePuttingAwayCursorSprite2(struct Sprite *);
bool8 HasDecorationsInUse(u8);
void Task_ContinuePuttingAwayDecorations(u8);
void ContinuePuttingAwayDecorations(u8);
void AttemptPutAwayDecoration_(u8);
void ContinuePuttingAwayDecorationsPrompt(u8);
void AttemptMarkDecorUnderCursorForRemoval(u8);
void ReturnDecorationPrompt(u8);
void StopPuttingAwayDecorations_(u8);
void Task_StopPuttingAwayDecorations(u8);
void StopPuttingAwayDecorationsPrompt(u8);
void FieldCB_StopPuttingAwayDecorations(void);
void InitializeCameraSprite1(struct Sprite *);
void LoadPlayerSpritePalette(void);
void FreePlayerSpritePalette(void);
void TossDecorationPrompt(u8);
void HandleVarSet(u8);

void GetNumDecorationsInInventoryInitialize(u8);
void DecorationItemsMenuAction_AttemptPlace(u8);
void DecorationItemsMenuAction_Cancel(u8);
void HandleFadeScreen(u8);
void GetNumDecorationsInInventoryUpdate(u8);
void DecorationItemsMenuAction_AttemptToss(u8);
void DecorationItemsMenuAction_Trade(u8);

void LoadScrollIndicatorPaletteInitialize(u8);
void AttemptPlaceDecoration(u8);
void AttemptCancelPlaceDecoration(u8);
void PlaceDecoration(u8);
void CancelDecorating(u8);
void AttemptPutAwayDecoration(u8);
void AttemptCancelPutAwayDecoration(u8);
void PutAwayDecoration(u8);
void StopPuttingAwayDecorations(u8);
void TossDecoration(u8);
void DoPlayerPCDecoration(u8);

#endif
