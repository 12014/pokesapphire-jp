#ifndef GUARD_FLDEFF_MISC_H
#define GUARD_FLDEFF_MISC_H

void PopSecretBaseBalloon(s16 metatileId, s16 x, s16 y);
void ShatterSecretBaseBreakableDoor(s16 x, s16 y);
void PlaySecretBaseMusicNoteMatSound(s16 metatileId);
void DoSecretBaseGlitterMatSparkle(void);

void FldeffPoison_Start(void);
bool32 FldeffPoison_IsActive(void);

u8 CreateRecordMixingSprite(void);
void DestroyRecordMixingSprite(void);

bool8 SetUpFieldMove_SoftBoiled(void);
void HandleDoPokemonMenuSwitch(u8 taskid);

#endif // GUARD_FLDEFF_MISC_H
