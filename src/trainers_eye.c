#include "global.h"
#include "main.h"
#include "decompress.h"
#include "battle_setup.h"
#include "overworld.h"
#include "pokenav.h"
#include "battle.h"
#include "data.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "text.h"
#include "string_util.h"

void HandleDecompressPicFromTable(u8);

void HandleHasTrainerAlreadyBeen(void)
{
    u16 i;

    gPokenavStructPtr->unkD158 = 0;

    for (i = 0; i < 56; i++)
    {
        if (HasTrainerAlreadyBeenFought(gTrainerEyeTrainers[i].opponentIDs[0]))
        {
            gPokenavStructPtr->trainersEye[gPokenavStructPtr->unkD158].opponentId = gTrainerEyeTrainers[i].opponentIDs[0];
            gPokenavStructPtr->trainersEye[gPokenavStructPtr->unkD158].rematchTableIdx = i;
            gPokenavStructPtr->trainersEye[gPokenavStructPtr->unkD158].rematchNo = gSaveBlock1.trainerRematches[i];
            gPokenavStructPtr->trainersEye[gPokenavStructPtr->unkD158].regionMapSectionId = Overworld_GetMapHeaderByGroupAndId(gTrainerEyeTrainers[i].mapGroup, gTrainerEyeTrainers[i].mapNum)->regionMapSectionId;
            gPokenavStructPtr->unkD158++;
        }
    }

    for (i = 0; i < 13; i++)
    {
        {
            if (HasTrainerAlreadyBeenFought(sGymLeaderTrainersEye[i].opponentId))
            {
                gPokenavStructPtr->trainersEye[gPokenavStructPtr->unkD158].opponentId = sGymLeaderTrainersEye[i].opponentId;
                gPokenavStructPtr->trainersEye[gPokenavStructPtr->unkD158].regionMapSectionId = sGymLeaderTrainersEye[i].regionMapSectionId;
                gPokenavStructPtr->trainersEye[gPokenavStructPtr->unkD158].rematchNo = 0;
                gPokenavStructPtr->trainersEye[gPokenavStructPtr->unkD158].rematchTableIdx = i + 0x38;
                gPokenavStructPtr->unkD158++;
            }
        }
    }

    gPokenavScroll->unk876C = 0;
    gPokenavScroll->unk8770 = 0;
    gPokenavScroll->unk876E = 0;
    gPokenavScroll->unk8772 = gPokenavStructPtr->unkD158 <= 8 ? gPokenavStructPtr->unkD158 - 1 : 7;
    gPokenavScroll->unk8774 = gPokenavStructPtr->unkD158 - 1;
    gPokenavScroll->unk87C9 = gPokenavScroll->unk8774 < 8 ? 0 : 1;
}

void HandlePokenavStateFunc122(void)
{
    s32 r1 = 0;
    gPokenavScroll->unk8fe9 = r1;
    HandleDecompressPicFromTable(0);
    gPokenavStructPtr->unkD15A = -72;
    Pokenav_StateFunc122(0);
    gPokenavScroll->unk87DC = gPokenavScroll->unk876E;
}

void HandleDecompressPicFromTable(u8 a0)
{
    u16 r1 = gPokenavStructPtr->trainersEye[gPokenavScroll->unk876E].opponentId;
    u8 r6 = gTrainers[r1].trainerPic;
    DecompressPicFromTable_2(&gTrainerFrontPicTable[r6], gTrainerFrontPicCoords[r6].coords, 1, gPokenavStructPtr->unk131E4, gPokenavStructPtr->unkD1E4[a0], r6);
    LZ77UnCompWram(gTrainerFrontPicPaletteTable[r6].data, gPokenavStructPtr->unk0[a0]);
}

bool8 IsPokenavStructPtr(void)
{
    if (gPokenavStructPtr->unkD15A == 0)
    {
        return FALSE;
    }
    if ((gPokenavStructPtr->unkD15A += 8) >= 0)
    {
        gPokenavStructPtr->unkD15A = 0;
        return FALSE;
    }
    return TRUE;
}

bool8 IsPokenavStructPtrInitialize(void)
{
    if (gPokenavStructPtr->unkD15A == -72)
    {
        return FALSE;
    }
    if ((gPokenavStructPtr->unkD15A -= 8) <= -72)
    {
        gPokenavStructPtr->unkD15A = -72;
        return FALSE;
    }
    return TRUE;
}

void VBlankCB_WhiteBarsFade_Blend(void)
{
    gPokenavStructPtr->unkD15E = 0;
    gPokenavStructPtr->unkD15F = 0;
    REG_BLDCNT = BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 0;
    REG_WININ = 0x3F3F;
    REG_WINOUT = 0x1F1F;
    HandleStateStateInitialize(0);
}

void SetPokenavStructPtr(void)
{
    if (++gPokenavStructPtr->unkD15E > 8)
    {
        gPokenavStructPtr->unkD15E = 0;
        ++gPokenavStructPtr->unkD15F;
        if (gPokenavStructPtr->unkD15F & 1)
            REG_BLDY = 6;
        else
            REG_BLDY = 0;
    }
}

void HandleStateStateInitialize(bool8 a0)
{
    if (!a0)
    {
        REG_WIN0H = -0x1710;
        REG_WIN0V = 0x888;
    }
    else
    {
        REG_WIN0H = -0x1710;
        REG_WIN0V = 0x818;
    }
}

void HandleStateStateUpdate(void)
{
    REG_BLDCNT = 0;
    REG_BLDY = 0;
}

void HandleStringFillInitialize(u8 *arg0, u16 arg1)
{
    const struct Trainer *trainer = &gTrainers[gPokenavStructPtr->trainersEye[arg1].opponentId];

    if (arg1 < gPokenavStructPtr->unkD158)
    {
        arg0[0] = 0;
        arg0 = StringCopyPadded(arg0 + 1, gTrainerClassNames[trainer->trainerClass], 0, 10);
        StringCopyPadded(arg0, trainer->trainerName, 0, 5);
    }
    else
    {
        StringFill(&gPokenavScroll->unk8788[0], 0, 17);
    }
}

void SetPokenavScroll(s8 a0)
{
    gPokenavScroll->unk876E += a0;
    if (gPokenavScroll->unk876E < 0)
    {
        gPokenavScroll->unk876E = gPokenavScroll->unk8774;
    }
    if (gPokenavScroll->unk876E > gPokenavScroll->unk8774)
    {
        gPokenavScroll->unk876E = 0;
    }
    gPokenavScroll->unkBC94 = a0;
    gPokenavScroll->unk87DC = gPokenavScroll->unk876E;
    gPokenavScroll->unk87DE = 0;
}

bool8 IsPokenavScroll(void)
{
    switch (gPokenavScroll->unk87DE)
    {
    case 0:
        if (!IsPokenavStructPtrInitialize())
            gPokenavScroll->unk87DE++;
        break;
    case 1:
        HandleDecompressPicFromTable(0);
        gPokenavScroll->unk87DE++;
        break;
    case 2:
        Pokenav_StateFunc122(0);
        gPokenavScroll->unk87DE++;
        break;
    case 3:
        HandleStringFillInitialize(gPokenavScroll->unk8788, gPokenavScroll->unk876E);
        Pokenav_StateFunc172(gPokenavScroll->unk8788);
        Pokenav_StateFunc065();
        Pokenav_StateFunc045(gPokenavScroll->unk876E);
        gPokenavScroll->unk87DE++;
        break;
    case 4:
        LoadTrainerEyesDescriptionLines();
        gPokenavScroll->unkBC95 = 0;
        gPokenavScroll->unk87DE++;
        // fallthrough
    case 5:
        if (gPokenavScroll->unkBC95 < 2){
            Pokenav_StateFunc059();
            gPokenavScroll->unkBC95++;
            break;
        }
        gPokenavScroll->unk87DE++;
        // fallthrough
    case 6:
        if (!IsPokenavStructPtr() && !Pokenav_StateFunc059())
            gPokenavScroll->unk87DE++;
        break;
    default:
        return FALSE;
    }

    return TRUE;
}

void GetTrainersEyePokenavScroll(u8 a0)
{
    u8 sheen = GetMonData(&gPlayerParty[a0], MON_DATA_SHEEN);
    gPokenavScroll->unk8931[gPokenavScroll->unk8fe9] = sheen != 255 ? sheen / 29 : 9;
}
