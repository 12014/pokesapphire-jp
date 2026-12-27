const struct BattleTowerTrainer gBattleTowerTrainers[BATTLE_TOWER_TRAINERS_COUNT] =
{
    [BATTLE_TOWER_TRAINER_ALVIN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("ウサオ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_DECIDE, EC_WORD_GOOD, EC_WORD_QUES_EXCL, EC_WORD_MISS, EC_WORD_HERE_I_COME, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_DIRK] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("ヨリト"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_OKAY, EC_WORD_TRIES, EC_WORD_OTHER, EC_WORD_WHOAH, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_CYBIL] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("ユカコ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_PUSHOVER, EC_WORD_MAYBE, EC_WORD_EVER, EC_WORD_MISS, EC_WORD_BEGINNING, EC_WORD_TOO}
    },
    [BATTLE_TOWER_TRAINER_CHEN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = __("マヒロ"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_SPIRIT, EC_WORD_ENOUGH, EC_WORD_EXCL, EC_WORD_WROOOAAR_EXCL, EC_WORD_OH, EC_WORD_ARRGH}
    },
    [BATTLE_TOWER_TRAINER_YOSHI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("カスケ"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_YAY, EC_WORD_MATCH, EC_WORD_CAN, EC_WORD_GO, EC_WORD_THEIR, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_TINA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("アサエ"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_STUDY, EC_WORD_FALL, EC_WORD_WAS, EC_WORD_MATCH, EC_WORD_LET_S, EC_WORD_AFTER}
    },
    [BATTLE_TOWER_TRAINER_COREY] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("センゴ"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_HEY, EC_WORD_EXCL_EXCL, EC_WORD_STRONG, EC_WORD_TO_THEM, EC_MOVE2(TRANSFORM), EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_GORDON] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("ミナト"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_VACATION, EC_WORD_GOES, EC_WORD_HEY_QUES, EC_WORD_HOLIDAY, EC_WORD_WANT, EC_WORD_HEY_QUES}
    },
    [BATTLE_TOWER_TRAINER_ANN] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = _("カヤ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_ADULT, EC_WORD_CHILDREN, EC_WORD_WE, EC_WORD_POKEMON, EC_WORD_ADORE, EC_WORD_FOR}
    },
    [BATTLE_TOWER_TRAINER_JULIA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("ヌマエ"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_CUTE, EC_WORD_AUNT, EC_WORD_HAVEN_T, EC_WORD_GIGGLE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_GREGORY] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("コリン"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THESE_WERE, EC_WORD_THERE, EC_WORD_HEY_QUES, EC_WORD_BEGINNING, EC_WORD_OUT, EC_WORD_OR}
    },
    [BATTLE_TOWER_TRAINER_KEITH] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("キミオ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_TODAY, EC_WORD_FROM, EC_WORD_FRIEND, EC_WORD_DON_T, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KENDRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = __("ナリス"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_SHE_IS, EC_MOVE(SWIFT), EC_WORD_WITHOUT, EC_WORD_YOU_RE, EC_WORD_WHAT, EC_WORD_WONDER}
    },
    [BATTLE_TOWER_TRAINER_DEV] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("タイガ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WAHAHAHA, EC_WORD_YEAH, EC_EMPTY_WORD, EC_WORD_GOOD, EC_WORD_FEELING, EC_WORD_IS}
    },
    [BATTLE_TOWER_TRAINER_CASSIE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("アキホ"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_ELLIPSIS, EC_WORD_YOU, EC_WORD_STRONG, EC_WORD_AN, EC_WORD_FAINT, EC_WORD_ANYWHERE}
    },
    [BATTLE_TOWER_TRAINER_JULIAN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = __("ナオジ"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_FUFUFU, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_HE_S, EC_WORD_CAN_T_WIN, EC_WORD_ELLIPSIS_EXCL}
    },
    [BATTLE_TOWER_TRAINER_JOYCE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("ハイネ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_YOU, EC_WORD_CHORES, EC_WORD_OF, EC_WORD_IDOL, EC_WORD_LAVISH, EC_WORD_WHILE}
    },
    [BATTLE_TOWER_TRAINER_LES] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("カイリ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_ME, EC_WORD_EXCELLENT, EC_WORD_EXCL_EXCL, EC_WORD_HE_S, EC_WORD_OH_DEAR, EC_WORD_OH_DEAR}
    },
    [BATTLE_TOWER_TRAINER_CLINTON] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("リマー"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_ROUGH_SKIN, EC_WORD_IS, EC_WORD_HUH_QUES, EC_WORD_QUES_EXCL, EC_WORD_RAIN_DISH, EC_WORD_RAIN_DISH}
    },
    [BATTLE_TOWER_TRAINER_LEWIS] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = __("エイタ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_EXCITING, EC_WORD_EXCL, EC_EMPTY_WORD, EC_WORD_THEY, EC_WORD_CAN_WIN, EC_WORD_IS_IT_QUES}
    },
    [BATTLE_TOWER_TRAINER_RACHAEL] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("コマキ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_POKEMON, EC_WORD_WALK, EC_WORD_CHAT, EC_WORD_ENJOY, EC_WORD_AFTER, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_HAROLD] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("スミト"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_CURRENT, EC_WORD_FROM, EC_WORD_MUCH, EC_WORD_POKEMON, EC_WORD_HERE_GOES, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_KIPP] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = _("カイ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THEY, EC_WORD_GENIUS, EC_WORD_TRAINER, EC_WORD_THOSE, EC_WORD_WIN, EC_WORD_DOESN_T}
    },
    [BATTLE_TOWER_TRAINER_IRWIN] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("オトキ"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_FIRE, EC_WORD_FIERY, EC_WORD_ELLIPSIS, EC_WORD_HOHOHO, EC_WORD_FIRE, EC_WORD_FIERY}
    },
    [BATTLE_TOWER_TRAINER_EILEEN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("ノン"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_A_TINY_BIT, EC_WORD_MYSTERY, EC_WORD_FABULOUS, EC_WORD_THAT_WAS, EC_WORD_MATCH, EC_WORD_WILL}
    },
    [BATTLE_TOWER_TRAINER_ANNE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("ナオカ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_REALLY, EC_WORD_FORGIVE, EC_WORD_EXCL_EXCL, EC_WORD_YOU_RE, EC_WORD_TO_HER, EC_WORD_CAN_T_WIN}
    },
    [BATTLE_TOWER_TRAINER_RUTH] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = __("ヒトエ"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_STRONG, EC_WORD_GIRL, EC_WORD_ALTHOUGH, EC_WORD_STRONG, EC_WORD_POKEMON, EC_WORD_EVER}
    },
    [BATTLE_TOWER_TRAINER_JEREMY] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("ナルオ"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_THEIR, EC_WORD_POKEMON, EC_WORD_COOL, EC_WORD_HIS, EC_WORD_POKEMON, EC_WORD_IGNORANT}
    },
    [BATTLE_TOWER_TRAINER_TREVOR] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("サンジ"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_FINAL, EC_WORD_UNCLE, EC_WORD_OF, EC_WORD_OPPONENT, EC_WORD_ON, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_COLETTE] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = __("ミネコ"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_DEEP, EC_WORD_EAT, EC_WORD_HEY_QUES, EC_MOVE2(BELLY_DRUM), EC_WORD_KNOWS, EC_WORD_STORES}
    },
    [BATTLE_TOWER_TRAINER_PAULA] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = __("ヒイナ"),
        .teamFlags = 0x42,
        .speechBefore = {EC_MOVE(SPITE), EC_MOVE(ENDURE), EC_EMPTY_WORD, EC_WORD_COLD, EC_WORD_FIGHTS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_STANLY] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("トキオ"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_ADVENTURE, EC_WORD_ELLIPSIS_EXCL, EC_WORD_MATCH, EC_WORD_ELLIPSIS_EXCL, EC_WORD_HMM, EC_WORD_ANTICIPATION}
    },
    [BATTLE_TOWER_TRAINER_TROY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = __("オウキ"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_EVERY, EC_WORD_CHILDREN, EC_WORD_OPPONENT, EC_WORD_WHEN_I_WIN, EC_WORD_NATURALLY, EC_WORD_CAN_T}
    },
    [BATTLE_TOWER_TRAINER_ED] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = __("スグル"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_SCHOOL, EC_WORD_EVEN_SO, EC_WORD_LESSONS, EC_WORD_EVEN_SO, EC_WORD_DAILY, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_ELLEN] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = __("ナツル"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_HUH_QUES, EC_WORD_YOUR, EC_WORD_POKEMON, EC_WORD_LAVISH, EC_WORD_NEED, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_ARNIE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("トヨジ"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_ME, EC_WORD_OF, EC_WORD_FIGHTS, EC_WORD_SERIOUSLY, EC_WORD_BEAUTIFUL, EC_WORD_OTHER}
    },
    [BATTLE_TOWER_TRAINER_HAL] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = __("デイブ"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_THIN, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_TIRED, EC_WORD_TRAVEL, EC_WORD_DASH}
    },
    [BATTLE_TOWER_TRAINER_LAUREN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("コトエ"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_HE, EC_WORD_DID, EC_WORD_TRAINER, EC_WORD_EXCITING, EC_WORD_SLIDE, EC_WORD_GWAH}
    },
    [BATTLE_TOWER_TRAINER_STACY] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("キリエ"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_YOU_RE, EC_MOVE(SWEET_SCENT), EC_WORD_QUES, EC_WORD_STENCH, EC_WORD_QUES, EC_WORD_GIGGLE}
    },
    [BATTLE_TOWER_TRAINER_DARYL] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("ヒダカ"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_HIS, EC_WORD_POKEMON, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_WANT}
    },
    [BATTLE_TOWER_TRAINER_KATHY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = __("クレア"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_MISS, EC_WORD_SPIRIT, EC_WORD_FULL, EC_WORD_TRY, EC_WORD_HERE_IT_IS, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_HARRIS] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = __("テツシ"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_WAAAH, EC_WORD_CRIES, EC_WORD_CRY, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_HEHE, EC_MOVE(FAKE_TEARS)}
    },
    [BATTLE_TOWER_TRAINER_GLENN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("スギオ"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_HEAR, EC_WORD_QUES, EC_WORD_HERS, EC_WORD_MUCH, EC_WORD_ANIME, EC_WORD_SONG}
    },
    [BATTLE_TOWER_TRAINER_NICO] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = __("トウア"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_MATCH, EC_WORD_ONLY, EC_WORD_SPORTS, EC_WORD_ONLY, EC_WORD_WELL, EC_WORD_NONE}
    },
    [BATTLE_TOWER_TRAINER_BAILEY] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = __("ノンキ"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_HE, EC_WORD_BUSY, EC_WORD_QUES, EC_WORD_USELESS, EC_WORD_HOLIDAY, EC_WORD_ALL}
    },
    [BATTLE_TOWER_TRAINER_ABBIE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("ソヨギ"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_HIGHS, EC_MOVE(MORNING_SUN), EC_EMPTY_WORD, EC_WORD_STRONG, EC_WORD_MAYBE, EC_WORD_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_AL] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("ヒビキ"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_GOOD, EC_WORD_MATCH, EC_WORD_KNOWS, EC_WORD_ANTICIPATION, EC_WORD_LET_S, EC_WORD_OTHER}
    },
    [BATTLE_TOWER_TRAINER_PEGGY] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("ニナ"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_FAST, EC_WORD_CASE, EC_WORD_ADULT, EC_WORD_SISTER, EC_MOVE(GROWTH), EC_WORD_GETS}
    },
    [BATTLE_TOWER_TRAINER_NAOMI] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("カナコ"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_UH_OH, EC_WORD_CHILDREN, EC_WORD_GREAT, EC_WORD_GO_HOME, EC_WORD_HEY_QUES, EC_WORD_DASH}
    },
    [BATTLE_TOWER_TRAINER_KENJI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("トイチ"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_CUTE, EC_WORD_TO_THEM, EC_WORD_MEAN, EC_WORD_REFUSE, EC_WORD_AN, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ROSS] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("ルイ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THEIR, EC_MOVE2(HIDDEN_POWER), EC_WORD_EXCL_EXCL, EC_WORD_WAKE_UP, EC_WORD_WITHOUT, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_EDNA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = __("リリコ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_BATTLE_TOWER, EC_WORD_ENJOY, EC_WORD_SINCE, EC_WORD_COUNT_ON, EC_WORD_EVER, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_ANTON] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("ザック"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_THICK_FAT, EC_WORD_CHLOROPHYLL, EC_EMPTY_WORD, EC_WORD_ILLUMINATE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MITCH] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("ツカサ"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_SHAKY, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_NEXT, EC_WORD_SCARY, EC_WORD_SISTER, EC_WORD_ISN_T}
    },
    [BATTLE_TOWER_TRAINER_ROD] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("マヤ"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_LONESOME, EC_WORD_MATCH, EC_WORD_GETS, EC_WORD_ENJOY, EC_WORD_MATCH, EC_WORD_NEVER}
    },
    [BATTLE_TOWER_TRAINER_RICH] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = __("ソウキ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_TASTY, EC_WORD_WATER, EC_WORD_THIRSTY, EC_WORD_ELLIPSIS, EC_WORD_YEEHAW_EXCL, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_DANIEL] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("シゲ"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_HERE_I_COME, EC_WORD_EXCL_EXCL, EC_WORD_THEIR, EC_WORD_LOVEY_DOVEY, EC_WORD_POKEMON, EC_WORD_LADY}
    },
    [BATTLE_TOWER_TRAINER_GLORIA] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("シオ"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_HOT, EC_WORD_MATCH, EC_EMPTY_WORD, EC_WORD_START, EC_WORD_SLIDE, EC_WORD_OF}
    },
    [BATTLE_TOWER_TRAINER_NELSON] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("ナミオ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_MUSIC, EC_WORD_HAH, EC_WORD_EXCL_EXCL, EC_WORD_ME, EC_WORD_OF, EC_WORD_WORLD}
    },
    [BATTLE_TOWER_TRAINER_FERRIS] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("チカシ"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_GOOD, EC_WORD_ELLIPSIS_EXCL, EC_EMPTY_WORD, EC_WORD_MUFUFU, EC_WORD_GOOD, EC_WORD_ELLIPSIS_EXCL}
    },
    [BATTLE_TOWER_TRAINER_AMANDA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("フミカ"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_COLOR, EC_WORD_COLOR, EC_WORD_TRAINER, EC_WORD_NEED, EC_WORD_OF, EC_WORD_HUH_QUES}
    },
    [BATTLE_TOWER_TRAINER_MASON] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = __("トーマ"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_HEY, EC_WORD_HE, EC_WORD_EXCL_EXCL, EC_WORD_SHE, EC_WORD_LOSS, EC_WORD_IGNORANT}
    },
    [BATTLE_TOWER_TRAINER_NATE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = __("トニー"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_DRAGON, EC_WORD_DRAGON, EC_WORD_EXCL, EC_WORD_COOL, EC_WORD_EXCL, EC_WORD_YAY}
    },
    [BATTLE_TOWER_TRAINER_MIRIAM] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("ルリ"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_YOU, EC_WORD_TOO_STRONG, EC_WORD_NOT, EC_WORD_SERIOUSLY, EC_WORD_DANGER, EC_WORD_ISN_T_IT_QUES}
    },
    [BATTLE_TOWER_TRAINER_THEO] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("キハチ"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_PLUSH_DOLL, EC_WORD_ELLIPSIS, EC_WORD_HOT, EC_WORD_EVEN_SO, EC_WORD_JOY, EC_WORD_DASH_DASH_DASH}
    },
    [BATTLE_TOWER_TRAINER_PAMELA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = __("ミイナ"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_HERE_IT_IS, EC_WORD_SHE, EC_WORD_EXCL_EXCL, EC_MOVE2(WATER_SPORT), EC_WORD_IDOL, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_ALISSA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("ウキコ"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_PREPOSTEROUS, EC_WORD_MATCH, EC_WORD_THOSE, EC_WORD_BEEN, EC_WORD_SURPRISE, EC_WORD_AS}
    },
    [BATTLE_TOWER_TRAINER_ARTHUR] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("ケント"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_SHE, EC_WORD_OF, EC_WORD_OPPONENT, EC_WORD_PLEASE, EC_WORD_EVER, EC_WORD_DASH}
    },
    [BATTLE_TOWER_TRAINER_MARCY] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("トウコ"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_INSIDE, EC_WORD_BEAUTIFUL, EC_WORD_TO_HER, EC_WORD_YOU, EC_WORD_CAN_WIN, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_MILLER] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("モリヤ"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_DAILY, EC_WORD_FIGHTS, EC_WORD_OVERDO, EC_WORD_ABSOLUTELY, EC_WORD_THEY_WERE, EC_WORD_WIN}
    },
    [BATTLE_TOWER_TRAINER_OLIVER] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("コダマ"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_TICKLISH, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MOLLY] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = __("アマネ"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_ABOUT, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_MONDAY, EC_WORD_OF, EC_WORD_YOU}
    },
    [BATTLE_TOWER_TRAINER_JASON] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("ヒロ"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_WATER, EC_WORD_BUG, EC_WORD_YAY, EC_WORD_WATER, EC_WORD_BUG, EC_WORD_EEK}
    },
    [BATTLE_TOWER_TRAINER_AVA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("エレナ"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_JOKING, EC_WORD_PRESSURE, EC_WORD_EXCL_EXCL, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_STATIC, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_HANK] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("カズホ"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_CHILDREN, EC_WORD_OF, EC_WORD_PLACE, EC_WORD_TO_HER, EC_WORD_CAN_WIN, EC_WORD_IS_IT_QUES}
    },
    [BATTLE_TOWER_TRAINER_PETER] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("ナンリ"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_HOO_HAH, EC_WORD_HOO_HAH, EC_WORD_HOO_HAH, EC_WORD_SERIOUSLY, EC_WORD_DANGER, EC_WORD_SO}
    },
    [BATTLE_TOWER_TRAINER_MINDY] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("キサ"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WELL, EC_WORD_TRAINS, EC_WORD_HAVE, EC_WORD_YO, EC_WORD_IS, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_DWIGHT] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("コウ"),
        .teamFlags = 0x11,
        .speechBefore = {EC_MOVE(BUBBLE), EC_MOVE(BUBBLE), EC_WORD_HE, EC_WORD_STRONG, EC_WORD_QUES_EXCL, EC_WORD_RICKETY}
    },
    [BATTLE_TOWER_TRAINER_REENA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = __("コスズ"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_ALWAYS, EC_WORD_LOSS, EC_WORD_USELESS, EC_WORD_TODAY, EC_WORD_HOWEVER, EC_WORD_ELLIPSIS_EXCL}
    },
    [BATTLE_TOWER_TRAINER_MEGAN] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("イリス"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_THAT_WAS, EC_MOVE(SCARY_FACE), EC_WORD_REFUSE, EC_WORD_EVEN_SO, EC_WORD_GOOD, EC_WORD_AN}
    },
    [BATTLE_TOWER_TRAINER_SIERRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("メリ"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_RUNS, EC_WORD_WHICH, EC_WORD_WITHOUT, EC_WORD_YET, EC_WORD_TIRED, EC_WORD_NONE}
    },
    [BATTLE_TOWER_TRAINER_ARNOLD] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = __("ケイマ"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_ALWAYS, EC_WORD_HEALTHY, EC_WORD_WERE, EC_WORD_POKEMON, EC_WORD_ENJOY, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_XIN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = __("タスク"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_HOW_DO, EC_WORD_EXCL_EXCL, EC_WORD_SERIOUSLY, EC_WORD_SPIRIT, EC_WORD_DOES, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_KELLY] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("ミワコ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_I, EC_WORD_ALTHOUGH, EC_WORD_NO_MATCH, EC_WORD_ANYWHERE, EC_WORD_GIGGLE, EC_WORD_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_VANCE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("セオ"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_POKEMON, EC_WORD_EXCL_EXCL, EC_WORD_POKEMON, EC_WORD_FULL, EC_WORD_FUFUFU, EC_WORD_HEHEHE}
    },
    [BATTLE_TOWER_TRAINER_TOBY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = __("ナツオ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_SPORTS, EC_WORD_IS, EC_WORD_HUH_QUES, EC_WORD_THIS, EC_WORD_MATCH, EC_WORD_WERE}
    },
    [BATTLE_TOWER_TRAINER_NORTON] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("ユーリ"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_UNCLE, EC_WORD_LATER, EC_WORD_TRIES, EC_WORD_THOSE, EC_WORD_HE, EC_WORD_LOST}
    },
    [BATTLE_TOWER_TRAINER_ZOE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("コウコ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_DESTROYED, EC_WORD_EXCITING, EC_WORD_SLIDE, EC_WORD_EHEHE, EC_WORD_COUNT_ON, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_EMMA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("イカホ"),
        .teamFlags = 0x20,
        .speechBefore = {EC_MOVE(FLAIL), EC_WORD_THESE, EC_WORD_THAT_S, EC_WORD_ESCAPE, EC_WORD_FORGETS, EC_WORD_ANYWHERE}
    },
    [BATTLE_TOWER_TRAINER_VINCE] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("ホクト"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_YAHOO, EC_WORD_EXCL, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_HAH, EC_WORD_YAHOO, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_MARV] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("ヒフミ"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_CORRECT, EC_WORD_FIGHTS, EC_WORD_GETS, EC_WORD_DIDN_T, EC_WORD_IS, EC_WORD_ELLIPSIS_EXCL}
    },
    [BATTLE_TOWER_TRAINER_TODD] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = __("バンリ"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_HE, EC_WORD_OF, EC_WORD_MOVE, EC_WORD_JOKING, EC_WORD_CHILD_S_PLAY, EC_WORD_WERE}
    },
    [BATTLE_TOWER_TRAINER_GAVIN] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("チカオ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_LADY, EC_WORD_LADY, EC_WORD_LADY, EC_WORD_OR, EC_WORD_LADY, EC_WORD_OR}
    },
    [BATTLE_TOWER_TRAINER_QUINN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = __("ミノブ"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_STICKY_HOLD, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_INCREDIBLE, EC_WORD_DAMP, EC_WORD_STRATEGY}
    },
    [BATTLE_TOWER_TRAINER_JENN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("サトヒ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_STRONG, EC_WORD_TRAINER, EC_WORD_SEARCH, EC_WORD_HAVE, EC_WORD_OF, EC_WORD_ELLIPSIS_EXCL}
    },
    [BATTLE_TOWER_TRAINER_JOEL] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("タモン"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_YOUR, EC_WORD_POKEMON, EC_WORD_BELIEVE, EC_WORD_TRIES, EC_WORD_OF, EC_WORD_IS}
    },
    [BATTLE_TOWER_TRAINER_KYLE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("ニノ"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_SHE_IS, EC_WORD_KEEN_EYE, EC_WORD_OF, EC_WORD_SISTER, EC_WORD_ADORE, EC_WORD_SHALLOW}
    },
    [BATTLE_TOWER_TRAINER_BRET] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("ソウマ"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_TAKE_THAT, EC_WORD_THEIR, EC_WORD_POWER, EC_WORD_FULL, EC_WORD_OF, EC_WORD_ATTACK}
    },
    [BATTLE_TOWER_TRAINER_CARRIE] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("チヅコ"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_TRAINER, EC_WORD_FAR, EC_WORD_WELL, EC_WORD_TRY, EC_WORD_NEED, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_GILLIAN] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("ユキノ"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_MISS, EC_WORD_EXCELLENT, EC_WORD_OF, EC_WORD_FIGHTS, EC_WORD_MEET_YOU, EC_WORD_WITHOUT}
    },
};
