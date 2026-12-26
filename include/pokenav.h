#ifndef GUARD_POKENAV_H
#define GUARD_POKENAV_H

#include "main.h"
#include "region_map.h"
#include "mon_markings.h"

struct TrainersEyeStruct {
    /*0x0*/ u16 opponentId;
    /*0x2*/ u16 regionMapSectionId;
    /*0x4*/ u8 rematchTableIdx;
    /*0x5*/ u8 rematchNo;
};

struct UnkPokenavStruct_Sub1 {
    /*0x00*/ void (*unk0)(void);
    /*0x04*/ MainCallback callback;
    /*0x08*/ struct Pokeblock *pokeblock;
    /*0x0C*/ struct Pokemon *pokemon;
    /*0x10*/ u8 stringBuffer[0x40];
    /*0x50*/ u8 unk50;
    /*0x51*/ u8 unk51;
    /*0x52*/ u8 unk52;
    /*0x53*/ u8 unk53;
    /*0x54*/ u8 unk54;
    /*0x55*/ u8 unk55;
    /*0x56*/ u8 unk56;
    /*0x57*/ u8 unk57[5];
    /*0x5c*/ u8 unk5c[5];
    /*0x61*/ u8 unk61[5];
    /*0x66*/ s16 unk66[5];
};

struct UnkPokenavStruct_Sub3 {
    /*0x00*/s16 unk0;
};

struct UnkUsePokeblockSub {
    /*0x0*/ u8 unk0;
    /*0x1*/ u8 unk1;
    /*0x2*/ u16 partyIdx:5;
    /*0x2*/ u16 unk2_5:9;
    /*0x3*/ u16 unk3_14:1;
};

struct UnkPokenav11 {
    u16 unk0;
    u16 unk2;
};

struct UnknownStruct_Pokenav_8FF0 {
    /*0x000*/ u8 unk0[4][5];
    /*0x014*/ struct UnkPokenav11 unk14[4][5];
    /*0x064*/ struct UnkPokenav11 unk64[10][5];
    /*0x12C*/ struct UnkPokenav11 unk12C[5];
    /*0x140*/ u16 unk140[66][2];
    /*0x248*/ u16 unk248[66][2];
    /*0x350*/ u16 unk350;
    /*0x352*/ u16 unk352;
    /*0x354*/ u8 unk354;
    /*0x355*/ u8 unk355;
};

struct UnkPokenavStruct {
    /*0x0000*/ u16 unk0[6][0x40];
    /*0x0300*/ void (*unk300)(void);
    /*0x0304*/ u16 unk304;
    /*0x0306*/ u16 unk306;
    /*0x0306*/ int unk308;
    /*0x030C*/ s16 unk030C;
    /*0x030E*/ s8 unk30E;
    /*0x030F*/ u8 unk30F;
    /*0x0310*/ u8 filler0310[0x1];
    /*0x0311*/ u8 unk311;
    /*0x0312*/ u16 unk312;
    /*0x0314*/ u16 unk314[6];
    /*0x0320*/ struct Sprite *unk320[6][4];
    /*0x0380*/ struct SpriteSheet unk380;
    /*0x0388*/ u8 unk388[0x1400];
    /*0x1788*/ u8 unk1788[0xC00];
    /*0x2388*/ u8 unk2388[0x1800];
    /*0x3B88*/ struct Sprite *unk3B88[2];
    /*0x3B90*/ struct Sprite *unk3B90[2];
    /*0x3B98*/ u8 unk3B98[0x600];
    /*0x4198*/ u8 unk4198[0x600];
    /*0x4798*/ u8 unk4798[0x600];
    /*0x4D98*/ u8 unk4D98[0x600];
    /*0x5398*/ u8 unk5398[0xC00];
    /*0x5F98*/ u8 unk5F98[0x200];
    /*0x6198*/ u8 unk6198[0x200];
    /*0x6398*/ u8 unk6398[0x200];
    /*0x6598*/ u8 unk6598[0x200];
    /*0x6798*/ u8 unk6798[0x200];
    /*0x6998*/ u8 unk6998[0x200];
    /*0x6B98*/ u8 unk6B98[0x200];
    /*0x6D98*/ struct Sprite *unk6D98;
    /*0x6D9C*/ struct Sprite *unk6D9C;
    /*0x6DA0*/ u16 unk6DA0;
    /*0x6DA2*/ u16 unk6DA2;
    /*0x6DA4*/ u16 taskId6DA4;
    /*0x6DA6*/ u8 filler6DA6[0x5];
    /*0x6DAB*/ u8 unk6DAB;
    /*0x6DAC*/ u8 unk6DAC;
    /*0x6DAD*/ s8 unk6DAD;
    /*0x6DAE*/ s8 unk6DAE;
    /*0x6DAF*/ u8 filler6DAF[0x3];
    /*0x6DB2*/ u8 unk6DB2[0x2A];
    /*0x6DDC*/ s8 unk6DDC;
    /*0x6DDD*/ u8 filler6DDD[0x13];
    /*0x6DF0*/ s8 unk6DF0;
    /*0x6DF1*/ u8 filler6DF1[0x0B];
    /*0x6DFC*/ u8 unk6DFC;
    /*0x6DFD*/ u8 filler6DFD[0x17];
    /*0x6E14*/ u8 unk6E14;
    /*0x6E15*/ u8 unk6E15;
    /*0x6E16*/ u8 unk6E16;
    /*0x6E17*/ u8 unk6E17;
    /*0x6E18*/ struct RegionMap regionMap;
    /*0x7698*/ u16 unk7698;
    /*0x769A*/ u16 unk769A;
    /*0x769C*/ u8 unk769C;
    /*0x769D*/ u8 unk769D;
    /*0x769E*/ u8 unk769E;
    /*0x769F*/ u8 filler769F[0xB];
    /*0x76AA*/ u8 unk76AA;
    /*0x76AC*/ struct Sprite *unk76AC;
    /*0x76B0*/ struct PokemonMarkMenu unk76B0;
    /*0x8764*/ u16 unk8764;
    /*0x8766*/ s16 unk8766;
    /*0x8768*/ struct Sprite *unk8768;
    /*0x876C*/ s16 unk876C;
    /*0x876E*/ s16 unk876E;
    /*0x8770*/ s16 unk8770;
    /*0x8772*/ s16 unk8772;
    /*0x8774*/ s16 unk8774;
    /*0x8776*/ s16 unk8776;
    /*0x8778*/ u16 unk8778;
    /*0x877A*/ s16 unk877A;
    /*0x877C*/ s16 unk877C;
    /*0x877E*/ u16 unk877E;
    /*0x8780*/ u16 unk8780;
    /*0x8782*/ u16 unk8782;
    /*0x8784*/ u16 unk8784;
    /*0x8786*/ u16 unk8786;
    /*0x8788*/ u8 unk8788[0x40];
    /*0x87C8*/ u8 unk87C8;
    /*0x87C9*/ u8 unk87C9;
    /*0x87CA*/ u8 unk87CA;
    /*0x87CB*/ u8 unk87CB;
    /*0x87CC*/ struct Sprite *unk87CC;
    /*0x87D0*/ struct Sprite *unk87D0[2];
    /*0x87D8*/ u8 unk87D8;
    /*0x87DA*/ s16 unk87DA;
    /*0x87DC*/ s16 unk87DC;
    /*0x87DE*/ u8 unk87DE;
    /*0x87E0*/ bool8 (*unk87E0)(void);
    /*0x87E4*/ struct Sprite *unk87E4[7];
    /*0x8800*/ struct Sprite *unk8800[10];
    /*0x8828*/ u8 unk8828;
    /*0x8829*/ u8 unk8829[3][64];
    /*0x88E9*/ u8 unk88E9[3][24];
    /*0x8931*/ u8 unk8931[3];
    /*0x8934*/ u8 unk8934[3];
    /*0x8937*/ u8 unk8937[5];
    /*0x893C*/ struct UnkUsePokeblockSub unk893c[0x1AA];
    /*0x8FE4*/ u16 unk8FE4;
    /*0x8FE6*/ u8 unk8FE6;
    /*0x8FE7*/ u8 unk8FE7;
    /*0x8FE8*/ s8 unk8FE8;
    /*0x8fe9*/ s8 unk8fe9;
    /*0x8fea*/ s8 unk8FEA;
    /*0x8feb*/ s8 unk8FEB;
    /*0x8fec*/ s8 unk8FEC;
    /*0x8fee*/ u16 unk8FEE;

    // UnknownStruct_Pokenav_8FF0
    /*0x8ff0*/ u8 unk8ff0[4][5];
    /*0x9004*/ struct UnkPokenav11 unk9004[4][5];
    /*0x9054*/ struct UnkPokenav11 unk9054[10][5];
    /*0x911C*/ struct UnkPokenav11 unk911C[5];
    /*0x9130*/ u16 unk9130[66][2];
    /*0x9238*/ u16 unk9238[66][2];
    /*0x9340*/ u16 unk9340;
    /*0x9342*/ u16 unk9342;
    /*0x9344*/ u8 unk9344;
    /*0x9345*/ u8 unk9345;

    /*0x9348*/ struct Sprite *unk9348;
    /*0x934C*/ u16 unk934C[0x280];
    /*0x984C*/ u8 unk984C[0xC][0x100];
    /*0xA44C*/ u8 unkA44C[0xC][0x200];
    /*0xBC4C*/ u8 unkBC4C[0x42];
    /*0xBC8E*/ u8 unkBC8E;
    /*0xBC8F*/ u8 unkBC8F;
    /*0xBC90*/ u8 unkBC90;
    /*0xBC91*/ u8 unkBC91;
    /*0xBC92*/ u8 unkBC92;
    /*0xBC93*/ u8 unkBC93;
    /*0xBC94*/ u8 unkBC94;
    /*0xBC95*/ u8 unkBC95;
    /*0xBC96*/ u8 unkBC96[0x4];
    /*0xBC9A*/ u8 unkBC9A;
    /*0xBC9B*/ u8 unkBC9B;
    /*0xBC9C*/ u8 unkBC9C[22][200];
    /*0xCDCC*/ const u8 *unkCDCC[16][2];
    /*0xCE4C*/ u16 unkCE4C;
    /*0xCE4E*/ u16 unkCE4E;
    /*0xCE50*/ u16 unkCE50;
    /*0xCE52*/ u16 palettesCE52[30];
    /*0xCE8E*/ u16 palettesCE8E[0x21];
    /*0xCED0*/ struct Sprite *unkCED0;
    /*0xCED4*/ struct Sprite *unkCED4[5];
    /*0xCEE8*/ struct TrainersEyeStruct trainersEye[69];
    /*0xD110*/ const u8 *trainerEyeDescriptionLines[4];
    /*0xD120*/ u8 fillerD114[0x18];
    /*0xD138*/ u8 unkD138[0x20];
    /*0xD158*/ u16 unkD158;
    /*0xD15A*/ s16 unkD15A;
    /*0xD15C*/ u16 unkD15C;
    /*0xD15E*/ u8 unkD15E;
    /*0xD15F*/ u8 unkD15F;
    /*0xD160*/ u16 unkD160;
    /*0xD162*/ u8 unkD162;
    /*0xD164*/ struct UnkPokenavStruct_Sub1 unkD164;
    /*0xD1D4*/ u8 fillerD1D6[0x2];
    /*0xD1D6*/ u16 unkD1D6[3];
    /*0xD1DC*/ u16 unkD1DC;
    /*0xD1DE*/ u16 unkD1DE;
    /*0xD1E0*/ u8 *unkD1E0;
    /*0xD1E4*/ u8 unkD1E4[3][0x2000];
    /*0x131E4*/ u8 unk131E4[0x1000];
};

extern struct UnkPokenavStruct *const gPokenavStructPtr;

// Japanese builds place several shared work fields four bytes later than
// the shared layout. Keep the differences in named views.
#define gPokenavScroll ((struct UnkPokenavStruct *)((u8 *)gPokenavStructPtr + 4))

struct PokenavConditionWork
{
    u8 filler0[0x8935];
    u8 numSparkles[3];
    u8 monMarks[3];
    u8 unk893B[5];
    struct UnkUsePokeblockSub monData[0x1AA];
    u16 listCount;
    u8 filler1[0x8FF4 - 0x8FEA];
    u8 conditions[4][5];
    struct UnkPokenav11 savedPositions[4][5];
};

#define gPokenavConditionWork ((struct PokenavConditionWork *)gPokenavStructPtr)

struct PokenavAnimWork
{
    u8 filler0[0x9058];
    struct UnkPokenav11 newPositions[10][5];
    struct UnkPokenav11 curPositions[5];
    u8 filler1[0x9344 - 0x9134];
    u16 bottom;
    u16 updateCounter;
    u8 needsDraw;
    u8 scanlineResetState;
};

#define gPokenavAnimWork ((struct PokenavAnimWork *)gPokenavStructPtr)

bool8 Pokenav_StateFunc072(void);
bool8 Pokenav_StateFunc074(void);
void Pokenav_StateFunc075(void);
void Pokenav_StateFunc113(u8);
void Pokenav_StateFunc106(void);
bool8 Pokenav_StateFunc107(void);
bool8 Pokenav_StateFunc114(u8);
void Pokenav_StateFunc120(u8);
void Pokenav_StateFunc133(void);
void Pokenav_StateFunc158(void);
void Pokenav_StateFunc160(void);
void Pokenav_LoadPartyMonSort(void);
void Pokenav_SetRadarPoint(struct UnkPokenav11*);
void Pokenav_CalcRadarPositions(u8 *a0, struct UnkPokenav11 a1[]);
void Pokenav_CalcRadarPositionsEx(u8 *, struct UnkPokenav11 *);
void Pokenav_InitScanlineEffect(void);
bool8 Pokenav_UpdateScanlineEffect(void);
void Pokenav_DrawConditionScanlinesOffset(u8);
void Pokenav_StateFunc173(void);
void Pokenav_MoveMonSelection(bool8);
void move_anim_execute(void);
bool8 Pokenav_UpdateActiveTransition(void);
void Pokenav_SetConditionGraphEndpoints(struct UnkPokenav11*, struct UnkPokenav11*);
bool8 Pokenav_StepConditionGraphAnim(void);
void GetTrainersEyePokenavScroll(u8);
void Pokenav_SetScanlineState(void);
void Pokenav_StateFunc122(u8 arg0);

bool8 Pokenav_StateFunc059(void);
void LoadTrainerEyesDescriptionLines(void);
void Pokenav_StateFunc045(u8);
void Pokenav_StateFunc065(void);
void Pokenav_StateFunc172(u8 *);
void Pokenav_StateFunc046(s16 arg0);
void Pokenav_ShiftScrollWindow(s16 arg0);
void Pokenav_FindRibbonMon(void);
bool8 Pokenav_FindRibbonMonStep();

void Pokenav_StateFunc180();
void Pokenav_StateFunc002();
bool8 Pokenav_StateFunc003();
void Pokenav_StateFunc001();
void Pokenav_StateFunc186(u8);
void Pokenav_StateFunc187();
void Pokenav_StateFunc189();
void Pokenav_StateFunc192(u8, u8, u8);
bool8 Pokenav_StateFunc193();
bool8 Pokenav_StateFunc194();
void Pokenav_StateFunc198();
void Pokenav_StateFunc195();
void Pokenav_StateFunc196();
void Pokenav_StateFunc197();
void Pokenav_StateFunc200();
bool8 Pokenav_StateFunc005();
void Pokenav_StateFunc201();
void Pokenav_StateFunc202();
void Pokenav_StateFunc205();
bool8 Pokenav_StateFunc206();
void Pokenav_StateFunc207();
void Pokenav_StateFunc208();
void Pokenav_StateFunc212();
void Pokenav_StateFunc209();
void Pokenav_StateFunc214();
void Pokenav_StateFunc215();
void Pokenav_StateFunc217();
void Pokenav_StateFunc219();
void Pokenav_StateFunc221();
void Pokenav_StateFunc220();
void Pokenav_StateFunc222();
void Pokenav_StateFunc223();
void Pokenav_StateFunc225();
void Pokenav_StateFunc226();
void Pokenav_StateFunc227();
void ShowMapNamePopUpWindow(void);
void Pokenav_StateFunc047(u16, u16, u16);
bool8 Pokenav_StateFunc049(void);
u8 *Pokenav_CopySelectionCounter(u8 *, u16);
void Pokenav_StateFunc044(u8);
bool8 Pokenav_StateFunc043(void);
void HandleStringFillInitialize(u8*, u16);
void Pokenav_StateFunc055(void);
bool8 Pokenav_StateFunc056(void);
void Pokenav_StateFunc057(void);
bool8 Pokenav_StateFunc058(void);
void LoadTrainerEyesDescriptionLines(void);
bool8 Pokenav_StateFunc059(void);
void Pokenav_StateFunc060(void);
bool8 Pokenav_StateFunc061(void);
void Pokenav_StateFunc062(void);
void Pokenav_StateFunc063(void);
bool8 Pokenav_StateFunc064(void);
bool8 Pokenav_StateFunc048(void);
void Pokenav_StateFunc045(u8);
bool8 Pokenav_StateFunc066(void);
void Pokenav_StateFunc034(void);
void DrawMonRibbonIcons(void);
void Pokenav_StateFunc067(void);
void Pokenav_StateFunc068(void);
void Pokenav_StateFunc070(void);
bool8 Pokenav_StateFunc035(u8);
void Pokenav_StateFunc037(u16);
void Pokenav_StateFunc077(void);
bool8 Pokenav_StateFunc078(void);
void Pokenav_StateFunc079(u8);
bool8 Pokenav_StateFunc080(u8);
void Pokenav_StateFunc081(u8);
void Pokenav_StateFunc082(u8);
void Pokenav_StateFunc083(void);
void Pokenav_StateFunc084(struct Sprite *sprite);
bool8 Pokenav_StateFunc085(void);
bool8 Pokenav_StateFunc086(void);
void Pokenav_StateFunc087(void);
bool8 Pokenav_StateFunc088(void);
void Pokenav_StateFunc089(void);
void Pokenav_StateFunc090(void);
void Pokenav_StateFunc091(struct Sprite *sprite);
bool8 Pokenav_StateFunc092(void);
bool8 Pokenav_StateFunc093(void);
void Pokenav_StateFunc094(void);
bool8 Pokenav_StateFunc095(void);
void Pokenav_StateFunc096(void);
void Pokenav_StateFunc097(void);
void Pokenav_StateFunc098(void);
void Pokenav_StateFunc101(struct Sprite *sprite);
void Pokenav_StateFunc102(struct Sprite *sprite);
void Pokenav_StateFunc103(void);
void Pokenav_StateFunc104(void);
bool8 Pokenav_StateFunc107(void);
void Pokenav_StateFunc111(struct Sprite *sprite);
void Pokenav_StateFunc115(u8);
void Pokenav_StateFunc116(u8);
void Pokenav_StateFunc117(void);
void Pokenav_StateFunc118(void);
void Pokenav_StateFunc123(struct Sprite *sprite);
void Pokenav_StateFunc124(void);
void Pokenav_StateFunc125(u8);
void Pokenav_StateFunc126(void);
void Pokenav_StateFunc129(void);
void Pokenav_StateFunc130(u8);
void Pokenav_StateFunc135(void);
void Pokenav_StateFunc138(struct Sprite *sprite);
void SetMonMarkings(u16, u16, u8);
void Pokenav_StateFunc144(void);
bool8 Pokenav_StateFunc145(void);
void Pokenav_StateFunc146(void);
bool8 Pokenav_StateFunc147(void);
void Pokenav_StateFunc148(void);
bool8 Pokenav_StateFunc149(void);
void Pokenav_StateFunc150(void);
bool8 Pokenav_StateFunc151(void);
void Pokenav_StateFunc153(void);
bool8 Pokenav_StateFunc154(void);
void Pokenav_StateFunc155(void);
bool8 Pokenav_StateFunc156(void);
void Pokenav_StateFunc157(void);
void Pokenav_StateFunc161(u8, u8);
void Pokenav_StateFunc166(void);
void Pokenav_StateFunc167(void);
bool8 Pokenav_StateFunc168(void);
void Pokenav_StateFunc170(u8*);
void Pokenav_StateFunc171(void);
u8 *Pokenav_CopyDecimalNumber(u8 *, u16);
void Pokenav_CalcRadarPositions(u8*, struct UnkPokenav11 *);
void Pokenav_SyncSortCursor(void);
void Pokenav_BeginMonSort(void);
bool8 Pokenav_UpdateMonSort(void);
void Pokenav_InitConditionGraphAnim(struct UnkPokenav11*, struct UnkPokenav11*);
bool8 Pokenav_UpdateConditionGraphAnim(void);
bool8 Pokenav_ChangeMonBothValid(void);
bool8 Pokenav_ChangeMonNextInvalid(void);
bool8 Pokenav_ChangeMonPrevInvalid(void);

void Pokenav_StateFunc042(void);
void Pokenav_StateFunc036(void);
void Pokenav_StateFunc030(void);
void UnusedWriteRectCpu();
void Pokenav_StateFunc027(void);
void Pokenav_StateFunc026(void);
bool8 Pokenav_StateFunc024(void);
void Pokenav_StateFunc023(void);
void Pokenav_StateFunc015(const u16 *, const u16 *, u8, u8, u16 *);
void Pokenav_StateFunc011(void);
void Pokenav_StateFunc010(u8);
void Pokenav_StateFunc004(u8);
void HandleStateStateUpdate();
void HandleStateStateInitialize(bool8);
void HandlePokenavStateFunc122();
bool8 IsPokenavStructPtr();
bool8 IsPokenavStructPtrInitialize();
bool8 IsPokenavScroll();
void SetPokenavScroll(s8);
void VBlankCB_WhiteBarsFade_Blend();
void Pokenav_StateFunc071(void);
void Pokenav_StartRibbonSlide(s8);
bool8 Pokenav_UpdateRibbonSlide();
u8 Pokenav_UpdateRibbonCursor();
void Pokenav_SetMonRibbonData();
void Pokenav_SortRibbonMon();
bool8 Pokenav_SortRibbonMonStep();
void Pokenav_StateFunc032();
bool8 Pokenav_StateFunc033();
void Pokenav_SetScrollPosition();
u8 Pokenav_HandleConditionInput();
void Pokenav_StateFunc040(u8);
bool8 Pokenav_StateFunc041();
void Pokenav_StateFunc025(void);
bool8 Pokenav_StateFunc029(bool8);
void Pokenav_StateFunc028(void);
void Pokenav_StateFunc007(u8);
void Pokenav_StateFunc018(void);
void Pokenav_StateFunc019(void);
bool8 Pokenav_StateFunc020(void);
bool8 Pokenav_FindRibbonMonStep();
void HandleHasTrainerAlreadyBeen();
void Pokenav_StateFunc008(u8);
bool8 Pokenav_StateFunc009(u8);
void Pokenav_StateFunc012(u8, u8);
bool8 Pokenav_StateFunc006();
void Pokenav_StateFunc175();
void Pokenav_StateFunc176(void (*func)(void));
void Pokenav_StateFunc174();
void Pokenav_StateFunc177();
void Pokenav_StateFunc178();
void Pokenav_StateFunc179();
void Pokenav_StateFunc031(void);
void Pokenav_DrawConditionScanlines();
void SetPokenavStructPtr();

// Compatibility names for dependent modules not owned by this session.

extern const u8 sPokenavHoennMapData[];

extern const u8 gPokenavRibbonPokeView_Gfx[];

extern const u8 gUiExtraTilemap27[];

extern const u16 gPokenavConditionMenu2_Pal[];

extern const u16 gPokenavConditionInterface_Pal[];

extern const u16 gPokenavConditionOverlay_Pal[];

extern const u8 sPokenavRibbonData[];

extern const u8 sPokenavConditionMenuData[];

extern const u8 MatsudaDebugMenuText_CoolContest[];

extern const u8 MatsudaDebugMenuText_BeautyContest[];

extern const struct OamData gOamData_AffineOff_ObjNormal_64x32;

extern const struct OamData gOamData_AffineOff_ObjNormal_16x16_8;

struct TrainersEyeGymLeadersAndE4
{
    u16 opponentId;
    u16 regionMapSectionId;
};

extern const struct TrainersEyeGymLeadersAndE4 sGymLeaderTrainersEye[13];

#endif // GUARD_POKENAV_H
