#ifndef GUARD_FIELD_SCREEN_EFFECT_H
#define GUARD_FIELD_SCREEN_EFFECT_H

void AnimateFlash(u8);
void WriteFlashScanlineEffectBuffer(u8 val);

void palette_bg_fill_white(void);
void palette_bg_fill_black(void);
void pal_fill_black(void);
void pal_fill_black();
void task0A_asap_script_env_2_enable_and_set_ctx_running(u8);
void HandleOverworldPlaySpecialMap(void);
void HandlePalFillBlack(void);
void HandlePaletteBgFillBlack(void);
void HandlePaletteBgFillBlackInitialize(void);
void mapldr_default();
void HandleOverworldPlaySpecialMapInitialize(void);
void CreateStartMenuTaskInitialize(void);
void HandlePalFillBlackInitialize(void);
void HandleOverworldPlaySpecialMapUpdate(void);
bool32 IsTaskIDInitialize(void);
void PlayRainSoundEffectUpdate(void);
void sp13E_warp_to_last_warp(void);
void HandleLockPlayerFieldControlsUpdate(void);
void DoFallWarp(void);
void HandleLockPlayerFieldControlsFinish(u8);
void HandleLockPlayerFieldControlsWait(void);
void HandleLockPlayerFieldControlsPrepare(void);
void TryFadeOutOldMap(void);
void HandleWarpFadeScreen(void);
void Debug_StartNewGameFromLink(void);
void WarpFadeScreen(void);
void pal_fill_for_map_transition(void);

#endif // GUARD_FIELD_SCREEN_EFFECT_H
