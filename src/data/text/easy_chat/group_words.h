#ifndef DATA_TEXT_EASY_CHAT_GROUP_WORDS
#define DATA_TEXT_EASY_CHAT_GROUP_WORDS

#include "global.h"
#include "groups/pokemon/words.h"
#include "groups/trainer/words.h"
#include "groups/status/words.h"
#include "groups/battle/words.h"
#include "groups/greetings/words.h"
#include "groups/people/words.h"
#include "groups/voices/words.h"
#include "groups/speech/words.h"
#include "groups/endings/words.h"
#include "groups/feelings/words.h"
#include "groups/conditions/words.h"
#include "groups/actions/words.h"
#include "groups/lifestyle/words.h"
#include "groups/hobbies/words.h"
#include "groups/time/words.h"
#include "groups/misc/words.h"
#include "groups/adjectives/words.h"
#include "groups/events/words.h"
#include "groups/move_1/words.h"
#include "groups/move_2/words.h"
#include "groups/trendy_saying/words.h"
#include "groups/pokemon_2/words.h"

const u8 *const gEasyChatGroupWords[] = {
    (const u8 *)gEasyChatValueList_Pokemon,
    gEasyChatWord_IChooseYou,
    gEasyChatWord_Dark,
    gEasyChatWord_MatchUp,
    gEasyChatWord_Thanks,
    gEasyChatWord_Opponent,
    gEasyChatWord_Excl,
    gEasyChatWord_Listen,
    gEasyChatWord_Will,
    gEasyChatWord_Meet,
    gEasyChatWord_Hot,
    gEasyChatWord_Meets,
    gEasyChatWord_Chores,
    gEasyChatWord_Idol,
    gEasyChatWord_Fall,
    gEasyChatWord_Highs,
    gEasyChatWord_Wandering,
    gEasyChatWord_Appeal,
    (const u8 *)gEasyChatValueList_Move1,
    (const u8 *)gEasyChatValueList_Move2,
    gEasyChatWord_KthxBye,
    (const u8 *)gEasyChatValueList_Pokemon2,
};

#endif // DATA_TEXT_EASY_CHAT_GROUP_WORDS
