#ifndef GUARD_DEBUG_H
#define GUARD_DEBUG_H

// matsuda_debug_menu
bool8 InitMatsudaDebugMenu(void);
void PrepareContestArtistDebugResult(void);

// crash
void Crash(const u8 *text);

// sound_check_menu
void CB2_StartSoundCheckMenu(void);

// sogabe_debug_menu
int InitSogabeDebugMenu(void);

#endif // GUARD_DEBUG_H
