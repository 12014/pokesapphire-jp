#include "global.h"
#include "bard_music.h"
#include "m4a.h"

enum
{
    BARD_SOUND_VOLUME = 10,
    BARD_PITCH_STEP,
    BARD_WORD_LENGTH_INDEX,
    BARD_PITCH_TABLE_INDEX,
    BARD_SKIP_PITCH_UPDATE,
};

static const s16 sMusicPlayerSong00[] = { -768, 6144 };
static const s16 sMusicPlayerSong01[] = { 2304, 6144 };
static const s16 sMusicPlayerSong02[] = { 256, 6144 };
static const s16 sMusicPlayerSong03[] = { 1024, 6144 };
static const s16 sMusicPlayerSong04[] = { 2816, 6144 };
static const s16 sMusicPlayerSong05[] = { -768, -256, 6144 };
static const s16 sMusicPlayerSong06[] = { -768, 512, 6144 };
static const s16 sMusicPlayerSong07[] = { 512, 1024, 6144 };
static const s16 sMusicPlayerSong08[] = { 1536, 2048, 6144 };
static const s16 sMusicPlayerSong09[] = { 2304, 2048, 6144 };
static const s16 sMusicPlayerSong10[] = { -768, -256, -768, 6144 };
static const s16 sMusicPlayerSong11[] = { 1024, -768, 1024, 6144 };
static const s16 sMusicPlayerSong12[] = { 2304, 2048, 1536, 6144 };
static const s16 sMusicPlayerSong13[] = { 256, 512, 1024, 6144 };
static const s16 sMusicPlayerSong14[] = { 1536, 4096, 3328, 6144 };
static const s16 sMusicPlayerSong15[] = { 1024, 2304, 1024, 2304, 6144 };
static const s16 sMusicPlayerSong16[] = { 2304, 1024, 3328, 1024, 6144 };
static const s16 sMusicPlayerSong17[] = { 256, 512, 1024, 1536, 6144 };
static const s16 sMusicPlayerSong18[] = { 2048, 1536, 1024, 512, 6144 };
static const s16 sMusicPlayerSong19[] = { 3840, 3328, 2816, 2560, 6144 };
static const s16 sMusicPlayerSong20[] = { -768, -256, 256, 512, 1024, 6144 };
static const s16 sMusicPlayerSong21[] = { 2304, 2048, 1536, 1024, 512, 6144 };
static const s16 sMusicPlayerSong22[] = { 256, 1024, 2304, 1024, 256, 6144 };
static const s16 sMusicPlayerSong23[] = { 2304, 1024, 2304, 1024, -768, 6144 };
static const s16 sMusicPlayerSong24[] = { 2816, 2048, 1024, 1024, 1536, 6144 };
static const s16 sMusicPlayerSong25[] = { -768, -256, 256, 512, 1024, 1536, 6144 };
static const s16 sMusicPlayerSong26[] = { 2048, 1536, 1024, 512, 256, -256, 6144 };
static const s16 sMusicPlayerSong27[] = { 256, 512, 1024, 256, 512, 4096, 6144 };
static const s16 sMusicPlayerSong28[] = { 1024, -768, 2304, 1024, 2304, 1024, 6144 };
static const s16 sMusicPlayerSong29[] = { 2048, 2304, 2048, 2304, 2048, 2304, 6144 };
static const s16 sMusicPlayerSong30[] = { 512, 256, 512, 256, 512, 1024, 512, 6144 };
static const s16 sMusicPlayerSong31[] = { 256, 256, -256, -256, -768, 1024, -768, 6144 };
static const s16 sMusicPlayerSong32[] = { 2048, 2304, 2816, 3328, 3584, 3328, 2816, 6144 };
static const s16 sMusicPlayerSong33[] = { 2048, 1536, 1024, 512, 3328, 2816, 2304, 6144 };
static const s16 sMusicPlayerSong34[] = { 768, 1024, 1536, 2048, 1792, 2048, 1024, 6144 };

const s16 *const gBardSoundPitchTables[] =
{
    sMusicPlayerSong00,
    sMusicPlayerSong01,
    sMusicPlayerSong02,
    sMusicPlayerSong03,
    sMusicPlayerSong04,
    sMusicPlayerSong05,
    sMusicPlayerSong06,
    sMusicPlayerSong07,
    sMusicPlayerSong08,
    sMusicPlayerSong09,
    sMusicPlayerSong10,
    sMusicPlayerSong11,
    sMusicPlayerSong12,
    sMusicPlayerSong13,
    sMusicPlayerSong14,
    sMusicPlayerSong15,
    sMusicPlayerSong16,
    sMusicPlayerSong17,
    sMusicPlayerSong18,
    sMusicPlayerSong19,
    sMusicPlayerSong20,
    sMusicPlayerSong21,
    sMusicPlayerSong22,
    sMusicPlayerSong23,
    sMusicPlayerSong24,
    sMusicPlayerSong25,
    sMusicPlayerSong26,
    sMusicPlayerSong27,
    sMusicPlayerSong28,
    sMusicPlayerSong29,
    sMusicPlayerSong30,
    sMusicPlayerSong31,
    sMusicPlayerSong32,
    sMusicPlayerSong33,
    sMusicPlayerSong34,
};

const s16 gBardSoundsByChar[480] =
{
    -2, 256, 25, 256, 26, 256, 27, 256, 28, 256, 29, 256,
    25, 256, 26, 256, 27, 256, 28, 256, 29, 256, 25, 256,
    26, 256, 27, 256, 28, 256, 29, 256, 25, 256, 26, 256,
    27, 256, 28, 256, 29, 256, 25, 256, 26, 256, 27, 256,
    28, 256, 29, 256, 25, 256, 26, 256, 27, 256, 28, 256,
    29, 256, 25, 256, 26, 256, 27, 256, 28, 256, 29, 256,
    25, 256, 27, 256, 29, 256, 25, 256, 26, 256, 27, 256,
    28, 256, 29, 256, 25, 256, 29, 256, 30, 256, 25, 192,
    26, 192, 27, 192, 28, 192, 29, 192, 25, 192, 27, 192,
    29, 192, 25, 256, 26, 256, 27, 256, 28, 256, 29, 256,
    25, 256, 26, 256, 27, 256, 28, 256, 29, 256, 25, 256,
    26, 256, 27, 256, 28, 256, 29, 256, 25, 256, 26, 256,
    27, 256, 28, 256, 29, 256, 25, 256, 26, 256, 27, 256,
    28, 256, 29, 256, -2, 256, 25, 256, 26, 256, 27, 256,
    28, 256, 29, 256, 25, 256, 26, 256, 27, 256, 28, 256,
    29, 256, 25, 256, 26, 256, 27, 256, 28, 256, 29, 256,
    25, 256, 26, 256, 27, 256, 28, 256, 29, 256, 25, 256,
    26, 256, 27, 256, 28, 256, 29, 256, 25, 256, 26, 256,
    27, 256, 28, 256, 29, 256, 25, 256, 26, 256, 27, 256,
    28, 256, 29, 256, 25, 256, 27, 256, 29, 256, 25, 256,
    26, 256, 27, 256, 28, 256, 29, 256, 25, 256, 29, 256,
    30, 256, 25, 192, 26, 192, 27, 192, 28, 192, 29, 192,
    25, 192, 27, 192, 29, 192, 25, 256, 26, 256, 27, 256,
    28, 256, 29, 256, 25, 256, 26, 256, 27, 256, 28, 256,
    29, 256, 25, 256, 26, 256, 27, 256, 28, 256, 29, 256,
    25, 256, 26, 256, 27, 256, 28, 256, 29, 256, 25, 256,
    26, 256, 27, 256, 28, 256, 29, 256, -2, 256, 28, 256,
    26, 256, 26, 256, 25, 256, 26, 256, 29, 256, 29, 256,
    25, 256, 25, 256, 27, 256, -2, 256, -2, 256, -2, 256,
    -1, 256, -2, 256, 0, 256, -2, 256, -2, 256, -2, 256,
    -2, 256, -2, 256, -2, 256, 25, 256, -2, 256, -2, 256,
    -2, 256, 28, 256, 26, 256, 26, 256, 26, 256, 26, 256,
    28, 256, 26, 256, 28, 256, 25, 256, 28, 256, 28, 256,
    28, 256, 28, 256, 28, 256, 29, 256, 26, 256, 27, 256,
    25, 256, 28, 256, 26, 256, 27, 256, 27, 256, 25, 256,
    28, 256, 25, 256, 28, 256, 28, 256, 26, 256, 26, 256,
    26, 256, 26, 256, 28, 256, 26, 256, 28, 256, 25, 256,
    28, 256, 28, 256, 28, 256, 28, 256, 28, 256, 29, 256,
    26, 256, 27, 256, 25, 256, 28, 256, 26, 256, 27, 256,
    27, 256, 25, 256, 28, 256, 25, 256, 28, 256, -2, 256,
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
        m4aMPlayVolumeControl(&gMPlayInfo_SE1, 0xFFFF, (u16)taskData[BARD_SOUND_VOLUME]);
        song = (s16 *)gBardSoundPitchTables[taskData[BARD_WORD_LENGTH_INDEX] * 5 + taskData[BARD_PITCH_TABLE_INDEX]];
        m4aMPlayPitchControl(&gMPlayInfo_SE1, 0xFFFF, song[taskData[BARD_PITCH_STEP]]);
    }
    taskData[BARD_PITCH_STEP]++;
}
