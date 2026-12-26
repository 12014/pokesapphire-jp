#ifndef GUARD_EASYCHAT_H
#define GUARD_EASYCHAT_H

#include "constants/easy_chat.h"

struct Sprite;

extern const u8 *const gEasyChatGroupWords[EC_NUM_GROUPS];
extern const u16 gEasyChatGroupOrders[EC_NUM_ALPHABET_GROUPS + 1];
extern const u8 gEasyChatWordsAlphabetized[2998];
extern const u8 gEasyChatGroupSizes[EC_NUM_GROUPS];
extern const u8 *const gEasyChatGroupNames[EC_NUM_GROUPS];
extern const u8 gEasyChatUnusedTrailingText[];

struct UnknownEasyChatStruct1
{
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    void *unk8;
    u16 unkC;
};

struct Shared1000
{
    void (*unk0)(void);  // main cb 2
    u16 *unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;  // length of contestant array
    u8 unkB;  // reporter talked to (Gabby or Ty)
    u16 unkC[9];
    void (*unk20)(void);
    u16 unk24;
    u8 unk26;
    u8 unk27;
    u16 unk28;
    u8 unk2A[8][3];
    u8 unk40[4][14];
    u8 unk78[5];
    u8 unk7D;
    u8 unk7E[3];
    s8 unk83;
    s8 unk84;
    s8 unk85;
    s8 unk86;
    bool8 unk87;
    u16 unk88;
    u16 unk8A;
    u8 unk8C[3][3];
    u8 unk96;
    u8 filler97;
    struct Sprite *unk98;
    struct Sprite *unk9C;
    struct Sprite *unkA0;
    struct Sprite *unkA8;
    struct Sprite *unkAC[2];
    struct Sprite *unkB4[2];
    u8 unkBC;
    u8 fillerBD;
    u16 unkBE;
    u16 fillerBC;
    u16 unkC2;
    u16 unkC4;
    u16 fillerC2;
    u16 unkC8[(0x148-0xC8)/16][8];
    struct UnknownEasyChatStruct1 unk148[(0x1A8-0x148)/12];
    s8 unk1A8;
    s8 unk1A9;
    s8 unk1AA[8];
    s8 unk1B5;
    s8 unk1B6;
    s8 unk1B7;
    u8 unk1B8;
    u8 unk1B9;
    u8 filler1D3;
    u16 unk1BA;
    u16 unk1BC;
    u8 unk1BE;
    s8 unk1BF;
    s8 unk1C0;
    u8 filler1DB;
    u32 unk1DC;
    u16 unk1C8[30 * 20];
    u16 unk690[20 * 6];
    u16 unk780[30 * 6];
    u16 unk8E8[30 * 8];
    u16 unkAC8[20 * 4];
    u16 unkB68[11 * 4];
    u16 unk6C8[30 * 10];
    u16 unkE18[6 * 8];
    u32 unkE78;
    u16 wordSortCounts[22];
    u16 unlockedAlphabetWords[45][120];
    u16 numUnlockedAlphabetWords[45];
    u16 unk4178[22];
    const u8 *ecWordStrings[22][256];
    s8 unk9160;
    s8 unk9161;
    s8 unk9162[86];
    s8 unk9A28;
    s8 unk9A29;
    u16 unk9A2A[86][3];
    u8 unk9C32;
    u8 filler93BF;
    u16 unk9C34[3][9];
    s8 *unk9C6C;
    u8 unk9C70;
    s8 unk9C71;
    u8 filler93FE[2];
    u32 unk9400;
    u16 unk9404;
    u16 unk9406;
    u16 unk9408[2];
    u8 unk9C80[0x73];
    u8 unk947F[22];
    u8 unk9495[10];
    u8 unk949F[10];
    u8 unk94A9[64];
    u8 unk94E9[64];
    u8 unk9529[32];
    u8 unk9549[48];
    u8 filler9579[3];
};

// const pointer to shared1000. easy_chat might be two separate files.
extern struct Shared1000 *const gEasyChatStruct;

void ShowEasyChatScreen(void);
void EasyChat_Start(u8 arg0, u16 *arg1, void (*arg2)(void), u8 arg3);
u16 GetRandomEasyChatWordFromGroup(u16 group);
void HandleStateStateBattleParty(u16 *, u16);
void InitEasyChatPhrases(void);
u8 IsEasyChatGroupUnlocked(u8 group);
u16 GetHoennPokedexCountInitialize(u8);
u8 IsEasyChatGroupWords(u16);
u8* EasyChat_GetWordText(u8 *, u16);
u8 *ConvertEasyChatWordsToString(u8 *dst, u16 *words, u16, u16);
u16 HandleStateEasyChatGroup(u16 group);
u8 InitSaveBlockUpdate(u8);
void UnlockTrendySaying(u8);
u8 HandleState(void);
u16 HandleUnlockTrendySaying(void);
bool8 IsTionEasyChat(u16 *words, u16 arg1, u16 arg2, u16 arg3);


#endif
