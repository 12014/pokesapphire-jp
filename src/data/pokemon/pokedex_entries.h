const struct PokedexEntry gPokedexEntries[] =
{
    [NATIONAL_DEX_NONE] =
    {
        .categoryName = __("みかくにん　"),
        .height = 0,
        .weight = 0,
        .descriptionPage1 = sDummyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BULBASAUR] =
    {
        .categoryName = __("たね　　　　"),
        .height = 7,
        .weight = 69,
        .descriptionPage1 = sBulbasaurPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_IVYSAUR] =
    {
        .categoryName = __("たね　　　　"),
        .height = 10,
        .weight = 130,
        .descriptionPage1 = sIvysaurPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 335,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VENUSAUR] =
    {
        .categoryName = __("たね　　　　"),
        .height = 20,
        .weight = 1000,
        .descriptionPage1 = sVenusaurPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 388,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_CHARMANDER] =
    {
        .categoryName = __("とかげ　　　"),
        .height = 6,
        .weight = 85,
        .descriptionPage1 = sCharmanderPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 444,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CHARMELEON] =
    {
        .categoryName = __("かえん　　　"),
        .height = 11,
        .weight = 190,
        .descriptionPage1 = sCharmeleonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 302,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CHARIZARD] =
    {
        .categoryName = __("かえん　　　"),
        .height = 17,
        .weight = 905,
        .descriptionPage1 = sCharizardPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 302,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_SQUIRTLE] =
    {
        .categoryName = __("かめのこ　　"),
        .height = 5,
        .weight = 90,
        .descriptionPage1 = sSquirtlePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 412,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WARTORTLE] =
    {
        .categoryName = __("かめ　　　　"),
        .height = 10,
        .weight = 225,
        .descriptionPage1 = sWartortlePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 332,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BLASTOISE] =
    {
        .categoryName = __("こうら　　　"),
        .height = 16,
        .weight = 855,
        .descriptionPage1 = sBlastoisePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_CATERPIE] =
    {
        .categoryName = __("いもむし　　"),
        .height = 3,
        .weight = 29,
        .descriptionPage1 = sCaterpiePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 549,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_METAPOD] =
    {
        .categoryName = __("さなぎ　　　"),
        .height = 7,
        .weight = 99,
        .descriptionPage1 = sMetapodPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 350,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BUTTERFREE] =
    {
        .categoryName = __("ちょうちょ　"),
        .height = 11,
        .weight = 320,
        .descriptionPage1 = sButterfreePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 312,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WEEDLE] =
    {
        .categoryName = __("けむし　　　"),
        .height = 3,
        .weight = 32,
        .descriptionPage1 = sWeedlePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 455,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KAKUNA] =
    {
        .categoryName = __("さなぎ　　　"),
        .height = 6,
        .weight = 100,
        .descriptionPage1 = sKakunaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 424,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BEEDRILL] =
    {
        .categoryName = __("どくばち　　"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = sBeedrillPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 366,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PIDGEY] =
    {
        .categoryName = __("ことり　　　"),
        .height = 3,
        .weight = 18,
        .descriptionPage1 = sPidgeyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 508,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PIDGEOTTO] =
    {
        .categoryName = __("とり　　　　"),
        .height = 11,
        .weight = 300,
        .descriptionPage1 = sPidgeottoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 331,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PIDGEOT] =
    {
        .categoryName = __("とり　　　　"),
        .height = 15,
        .weight = 395,
        .descriptionPage1 = sPidgeotPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 269,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RATTATA] =
    {
        .categoryName = __("ねずみ　　　"),
        .height = 3,
        .weight = 35,
        .descriptionPage1 = sRattataPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 481,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RATICATE] =
    {
        .categoryName = __("ねずみ　　　"),
        .height = 7,
        .weight = 185,
        .descriptionPage1 = sRaticatePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 459,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPEAROW] =
    {
        .categoryName = __("ことり　　　"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = sSpearowPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 571,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FEAROW] =
    {
        .categoryName = __("くちばし　　"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = sFearowPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 278,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EKANS] =
    {
        .categoryName = __("へび　　　　"),
        .height = 20,
        .weight = 69,
        .descriptionPage1 = sEkansPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 298,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARBOK] =
    {
        .categoryName = __("コブラ　　　"),
        .height = 35,
        .weight = 650,
        .descriptionPage1 = sArbokPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_PIKACHU] =
    {
        .categoryName = __("ねずみ　　　"),
        .height = 4,
        .weight = 60,
        .descriptionPage1 = sPikachuPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 479,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RAICHU] =
    {
        .categoryName = __("ねずみ　　　"),
        .height = 8,
        .weight = 300,
        .descriptionPage1 = sRaichuPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 426,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SANDSHREW] =
    {
        .categoryName = __("ねずみ　　　"),
        .height = 6,
        .weight = 120,
        .descriptionPage1 = sSandshrewPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 365,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SANDSLASH] =
    {
        .categoryName = __("ねずみ　　　"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = sSandslashPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 341,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDORAN_F] =
    {
        .categoryName = __("どくばり　　"),
        .height = 4,
        .weight = 70,
        .descriptionPage1 = sNidoranFPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 488,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDORINA] =
    {
        .categoryName = __("どくばり　　"),
        .height = 8,
        .weight = 200,
        .descriptionPage1 = sNidorinaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 381,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDOQUEEN] =
    {
        .categoryName = __("ドリル　　　"),
        .height = 13,
        .weight = 600,
        .descriptionPage1 = sNidoqueenPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 293,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDORAN_M] =
    {
        .categoryName = __("どくばり　　"),
        .height = 5,
        .weight = 90,
        .descriptionPage1 = sNidoranMPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 511,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDORINO] =
    {
        .categoryName = __("どくばり　　"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = sNidorinoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 408,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDOKING] =
    {
        .categoryName = __("ドリル　　　"),
        .height = 14,
        .weight = 620,
        .descriptionPage1 = sNidokingPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLEFAIRY] =
    {
        .categoryName = __("ようせい　　"),
        .height = 6,
        .weight = 75,
        .descriptionPage1 = sClefairyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 441,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLEFABLE] =
    {
        .categoryName = __("ようせい　　"),
        .height = 13,
        .weight = 400,
        .descriptionPage1 = sClefablePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VULPIX] =
    {
        .categoryName = __("きつね　　　"),
        .height = 6,
        .weight = 99,
        .descriptionPage1 = sVulpixPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 542,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NINETALES] =
    {
        .categoryName = __("きつね　　　"),
        .height = 11,
        .weight = 199,
        .descriptionPage1 = sNinetalesPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 339,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_JIGGLYPUFF] =
    {
        .categoryName = __("ふうせん　　"),
        .height = 5,
        .weight = 55,
        .descriptionPage1 = sJigglypuffPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 433,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WIGGLYTUFF] =
    {
        .categoryName = __("ふうせん　　"),
        .height = 10,
        .weight = 120,
        .descriptionPage1 = sWigglytuffPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 328,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ZUBAT] =
    {
        .categoryName = __("こうもり　　"),
        .height = 8,
        .weight = 75,
        .descriptionPage1 = sZubatPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 362,
        .pokemonOffset = -5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOLBAT] =
    {
        .categoryName = __("こうもり　　"),
        .height = 16,
        .weight = 550,
        .descriptionPage1 = sGolbatPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ODDISH] =
    {
        .categoryName = __("ざっそう　　"),
        .height = 5,
        .weight = 54,
        .descriptionPage1 = sOddishPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 423,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GLOOM] =
    {
        .categoryName = __("ざっそう　　"),
        .height = 8,
        .weight = 86,
        .descriptionPage1 = sGloomPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 329,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VILEPLUME] =
    {
        .categoryName = __("フラワー　　"),
        .height = 12,
        .weight = 186,
        .descriptionPage1 = sVileplumePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PARAS] =
    {
        .categoryName = __("きのこ　　　"),
        .height = 3,
        .weight = 54,
        .descriptionPage1 = sParasPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 593,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PARASECT] =
    {
        .categoryName = __("きのこ　　　"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = sParasectPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 307,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VENONAT] =
    {
        .categoryName = __("こんちゅう　"),
        .height = 10,
        .weight = 300,
        .descriptionPage1 = sVenonatPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 360,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = -1,
    },

    [NATIONAL_DEX_VENOMOTH] =
    {
        .categoryName = __("どくが　　　"),
        .height = 15,
        .weight = 125,
        .descriptionPage1 = sVenomothPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 285,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_DIGLETT] =
    {
        .categoryName = __("もぐら　　　"),
        .height = 2,
        .weight = 8,
        .descriptionPage1 = sDiglettPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 833,
        .pokemonOffset = 25,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUGTRIO] =
    {
        .categoryName = __("もぐら　　　"),
        .height = 7,
        .weight = 333,
        .descriptionPage1 = sDugtrioPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 406,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MEOWTH] =
    {
        .categoryName = __("ばけねこ　　"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = sMeowthPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 480,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PERSIAN] =
    {
        .categoryName = __("シャムネコ　"),
        .height = 10,
        .weight = 320,
        .descriptionPage1 = sPersianPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 320,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PSYDUCK] =
    {
        .categoryName = __("あひる　　　"),
        .height = 8,
        .weight = 196,
        .descriptionPage1 = sPsyduckPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 369,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOLDUCK] =
    {
        .categoryName = __("あひる　　　"),
        .height = 17,
        .weight = 766,
        .descriptionPage1 = sGolduckPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 273,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_MANKEY] =
    {
        .categoryName = __("ぶたざる　　"),
        .height = 5,
        .weight = 280,
        .descriptionPage1 = sMankeyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 404,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PRIMEAPE] =
    {
        .categoryName = __("ぶたざる　　"),
        .height = 10,
        .weight = 320,
        .descriptionPage1 = sPrimeapePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 326,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GROWLITHE] =
    {
        .categoryName = __("こいぬ　　　"),
        .height = 7,
        .weight = 190,
        .descriptionPage1 = sGrowlithePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 346,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARCANINE] =
    {
        .categoryName = __("でんせつ　　"),
        .height = 19,
        .weight = 1550,
        .descriptionPage1 = sArcaninePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 312,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_POLIWAG] =
    {
        .categoryName = __("おたま　　　"),
        .height = 6,
        .weight = 124,
        .descriptionPage1 = sPoliwagPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 369,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_POLIWHIRL] =
    {
        .categoryName = __("おたま　　　"),
        .height = 10,
        .weight = 200,
        .descriptionPage1 = sPoliwhirlPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 288,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_POLIWRATH] =
    {
        .categoryName = __("おたま　　　"),
        .height = 13,
        .weight = 540,
        .descriptionPage1 = sPoliwrathPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ABRA] =
    {
        .categoryName = __("ねんりき　　"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = sAbraPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KADABRA] =
    {
        .categoryName = __("ねんりき　　"),
        .height = 13,
        .weight = 565,
        .descriptionPage1 = sKadabraPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ALAKAZAM] =
    {
        .categoryName = __("ねんりき　　"),
        .height = 15,
        .weight = 480,
        .descriptionPage1 = sAlakazamPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MACHOP] =
    {
        .categoryName = __("かいりき　　"),
        .height = 8,
        .weight = 195,
        .descriptionPage1 = sMachopPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 342,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MACHOKE] =
    {
        .categoryName = __("かいりき　　"),
        .height = 15,
        .weight = 705,
        .descriptionPage1 = sMachokePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 323,
        .pokemonOffset = 9,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MACHAMP] =
    {
        .categoryName = __("かいりき　　"),
        .height = 16,
        .weight = 1300,
        .descriptionPage1 = sMachampPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 280,
        .pokemonOffset = 1,
        .trainerScale = 269,
        .trainerOffset = -1,
    },

    [NATIONAL_DEX_BELLSPROUT] =
    {
        .categoryName = __("フラワー　　"),
        .height = 7,
        .weight = 40,
        .descriptionPage1 = sBellsproutPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 354,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WEEPINBELL] =
    {
        .categoryName = __("ハエとり　　"),
        .height = 10,
        .weight = 64,
        .descriptionPage1 = sWeepinbellPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VICTREEBEL] =
    {
        .categoryName = __("ハエとり　　"),
        .height = 17,
        .weight = 155,
        .descriptionPage1 = sVictreebelPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 312,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_TENTACOOL] =
    {
        .categoryName = __("くらげ　　　"),
        .height = 9,
        .weight = 455,
        .descriptionPage1 = sTentacoolPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TENTACRUEL] =
    {
        .categoryName = __("くらげ　　　"),
        .height = 16,
        .weight = 550,
        .descriptionPage1 = sTentacruelPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 312,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_GEODUDE] =
    {
        .categoryName = __("がんせき　　"),
        .height = 4,
        .weight = 200,
        .descriptionPage1 = sGeodudePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 347,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GRAVELER] =
    {
        .categoryName = __("がんせき　　"),
        .height = 10,
        .weight = 1050,
        .descriptionPage1 = sGravelerPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOLEM] =
    {
        .categoryName = __("メガトン　　"),
        .height = 14,
        .weight = 3000,
        .descriptionPage1 = sGolemPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_PONYTA] =
    {
        .categoryName = __("ひのうま　　"),
        .height = 10,
        .weight = 300,
        .descriptionPage1 = sPonytaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 283,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RAPIDASH] =
    {
        .categoryName = __("ひのうま　　"),
        .height = 17,
        .weight = 950,
        .descriptionPage1 = sRapidashPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 289,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_SLOWPOKE] =
    {
        .categoryName = __("まぬけ　　　"),
        .height = 12,
        .weight = 360,
        .descriptionPage1 = sSlowpokePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SLOWBRO] =
    {
        .categoryName = __("やどかり　　"),
        .height = 16,
        .weight = 785,
        .descriptionPage1 = sSlowbroPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_MAGNEMITE] =
    {
        .categoryName = __("じしゃく　　"),
        .height = 3,
        .weight = 60,
        .descriptionPage1 = sMagnemitePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 288,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGNETON] =
    {
        .categoryName = __("じしゃく　　"),
        .height = 10,
        .weight = 600,
        .descriptionPage1 = sMagnetonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 292,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FARFETCHD] =
    {
        .categoryName = __("かるがも　　"),
        .height = 8,
        .weight = 150,
        .descriptionPage1 = sFarfetchdPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 330,
        .pokemonOffset = 2,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_DODUO] =
    {
        .categoryName = __("ふたごどり　"),
        .height = 14,
        .weight = 392,
        .descriptionPage1 = sDoduoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = -1,
    },

    [NATIONAL_DEX_DODRIO] =
    {
        .categoryName = __("みつごどり　"),
        .height = 18,
        .weight = 852,
        .descriptionPage1 = sDodrioPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEEL] =
    {
        .categoryName = __("あしか　　　"),
        .height = 11,
        .weight = 900,
        .descriptionPage1 = sSeelPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 297,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DEWGONG] =
    {
        .categoryName = __("あしか　　　"),
        .height = 17,
        .weight = 1200,
        .descriptionPage1 = sDewgongPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 275,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GRIMER] =
    {
        .categoryName = __("ヘドロ　　　"),
        .height = 9,
        .weight = 300,
        .descriptionPage1 = sGrimerPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 258,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MUK] =
    {
        .categoryName = __("ヘドロ　　　"),
        .height = 12,
        .weight = 300,
        .descriptionPage1 = sMukPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHELLDER] =
    {
        .categoryName = __("2まいがい　"),
        .height = 3,
        .weight = 40,
        .descriptionPage1 = sShellderPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 675,
        .pokemonOffset = 24,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLOYSTER] =
    {
        .categoryName = __("2まいがい　"),
        .height = 15,
        .weight = 1325,
        .descriptionPage1 = sCloysterPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 269,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_GASTLY] =
    {
        .categoryName = __("ガスじょう　"),
        .height = 13,
        .weight = 1,
        .descriptionPage1 = sGastlyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HAUNTER] =
    {
        .categoryName = __("ガスじょう　"),
        .height = 16,
        .weight = 1,
        .descriptionPage1 = sHaunterPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_GENGAR] =
    {
        .categoryName = __("シャドー　　"),
        .height = 15,
        .weight = 405,
        .descriptionPage1 = sGengarPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 302,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_ONIX] =
    {
        .categoryName = __("いわへび　　"),
        .height = 88,
        .weight = 2100,
        .descriptionPage1 = sOnixPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 515,
        .trainerOffset = 14,
    },

    [NATIONAL_DEX_DROWZEE] =
    {
        .categoryName = __("さいみん　　"),
        .height = 10,
        .weight = 324,
        .descriptionPage1 = sDrowzeePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 274,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HYPNO] =
    {
        .categoryName = __("さいみん　　"),
        .height = 16,
        .weight = 756,
        .descriptionPage1 = sHypnoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KRABBY] =
    {
        .categoryName = __("さわがに　　"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = sKrabbyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 469,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KINGLER] =
    {
        .categoryName = __("はさみ　　　"),
        .height = 13,
        .weight = 600,
        .descriptionPage1 = sKinglerPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VOLTORB] =
    {
        .categoryName = __("ボール　　　"),
        .height = 5,
        .weight = 104,
        .descriptionPage1 = sVoltorbPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 364,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ELECTRODE] =
    {
        .categoryName = __("ボール　　　"),
        .height = 12,
        .weight = 666,
        .descriptionPage1 = sElectrodePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EXEGGCUTE] =
    {
        .categoryName = __("たまご　　　"),
        .height = 4,
        .weight = 25,
        .descriptionPage1 = sExeggcutePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 489,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EXEGGUTOR] =
    {
        .categoryName = __("やしのみ　　"),
        .height = 20,
        .weight = 1200,
        .descriptionPage1 = sExeggutorPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 5,
    },

    [NATIONAL_DEX_CUBONE] =
    {
        .categoryName = __("こどく　　　"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = sCubonePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 545,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAROWAK] =
    {
        .categoryName = __("ほねずき　　"),
        .height = 10,
        .weight = 450,
        .descriptionPage1 = sMarowakPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 293,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HITMONLEE] =
    {
        .categoryName = __("キック　　　"),
        .height = 15,
        .weight = 498,
        .descriptionPage1 = sHitmonleePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 259,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_HITMONCHAN] =
    {
        .categoryName = __("パンチ　　　"),
        .height = 14,
        .weight = 502,
        .descriptionPage1 = sHitmonchanPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 277,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_LICKITUNG] =
    {
        .categoryName = __("なめまわし　"),
        .height = 12,
        .weight = 655,
        .descriptionPage1 = sLickitungPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KOFFING] =
    {
        .categoryName = __("どくガス　　"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = sKoffingPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 369,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WEEZING] =
    {
        .categoryName = __("どくガス　　"),
        .height = 12,
        .weight = 95,
        .descriptionPage1 = sWeezingPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 305,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RHYHORN] =
    {
        .categoryName = __("とげとげ　　"),
        .height = 10,
        .weight = 1150,
        .descriptionPage1 = sRhyhornPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 267,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RHYDON] =
    {
        .categoryName = __("ドリル　　　"),
        .height = 19,
        .weight = 1200,
        .descriptionPage1 = sRhydonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 299,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_CHANSEY] =
    {
        .categoryName = __("たまご　　　"),
        .height = 11,
        .weight = 346,
        .descriptionPage1 = sChanseyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 257,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TANGELA] =
    {
        .categoryName = __("ツルじょう　"),
        .height = 10,
        .weight = 350,
        .descriptionPage1 = sTangelaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 304,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KANGASKHAN] =
    {
        .categoryName = __("おやこ　　　"),
        .height = 22,
        .weight = 800,
        .descriptionPage1 = sKangaskhanPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 387,
        .trainerOffset = 8,
    },

    [NATIONAL_DEX_HORSEA] =
    {
        .categoryName = __("ドラゴン　　"),
        .height = 4,
        .weight = 80,
        .descriptionPage1 = sHorseaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 399,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEADRA] =
    {
        .categoryName = __("ドラゴン　　"),
        .height = 12,
        .weight = 250,
        .descriptionPage1 = sSeadraPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 299,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOLDEEN] =
    {
        .categoryName = __("きんぎょ　　"),
        .height = 6,
        .weight = 150,
        .descriptionPage1 = sGoldeenPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 379,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEAKING] =
    {
        .categoryName = __("きんぎょ　　"),
        .height = 13,
        .weight = 390,
        .descriptionPage1 = sSeakingPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_STARYU] =
    {
        .categoryName = __("ほしがた　　"),
        .height = 8,
        .weight = 345,
        .descriptionPage1 = sStaryuPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 326,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_STARMIE] =
    {
        .categoryName = __("なぞの　　　"),
        .height = 11,
        .weight = 800,
        .descriptionPage1 = sStarmiePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 301,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MR_MIME] =
    {
        .categoryName = __("バリアー　　"),
        .height = 13,
        .weight = 545,
        .descriptionPage1 = sMrMimePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 258,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SCYTHER] =
    {
        .categoryName = __("かまきり　　"),
        .height = 15,
        .weight = 560,
        .descriptionPage1 = sScytherPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_JYNX] =
    {
        .categoryName = __("ひとがた　　"),
        .height = 14,
        .weight = 406,
        .descriptionPage1 = sJynxPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 300,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_ELECTABUZZ] =
    {
        .categoryName = __("でんげき　　"),
        .height = 11,
        .weight = 300,
        .descriptionPage1 = sElectabuzzPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 351,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGMAR] =
    {
        .categoryName = __("ひふき　　　"),
        .height = 13,
        .weight = 445,
        .descriptionPage1 = sMagmarPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 277,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PINSIR] =
    {
        .categoryName = __("くわがた　　"),
        .height = 15,
        .weight = 550,
        .descriptionPage1 = sPinsirPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TAUROS] =
    {
        .categoryName = __("あばれうし　"),
        .height = 14,
        .weight = 884,
        .descriptionPage1 = sTaurosPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGIKARP] =
    {
        .categoryName = __("さかな　　　"),
        .height = 9,
        .weight = 100,
        .descriptionPage1 = sMagikarpPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 310,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GYARADOS] =
    {
        .categoryName = __("きょうあく　"),
        .height = 65,
        .weight = 2350,
        .descriptionPage1 = sGyaradosPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 481,
        .trainerOffset = 13,
    },

    [NATIONAL_DEX_LAPRAS] =
    {
        .categoryName = __("のりもの　　"),
        .height = 25,
        .weight = 2200,
        .descriptionPage1 = sLaprasPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 257,
        .pokemonOffset = 10,
        .trainerScale = 423,
        .trainerOffset = 8,
    },

    [NATIONAL_DEX_DITTO] =
    {
        .categoryName = __("へんしん　　"),
        .height = 3,
        .weight = 40,
        .descriptionPage1 = sDittoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 633,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EEVEE] =
    {
        .categoryName = __("しんか　　　"),
        .height = 3,
        .weight = 65,
        .descriptionPage1 = sEeveePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 476,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VAPOREON] =
    {
        .categoryName = __("あわはき　　"),
        .height = 10,
        .weight = 290,
        .descriptionPage1 = sVaporeonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_JOLTEON] =
    {
        .categoryName = __("かみなり　　"),
        .height = 8,
        .weight = 245,
        .descriptionPage1 = sJolteonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 283,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FLAREON] =
    {
        .categoryName = __("ほのお　　　"),
        .height = 9,
        .weight = 250,
        .descriptionPage1 = sFlareonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 306,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PORYGON] =
    {
        .categoryName = __("バーチャル　"),
        .height = 8,
        .weight = 365,
        .descriptionPage1 = sPorygonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 328,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_OMANYTE] =
    {
        .categoryName = __("うずまき　　"),
        .height = 4,
        .weight = 75,
        .descriptionPage1 = sOmanytePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 521,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_OMASTAR] =
    {
        .categoryName = __("うずまき　　"),
        .height = 10,
        .weight = 350,
        .descriptionPage1 = sOmastarPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 307,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KABUTO] =
    {
        .categoryName = __("こうら　　　"),
        .height = 5,
        .weight = 115,
        .descriptionPage1 = sKabutoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 454,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KABUTOPS] =
    {
        .categoryName = __("こうら　　　"),
        .height = 13,
        .weight = 405,
        .descriptionPage1 = sKabutopsPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 271,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AERODACTYL] =
    {
        .categoryName = __("かせき　　　"),
        .height = 18,
        .weight = 590,
        .descriptionPage1 = sAerodactylPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 302,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_SNORLAX] =
    {
        .categoryName = __("いねむり　　"),
        .height = 21,
        .weight = 4600,
        .descriptionPage1 = sSnorlaxPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 423,
        .trainerOffset = 11,
    },

    [NATIONAL_DEX_ARTICUNO] =
    {
        .categoryName = __("れいとう　　"),
        .height = 17,
        .weight = 554,
        .descriptionPage1 = sArticunoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_ZAPDOS] =
    {
        .categoryName = __("でんげき　　"),
        .height = 16,
        .weight = 526,
        .descriptionPage1 = sZapdosPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 318,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_MOLTRES] =
    {
        .categoryName = __("かえん　　　"),
        .height = 20,
        .weight = 600,
        .descriptionPage1 = sMoltresPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 270,
        .pokemonOffset = 0,
        .trainerScale = 387,
        .trainerOffset = 8,
    },

    [NATIONAL_DEX_DRATINI] =
    {
        .categoryName = __("ドラゴン　　"),
        .height = 18,
        .weight = 33,
        .descriptionPage1 = sDratiniPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 8,
        .trainerScale = 386,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_DRAGONAIR] =
    {
        .categoryName = __("ドラゴン　　"),
        .height = 40,
        .weight = 165,
        .descriptionPage1 = sDragonairPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 411,
        .trainerOffset = 5,
    },

    [NATIONAL_DEX_DRAGONITE] =
    {
        .categoryName = __("ドラゴン　　"),
        .height = 22,
        .weight = 2100,
        .descriptionPage1 = sDragonitePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_MEWTWO] =
    {
        .categoryName = __("いでんし　　"),
        .height = 20,
        .weight = 1220,
        .descriptionPage1 = sMewtwoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_MEW] =
    {
        .categoryName = __("しんしゅ　　"),
        .height = 4,
        .weight = 40,
        .descriptionPage1 = sMewPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 457,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CHIKORITA] =
    {
        .categoryName = __("はっぱ　　　"),
        .height = 9,
        .weight = 64,
        .descriptionPage1 = sChikoritaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 512,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BAYLEEF] =
    {
        .categoryName = __("はっぱ　　　"),
        .height = 12,
        .weight = 158,
        .descriptionPage1 = sBayleefPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 296,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MEGANIUM] =
    {
        .categoryName = __("ハーブ　　　"),
        .height = 18,
        .weight = 1005,
        .descriptionPage1 = sMeganiumPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 277,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_CYNDAQUIL] =
    {
        .categoryName = __("ひねずみ　　"),
        .height = 5,
        .weight = 79,
        .descriptionPage1 = sCyndaquilPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 539,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_QUILAVA] =
    {
        .categoryName = __("かざん　　　"),
        .height = 9,
        .weight = 190,
        .descriptionPage1 = sQuilavaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 329,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TYPHLOSION] =
    {
        .categoryName = __("かざん　　　"),
        .height = 17,
        .weight = 795,
        .descriptionPage1 = sTyphlosionPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_TOTODILE] =
    {
        .categoryName = __("おおあご　　"),
        .height = 6,
        .weight = 95,
        .descriptionPage1 = sTotodilePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 487,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CROCONAW] =
    {
        .categoryName = __("おおあご　　"),
        .height = 11,
        .weight = 250,
        .descriptionPage1 = sCroconawPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 378,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FERALIGATR] =
    {
        .categoryName = __("おおあご　　"),
        .height = 23,
        .weight = 888,
        .descriptionPage1 = sFeraligatrPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 342,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_SENTRET] =
    {
        .categoryName = __("みはり　　　"),
        .height = 8,
        .weight = 60,
        .descriptionPage1 = sSentretPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 439,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FURRET] =
    {
        .categoryName = __("どうなが　　"),
        .height = 18,
        .weight = 325,
        .descriptionPage1 = sFurretPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 346,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HOOTHOOT] =
    {
        .categoryName = __("ふくろう　　"),
        .height = 7,
        .weight = 212,
        .descriptionPage1 = sHoothootPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 380,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NOCTOWL] =
    {
        .categoryName = __("ふくろう　　"),
        .height = 16,
        .weight = 408,
        .descriptionPage1 = sNoctowlPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 278,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LEDYBA] =
    {
        .categoryName = __("いつつぼし　"),
        .height = 10,
        .weight = 108,
        .descriptionPage1 = sLedybaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LEDIAN] =
    {
        .categoryName = __("いつつぼし　"),
        .height = 14,
        .weight = 356,
        .descriptionPage1 = sLedianPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPINARAK] =
    {
        .categoryName = __("いとはき　　"),
        .height = 5,
        .weight = 85,
        .descriptionPage1 = sSpinarakPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 414,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARIADOS] =
    {
        .categoryName = __("あしなが　　"),
        .height = 11,
        .weight = 335,
        .descriptionPage1 = sAriadosPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CROBAT] =
    {
        .categoryName = __("こうもり　　"),
        .height = 18,
        .weight = 750,
        .descriptionPage1 = sCrobatPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 281,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_CHINCHOU] =
    {
        .categoryName = __("あんこう　　"),
        .height = 5,
        .weight = 120,
        .descriptionPage1 = sChinchouPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 424,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LANTURN] =
    {
        .categoryName = __("ライト　　　"),
        .height = 12,
        .weight = 225,
        .descriptionPage1 = sLanturnPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 269,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PICHU] =
    {
        .categoryName = __("こねずみ　　"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = sPichuPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 508,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLEFFA] =
    {
        .categoryName = __("ほしがた　　"),
        .height = 3,
        .weight = 30,
        .descriptionPage1 = sCleffaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 462,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_IGGLYBUFF] =
    {
        .categoryName = __("ふうせん　　"),
        .height = 3,
        .weight = 10,
        .descriptionPage1 = sIgglybuffPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 457,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TOGEPI] =
    {
        .categoryName = __("はりたま　　"),
        .height = 3,
        .weight = 15,
        .descriptionPage1 = sTogepiPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 507,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TOGETIC] =
    {
        .categoryName = __("しあわせ　　"),
        .height = 6,
        .weight = 32,
        .descriptionPage1 = sTogeticPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 424,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NATU] =
    {
        .categoryName = __("ことり　　　"),
        .height = 2,
        .weight = 20,
        .descriptionPage1 = sNatuPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 610,
        .pokemonOffset = 25,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_XATU] =
    {
        .categoryName = __("せいれい　　"),
        .height = 15,
        .weight = 150,
        .descriptionPage1 = sXatuPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 318,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_MAREEP] =
    {
        .categoryName = __("わたげ　　　"),
        .height = 6,
        .weight = 78,
        .descriptionPage1 = sMareepPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 379,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FLAAFFY] =
    {
        .categoryName = __("わたげ　　　"),
        .height = 8,
        .weight = 133,
        .descriptionPage1 = sFlaaffyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 372,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AMPHAROS] =
    {
        .categoryName = __("ライト　　　"),
        .height = 14,
        .weight = 615,
        .descriptionPage1 = sAmpharosPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BELLOSSOM] =
    {
        .categoryName = __("フラワー　　"),
        .height = 4,
        .weight = 58,
        .descriptionPage1 = sBellossomPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 472,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MARILL] =
    {
        .categoryName = __("みずねずみ　"),
        .height = 4,
        .weight = 85,
        .descriptionPage1 = sMarillPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 476,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AZUMARILL] =
    {
        .categoryName = __("みずうさぎ　"),
        .height = 8,
        .weight = 285,
        .descriptionPage1 = sAzumarillPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 448,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SUDOWOODO] =
    {
        .categoryName = __("まね　　　　"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = sSudowoodoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 305,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_POLITOED] =
    {
        .categoryName = __("かえる　　　"),
        .height = 11,
        .weight = 339,
        .descriptionPage1 = sPolitoedPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 289,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HOPPIP] =
    {
        .categoryName = __("わたくさ　　"),
        .height = 4,
        .weight = 5,
        .descriptionPage1 = sHoppipPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 562,
        .pokemonOffset = -7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SKIPLOOM] =
    {
        .categoryName = __("わたくさ　　"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = sSkiploomPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 387,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_JUMPLUFF] =
    {
        .categoryName = __("わたくさ　　"),
        .height = 8,
        .weight = 30,
        .descriptionPage1 = sJumpluffPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 418,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AIPOM] =
    {
        .categoryName = __("おなが　　　"),
        .height = 8,
        .weight = 115,
        .descriptionPage1 = sAipomPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 363,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SUNKERN] =
    {
        .categoryName = __("たね　　　　"),
        .height = 3,
        .weight = 18,
        .descriptionPage1 = sSunkernPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 541,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SUNFLORA] =
    {
        .categoryName = __("たいよう　　"),
        .height = 8,
        .weight = 85,
        .descriptionPage1 = sSunfloraPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 444,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_YANMA] =
    {
        .categoryName = __("うすばね　　"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = sYanmaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 274,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WOOPER] =
    {
        .categoryName = __("みずうお　　"),
        .height = 4,
        .weight = 85,
        .descriptionPage1 = sWooperPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 479,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_QUAGSIRE] =
    {
        .categoryName = __("みずうお　　"),
        .height = 14,
        .weight = 750,
        .descriptionPage1 = sQuagsirePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ESPEON] =
    {
        .categoryName = __("たいよう　　"),
        .height = 9,
        .weight = 265,
        .descriptionPage1 = sEspeonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_UMBREON] =
    {
        .categoryName = __("げっこう　　"),
        .height = 10,
        .weight = 270,
        .descriptionPage1 = sUmbreonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 317,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MURKROW] =
    {
        .categoryName = __("くらやみ　　"),
        .height = 5,
        .weight = 21,
        .descriptionPage1 = sMurkrowPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 401,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_SLOWKING] =
    {
        .categoryName = __("おうじゃ　　"),
        .height = 20,
        .weight = 795,
        .descriptionPage1 = sSlowkingPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 5,
    },

    [NATIONAL_DEX_MISDREAVUS] =
    {
        .categoryName = __("よなき　　　"),
        .height = 7,
        .weight = 10,
        .descriptionPage1 = sMisdreavusPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 407,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_UNOWN] =
    {
        .categoryName = __("シンボル　　"),
        .height = 5,
        .weight = 50,
        .descriptionPage1 = sUnownPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 411,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WOBBUFFET] =
    {
        .categoryName = __("がまん　　　"),
        .height = 13,
        .weight = 285,
        .descriptionPage1 = sWobbuffetPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 274,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GIRAFARIG] =
    {
        .categoryName = __("くびなが　　"),
        .height = 15,
        .weight = 415,
        .descriptionPage1 = sGirafarigPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 281,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PINECO] =
    {
        .categoryName = __("みのむし　　"),
        .height = 6,
        .weight = 72,
        .descriptionPage1 = sPinecoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 445,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FORRETRESS] =
    {
        .categoryName = __("みのむし　　"),
        .height = 12,
        .weight = 1258,
        .descriptionPage1 = sForretressPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 293,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUNSPARCE] =
    {
        .categoryName = __("つちへび　　"),
        .height = 15,
        .weight = 140,
        .descriptionPage1 = sDunsparcePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GLIGAR] =
    {
        .categoryName = __("とびさそり　"),
        .height = 11,
        .weight = 648,
        .descriptionPage1 = sGligarPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 350,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_STEELIX] =
    {
        .categoryName = __("てつへび　　"),
        .height = 92,
        .weight = 4000,
        .descriptionPage1 = sSteelixPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 516,
        .trainerOffset = 13,
    },

    [NATIONAL_DEX_SNUBBULL] =
    {
        .categoryName = __("ようせい　　"),
        .height = 6,
        .weight = 78,
        .descriptionPage1 = sSnubbullPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 465,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GRANBULL] =
    {
        .categoryName = __("ようせい　　"),
        .height = 14,
        .weight = 487,
        .descriptionPage1 = sGranbullPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_QWILFISH] =
    {
        .categoryName = __("ふうせん　　"),
        .height = 5,
        .weight = 39,
        .descriptionPage1 = sQwilfishPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 430,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SCIZOR] =
    {
        .categoryName = __("はさみ　　　"),
        .height = 18,
        .weight = 1180,
        .descriptionPage1 = sScizorPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 278,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHUCKLE] =
    {
        .categoryName = __("はっこう　　"),
        .height = 6,
        .weight = 205,
        .descriptionPage1 = sShucklePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 485,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HERACROSS] =
    {
        .categoryName = __("1ぽんヅノ　"),
        .height = 15,
        .weight = 540,
        .descriptionPage1 = sHeracrossPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SNEASEL] =
    {
        .categoryName = __("かぎづめ　　"),
        .height = 9,
        .weight = 280,
        .descriptionPage1 = sSneaselPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 413,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TEDDIURSA] =
    {
        .categoryName = __("こぐま　　　"),
        .height = 6,
        .weight = 88,
        .descriptionPage1 = sTeddiursaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 455,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_URSARING] =
    {
        .categoryName = __("とうみん　　"),
        .height = 18,
        .weight = 1258,
        .descriptionPage1 = sUrsaringPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SLUGMA] =
    {
        .categoryName = __("ようがん　　"),
        .height = 7,
        .weight = 350,
        .descriptionPage1 = sSlugmaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 329,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGCARGO] =
    {
        .categoryName = __("ようがん　　"),
        .height = 8,
        .weight = 550,
        .descriptionPage1 = sMagcargoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 332,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWINUB] =
    {
        .categoryName = __("いのぶた　　"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = sSwinubPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 324,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PILOSWINE] =
    {
        .categoryName = __("いのしし　　"),
        .height = 11,
        .weight = 558,
        .descriptionPage1 = sPiloswinePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 306,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CORSOLA] =
    {
        .categoryName = __("さんご　　　"),
        .height = 6,
        .weight = 50,
        .descriptionPage1 = sCorsolaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 410,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_REMORAID] =
    {
        .categoryName = __("ふんしゃ　　"),
        .height = 6,
        .weight = 120,
        .descriptionPage1 = sRemoraidPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_OCTILLERY] =
    {
        .categoryName = __("ふんしゃ　　"),
        .height = 9,
        .weight = 285,
        .descriptionPage1 = sOctilleryPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 296,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DELIBIRD] =
    {
        .categoryName = __("はこびや　　"),
        .height = 9,
        .weight = 160,
        .descriptionPage1 = sDelibirdPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 293,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MANTINE] =
    {
        .categoryName = __("カイト　　　"),
        .height = 21,
        .weight = 2200,
        .descriptionPage1 = sMantinePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 342,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_SKARMORY] =
    {
        .categoryName = __("よろいどり　"),
        .height = 17,
        .weight = 505,
        .descriptionPage1 = sSkarmoryPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 271,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_HOUNDOUR] =
    {
        .categoryName = __("ダーク　　　"),
        .height = 6,
        .weight = 108,
        .descriptionPage1 = sHoundourPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 393,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HOUNDOOM] =
    {
        .categoryName = __("ダーク　　　"),
        .height = 14,
        .weight = 350,
        .descriptionPage1 = sHoundoomPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KINGDRA] =
    {
        .categoryName = __("ドラゴン　　"),
        .height = 18,
        .weight = 1520,
        .descriptionPage1 = sKingdraPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 287,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PHANPY] =
    {
        .categoryName = __("ながはな　　"),
        .height = 5,
        .weight = 335,
        .descriptionPage1 = sPhanpyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 465,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DONPHAN] =
    {
        .categoryName = __("よろい　　　"),
        .height = 11,
        .weight = 1200,
        .descriptionPage1 = sDonphanPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 313,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PORYGON2] =
    {
        .categoryName = __("バーチャル　"),
        .height = 6,
        .weight = 325,
        .descriptionPage1 = sPorygon2PokedexText_Page1,
        .unused = 0,
        .pokemonScale = 320,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_STANTLER] =
    {
        .categoryName = __("おおツノ　　"),
        .height = 14,
        .weight = 712,
        .descriptionPage1 = sStantlerPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SMEARGLE] =
    {
        .categoryName = __("えかき　　　"),
        .height = 12,
        .weight = 580,
        .descriptionPage1 = sSmearglePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 287,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TYROGUE] =
    {
        .categoryName = __("けんか　　　"),
        .height = 7,
        .weight = 210,
        .descriptionPage1 = sTyroguePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 292,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HITMONTOP] =
    {
        .categoryName = __("さかだち　　"),
        .height = 14,
        .weight = 480,
        .descriptionPage1 = sHitmontopPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SMOOCHUM] =
    {
        .categoryName = __("くちづけ　　"),
        .height = 4,
        .weight = 60,
        .descriptionPage1 = sSmoochumPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 440,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ELEKID] =
    {
        .categoryName = __("でんき　　　"),
        .height = 6,
        .weight = 235,
        .descriptionPage1 = sElekidPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGBY] =
    {
        .categoryName = __("ひだね　　　"),
        .height = 7,
        .weight = 214,
        .descriptionPage1 = sMagbyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 284,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MILTANK] =
    {
        .categoryName = __("ちちうし　　"),
        .height = 12,
        .weight = 755,
        .descriptionPage1 = sMiltankPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 280,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BLISSEY] =
    {
        .categoryName = __("しあわせ　　"),
        .height = 15,
        .weight = 468,
        .descriptionPage1 = sBlisseyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 310,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_RAIKOU] =
    {
        .categoryName = __("いかずち　　"),
        .height = 19,
        .weight = 1780,
        .descriptionPage1 = sRaikouPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_ENTEI] =
    {
        .categoryName = __("かざん　　　"),
        .height = 21,
        .weight = 1980,
        .descriptionPage1 = sEnteiPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 259,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_SUICUNE] =
    {
        .categoryName = __("オーロラ　　"),
        .height = 20,
        .weight = 1870,
        .descriptionPage1 = sSuicunePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 269,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_LARVITAR] =
    {
        .categoryName = __("いわはだ　　"),
        .height = 6,
        .weight = 720,
        .descriptionPage1 = sLarvitarPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 472,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PUPITAR] =
    {
        .categoryName = __("だんがん　　"),
        .height = 12,
        .weight = 1520,
        .descriptionPage1 = sPupitarPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 292,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TYRANITAR] =
    {
        .categoryName = __("よろい　　　"),
        .height = 20,
        .weight = 2020,
        .descriptionPage1 = sTyranitarPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_LUGIA] =
    {
        .categoryName = __("せんすい　　"),
        .height = 52,
        .weight = 2160,
        .descriptionPage1 = sLugiaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 721,
        .trainerOffset = 19,
    },

    [NATIONAL_DEX_HO_OH] =
    {
        .categoryName = __("にじいろ　　"),
        .height = 38,
        .weight = 1990,
        .descriptionPage1 = sHoOhPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 610,
        .trainerOffset = 17,
    },

    [NATIONAL_DEX_CELEBI] =
    {
        .categoryName = __("ときわたり　"),
        .height = 6,
        .weight = 50,
        .descriptionPage1 = sCelebiPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 393,
        .pokemonOffset = -10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TREECKO] =
    {
        .categoryName = __("もりトカゲ　"),
        .height = 5,
        .weight = 50,
        .descriptionPage1 = sTreeckoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 541,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GROVYLE] =
    {
        .categoryName = __("もりトカゲ　"),
        .height = 9,
        .weight = 216,
        .descriptionPage1 = sGrovylePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 360,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SCEPTILE] =
    {
        .categoryName = __("みつりん　　"),
        .height = 17,
        .weight = 522,
        .descriptionPage1 = sSceptilePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 275,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_TORCHIC] =
    {
        .categoryName = __("ひよこ　　　"),
        .height = 4,
        .weight = 25,
        .descriptionPage1 = sTorchicPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 566,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_COMBUSKEN] =
    {
        .categoryName = __("わかどり　　"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = sCombuskenPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 343,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BLAZIKEN] =
    {
        .categoryName = __("もうか　　　"),
        .height = 19,
        .weight = 520,
        .descriptionPage1 = sBlazikenPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 301,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_MUDKIP] =
    {
        .categoryName = __("ぬまうお　　"),
        .height = 4,
        .weight = 76,
        .descriptionPage1 = sMudkipPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 535,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MARSHTOMP] =
    {
        .categoryName = __("ぬまうお　　"),
        .height = 7,
        .weight = 280,
        .descriptionPage1 = sMarshtompPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 340,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWAMPERT] =
    {
        .categoryName = __("ぬまうお　　"),
        .height = 15,
        .weight = 819,
        .descriptionPage1 = sSwampertPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_POOCHYENA] =
    {
        .categoryName = __("かみつき　　"),
        .height = 5,
        .weight = 136,
        .descriptionPage1 = sPoochyenaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 481,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MIGHTYENA] =
    {
        .categoryName = __("かみつき　　"),
        .height = 10,
        .weight = 370,
        .descriptionPage1 = sMightyenaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 362,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ZIGZAGOON] =
    {
        .categoryName = __("まめだぬき　"),
        .height = 4,
        .weight = 175,
        .descriptionPage1 = sZigzagoonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 560,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LINOONE] =
    {
        .categoryName = __("とっしん　　"),
        .height = 5,
        .weight = 325,
        .descriptionPage1 = sLinoonePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 321,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WURMPLE] =
    {
        .categoryName = __("いもむし　　"),
        .height = 3,
        .weight = 36,
        .descriptionPage1 = sWurmplePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 711,
        .pokemonOffset = 24,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SILCOON] =
    {
        .categoryName = __("さなぎ　　　"),
        .height = 6,
        .weight = 100,
        .descriptionPage1 = sSilcoonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 431,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BEAUTIFLY] =
    {
        .categoryName = __("ちょうちょ　"),
        .height = 10,
        .weight = 284,
        .descriptionPage1 = sBeautiflyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 298,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CASCOON] =
    {
        .categoryName = __("さなぎ　　　"),
        .height = 7,
        .weight = 115,
        .descriptionPage1 = sCascoonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 391,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUSTOX] =
    {
        .categoryName = __("どくが　　　"),
        .height = 12,
        .weight = 316,
        .descriptionPage1 = sDustoxPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 269,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LOTAD] =
    {
        .categoryName = __("うきくさ　　"),
        .height = 5,
        .weight = 26,
        .descriptionPage1 = sLotadPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 406,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LOMBRE] =
    {
        .categoryName = __("ようき　　　"),
        .height = 12,
        .weight = 325,
        .descriptionPage1 = sLombrePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 277,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LUDICOLO] =
    {
        .categoryName = __("のうてんき　"),
        .height = 15,
        .weight = 550,
        .descriptionPage1 = sLudicoloPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = -1,
    },

    [NATIONAL_DEX_SEEDOT] =
    {
        .categoryName = __("どんぐり　　"),
        .height = 5,
        .weight = 40,
        .descriptionPage1 = sSeedotPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 472,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NUZLEAF] =
    {
        .categoryName = __("いじわる　　"),
        .height = 10,
        .weight = 280,
        .descriptionPage1 = sNuzleafPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 299,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHIFTRY] =
    {
        .categoryName = __("よこしま　　"),
        .height = 13,
        .weight = 596,
        .descriptionPage1 = sShiftryPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 290,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TAILLOW] =
    {
        .categoryName = __("こツバメ　　"),
        .height = 3,
        .weight = 23,
        .descriptionPage1 = sTaillowPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 465,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWELLOW] =
    {
        .categoryName = __("ツバメ　　　"),
        .height = 7,
        .weight = 198,
        .descriptionPage1 = sSwellowPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 428,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WINGULL] =
    {
        .categoryName = __("うみねこ　　"),
        .height = 6,
        .weight = 95,
        .descriptionPage1 = sWingullPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 295,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PELIPPER] =
    {
        .categoryName = __("みずどり　　"),
        .height = 12,
        .weight = 280,
        .descriptionPage1 = sPelipperPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 288,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RALTS] =
    {
        .categoryName = __("きもち　　　"),
        .height = 4,
        .weight = 66,
        .descriptionPage1 = sRaltsPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 457,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KIRLIA] =
    {
        .categoryName = __("かんじょう　"),
        .height = 8,
        .weight = 202,
        .descriptionPage1 = sKirliaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 354,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GARDEVOIR] =
    {
        .categoryName = __("ほうよう　　"),
        .height = 16,
        .weight = 484,
        .descriptionPage1 = sGardevoirPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SURSKIT] =
    {
        .categoryName = __("あめんぼ　　"),
        .height = 5,
        .weight = 17,
        .descriptionPage1 = sSurskitPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 375,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MASQUERAIN] =
    {
        .categoryName = __("めだま　　　"),
        .height = 8,
        .weight = 36,
        .descriptionPage1 = sMasquerainPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 378,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHROOMISH] =
    {
        .categoryName = __("きのこ　　　"),
        .height = 4,
        .weight = 45,
        .descriptionPage1 = sShroomishPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 513,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BRELOOM] =
    {
        .categoryName = __("きのこ　　　"),
        .height = 12,
        .weight = 392,
        .descriptionPage1 = sBreloomPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 324,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SLAKOTH] =
    {
        .categoryName = __("なまけもの　"),
        .height = 8,
        .weight = 240,
        .descriptionPage1 = sSlakothPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 291,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VIGOROTH] =
    {
        .categoryName = __("あばれザル　"),
        .height = 14,
        .weight = 465,
        .descriptionPage1 = sVigorothPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 301,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SLAKING] =
    {
        .categoryName = __("ものぐさ　　"),
        .height = 20,
        .weight = 1305,
        .descriptionPage1 = sSlakingPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 300,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_NINCADA] =
    {
        .categoryName = __("したづみ　　"),
        .height = 5,
        .weight = 55,
        .descriptionPage1 = sNincadaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 405,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NINJASK] =
    {
        .categoryName = __("しのび　　　"),
        .height = 8,
        .weight = 120,
        .descriptionPage1 = sNinjaskPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 383,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHEDINJA] =
    {
        .categoryName = __("ぬけがら　　"),
        .height = 8,
        .weight = 12,
        .descriptionPage1 = sShedinjaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 372,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WHISMUR] =
    {
        .categoryName = __("ささやき　　"),
        .height = 6,
        .weight = 163,
        .descriptionPage1 = sWhismurPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 373,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LOUDRED] =
    {
        .categoryName = __("おおごえ　　"),
        .height = 10,
        .weight = 405,
        .descriptionPage1 = sLoudredPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 356,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EXPLOUD] =
    {
        .categoryName = __("そうおん　　"),
        .height = 15,
        .weight = 840,
        .descriptionPage1 = sExploudPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 284,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAKUHITA] =
    {
        .categoryName = __("こんじょう　"),
        .height = 10,
        .weight = 864,
        .descriptionPage1 = sMakuhitaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HARIYAMA] =
    {
        .categoryName = __("つっぱり　　"),
        .height = 23,
        .weight = 2538,
        .descriptionPage1 = sHariyamaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 343,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_AZURILL] =
    {
        .categoryName = __("みずたま　　"),
        .height = 2,
        .weight = 20,
        .descriptionPage1 = sAzurillPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 603,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NOSEPASS] =
    {
        .categoryName = __("コンパス　　"),
        .height = 10,
        .weight = 970,
        .descriptionPage1 = sNosepassPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 9,
        .trainerScale = 289,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_SKITTY] =
    {
        .categoryName = __("こねこ　　　"),
        .height = 6,
        .weight = 110,
        .descriptionPage1 = sSkittyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 492,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DELCATTY] =
    {
        .categoryName = __("おすまし　　"),
        .height = 11,
        .weight = 326,
        .descriptionPage1 = sDelcattyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 322,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SABLEYE] =
    {
        .categoryName = __("くらやみ　　"),
        .height = 5,
        .weight = 110,
        .descriptionPage1 = sSableyePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 451,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAWILE] =
    {
        .categoryName = __("あざむき　　"),
        .height = 6,
        .weight = 115,
        .descriptionPage1 = sMawilePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 466,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARON] =
    {
        .categoryName = __("てつヨロイ　"),
        .height = 4,
        .weight = 600,
        .descriptionPage1 = sAronPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 419,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LAIRON] =
    {
        .categoryName = __("てつヨロイ　"),
        .height = 9,
        .weight = 1200,
        .descriptionPage1 = sLaironPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 275,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AGGRON] =
    {
        .categoryName = __("てつヨロイ　"),
        .height = 21,
        .weight = 3600,
        .descriptionPage1 = sAggronPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 350,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_MEDITITE] =
    {
        .categoryName = __("めいそう　　"),
        .height = 6,
        .weight = 112,
        .descriptionPage1 = sMedititePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 465,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MEDICHAM] =
    {
        .categoryName = __("めいそう　　"),
        .height = 13,
        .weight = 315,
        .descriptionPage1 = sMedichamPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 298,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ELECTRIKE] =
    {
        .categoryName = __("いなずま　　"),
        .height = 6,
        .weight = 152,
        .descriptionPage1 = sElectrikePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 290,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MANECTRIC] =
    {
        .categoryName = __("ほうでん　　"),
        .height = 15,
        .weight = 402,
        .descriptionPage1 = sManectricPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PLUSLE] =
    {
        .categoryName = __("おうえん　　"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = sPluslePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 515,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MINUN] =
    {
        .categoryName = __("おうえん　　"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = sMinunPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 512,
        .pokemonOffset = -7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VOLBEAT] =
    {
        .categoryName = __("ほたる　　　"),
        .height = 7,
        .weight = 177,
        .descriptionPage1 = sVolbeatPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 442,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ILLUMISE] =
    {
        .categoryName = __("ほたる　　　"),
        .height = 6,
        .weight = 177,
        .descriptionPage1 = sIllumisePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 572,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ROSELIA] =
    {
        .categoryName = __("いばら　　　"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = sRoseliaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 677,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GULPIN] =
    {
        .categoryName = __("いぶくろ　　"),
        .height = 4,
        .weight = 103,
        .descriptionPage1 = sGulpinPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 593,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWALOT] =
    {
        .categoryName = __("どくぶくろ　"),
        .height = 17,
        .weight = 800,
        .descriptionPage1 = sSwalotPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 345,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_CARVANHA] =
    {
        .categoryName = __("どうもう　　"),
        .height = 8,
        .weight = 208,
        .descriptionPage1 = sCarvanhaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 362,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHARPEDO] =
    {
        .categoryName = __("きょうぼう　"),
        .height = 18,
        .weight = 888,
        .descriptionPage1 = sSharpedoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 317,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_WAILMER] =
    {
        .categoryName = __("たまくじら　"),
        .height = 20,
        .weight = 1300,
        .descriptionPage1 = sWailmerPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 493,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WAILORD] =
    {
        .categoryName = __("うきくじら　"),
        .height = 145,
        .weight = 3980,
        .descriptionPage1 = sWailordPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 1352,
        .trainerOffset = 18,
    },

    [NATIONAL_DEX_NUMEL] =
    {
        .categoryName = __("どんかん　　"),
        .height = 7,
        .weight = 240,
        .descriptionPage1 = sNumelPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 342,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CAMERUPT] =
    {
        .categoryName = __("ふんか　　　"),
        .height = 19,
        .weight = 2200,
        .descriptionPage1 = sCameruptPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 7,
        .trainerScale = 345,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_TORKOAL] =
    {
        .categoryName = __("せきたん　　"),
        .height = 5,
        .weight = 804,
        .descriptionPage1 = sTorkoalPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 390,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPOINK] =
    {
        .categoryName = __("とびはね　　"),
        .height = 7,
        .weight = 306,
        .descriptionPage1 = sSpoinkPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 423,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GRUMPIG] =
    {
        .categoryName = __("あやつり　　"),
        .height = 9,
        .weight = 715,
        .descriptionPage1 = sGrumpigPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 358,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPINDA] =
    {
        .categoryName = __("ぶちパンダ　"),
        .height = 11,
        .weight = 50,
        .descriptionPage1 = sSpindaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 321,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TRAPINCH] =
    {
        .categoryName = __("ありじごく　"),
        .height = 7,
        .weight = 150,
        .descriptionPage1 = sTrapinchPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 298,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VIBRAVA] =
    {
        .categoryName = __("しんどう　　"),
        .height = 11,
        .weight = 153,
        .descriptionPage1 = sVibravaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 370,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FLYGON] =
    {
        .categoryName = __("せいれい　　"),
        .height = 20,
        .weight = 820,
        .descriptionPage1 = sFlygonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_CACNEA] =
    {
        .categoryName = __("サボテン　　"),
        .height = 4,
        .weight = 513,
        .descriptionPage1 = sCacneaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 455,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CACTURNE] =
    {
        .categoryName = __("カカシぐさ　"),
        .height = 13,
        .weight = 774,
        .descriptionPage1 = sCacturnePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 327,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWABLU] =
    {
        .categoryName = __("わたどり　　"),
        .height = 4,
        .weight = 12,
        .descriptionPage1 = sSwabluPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 422,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ALTARIA] =
    {
        .categoryName = __("ハミング　　"),
        .height = 11,
        .weight = 206,
        .descriptionPage1 = sAltariaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 327,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ZANGOOSE] =
    {
        .categoryName = __("ネコイタチ　"),
        .height = 13,
        .weight = 403,
        .descriptionPage1 = sZangoosePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEVIPER] =
    {
        .categoryName = __("キバへび　　"),
        .height = 27,
        .weight = 525,
        .descriptionPage1 = sSeviperPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 275,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LUNATONE] =
    {
        .categoryName = __("いんせき　　"),
        .height = 10,
        .weight = 1680,
        .descriptionPage1 = sLunatonePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 300,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SOLROCK] =
    {
        .categoryName = __("いんせき　　"),
        .height = 12,
        .weight = 1540,
        .descriptionPage1 = sSolrockPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 328,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BARBOACH] =
    {
        .categoryName = __("ひげうお　　"),
        .height = 4,
        .weight = 19,
        .descriptionPage1 = sBarboachPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 581,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WHISCASH] =
    {
        .categoryName = __("ひげうお　　"),
        .height = 9,
        .weight = 236,
        .descriptionPage1 = sWhiscashPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 317,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CORPHISH] =
    {
        .categoryName = __("ごろつき　　"),
        .height = 6,
        .weight = 115,
        .descriptionPage1 = sCorphishPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 484,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CRAWDAUNT] =
    {
        .categoryName = __("ならずもの　"),
        .height = 11,
        .weight = 328,
        .descriptionPage1 = sCrawdauntPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 365,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BALTOY] =
    {
        .categoryName = __("どぐう　　　"),
        .height = 5,
        .weight = 215,
        .descriptionPage1 = sBaltoyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 457,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLAYDOL] =
    {
        .categoryName = __("どぐう　　　"),
        .height = 15,
        .weight = 1080,
        .descriptionPage1 = sClaydolPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 280,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_LILEEP] =
    {
        .categoryName = __("ウミユリ　　"),
        .height = 10,
        .weight = 238,
        .descriptionPage1 = sLileepPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 305,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CRADILY] =
    {
        .categoryName = __("いわつぼ　　"),
        .height = 15,
        .weight = 604,
        .descriptionPage1 = sCradilyPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 267,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ANORITH] =
    {
        .categoryName = __("むかしエビ　"),
        .height = 7,
        .weight = 125,
        .descriptionPage1 = sAnorithPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 296,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARMALDO] =
    {
        .categoryName = __("かっちゅう　"),
        .height = 15,
        .weight = 682,
        .descriptionPage1 = sArmaldoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 312,
        .pokemonOffset = 3,
        .trainerScale = 271,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FEEBAS] =
    {
        .categoryName = __("さかな　　　"),
        .height = 6,
        .weight = 74,
        .descriptionPage1 = sFeebasPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 423,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MILOTIC] =
    {
        .categoryName = __("いつくしみ　"),
        .height = 62,
        .weight = 1620,
        .descriptionPage1 = sMiloticPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 360,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_CASTFORM] =
    {
        .categoryName = __("てんき　　　"),
        .height = 3,
        .weight = 8,
        .descriptionPage1 = sCastformPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 435,
        .pokemonOffset = -5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KECLEON] =
    {
        .categoryName = __("いろへんげ　"),
        .height = 10,
        .weight = 220,
        .descriptionPage1 = sKecleonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHUPPET] =
    {
        .categoryName = __("にんぎょう　"),
        .height = 6,
        .weight = 23,
        .descriptionPage1 = sShuppetPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 440,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BANETTE] =
    {
        .categoryName = __("ぬいぐるみ　"),
        .height = 11,
        .weight = 125,
        .descriptionPage1 = sBanettePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 262,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUSKULL] =
    {
        .categoryName = __("おむかえ　　"),
        .height = 8,
        .weight = 150,
        .descriptionPage1 = sDuskullPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 406,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUSCLOPS] =
    {
        .categoryName = __("てまねき　　"),
        .height = 16,
        .weight = 306,
        .descriptionPage1 = sDusclopsPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 299,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_TROPIUS] =
    {
        .categoryName = __("フルーツ　　"),
        .height = 20,
        .weight = 1000,
        .descriptionPage1 = sTropiusPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 344,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_CHIMECHO] =
    {
        .categoryName = __("ふうりん　　"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = sChimechoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 505,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ABSOL] =
    {
        .categoryName = __("わざわい　　"),
        .height = 12,
        .weight = 470,
        .descriptionPage1 = sAbsolPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 301,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WYNAUT] =
    {
        .categoryName = __("ほがらか　　"),
        .height = 6,
        .weight = 140,
        .descriptionPage1 = sWynautPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 484,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SNORUNT] =
    {
        .categoryName = __("ゆきかさ　　"),
        .height = 7,
        .weight = 168,
        .descriptionPage1 = sSnoruntPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 380,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GLALIE] =
    {
        .categoryName = __("がんめん　　"),
        .height = 15,
        .weight = 2565,
        .descriptionPage1 = sGlaliePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 344,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPHEAL] =
    {
        .categoryName = __("てたたき　　"),
        .height = 8,
        .weight = 395,
        .descriptionPage1 = sSphealPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 315,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEALEO] =
    {
        .categoryName = __("たままわし　"),
        .height = 11,
        .weight = 876,
        .descriptionPage1 = sSealeoPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 338,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WALREIN] =
    {
        .categoryName = __("こおりわり　"),
        .height = 14,
        .weight = 1506,
        .descriptionPage1 = sWalreinPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLAMPERL] =
    {
        .categoryName = __("2まいがい　"),
        .height = 4,
        .weight = 525,
        .descriptionPage1 = sClamperlPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 691,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HUNTAIL] =
    {
        .categoryName = __("しんかい　　"),
        .height = 17,
        .weight = 270,
        .descriptionPage1 = sHuntailPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 307,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOREBYSS] =
    {
        .categoryName = __("なんかい　　"),
        .height = 18,
        .weight = 226,
        .descriptionPage1 = sGorebyssPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 278,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RELICANTH] =
    {
        .categoryName = __("ちょうじゅ　"),
        .height = 10,
        .weight = 234,
        .descriptionPage1 = sRelicanthPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LUVDISC] =
    {
        .categoryName = __("ランデブー　"),
        .height = 6,
        .weight = 87,
        .descriptionPage1 = sLuvdiscPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 371,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BAGON] =
    {
        .categoryName = __("いしあたま　"),
        .height = 6,
        .weight = 421,
        .descriptionPage1 = sBagonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 448,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHELGON] =
    {
        .categoryName = __("にんたい　　"),
        .height = 11,
        .weight = 1105,
        .descriptionPage1 = sShelgonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 311,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SALAMENCE] =
    {
        .categoryName = __("ドラゴン　　"),
        .height = 15,
        .weight = 1026,
        .descriptionPage1 = sSalamencePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BELDUM] =
    {
        .categoryName = __("てっきゅう　"),
        .height = 6,
        .weight = 952,
        .descriptionPage1 = sBeldumPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 414,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_METANG] =
    {
        .categoryName = __("てつツメ　　"),
        .height = 12,
        .weight = 2025,
        .descriptionPage1 = sMetangPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_METAGROSS] =
    {
        .categoryName = __("てつあし　　"),
        .height = 16,
        .weight = 5500,
        .descriptionPage1 = sMetagrossPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 447,
        .trainerOffset = 9,
    },

    [NATIONAL_DEX_REGIROCK] =
    {
        .categoryName = __("いわやま　　"),
        .height = 17,
        .weight = 2300,
        .descriptionPage1 = sRegirockPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 309,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_REGICE] =
    {
        .categoryName = __("ひょうざん　"),
        .height = 18,
        .weight = 1750,
        .descriptionPage1 = sRegicePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 301,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_REGISTEEL] =
    {
        .categoryName = __("くろがね　　"),
        .height = 19,
        .weight = 2050,
        .descriptionPage1 = sRegisteelPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 359,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_LATIAS] =
    {
        .categoryName = __("むげん　　　"),
        .height = 14,
        .weight = 400,
        .descriptionPage1 = sLatiasPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 304,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LATIOS] =
    {
        .categoryName = __("むげん　　　"),
        .height = 20,
        .weight = 600,
        .descriptionPage1 = sLatiosPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 294,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_KYOGRE] =
    {
        .categoryName = __("かいてい　　"),
        .height = 45,
        .weight = 3520,
        .descriptionPage1 = sKyogrePokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 614,
        .trainerOffset = 13,
    },

    [NATIONAL_DEX_GROUDON] =
    {
        .categoryName = __("たいりく　　"),
        .height = 35,
        .weight = 9500,
        .descriptionPage1 = sGroudonPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 515,
        .trainerOffset = 14,
    },

    [NATIONAL_DEX_RAYQUAZA] =
    {
        .categoryName = __("てんくう　　"),
        .height = 70,
        .weight = 2065,
        .descriptionPage1 = sRayquazaPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 448,
        .trainerOffset = 12,
    },

    [NATIONAL_DEX_JIRACHI] =
    {
        .categoryName = __("ねがいごと　"),
        .height = 3,
        .weight = 11,
        .descriptionPage1 = sJirachiPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 608,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DEOXYS] =
    {
        .categoryName = __("DNA　　　"),
        .height = 17,
        .weight = 608,
        .descriptionPage1 = sDeoxysPokedexText_Page1,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 290,
        .trainerOffset = 2,
    },
};
