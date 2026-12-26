#ifndef GUARD_BATTLE_ANIM_INTERNAL_H
#define GUARD_BATTLE_ANIM_INTERNAL_H

#include "data.h"
#include "sprite.h"
#include "task.h"

struct BattleAnimBgData {
    u8 *field_0;
    u8 *field_4;
    u8 field_8;
};

struct TransformStatus
{
    u8 unk0;
    u16 species;
};

u8 GetBattlerSpriteCoord(u8, u8);
u8 GetBattlerSpriteFinal_Y(u8 slot, u16 species, u8 a3);
u8 GetAnimBattlerSpriteId(u8 bank);
void StoreSpriteCallbackInData(struct Sprite *sprite, void(*callback)(struct Sprite *));
void ConvertPosDataToTranslateLinearData(struct Sprite *sprite);
void TranslateSpriteOverDuration(struct Sprite *sprite);
void TranslateMonBGUntil(struct Sprite *sprite);
void TranslateMonBGSubPixelUntil(struct Sprite *sprite);
u8 GetBattlerSide(u8);
u8 GetBattlerSide(u8 side);
u8 GetBattlerSide(u8 slot);
u8 GetBattlerPosition(u8);
u8 GetBattlerPosition(u8 slot);
u8 GetBattlerAtPosition(u8);
u8 GetBattlerAtPosition(u8 state);
bool8 IsBattlerSpritePresent(u8);
bool8 IsDoubleBattle();
u8 IsDoubleBattle(void);
bool8 IsDoubleBattle(void);
void GetBattleAnimBg1Data(struct BattleAnimBgData * unk);
u8 GetBattleBgPaletteNum();
void InitSpriteDataForLinearTranslation(struct Sprite *sprite);
void InitAnimLinearTranslation(struct Sprite *sprite);
bool8 TranslateAnimLinear(struct Sprite *sprite);
void TranslateAnimLinearUntil(struct Sprite *sprite);
void AnimFastTranslateLinearWaitEnd(struct Sprite *sprite);
void obj_id_set_rotscale(u8 sprite, s16, s16, u16);
bool8 ShouldRotScaleSpeciesBeFlipped();
void PrepareBattlerSpriteForRotScale(u8 sprite, u8);
void ResetSpriteRotScale(u8 sprite);
void SetBattlerSpriteYOffsetFromRotation(u8 sprite);
void AnimThrowProjectile_Step(struct Sprite *sprite);
void AnimTravelDiagonally(struct Sprite *sprite);
void AnimTask_AlphaFadeIn_Step(u8 task);
void AnimTask_BlendMonInAndOutSetup(struct Task *task);
void AnimTask_BlendMonInAndOutStep(u8 taskId);
void SetBattlerSpriteYOffsetFromYScale(u8 sprite);
u16 GetBattlerYDeltaFromSpriteId(u8 sprite);
void StorePointerInVars(s16 *bottom, s16 *top, const void *ptr);
void *LoadPointerFromVars(s16 bottom, s16 top);
// u8 a2 := u8 sprite
void PrepareEruptAnimTaskData(struct Task *task, u8 a2, s16 a3, s16 a4, s16 a5, s16 a6, u16 a7);
u8 UpdateEruptAnimTask(struct Task *task);
void UpdateBattlerSpritePriorities();
u8 GetBattlerSpriteSubpriority(u8 bank);
u8 GetBattlerPosition_permutated(u8 slot);
void AnimTask_AttackerPunchWithTrace_Step(u8 taskId);
void CreateBattlerTrace(struct Task *task, u8 taskId);
void AnimBattlerTrace(struct Sprite *sprite);
void AnimWeatherBallUp_Step(struct Sprite *sprite);
void Trade_MoveSelectedMonToTarget(struct Sprite *sprite);
void InitAnimSpritePos(struct Sprite *sprite, u8);
void InitSpritePosToAnimTarget(struct Sprite *sprite, bool8);
void StartAnimLinearTranslation(struct Sprite *sprite);
void InitAnimFastLinearTranslationWithSpeed(struct Sprite *sprite);
void InitAnimArcTranslation(struct Sprite *sprite);
void InitAnimFastLinearTranslationWithSpeedAndPos(struct Sprite *sprite);
void WaitAnimForDuration(struct Sprite *sprite);
void InitAndRunAnimFastLinearTranslation(struct Sprite *sprite);
void RunStoredCallbackWhenAnimEnds(struct Sprite *sprite);
void TranslateSpriteLinearAndFlicker(struct Sprite *sprite);
void DestroyAnimSpriteAndDisableBlend(struct Sprite *sprite);
void SetSpriteCoordsToAnimAttackerCoords(struct Sprite *sprite);
void TranslateSpriteLinearFixedPoint(struct Sprite *sprite);
void RunStoredCallbackWhenAffineAnimEnds(struct Sprite *sprite);
void TranslateSpriteInEllipse(struct Sprite *sprite);
void InitAnimLinearTranslationWithSpeedAndPos(struct Sprite *sprite);
void TranslateSpriteInCircle(struct Sprite *sprite);
void TranslateSpriteInGrowingCircle(struct Sprite *sprite);
void AnimSpriteOnMonPos(struct Sprite *sprite);
void SetAverageBattlerPositions(u8 slot, u8 a2, s16 *a3, s16 *a4);
u8 GetBattlerSpriteBGPriority(u8 slot);
s16 GetBattlerSpriteCoordAttr(u8 slot, u8 a2);
u16 ArcTan2Neg(s16 a, s16 b);
void TrySetSpriteRotScale(struct Sprite *sprite, bool8 a2, s16 xScale, s16 yScale, u16 rotation);
void SetAnimSpriteInitialXOffset(struct Sprite *sprite, s16 a2);
u8 GetBattlerSpriteCoord2(u8 slot, u8 a2);
u32 GetBattlePalettesMask(u8 a1, u8 a2, u8 a3, u8 a4, u8 a5, u8 a6, u8 a7);
u32 GetBattleMonSpritePalettesMask(u8 a1, u8 a2, u8 a3, u8 a4);
s16 duplicate_obj_of_side_rel2move_in_transparent_mode(u8 a1);
void obj_delete_but_dont_free_vram(struct Sprite *sprite);
void SetGrayscaleOrOriginalPalette(u16 a1, bool8 a2);
void PrepareAffineAnimInTaskData(struct Task *task, u8 a2, const void *a3);
bool8 RunAffineAnimFromTaskData(struct Task *task);
u8 GetBattlerYCoordWithElevation(u8 slot);
void DestroySpriteAndMatrix(struct Sprite *sprite);
bool8 TranslateAnimArc(struct Sprite *sprite);
bool8 AnimFastTranslateLinear(struct Sprite *sprite);
void SetSpritePrimaryCoordsFromSecondaryCoords(struct Sprite *sprite);
void InitAnimLinearTranslationWithSpeed(struct Sprite *sprite);
void TranslateAnimSpriteToTargetMonLocation(struct Sprite *sprite);
void UpdateAnimBg3ScreenSize(bool8 a1);
void SetBattlerSpriteYOffsetFromOtherYScale(u8 sprite, u8 sprite2);
u8 CreateInvisibleSpriteCopy(int bank, u8 sprite, int species);
void AnimThrowProjectile(struct Sprite *sprite);
void AnimWeatherBallDown(struct Sprite *sprite);
void GetBgDataForTransform(struct BattleAnimBgData*, u8);
u8 CreateAdditionalMonSpriteForMoveAnim(u16 species, bool8 isBackpic, u8 a3, s16 a4, s16 a5, u8 a6, u32 a7, u32 a8);
void ResetSpriteRotScale_PreserveAffine(struct Sprite *sprite);
void DestroySpriteAndFreeResources_(struct Sprite *sprite);
void DestroyAnimVisualTaskAndDisableBlend(u8 task);
u8 GetSpritePalIdxByBattler(u8);

struct BattleAnimHelperPosition
{
    u8 x;
    u8 y;
};

extern const struct BattleAnimHelperPosition gBattleAnimBattlerCoords[][4];
extern const struct MonCoords gCastformFrontSpriteCoords[];
extern const u8 gCastformElevations[];
extern const u8 gCastformBackSpriteYCoords[];
extern const struct SpriteTemplate sBattleAnimMonSpriteTemplate[];
extern const struct SpriteSheet gMonPlaceholderSpriteSheets[];

#endif // GUARD_BATTLE_ANIM_INTERNAL_H
