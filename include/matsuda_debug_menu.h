#ifndef GUARD_MATSUDADEBUG_H
#define GUARD_MATSUDADEBUG_H

#define BIT(n) (1 << (n))

void HandleStateStateHealthboxNickname(u8);
void HandleTextInitWindowAndCleanup(u8);
void HandleStateSharedMem(u8);
u8 MatsudaDebugMenu_Contest(void);
u8 MatsudaDebugMenu_ContestResults(void);
u8 MatsudaDebugMenu_ContestComm(void);
u8 MatsudaDebugMenu_CommTest(void);
u8 MatsudaDebugMenu_SetHighScore(void);
u8 MatsudaDebugMenu_ResetHighScore(void);
u8 MatsudaDebugMenu_SetArtMuseumItems(void);
void SetMatsudaDebugMenuPositions(struct Sprite *sprite);
void HandleStateSetHighScore(struct Sprite *, s8);
void HandleStateSeumItems(struct Sprite *, s8);
void HandleStateDaMoveCallbacks(struct Sprite *, s8);
void HandleStateStateWait(struct Sprite *, s8);
void HandleContestInitAllPokemonInitialize(struct Sprite *, s8);
void HandleContestInitAllPokemonInitialize(struct Sprite *, s8);
void SetContestMons(struct Sprite *, s8);
void SetContestMonsInitialize(struct Sprite *, s8);
void SetContestMonsUpdate(struct Sprite *, s8);
void SetContestMonsFinish(struct Sprite *, s8);
void SetContestMonsWait(struct Sprite *, s8);
void SetContestMonsPrepare(struct Sprite *, s8);
void InitContestMonsInitialize(struct Sprite *, s8);
void InitContestMonsUpdate(struct Sprite *, s8);
void InitContestMonsFinish(struct Sprite *, s8);
void InitContestMonsWait(struct Sprite *, s8);
void HandleContestInitAllPokemon(struct Sprite *, s8);
void MainCallbackContestMonRoundPoints(struct Sprite *, s8);

#endif
