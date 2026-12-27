#ifndef GUARD_BARD_MUSIC_H
#define GUARD_BARD_MUSIC_H

// The maximum number of BardSounds there can be for each easy chat word.
#define MAX_BARD_SOUNDS_PER_WORD 6

// The number of pitch tables there are for each pitch table size (see sPitchTables).
#define NUM_BARD_PITCH_TABLES_PER_SIZE 5

struct BardSound
{
    u16 songId;
    u16 length;
    s16 pitch;
    u16 volume;
};

struct BardSong
{
    u8 lyricsIndex;
    u8 soundIndex;
    u8 timer;
    u8 state;
    s16 length; // Length of the sound for the word currently being sung (i.e. the sum of 'length' in all the current word's phonemes).
    u16 volume;
    s16 pitch;
    s16 voiceInflection;
    u16 lyrics[NUM_BARD_SONG_WORDS];
    struct BardSound sounds[MAX_BARD_SOUNDS_PER_WORD];
};

void InitMusicPlayerWork(s16 *taskData, u16 phraseLength, u16 pitchTableIndex);
void PlayMusicPlayerEntry(s16 *taskData, u8 charCode);
void UpdateMusicPlayerPitch(s16 *taskData);

#endif //GUARD_BARD_MUSIC_H
