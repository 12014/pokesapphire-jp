#include "easy_chat_group_pokemon.h"
#include "easy_chat_group_trainer.h"
#include "easy_chat_group_status.h"
#include "easy_chat_group_battle.h"
#include "easy_chat_group_greetings.h"
#include "easy_chat_group_people.h"
#include "easy_chat_group_voices.h"
#include "easy_chat_group_speech.h"
#include "easy_chat_group_endings.h"
#include "easy_chat_group_feelings.h"
#include "easy_chat_group_conditions.h"
#include "easy_chat_group_actions.h"
#include "easy_chat_group_lifestyle.h"
#include "easy_chat_group_hobbies.h"
#include "easy_chat_group_time.h"
#include "easy_chat_group_misc.h"
#include "easy_chat_group_adjectives.h"
#include "easy_chat_group_events.h"
#include "easy_chat_group_move_1.h"
#include "easy_chat_group_move_2.h"
#include "easy_chat_group_trendy_saying.h"
#include "easy_chat_group_pokemon2.h"

const u8 *const gEasyChatGroupWords[EC_NUM_GROUPS] = {
    [EC_GROUP_POKEMON]          = (const u8 *)gEasyChatGroup_Pokemon,
    [EC_GROUP_TRAINER]          = gEasyChatGroupWords_Trainer,
    [EC_GROUP_STATUS]           = gEasyChatGroupWords_Status,
    [EC_GROUP_BATTLE]           = gEasyChatGroupWords_Battle,
    [EC_GROUP_GREETINGS]        = gEasyChatGroupWords_Greetings,
    [EC_GROUP_PEOPLE]           = gEasyChatGroupWords_People,
    [EC_GROUP_VOICES]           = gEasyChatGroupWords_Voices,
    [EC_GROUP_SPEECH]           = gEasyChatGroupWords_Speech,
    [EC_GROUP_ENDINGS]          = gEasyChatGroupWords_Endings,
    [EC_GROUP_FEELINGS]         = gEasyChatGroupWords_Feelings,
    [EC_GROUP_CONDITIONS]       = gEasyChatGroupWords_Conditions,
    [EC_GROUP_ACTIONS]          = gEasyChatGroupWords_Actions,
    [EC_GROUP_LIFESTYLE]        = gEasyChatGroupWords_Lifestyle,
    [EC_GROUP_HOBBIES]          = gEasyChatGroupWords_Hobbies,
    [EC_GROUP_TIME]             = gEasyChatGroupWords_Time,
    [EC_GROUP_MISC]             = gEasyChatGroupWords_Misc,
    [EC_GROUP_ADJECTIVES]       = gEasyChatGroupWords_Adjectives,
    [EC_GROUP_EVENTS]           = gEasyChatGroupWords_Events,
    [EC_GROUP_MOVE_1]           = (const u8 *)gEasyChatGroup_Move1,
    [EC_GROUP_MOVE_2]           = (const u8 *)gEasyChatGroup_Move2,
    [EC_GROUP_TRENDY_SAYING]    = gEasyChatGroupWords_TrendySaying,
    [EC_GROUP_POKEMON_NATIONAL] = (const u8 *)gEasyChatGroup_Pokemon2,
};

#include "easy_chat_words_by_letter.h"

const u8 gEasyChatGroupSizes[EC_NUM_GROUPS] = {
    [EC_GROUP_POKEMON]          = ARRAY_COUNT(gEasyChatGroup_Pokemon),
    [EC_GROUP_TRAINER]          = 19,
    [EC_GROUP_STATUS]           = 109,
    [EC_GROUP_BATTLE]           = 63,
    [EC_GROUP_GREETINGS]        = 42,
    [EC_GROUP_PEOPLE]           = 75,
    [EC_GROUP_VOICES]           = 63,
    [EC_GROUP_SPEECH]           = 60,
    [EC_GROUP_ENDINGS]          = 69,
    [EC_GROUP_FEELINGS]         = 69,
    [EC_GROUP_CONDITIONS]       = 69,
    [EC_GROUP_ACTIONS]          = 78,
    [EC_GROUP_LIFESTYLE]        = 45,
    [EC_GROUP_HOBBIES]          = 54,
    [EC_GROUP_TIME]             = 45,
    [EC_GROUP_MISC]             = 42,
    [EC_GROUP_ADJECTIVES]       = 36,
    [EC_GROUP_EVENTS]           = 22,
    [EC_GROUP_MOVE_1]           = ARRAY_COUNT(gEasyChatGroup_Move1),
    [EC_GROUP_MOVE_2]           = ARRAY_COUNT(gEasyChatGroup_Move2),
    [EC_GROUP_TRENDY_SAYING]    = NUM_TRENDY_SAYINGS,
    [EC_GROUP_POKEMON_NATIONAL] = ARRAY_COUNT(gEasyChatGroup_Pokemon2),
};
