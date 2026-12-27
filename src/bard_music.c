#include "global.h"
#include "bard_music.h"
#include "m4a.h"
#include "constants/songs.h"

enum
{
    BARD_SOUND_VOLUME = 10,
    BARD_PITCH_STEP,
    BARD_WORD_LENGTH_INDEX,
    BARD_PITCH_TABLE_INDEX,
    BARD_SKIP_PITCH_UPDATE,
};

#define PITCH_END 0x1800

static const s16 sPitch1_0[] = { -0x300, PITCH_END };
static const s16 sPitch1_1[] = { 0x0900, PITCH_END };
static const s16 sPitch1_2[] = { 0x0100, PITCH_END };
static const s16 sPitch1_3[] = { 0x0400, PITCH_END };
static const s16 sPitch1_4[] = { 0x0b00, PITCH_END };

static const s16 sPitch2_0[] = { -0x300, -0x100, PITCH_END };
static const s16 sPitch2_1[] = { -0x300, 0x0200, PITCH_END };
static const s16 sPitch2_2[] = { 0x0200, 0x0400, PITCH_END };
static const s16 sPitch2_3[] = { 0x0600, 0x0800, PITCH_END };
static const s16 sPitch2_4[] = { 0x0900, 0x0800, PITCH_END };

static const s16 sPitch3_0[] = { -0x300, -0x100, -0x300, PITCH_END };
static const s16 sPitch3_1[] = { 0x0400, -0x300, 0x0400, PITCH_END };
static const s16 sPitch3_2[] = { 0x0900, 0x0800, 0x0600, PITCH_END };
static const s16 sPitch3_3[] = { 0x0100, 0x0200, 0x0400, PITCH_END };
static const s16 sPitch3_4[] = { 0x0600, 0x1000, 0x0d00, PITCH_END };

static const s16 sPitch4_0[] = { 0x0400, 0x0900, 0x0400, 0x0900, PITCH_END };
static const s16 sPitch4_1[] = { 0x0900, 0x0400, 0x0d00, 0x0400, PITCH_END };
static const s16 sPitch4_2[] = { 0x0100, 0x0200, 0x0400, 0x0600, PITCH_END };
static const s16 sPitch4_3[] = { 0x0800, 0x0600, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch4_4[] = { 0x0f00, 0x0d00, 0x0b00, 0x0a00, PITCH_END };

static const s16 sPitch5_0[] = { -0x300, -0x100, 0x0100, 0x0200, 0x0400, PITCH_END };
static const s16 sPitch5_1[] = { 0x0900, 0x0800, 0x0600, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch5_2[] = { 0x0100, 0x0400, 0x0900, 0x0400, 0x0100, PITCH_END };
static const s16 sPitch5_3[] = { 0x0900, 0x0400, 0x0900, 0x0400, -0x300, PITCH_END };
static const s16 sPitch5_4[] = { 0x0b00, 0x0800, 0x0400, 0x0400, 0x0600, PITCH_END };

static const s16 sPitch6_0[] = { -0x300, -0x100, 0x0100, 0x0200, 0x0400, 0x0600, PITCH_END };
static const s16 sPitch6_1[] = { 0x0800, 0x0600, 0x0400, 0x0200, 0x0100, -0x100, PITCH_END };
static const s16 sPitch6_2[] = { 0x0100, 0x0200, 0x0400, 0x0100, 0x0200, 0x1000, PITCH_END };
static const s16 sPitch6_3[] = { 0x0400, -0x300, 0x0900, 0x0400, 0x0900, 0x0400, PITCH_END };
static const s16 sPitch6_4[] = { 0x0800, 0x0900, 0x0800, 0x0900, 0x0800, 0x0900, PITCH_END };

static const s16 sPitch7_0[] = { 0x0200, 0x0100, 0x0200, 0x0100, 0x0200, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch7_1[] = { 0x0100, 0x0100, -0x100, -0x100, -0x300, 0x0400, -0x300, PITCH_END };
static const s16 sPitch7_2[] = { 0x0800, 0x0900, 0x0b00, 0x0d00, 0x0e00, 0x0d00, 0x0b00, PITCH_END };
static const s16 sPitch7_3[] = { 0x0800, 0x0600, 0x0400, 0x0200, 0x0d00, 0x0b00, 0x0900, PITCH_END };
static const s16 sPitch7_4[] = { 0x0300, 0x0400, 0x0600, 0x0800, 0x0700, 0x0800, 0x0400, PITCH_END };

// In practice only sPitch7_# below are used below.
// BASE_PITCH_TABLE_INDEX is 30 by default, and this table is always indexed with (x + 30), where x is some value 0 - 4
static const s16 *const sPitchTables[NUM_BARD_PITCH_TABLES_PER_SIZE * 7] = {
    sPitch1_0, sPitch1_1, sPitch1_2, sPitch1_3, sPitch1_4,
    sPitch2_0, sPitch2_1, sPitch2_2, sPitch2_3, sPitch2_4,
    sPitch3_0, sPitch3_1, sPitch3_2, sPitch3_3, sPitch3_4,
    sPitch4_0, sPitch4_1, sPitch4_2, sPitch4_3, sPitch4_4,
    sPitch5_0, sPitch5_1, sPitch5_2, sPitch5_3, sPitch5_4,
    sPitch6_0, sPitch6_1, sPitch6_2, sPitch6_3, sPitch6_4,
    sPitch7_0, sPitch7_1, sPitch7_2, sPitch7_3, sPitch7_4
};

const s16 gBardSoundsByChar[480] =
{
    -2, 256, SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256,
    SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256,
    SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256,
    SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256,
    SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256,
    SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256,
    SE_A, 256, SE_U, 256, SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256,
    SE_E, 256, SE_O, 256, SE_A, 256, SE_O, 256, SE_N, 256, SE_A, 192,
    SE_I, 192, SE_U, 192, SE_E, 192, SE_O, 192, SE_A, 192, SE_U, 192,
    SE_O, 192, SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256,
    SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256,
    SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256,
    SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256,
    SE_E, 256, SE_O, 256, -2, 256, SE_A, 256, SE_I, 256, SE_U, 256,
    SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256,
    SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256,
    SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256,
    SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256,
    SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256,
    SE_E, 256, SE_O, 256, SE_A, 256, SE_U, 256, SE_O, 256, SE_A, 256,
    SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256, SE_O, 256,
    SE_N, 256, SE_A, 192, SE_I, 192, SE_U, 192, SE_E, 192, SE_O, 192,
    SE_A, 192, SE_U, 192, SE_O, 192, SE_A, 256, SE_I, 256, SE_U, 256,
    SE_E, 256, SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256,
    SE_O, 256, SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256,
    SE_A, 256, SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, SE_A, 256,
    SE_I, 256, SE_U, 256, SE_E, 256, SE_O, 256, -2, 256, SE_E, 256,
    SE_I, 256, SE_I, 256, SE_A, 256, SE_I, 256, SE_O, 256, SE_O, 256,
    SE_A, 256, SE_A, 256, SE_U, 256, -2, 256, -2, 256, -2, 256,
    -1, 256, -2, 256, 0, 256, -2, 256, -2, 256, -2, 256,
    -2, 256, -2, 256, -2, 256, SE_A, 256, -2, 256, -2, 256,
    -2, 256, SE_E, 256, SE_I, 256, SE_I, 256, SE_I, 256, SE_I, 256,
    SE_E, 256, SE_I, 256, SE_E, 256, SE_A, 256, SE_E, 256, SE_E, 256,
    SE_E, 256, SE_E, 256, SE_E, 256, SE_O, 256, SE_I, 256, SE_U, 256,
    SE_A, 256, SE_E, 256, SE_I, 256, SE_U, 256, SE_U, 256, SE_A, 256,
    SE_E, 256, SE_A, 256, SE_E, 256, SE_E, 256, SE_I, 256, SE_I, 256,
    SE_I, 256, SE_I, 256, SE_E, 256, SE_I, 256, SE_E, 256, SE_A, 256,
    SE_E, 256, SE_E, 256, SE_E, 256, SE_E, 256, SE_E, 256, SE_O, 256,
    SE_I, 256, SE_U, 256, SE_A, 256, SE_E, 256, SE_I, 256, SE_U, 256,
    SE_U, 256, SE_A, 256, SE_E, 256, SE_A, 256, SE_E, 256, -2, 256,
};

void InitMusicPlayerWork(s16 *taskData, u16 phraseLength, u16 pitchTableIndex)
{
    taskData[BARD_PITCH_STEP] = 0;
    taskData[BARD_WORD_LENGTH_INDEX] = phraseLength - 1;
    taskData[BARD_PITCH_TABLE_INDEX] = pitchTableIndex;
    taskData[BARD_SKIP_PITCH_UPDATE] = 0;
}

void PlayMusicPlayerEntry(s16 *taskData, u8 charCode)
{
    s16 sound;

    taskData[BARD_SOUND_VOLUME] = gBardSoundsByChar[charCode * 2 + 1];
    sound = gBardSoundsByChar[charCode * 2];

    switch (sound)
    {
    case -2:
        m4aMPlayStop(&gMPlayInfo_SE1);
        taskData[BARD_SKIP_PITCH_UPDATE]++;
        break;
    case -1:
    case 0:
        taskData[BARD_SKIP_PITCH_UPDATE]++;
        break;
    default:
        m4aSongNumStart(sound);
        break;
    }
}

void UpdateMusicPlayerPitch(s16 *taskData)
{
    s16 *song;

    if (taskData[BARD_SKIP_PITCH_UPDATE])
    {
        taskData[BARD_SKIP_PITCH_UPDATE] = 0;
    }
    else
    {
        m4aMPlayVolumeControl(&gMPlayInfo_SE1, TRACKS_ALL, (u16)taskData[BARD_SOUND_VOLUME]);
        song = (s16 *)sPitchTables[taskData[BARD_WORD_LENGTH_INDEX] * NUM_BARD_PITCH_TABLES_PER_SIZE + taskData[BARD_PITCH_TABLE_INDEX]];
        m4aMPlayPitchControl(&gMPlayInfo_SE1, TRACKS_ALL, song[taskData[BARD_PITCH_STEP]]);
    }
    taskData[BARD_PITCH_STEP]++;
}
