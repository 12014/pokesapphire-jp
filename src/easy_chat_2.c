#include "global.h"
#include "data.h"
#include "decompress.h"
#include "easy_chat.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_message_box.h"
#include "graphics.h"
#include "menu.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "trig.h"
#include "constants/easy_chat.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"


static void CreateMainCursorSprite(void);
void SpriteCB_Cursor(struct Sprite *);
void UpdateRectangleCursorAnim(void);
void SpriteCB_RectangleCursorPrimary(struct Sprite *);
void SpriteCB_RectangleCursorMiddle(struct Sprite *);
static void CreateWordSelectCursorSprite(void);
static void SpriteCB_WordSelectCursor(struct Sprite *);
void CreateScrollAndPageIndicatorSprites(void);
void SpriteCB_ScrollAndPageIndicator(struct Sprite *);
void InitEasyChatFramePaletteBlend(void);
void DrawEasyChatPhraseFrame(void);
void PrintCurrentPhraseWords(u16, u16);
void PrintCurrentPhraseAsTextAt(u16, u16);
void PrintEasyChatTextAt(const u8 *, u16, u16);
void BufferEasyChatGroupNamesRow(u8 *, u16);
static void EraseWordSelectRows(u16);
static u8 UpdateLowerWindowAnim(void);
void InitLowerWindowExpandHorizontalAnim(void);
void InitLowerWindowCollapseHorizontalAnim(void);
void InitKeyboardExpandVerticalAnim(void);
void InitKeyboardCollapseVerticalAnim(void);
void InitKeyboardRightPanelExpandAnim(void);
void InitKeyboardRightPanelCollapseAnim(void);
void InitWordSelectRevealAnim(void);
void InitWordSelectRevealFinishAnim(void);
void InitWordSelectHideAnim(void);
void InitKeyboardRestoreAfterWordSelectAnim(void);
void InitWordSelectCollapseVerticalAnim(void);
void InitLowerWindowAnimRect(u16 *, u16, u16, u16, u16, u16, u16, u16, u16);
void UpdateLowerWindowAnimRect(u16 *);
void InitLowerWindowAnimSource(struct EasyChatWindowAnimSource *, u16, u16, u16, u16, void *, u16);
void UpdateLowerWindowAnimSource(struct EasyChatWindowAnimSource *);
void CopyLowerWindowAnimRectToVram(void *, u16 *, struct EasyChatWindowAnimSource *);
u8 *CopyEasyChatGroupName(u8 *, u8, int);
static bool8 IsEasyChatWordInvalid(u16);
static bool8 IsTrendySayingUnlocked(u8);
static u8 GetNumTrendySayingsUnlocked(void);
static u16 GetRandomUnlockedTrendySaying(void);
static bool8 EasyChatIsNationalPokedexEnabled(void);
static u16 GetRandomUnlockedEasyChatPokemon(void);

enum {
    GFXTAG_TRIANGLE_CURSOR,
    GFXTAG_RECTANGLE_CURSOR,
    GFXTAG_SCROLL_INDICATOR,
    GFXTAG_START_SELECT_BUTTONS,
    GFXTAG_RS_INTERVIEW_FRAME = 6,
    GFXTAG_MODE_WINDOW,
};

enum {
    PALTAG_TRIANGLE_CURSOR,
    PALTAG_RECTANGLE_CURSOR,
    PALTAG_RS_INTERVIEW_FRAME = 4,
    PALTAG_MODE_WINDOW,
};

// Each anim changes the width of the rectangle cursor to fit what it should be selecting
enum {
    RECTCURSOR_ANIM_ON_GROUP,
    RECTCURSOR_ANIM_ON_BUTTON,
    RECTCURSOR_ANIM_ON_OTHERS,
    RECTCURSOR_ANIM_ON_LETTER,
};

EWRAM_DATA u8 gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_GROUP;

static const u16 sTriangleCursor_Pal[] __attribute__((section(".rodata.cursor_palettes"))) = INCGFX_U16("graphics/easy_chat/triangle_cursor.pal", ".gbapal");
const u16 gEasyChatRectangleCursor_Pal[] __attribute__((section(".rodata.cursor_palettes"))) = INCGFX_U16("graphics/easy_chat/rectangle_cursor.pal", ".gbapal");
static const u32 sScrollIndicator_Gfx[] __attribute__((section(".rodata.cursor_tiles"))) = INCGFX_U32("graphics/easy_chat/scroll_indicator.png", ".4bpp");
static const u32 sStartSelectButtons_Gfx[] __attribute__((section(".rodata.cursor_tiles"))) = INCGFX_U32("graphics/easy_chat/start_select_buttons.png", ".4bpp");
static const u16 sRSInterviewFrame_Pal[] __attribute__((section(".rodata.cursor_tiles"))) = INCGFX_U16("graphics/easy_chat/interview_frame.png", ".gbapal");
static const u32 sRSInterviewFrame_Gfx[] __attribute__((section(".rodata.cursor_tiles"))) = INCGFX_U32("graphics/easy_chat/interview_frame.png", ".4bpp.lz");
static const u32 sTriangleCursor_Gfx[] __attribute__((section(".rodata.cursor_tiles"))) = INCGFX_U32("graphics/easy_chat/triangle_cursor.png", ".4bpp");

void LoadEasyChatGfx(void)
{
    struct SpriteSheet spriteSheets[] =
    {
        {sTriangleCursor_Gfx, sizeof(sTriangleCursor_Gfx), GFXTAG_TRIANGLE_CURSOR},
        {gEasyChatRectangleCursor_Gfx, 0x600, GFXTAG_RECTANGLE_CURSOR},
        {sScrollIndicator_Gfx, sizeof(sScrollIndicator_Gfx), GFXTAG_SCROLL_INDICATOR},
        {sStartSelectButtons_Gfx, sizeof(sStartSelectButtons_Gfx), GFXTAG_START_SELECT_BUTTONS},
        {NULL, 0, 0},
    };
    struct SpritePalette spritePalettes[] =
    {
        {sTriangleCursor_Pal, PALTAG_TRIANGLE_CURSOR},
        {gEasyChatRectangleCursor_Pal, PALTAG_RECTANGLE_CURSOR},
        {NULL, 0},
    };

    LoadSpriteSheets(spriteSheets);
    LoadSpritePalettes(spritePalettes);
    CreateMainCursorSprite();
    CreateWordSelectCursorSprite();
    CreateScrollAndPageIndicatorSprites();
}

static const struct OamData sOamData_TriangleCursor = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_TriangleCursor =
{
    .tileTag = GFXTAG_TRIANGLE_CURSOR,
    .paletteTag = PALTAG_TRIANGLE_CURSOR,
    .oam = &sOamData_TriangleCursor,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Cursor,
};

#define sDelayTimer   data[0]
#define sCursorPaused data[1]

static void CreateMainCursorSprite(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_TriangleCursor, 0, 0, 0);
    gSprites[spriteId].y = gEasyChatScreen->phraseFrameTop * 8 + 8;
    gSprites[spriteId].x = gEasyChatScreen->phraseFrameLeft * 8 + 4;
    gSprites[spriteId].sDelayTimer = 0;
    gSprites[spriteId].sCursorPaused = 0;
    gEasyChatScreen->mainCursorSprite = &gSprites[spriteId];
}

void SpriteCB_Cursor(struct Sprite *sprite)
{
    if (sprite->sCursorPaused == 0)
    {
        if (gEasyChatScreen->mainCursorMoved)
        {
            u16 row = gEasyChatScreen->mainCursorRow;
            u16 column = gEasyChatScreen->mainCursorColumn;
            u16 wordSpacing = 0;
            u16 i;

            for (i = 0; i < column; i++)
                wordSpacing += gEasyChatScreen->phraseWordSpacing[row][i];

            if (row == gEasyChatScreen->numRows)
            {
                sprite->y = 88;
                sprite->x = (column * 7  + 3) * 8 + 4;
            }
            else
            {
                sprite->y = (gEasyChatScreen->phraseFrameTop + row * 2) * 8 + 8;
                sprite->x = (gEasyChatScreen->phraseFrameLeft + wordSpacing + column * 7) * 8 + 4;
            }

            sprite->x2 = -6;
            sprite->sDelayTimer = 0;
        }
        else
        {
            if (++sprite->sDelayTimer > 2)
            {
                sprite->sDelayTimer = 0;
                if (++sprite->x2 > 0)
                    sprite->x2 = -6;
            }
        }
    }
}

void SetMainCursorState(u8 state)
{
    switch (state)
    {
    case 0:
        gEasyChatScreen->mainCursorSprite->sCursorPaused = state;
        gEasyChatScreen->mainCursorSprite->x2 = state;
        gEasyChatScreen->mainCursorSprite->invisible = FALSE;
        break;
    case 1:
        gEasyChatScreen->mainCursorSprite->sCursorPaused = state;
        gEasyChatScreen->mainCursorSprite->x2 = 0;
        gEasyChatScreen->mainCursorSprite->invisible = FALSE;
        break;
    case 2:
        gEasyChatScreen->mainCursorSprite->sCursorPaused = 1;
        gEasyChatScreen->mainCursorSprite->x2 = 0;
        gEasyChatScreen->mainCursorSprite->invisible = TRUE;
        break;
    }
}

static const struct OamData sOamData_RectangleCursor = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_BLEND,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_RectangleCursorPrimary_OnGroup[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorPrimary_OnButton[] = {
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorPrimary_OnOthers[] = {
    ANIMCMD_FRAME(16, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorPrimary_OnLetter[] = {
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorMiddle_OnGroup[] = {
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorMiddle_OnButton[] = {
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorMiddle_OnOthers[] = {
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorMiddle_OnLetter[] = {
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_RectangleCursorPrimary[] = {
    [RECTCURSOR_ANIM_ON_GROUP]  = sAnim_RectangleCursorPrimary_OnGroup,
    [RECTCURSOR_ANIM_ON_BUTTON] = sAnim_RectangleCursorPrimary_OnButton,
    [RECTCURSOR_ANIM_ON_OTHERS] = sAnim_RectangleCursorPrimary_OnOthers,
    [RECTCURSOR_ANIM_ON_LETTER] = sAnim_RectangleCursorPrimary_OnLetter,
};

static const union AnimCmd *const sAnims_RectangleCursorMiddle[] = {
    [RECTCURSOR_ANIM_ON_GROUP]  = sAnim_RectangleCursorMiddle_OnGroup,
    [RECTCURSOR_ANIM_ON_BUTTON] = sAnim_RectangleCursorMiddle_OnButton,
    [RECTCURSOR_ANIM_ON_OTHERS] = sAnim_RectangleCursorMiddle_OnOthers,
    [RECTCURSOR_ANIM_ON_LETTER] = sAnim_RectangleCursorMiddle_OnLetter,
};

#define sFrame         data[0]
#define sBlendPhase    data[1]
#define sCursorAnim    data[2]
#define sPaletteOffset data[3]
#define sColumnOffset  data[4]
#define sEva           data[5]
#define sEvb           data[6]

void CreateRectangleCursorSprites(void)
{
    struct SpriteTemplate spriteTemplate =
    {
        .tileTag = GFXTAG_RECTANGLE_CURSOR,
        .paletteTag = PALTAG_RECTANGLE_CURSOR,
        .oam = &sOamData_RectangleCursor,
        .anims = sAnims_RectangleCursorPrimary,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_RectangleCursorPrimary,
    };
    u8 spriteId;

    spriteId = CreateSprite(&spriteTemplate, 0, 0, 3);
    gEasyChatScreen->rectangleCursorPrimarySprite = &gSprites[spriteId];

    spriteTemplate.anims = sAnims_RectangleCursorMiddle;
    spriteTemplate.callback = SpriteCB_RectangleCursorMiddle;
    spriteId = CreateSprite(&spriteTemplate, 0, 0, 4);
    gEasyChatScreen->rectangleCursorMiddleSprite = &gSprites[spriteId];

    gEasyChatScreen->rectangleCursorPrimarySprite->sFrame = 0;
    gEasyChatScreen->rectangleCursorMiddleSprite->sFrame = 0;

    gEasyChatScreen->rectangleCursorPrimarySprite->sPaletteOffset = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_RECTANGLE_CURSOR)) + 1;
    UpdateRectangleCursorAnim();
    gEasyChatScreen->keyboardCursorMoved = 1;
    REG_BLDCNT = BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
}

void DestroyRectangleCursorSprites(void)
{
    DestroySprite(gEasyChatScreen->rectangleCursorPrimarySprite);
    DestroySprite(gEasyChatScreen->rectangleCursorMiddleSprite);
}

void UpdateRectangleCursorAnim(void)
{
    if (gEasyChatScreen->inButtonWindow != 0)
        gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_BUTTON;
    else if (gEasyChatScreen->inAlphabetMode == 0)
        gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_GROUP;
    else if (*(u16 *)&gEasyChatScreen->keyboardRow == (1 | (10 << 8)))
        gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_OTHERS;
    else
        gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_LETTER;

    gEasyChatScreen->rectangleCursorPrimarySprite->sCursorAnim = gEasyChatRectangleCursorAnim;
    gEasyChatScreen->rectangleCursorMiddleSprite->sCursorAnim = gEasyChatRectangleCursorAnim;

    StartSpriteAnim(gEasyChatScreen->rectangleCursorPrimarySprite, gEasyChatRectangleCursorAnim);
    StartSpriteAnim(gEasyChatScreen->rectangleCursorMiddleSprite, gEasyChatRectangleCursorAnim);

    gEasyChatScreen->rectangleCursorPrimarySprite->sEva = 8;
    gEasyChatScreen->rectangleCursorPrimarySprite->sEvb = 8;
    gEasyChatScreen->rectangleCursorPrimarySprite->sBlendPhase = 0;
}

void SpriteCB_RectangleCursorPrimary(struct Sprite *sprite)
{
    register u16 zero asm("r6");
    u32 blendIndex;

    sprite->sFrame++;
    if (sprite->sFrame & 1)
        sprite->sEva = 8 + (gSineTable[sprite->sBlendPhase] >> 5);
    else
        sprite->sEvb = 8 - (gSineTable[sprite->sBlendPhase] >> 5);

    blendIndex = (u16)sprite->sBlendPhase + 5;
    asm volatile("movs r6, #0" : "=r"(zero) : : "memory");
    sprite->sBlendPhase = blendIndex & 0xFF;

    REG_BLDALPHA = (sprite->sEvb << 8) | sprite->sEva;

    if (gEasyChatScreen->keyboardCursorMoved != 0)
    {
        UpdateRectangleCursorAnim();

        gEasyChatScreen->rectangleCursorPrimarySprite->sEva = 8;
        gEasyChatScreen->rectangleCursorPrimarySprite->sEvb = 8;
        gEasyChatScreen->rectangleCursorPrimarySprite->sBlendPhase = zero;

        switch (sprite->sCursorAnim)
        {
        case RECTCURSOR_ANIM_ON_GROUP:
            sprite->x = gEasyChatScreen->keyboardColumn * 56 + 32;
            sprite->y = (gEasyChatScreen->keyboardRow - gEasyChatScreen->keyboardScrollOffset) * 16 + 96;
            break;
        case RECTCURSOR_ANIM_ON_BUTTON:
            sprite->x = 216;
            sprite->y = gEasyChatScreen->keyboardRow * 16 + 96;
            break;
        case RECTCURSOR_ANIM_ON_OTHERS:
            sprite->x = 128;
            sprite->y = 112;
            break;
        case RECTCURSOR_ANIM_ON_LETTER:
            sprite->sColumnOffset = zero;
            if (gEasyChatScreen->keyboardColumn > 4)
                sprite->sColumnOffset = 1;
            if (gEasyChatScreen->keyboardColumn > 9)
                sprite->sColumnOffset++;
            if (gEasyChatScreen->keyboardColumn > 12)
                sprite->sColumnOffset++;
            sprite->x = (gEasyChatScreen->keyboardColumn + sprite->sColumnOffset) * 8 + 32;
            sprite->y = (gEasyChatScreen->keyboardRow - gEasyChatScreen->keyboardScrollOffset) * 16 + 96;
            break;
        }
    }
}


void SpriteCB_RectangleCursorMiddle(struct Sprite *sprite)
{
    if (gEasyChatScreen->keyboardCursorMoved != 0 && sprite->sCursorAnim == RECTCURSOR_ANIM_ON_GROUP)
    {
        sprite->x = gEasyChatScreen->rectangleCursorPrimarySprite->x + 32;
        sprite->y = gEasyChatScreen->rectangleCursorPrimarySprite->y;
    }
}

#undef sFrame
#undef sBlendPhase
#undef sCursorAnim
#undef sPaletteOffset
#undef sColumnOffset
#undef sEva
#undef sEvb

void SetWordSelectCursorAnimEnabled(u8 visible)
{
    gEasyChatScreen->wordSelectCursorSprite->sCursorPaused = (visible == 0);
    gEasyChatScreen->wordSelectCursorSprite->x2 = 0;
}

void SetWordSelectCursorVisibility(u8 visible)
{
    gEasyChatScreen->wordSelectCursorSprite->invisible = (visible == 0);
    SetWordSelectCursorAnimEnabled(visible);
    if (visible != 0)
        gEasyChatScreen->wordSelectCursorMoved = 1;
}

// Cursor for selecting a new word
// Identical in appearance to the 'main' cursor
static void CreateWordSelectCursorSprite(void)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_TriangleCursor, 0, 0, 0);

    gSprites[spriteId].sDelayTimer = 0;
    gSprites[spriteId].sCursorPaused = 0;
    gEasyChatScreen->wordSelectCursorSprite = &gSprites[spriteId];
    gEasyChatScreen->wordSelectCursorSprite->callback = SpriteCB_WordSelectCursor;
    SetWordSelectCursorVisibility(0);
}

static void SpriteCB_WordSelectCursor(struct Sprite *sprite)
{
    if (sprite->sCursorPaused == 0)
    {
        if (gEasyChatScreen->wordSelectCursorMoved != 0)
        {
            sprite->x = gEasyChatScreen->wordSelectColumn * 72 + 20;
            sprite->y = (gEasyChatScreen->wordSelectRow - gEasyChatScreen->wordSelectScrollOffset) * 16 + 96;
            sprite->x2 = -6;
            sprite->sDelayTimer = 0;
        }
        else
        {
            sprite->sDelayTimer++;
            if (sprite->sDelayTimer > 2)
            {
                sprite->sDelayTimer = 0;
                sprite->x2++;
                if (sprite->x2 > 0)
                    sprite->x2 = -6;
            }
        }
    }
}

#undef sDelayTimer
#undef sCursorPaused

#define sIndicatorId data[0]
#define sEnabled     data[1]

void HideScrollAndPageIndicators(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->scrollIndicatorSprites); i++)
    {
        gEasyChatScreen->scrollIndicatorSprites[i]->invisible = TRUE;
        gEasyChatScreen->scrollIndicatorSprites[i]->sEnabled = 0;
        gEasyChatScreen->startSelectButtonSprites[i]->invisible = TRUE;
        gEasyChatScreen->startSelectButtonSprites[i]->sEnabled = 0;
    }
    gEasyChatScreen->scrollIndicatorsActive = 0;
}

void SetScrollAndPageIndicatorMode(u8 animNum)
{
    s16 indicatorX;
    u16 i;

    if (animNum == 0)
    {
        indicatorX = 100;
        gEasyChatScreen->indicatorScrollOffsetPtr = &gEasyChatScreen->keyboardScrollOffset;
        if (gEasyChatScreen->inAlphabetMode == 0)
            gEasyChatScreen->indicatorScrollOffsetMax = gEasyChatScreen->keyboardLastRow - NUM_GROUP_NAME_ROWS;
        else
            gEasyChatScreen->indicatorScrollOffsetMax = 0;
    }
    else
    {
        indicatorX = 120;
        gEasyChatScreen->indicatorScrollOffsetPtr = &gEasyChatScreen->wordSelectScrollOffset;
        gEasyChatScreen->indicatorScrollOffsetMax = gEasyChatScreen->numWordSelectRows - NUM_WORD_SELECT_ROWS;
        for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->startSelectButtonSprites); i++)
        {
            gEasyChatScreen->startSelectButtonSprites[i]->invisible = FALSE;
            gEasyChatScreen->startSelectButtonSprites[i]->sEnabled = 1;
        }
    }

    if (gEasyChatScreen->indicatorScrollOffsetMax < 0)
        gEasyChatScreen->indicatorScrollOffsetMax = 0;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->scrollIndicatorSprites); i++)
    {
        gEasyChatScreen->scrollIndicatorSprites[i]->x = indicatorX;
        gEasyChatScreen->scrollIndicatorSprites[i]->invisible = FALSE;
        gEasyChatScreen->scrollIndicatorSprites[i]->sEnabled = 1;
        StartSpriteAnim(gEasyChatScreen->scrollIndicatorSprites[i], animNum);
    }

    gEasyChatScreen->scrollIndicatorsActive = 1;
}

static const struct OamData sOamData_ScrollIndicator = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_ScrollIndicator_Keyboard[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ScrollIndicator_WordSelect[] = {
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_ScrollIndicator[] =
{
    sAnim_ScrollIndicator_Keyboard,
    sAnim_ScrollIndicator_WordSelect,
};

static const union AnimCmd sAnim_StartButton[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_SelectButton[] = {
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_StartSelectButtons[] =
{
    sAnim_StartButton,
    sAnim_SelectButton,
};

void CreateScrollAndPageIndicatorSprites(void)
{
    struct SpriteTemplate spriteTemplate =
    {
        .tileTag = GFXTAG_SCROLL_INDICATOR,
        .paletteTag = PALTAG_TRIANGLE_CURSOR,
        .oam = &sOamData_ScrollIndicator,
        .anims = sAnims_ScrollIndicator,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_ScrollAndPageIndicator,
    };
    u16 i;
    u8 spriteId;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->scrollIndicatorSprites); i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 0, 84 + i * 72 , 0);
        gEasyChatScreen->scrollIndicatorSprites[i] = &gSprites[spriteId];
        gEasyChatScreen->scrollIndicatorSprites[i]->sIndicatorId = i;
        gEasyChatScreen->scrollIndicatorSprites[i]->vFlip = i;
    }

    spriteTemplate.tileTag = GFXTAG_START_SELECT_BUTTONS;
    spriteTemplate.anims = sAnims_StartSelectButtons;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->startSelectButtonSprites); i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 166 + i * 40, 80, 0);
        gEasyChatScreen->startSelectButtonSprites[i] = &gSprites[spriteId];
        gEasyChatScreen->startSelectButtonSprites[i]->sIndicatorId = i;
        gEasyChatScreen->startSelectButtonSprites[i]->oam.shape = SPRITE_SHAPE(32x8);
        gEasyChatScreen->startSelectButtonSprites[i]->oam.size = SPRITE_SIZE(32x8);
        StartSpriteAnim(gEasyChatScreen->startSelectButtonSprites[i], i);
    }

    SetScrollAndPageIndicatorMode(0);
    HideScrollAndPageIndicators();
}

void SpriteCB_ScrollAndPageIndicator(struct Sprite *sprite)
{
    bool8 invisible;

    if (gEasyChatScreen->scrollIndicatorsActive != 0 && sprite->sEnabled != 0)
    {
        if (sprite->sIndicatorId == 0)
        {
            invisible = FALSE;
            if (*gEasyChatScreen->indicatorScrollOffsetPtr == 0)
                invisible = TRUE;
            sprite->invisible = invisible;
        }
        else
        {
            invisible = FALSE;
            if (*gEasyChatScreen->indicatorScrollOffsetPtr == gEasyChatScreen->indicatorScrollOffsetMax)
                invisible = TRUE;
            sprite->invisible = invisible;
        }
    }
}

#undef sIndicatorId
#undef sEnabled

// defined below
static const struct SpriteTemplate sSpriteTemplate_InterviewFrame;

void CreateInterviewSceneSprites(u8 displayedPersonType, u8 frameId)
{
    struct CompressedSpriteSheet interviewFrameSheet = {sRSInterviewFrame_Gfx, 2048, GFXTAG_RS_INTERVIEW_FRAME};
    struct SpritePalette interviewFramePalette = {sRSInterviewFrame_Pal, PALTAG_RS_INTERVIEW_FRAME};
    s16 x;
    s16 y;
    u16 reporterGfxId;
    u8 spriteId;

    switch (frameId)
    {
    case FRAMEID_INTERVIEW_SHOW_PERSON:
    default:
        x = 64;
        y = 40;
        break;
    case FRAMEID_INTERVIEW:
        x = 36;
        y = 48;
        break;
    }

    switch (displayedPersonType)
    {
    case EASY_CHAT_PERSON_REPORTER_MALE:  // Male reporter
    default:
        reporterGfxId = OBJ_EVENT_GFX_REPORTER_M;
        break;
    case EASY_CHAT_PERSON_REPORTER_FEMALE:  // Female reporter
        reporterGfxId = OBJ_EVENT_GFX_REPORTER_F;
        break;
    }

    LoadCompressedSpriteSheet(&interviewFrameSheet);
    LoadSpritePalette(&interviewFramePalette);
    CreateSprite(&sSpriteTemplate_InterviewFrame, x, y, 1);

    spriteId = CreateObjectGraphicsSprite(
      (gSaveBlock2.playerGender == MALE) ? OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL : OBJ_EVENT_GFX_RIVAL_MAY_NORMAL,
      SpriteCallbackDummy, x - 12, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 3);
    }

    spriteId = CreateObjectGraphicsSprite(reporterGfxId, SpriteCallbackDummy, x + 12, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 2);
    }
}

static const struct OamData sOamData_InterviewFrame =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_InterviewFrame =
{
    .tileTag = GFXTAG_RS_INTERVIEW_FRAME,
    .paletteTag = PALTAG_RS_INTERVIEW_FRAME,
    .oam = &sOamData_InterviewFrame,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sEasyChatModeWindowSpriteSheet = {gEasyChatMode_Gfx, 4096, GFXTAG_MODE_WINDOW};

static const struct SpritePalette sEasyChatModeWindowSpritePalette = {gEasyChatMode_Pal, PALTAG_MODE_WINDOW};

static const struct OamData sOamData_ModeWindow = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_ModeWindow_Hidden[] = {
    ANIMCMD_FRAME(96, 3),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ToAlphabet[] = {
    ANIMCMD_FRAME(64, 4), // Transition frame
    ANIMCMD_FRAME(96, 4), // Hidden frame
    ANIMCMD_FRAME(64, 4), // Transition frame
    ANIMCMD_FRAME(0, 4),  // Kana order frame
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ToGroup[] = {
    ANIMCMD_FRAME(64, 4), // Transition frame
    ANIMCMD_FRAME(96, 4), // Hidden frame
    ANIMCMD_FRAME(64, 4), // Transition frame
    ANIMCMD_FRAME(32, 4), // 'Group' frame
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ShowGroup[] = {
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(32, 2),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ShowAlphabet[] = {
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ToHidden[] = {
    ANIMCMD_FRAME(64, 2), // Transition frame
    ANIMCMD_FRAME(96, 2), // Hidden frame
    ANIMCMD_END,
};

enum {
    MODEWINDOW_ANIM_HIDDEN,
    MODEWINDOW_ANIM_TO_ALPHABET,
    MODEWINDOW_ANIM_TO_GROUP,
    MODEWINDOW_ANIM_SHOW_GROUP,
    MODEWINDOW_ANIM_SHOW_ALPHABET,
    MODEWINDOW_ANIM_TO_HIDDEN,
};

static const union AnimCmd *const sAnims_ModeWindow[] = {
    [MODEWINDOW_ANIM_HIDDEN]        = sAnim_ModeWindow_Hidden,
    [MODEWINDOW_ANIM_TO_ALPHABET]   = sAnim_ModeWindow_ToAlphabet,
    [MODEWINDOW_ANIM_TO_GROUP]      = sAnim_ModeWindow_ToGroup,
    [MODEWINDOW_ANIM_SHOW_GROUP]    = sAnim_ModeWindow_ShowGroup,
    [MODEWINDOW_ANIM_SHOW_ALPHABET] = sAnim_ModeWindow_ShowAlphabet,
    [MODEWINDOW_ANIM_TO_HIDDEN]     = sAnim_ModeWindow_ToHidden,
};

static const struct SpriteTemplate sSpriteTemplate_ModeWindow =
{
    .tileTag = GFXTAG_MODE_WINDOW,
    .paletteTag = PALTAG_MODE_WINDOW,
    .oam = &sOamData_ModeWindow,
    .anims = sAnims_ModeWindow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

void CreateModeWindowSprite(void)
{
    u8 spriteId;

    LoadCompressedSpriteSheet(&sEasyChatModeWindowSpriteSheet);
    LoadSpritePalette(&sEasyChatModeWindowSpritePalette);

    spriteId = CreateSprite(&sSpriteTemplate_ModeWindow, 224, 88, 0);
    if (spriteId != MAX_SPRITES)
        gEasyChatScreen->modeWindowSprite = &gSprites[spriteId];
    else
        gEasyChatScreen->modeWindowSprite = NULL;
}

void UpdateModeWindowAnim(void)
{
    if (gEasyChatScreen->modeWindowSprite != NULL)
    {
        if (gEasyChatScreen->inAlphabetMode == 0)
            StartSpriteAnim(gEasyChatScreen->modeWindowSprite, MODEWINDOW_ANIM_TO_ALPHABET);
        else
            StartSpriteAnim(gEasyChatScreen->modeWindowSprite, MODEWINDOW_ANIM_TO_GROUP);
    }
}

void SetModeWindowAnimForVisibility(u8 visible)
{
    if (gEasyChatScreen->modeWindowSprite != NULL)
    {
        if (visible != 0)
        {
            if (gEasyChatScreen->inAlphabetMode == 0)
                StartSpriteAnim(gEasyChatScreen->modeWindowSprite, MODEWINDOW_ANIM_SHOW_GROUP);
            else
                StartSpriteAnim(gEasyChatScreen->modeWindowSprite, MODEWINDOW_ANIM_SHOW_ALPHABET);
        }
        else
        {
            StartSpriteAnim(gEasyChatScreen->modeWindowSprite, MODEWINDOW_ANIM_TO_HIDDEN);
        }
    }
}

const u8 gEasyChatBg2_Pal[] = INCGFX_U8("graphics/easy_chat/bg2.pal", ".gbapal");
static const u16 sTitleText_Pal[] = INCGFX_U16("graphics/easy_chat/title_text.pal", ".gbapal");
const u8 gEasyChatBg2_Gfx[] = INCBIN_U8("graphics/easy_chat/bg2_gfx.bin");
const u8 gEasyChatBg2_Tilemap[] = INCGFX_U8("graphics/easy_chat/bg2.bin", ".lz");

static const u16 sEasyChatEmptyWordTilemap[] =
{
    0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x300, 0x300, 0x300, 0x300,
};

static const u16 sText_Pal[] = INCGFX_U16("graphics/easy_chat/text.pal", ".gbapal");
const u16 gEasyChatTextInputFrame_Pal[] = INCGFX_U16("graphics/easy_chat/text_input_frame.pal", ".gbapal");
const u8 gEasyChatTextInputFrame_Gfx[] = INCGFX_U8("graphics/easy_chat/text_input_frame.png", ".4bpp.lz");
const u8 gEasyChatWordGroup_Tilemap[] = INCGFX_U8("graphics/easy_chat/word_group.bin", ".lz");
static const u8 sEasyChatFrame2x2_Tilemap[] = INCGFX_U8("graphics/easy_chat/frame_2x2.bin", ".lz");
static const u8 sEasyChatFrame3x2_Tilemap[] = INCGFX_U8("graphics/easy_chat/frame_3x2.bin", ".lz");
static const u8 sEasyChatFrame3x3_Tilemap[] = INCGFX_U8("graphics/easy_chat/frame_3x3.bin", ".lz");
static const u8 sEasyChatFrame1x1_Tilemap[] = INCGFX_U8("graphics/easy_chat/frame_1x1.bin", ".lz");
static const u8 sEasyChatFrame2x1_Tilemap[] = INCGFX_U8("graphics/easy_chat/frame_2x1.bin", ".lz");
const u8 gEasyChatInputSelect_Tilemap[] = INCGFX_U8("graphics/easy_chat/input_select.bin", ".lz");
static const u8 sEasyChatButton_Tilemap[] = INCGFX_U8("graphics/easy_chat/button.bin", ".lz");

// unused tilemap?
const u16 gUnusedEasyChatTilemap[] =
{
    0x5036, 0x5037, 0x5038, 0x5039, 0x503A, 0x503B,
    0x5046, 0x5047, 0x5048, 0x5049, 0x504A, 0x504B,
    0x5056, 0x5057, 0x5058, 0x5059, 0x505A, 0x505B,
    0x5030, 0x5031, 0x5032, 0x5033, 0x5034, 0x5035,
    0x5040, 0x5041, 0x5042, 0x5043, 0x5044, 0x5045,
    0x5050, 0x5051, 0x5052, 0x5053, 0x5054, 0x5055,
};

void InitEasyChatBgs(void)
{
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 8;

    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(31) | BGCNT_TXT256x512;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(26) | BGCNT_TXT256x256;

    LZ77UnCompWram(gEasyChatWordGroup_Tilemap, gEasyChatScreen->wordGroupTilemapBuffer);
    LZ77UnCompWram(sEasyChatFrame2x2_Tilemap, gEasyChatScreen->frame2x2TilemapBuffer);
    LZ77UnCompWram(sEasyChatFrame3x2_Tilemap, gEasyChatScreen->frame3x2TilemapBuffer);
    LZ77UnCompWram(sEasyChatFrame3x3_Tilemap, gEasyChatScreen->frame3x3TilemapBuffer);
    LZ77UnCompWram(sEasyChatFrame1x1_Tilemap, gEasyChatScreen->frame1x1TilemapBuffer);
    LZ77UnCompWram(sEasyChatFrame2x1_Tilemap, gEasyChatScreen->frame2x1TilemapBuffer);
    LZ77UnCompWram(gEasyChatInputSelect_Tilemap, gEasyChatScreen->inputSelectTilemapBuffer);
    LZ77UnCompWram(sEasyChatButton_Tilemap, gEasyChatScreen->buttonTilemapBuffer);

    LZ77UnCompVram(gEasyChatTextInputFrame_Gfx, BG_CHAR_ADDR(2));
    WriteRectCpu(BG_SCREEN_ADDR(26), 0, 0, gEasyChatScreen->wordGroupTilemapBuffer, 0, 0, 30, 20, 30);
    LoadPalette(gEasyChatTextInputFrame_Pal, BG_PLTT_ID(4), sizeof(gEasyChatTextInputFrame_Pal));

    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(14) | BGCNT_TXT256x256;

    DmaClear16(3, BG_SCREEN_ADDR(14), BG_SCREEN_SIZE);
    DmaCopy16Defvars(3, gEasyChatBg2_Gfx, BG_SCREEN_ADDR(12), 64);
    LZ77UnCompVram(gEasyChatBg2_Tilemap, BG_SCREEN_ADDR(14));
    LoadPalette(gEasyChatBg2_Pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sTitleText_Pal, BG_PLTT_ID(1), sizeof(sTitleText_Pal));

    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(15) | BGCNT_TXT256x256;

    DmaClear32(3, BG_SCREEN_ADDR(15), BG_SCREEN_SIZE);
    LoadPalette(sText_Pal, BG_PLTT_ID(2), sizeof(sText_Pal));
    gPlttBufferUnfaded[BG_PLTT_ID(3) + 15] = RGB_WHITE;
    gPlttBufferUnfaded[BG_PLTT_ID(3) + 1] = RGB(27, 26, 27);
    gPlttBufferUnfaded[BG_PLTT_ID(3) + 8] = RGB(28, 28, 28);
    gPlttBufferFaded[BG_PLTT_ID(3) + 15] = RGB_WHITE;
    gPlttBufferFaded[BG_PLTT_ID(3) + 1] = RGB(27, 26, 27);
    gPlttBufferFaded[BG_PLTT_ID(3) + 8] = RGB(28, 28, 28);

    gEasyChatScreen->lowerWindowAnimDirty = 0;
    InitEasyChatFramePaletteBlend();
    DrawEasyChatPhraseFrame();
    PrintEasyChatStdMessage(0);
    PrintCurrentPhrase();

    REG_BLDCNT = BLDCNT_EFFECT_NONE;
}

// The components are ORed in the reverse order from the normal RGB macro
#define RGB_(r, g, b) ((((b) & 0x1F) << 10) | (((g) & 0x1F) << 5) | ((r) & 0x1F))

#define R_VAL(color) ((color) & 0x1F)
#define G_VAL(color) (((color) >> 5) & 0x1F)
#define B_VAL(color) (((color) >> 10) & 0x1F)

void InitEasyChatFramePaletteBlend(void)
{
    u16 i;
    u16 colorComponent;
    u16 blendStep;
    s32 startColors[3];
    s32 endColors[3];
    s32 colorSteps[3];

    for (i = 0; i < 3; i++)
    {
        startColors[0] = R_VAL(gEasyChatTextInputFrame_Pal[i + 17]) << 8;
        endColors[0] = R_VAL(gEasyChatTextInputFrame_Pal[i + 20]) << 8;
        startColors[1] = G_VAL(gEasyChatTextInputFrame_Pal[i + 17]) << 8;
        endColors[1] = G_VAL(gEasyChatTextInputFrame_Pal[i + 20]) << 8;
        startColors[2] = B_VAL(gEasyChatTextInputFrame_Pal[i + 17]) << 8;
        endColors[2] = B_VAL(gEasyChatTextInputFrame_Pal[i + 20]) << 8;

        for (colorComponent = 0; colorComponent < 3; colorComponent++)
            colorSteps[colorComponent] = (endColors[colorComponent] - startColors[colorComponent]) / 8;

        for (blendStep = 0; blendStep < 8; blendStep++)
        {
            gEasyChatScreen->framePaletteBlendColors[i][blendStep] = RGB_(startColors[0] >> 8, startColors[1] >> 8, startColors[2] >> 8);
            for (colorComponent = 0; colorComponent < 3; colorComponent++)
                startColors[colorComponent] += colorSteps[colorComponent];
        }
        gEasyChatScreen->framePaletteBlendColors[i][blendStep] = RGB_(endColors[0] >> 8, endColors[1] >> 8, endColors[2] >> 8);
    }
    gEasyChatScreen->framePaletteBlendIndex = 0;
}

void UpdateEasyChatFramePaletteBlend(s8 blendDelta)
{
    u16 i;

    gEasyChatScreen->framePaletteBlendIndex += blendDelta;
    for (i = 0; i < 3; i++)
    {
        gPlttBufferUnfaded[BG_PLTT_ID(5) + 1 + i] = gEasyChatScreen->framePaletteBlendColors[i][gEasyChatScreen->framePaletteBlendIndex];
        gPlttBufferFaded[BG_PLTT_ID(5) + 1 + i] = gEasyChatScreen->framePaletteBlendColors[i][gEasyChatScreen->framePaletteBlendIndex];
    }
}

void ResetEasyChatFramePaletteBlend(void)
{
    gEasyChatScreen->framePaletteBlendIndex = 0;
    UpdateEasyChatFramePaletteBlend(0);
}

void PrintEasyChatStdMessage(u8 msgId)
{
    BasicInitMenuWindow(8);

    if (msgId == 10)
    {
        Menu_EraseWindowRect(3, 14, 26, 19);
        return;
    }

    Menu_DrawStdWindowFrame(3, 14, 26, 19);
    switch (msgId)
    {
    case 0:
        Menu_PrintText(gEasyChatScreen->instructionsText1, 4, 15);
        Menu_PrintText(gEasyChatScreen->instructionsText2, 4, 17);
        break;
    case 1:
        Menu_PrintText(gEasyChatScreen->confirmText1, 4, 15);
        Menu_PrintText(gEasyChatScreen->confirmText2, 4, 17);
        break;
    case 2:
        Menu_PrintText(gText_AllTextBeingEditedWill, 4, 15);
        Menu_PrintText(gText_BeDeletedThatOkay, 4, 17);
        break;
    case 3:
        switch (gEasyChatScreen->type)
        {
        case EASY_CHAT_TYPE_TRENDY_PHRASE:
            Menu_PrintText(gText_QuitGivingInfo, 4, 15);
            break;
        case EASY_CHAT_TYPE_MAIL:
            Menu_PrintText(gText_StopGivingPkmnMail, 4, 15);
            break;
        default:
            Menu_PrintText(gText_QuitEditing, 4, 15);
            break;
        }
        break;
    case 4:
        Menu_PrintText(gText_EditedTextWillNotBeSaved, 4, 15);
        Menu_PrintText(gText_IsThatOkay, 4, 17);
        break;
    case 5:
        Menu_PrintText(gText_PleaseEnterPhraseOrWord, 4, 15);
        break;
    case 6:
        Menu_PrintText(gText_EntireTextCantBeDeleted, 4, 15);
        break;
    case 7:
        Menu_PrintText(gText_OnlyOnePhrase, 4, 15);
        Menu_PrintText(gText_OriginalSongWillBeUsed, 4, 17);
        break;
    case 8:
        Menu_PrintText(gText_ThatsTrendyAlready, 4, 15);
        break;
    case 9:
        Menu_PrintText(gText_CombineTwoWordsOrPhrases3, 4, 15);
        break;
    }
}

void PrintTitle(u8 type)
{
    const u8 *titleText;
    u16 xOffset;

    switch (type)
    {
    case EASY_CHAT_TYPE_PROFILE:
        titleText = gText_Profile;
        break;
    case EASY_CHAT_TYPE_BATTLE_START:
        titleText = gText_AtTheBattlesStart;
        break;
    case EASY_CHAT_TYPE_BATTLE_WON:
        titleText = gText_UponWinningABattle;
        break;
    case EASY_CHAT_TYPE_BATTLE_LOST:
        titleText = gText_UponLosingABattle;
        break;
    case EASY_CHAT_TYPE_BARD_SONG:
        titleText = gText_TheBardsSong;
        break;
    case EASY_CHAT_TYPE_TRENDY_PHRASE:
        titleText = gText_WhatsHipAndHappening;
        break;
    case EASY_CHAT_TYPE_INTERVIEW:
    case EASY_CHAT_TYPE_FAN_CLUB:
    case EASY_CHAT_TYPE_DUMMY_SHOW:
    case EASY_CHAT_TYPE_GABBY_AND_TY:
    case EASY_CHAT_TYPE_CONTEST_INTERVIEW:
    case EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW:
        titleText = gText_Interview;
        break;
    case EASY_CHAT_TYPE_GOOD_SAYING:
        titleText = gText_GoodSaying;
        break;
    default:
        titleText = NULL;
        break;
    }

    gEasyChatScreen->titlePrintBuffer[0] = EXT_CTRL_CODE_BEGIN;
    gEasyChatScreen->titlePrintBuffer[1] = EXT_CTRL_CODE_PALETTE;
    gEasyChatScreen->titlePrintBuffer[2] = 1;
    StringFill(gEasyChatScreen->titlePrintBuffer + 3, CHAR_SPACE, 30);

    if (titleText != NULL)
    {
        xOffset = (30 - StringLength(titleText)) / 2;
        xOffset += 3;
        titleText = StringCopy(gEasyChatScreen->titlePrintBuffer + xOffset, titleText);
        *(u8 *)titleText = CHAR_SPACE;
    }

    BasicInitMenuWindow(51);
    Menu_PrintText(gEasyChatScreen->titlePrintBuffer, 0, 0);
    BasicInitMenuWindow(8);
}

void DrawEasyChatPhraseFrame(void)
{
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
        WriteRectCpu(BG_SCREEN_ADDR(26), 5, 3, gEasyChatScreen->frame2x2TilemapBuffer, 0, 0, 20, 6, 20);
        break;
    case FRAMEID_INTERVIEW:
        WriteRectCpu(BG_SCREEN_ADDR(26), 9, 3, gEasyChatScreen->frame2x2TilemapBuffer, 0, 0, 20, 6, 20);
        break;
    case FRAMEID_GENERAL_3x2:
        WriteRectCpu(BG_SCREEN_ADDR(26), 0, 3, gEasyChatScreen->frame3x2TilemapBuffer, 0, 0, 30, 6, 30);
        break;
    case FRAMEID_MAIL:
        WriteRectCpu(BG_SCREEN_ADDR(26), 0, 1, gEasyChatScreen->frame3x3TilemapBuffer, 0, 0, 30, 8, 30);
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        WriteRectCpu(BG_SCREEN_ADDR(26), 15, 3, gEasyChatScreen->frame1x1TilemapBuffer, 0, 0, 11, 4, 11);
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        WriteRectCpu(BG_SCREEN_ADDR(26), 5, 2, gEasyChatScreen->frame2x1TilemapBuffer, 0, 0, 20, 4, 20);
        break;
    }
}

void PrintCurrentPhrase(void)
{
    BasicInitMenuWindow(51);
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
        PrintCurrentPhraseWords(4, 8);
        break;
    case FRAMEID_INTERVIEW:
        PrintCurrentPhraseWords(4, 12);
        break;
    case FRAMEID_GENERAL_3x2:
        PrintCurrentPhraseWords(4, 3);
        break;
    case FRAMEID_MAIL:
        PrintCurrentPhraseWords(2, 3);
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        PrintCurrentPhraseWords(4, 18);
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        PrintCurrentPhraseWords(3, 8);
        break;
    }
    BasicInitMenuWindow(8);
}

void PrintCurrentPhraseWords(u16 top, u16 left)
{
    u16 j;
    u16 i;
    u16 tileX;
    u16 tileY;
    u16 phraseWordIndex = 0;

    tileY = top;
    for (i = 0; i < gEasyChatScreen->numRows; i++)
    {
        tileX = left;
        for (j = 0; j < gEasyChatScreen->numColumns; j++)
        {
            if (gEasyChatScreen->currentPhrase[phraseWordIndex] != EC_EMPTY_WORD)
            {
                CopyEasyChatWordPadded(gEasyChatScreen->wordPrintBuffer, gEasyChatScreen->currentPhrase[phraseWordIndex], 9);
                Menu_PrintText(gEasyChatScreen->wordPrintBuffer, tileX, tileY);
                tileX += 7 + gEasyChatScreen->phraseWordSpacing[i][j];
            }
            else
            {
                WriteRectCpu(BG_SCREEN_ADDR(14), tileX, tileY, sEasyChatEmptyWordTilemap, 0, 0, 9, 2, 9);
                tileX += 7;
            }
            phraseWordIndex++;
        }
        tileY += 2;
    }
}

void PrintCurrentPhraseAsText(void)
{
    BasicInitMenuWindow(51);
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
        PrintCurrentPhraseAsTextAt(4, 8);
        break;
    case FRAMEID_INTERVIEW:
        PrintCurrentPhraseAsTextAt(4, 12);
        break;
    case FRAMEID_GENERAL_3x2:
        PrintCurrentPhraseAsTextAt(4, 3);
        break;
    case FRAMEID_MAIL:
        PrintCurrentPhraseAsTextAt(2, 3);
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        PrintCurrentPhraseAsTextAt(4, 18);
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        PrintCurrentPhraseAsTextAt(3, 8);
        break;
    }
    BasicInitMenuWindow(8);
}

void PrintCurrentPhraseAsTextAt(u16 top, u16 left)
{
    u8 *text;
    u8 phraseWordIndex;
    u8 column;
    u8 row;
    u16 padding;

    phraseWordIndex = 0;
    for (row = 0; row < gEasyChatScreen->numRows; row++)
    {
        text = gEasyChatScreen->phrasePrintBuffer;
        for (column = 0; column < gEasyChatScreen->numColumns; column++)
        {
            if (gEasyChatScreen->currentPhrase[phraseWordIndex] != EC_EMPTY_WORD)
            {
                text = CopyEasyChatWordPadded(text, gEasyChatScreen->currentPhrase[phraseWordIndex], 0);
                *text++ = CHAR_SPACE;
            }
            phraseWordIndex++;
        }

        padding = gEasyChatScreen->numColumns * 9;
        padding -= text - (gEasyChatScreen->phrasePrintBuffer);
        StringFill(text, CHAR_SPACE, padding);
        Menu_PrintText(gEasyChatScreen->phrasePrintBuffer, left, top);

        top += 2;
    }
}

void ClearPhraseWindow(void)
{
    register struct EasyChatScreen *work asm("r5");
    u16 topRow, numRows, rowOffset;

    BasicInitMenuWindow(51);
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
    case FRAMEID_INTERVIEW:
    case FRAMEID_GENERAL_3x2:
        topRow = 4;
        numRows = 2;
        break;
    case FRAMEID_MAIL:
        topRow = 2;
        numRows = 3;
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        topRow = 4;
        numRows = 1;
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        topRow = 3;
        numRows = 1;
        break;
    default:
        return;
    }

    work = gEasyChatScreen;
    StringFill(work->phrasePrintBuffer, CHAR_SPACE, 30);
    for (rowOffset = 0; rowOffset < numRows; rowOffset++)
    {
        u8 displayRow = topRow;
        Menu_PrintText(work->phrasePrintBuffer, 0, displayRow);
        topRow += 2;
    }

    BasicInitMenuWindow(8);
}

#define CHAR_HIRAGANA_A 0x01
#define CHAR_HIRAGANA_YA 0x24
#define CHAR_HIRAGANA_YU 0x25
#define CHAR_HIRAGANA_YO 0x26
#define CHAR_HIRAGANA_WA 0x2C
#define CHAR_HIRAGANA_SO 0x0F
#define CHAR_HIRAGANA_NO 0x19
#define CHAR_HIRAGANA_TA 0x10

void PrintKeyboardText(void)
{
    u8 character;
    u8 *dst;
    u16 groupIndex;
    u16 charIndex;
    u16 row;

    BasicInitMenuWindow(33);
    if (gEasyChatScreen->inAlphabetMode == 0)
    {
        for (row = 0; row < gEasyChatScreen->keyboardLastRow; row++)
        {
            BufferEasyChatGroupNamesRow(gEasyChatScreen->groupNamePrintBuffer, row);
            PrintEasyChatTextAt(gEasyChatScreen->groupNamePrintBuffer, 2, 0xB + row * 2);
        }
    }
    else
    {
        for (row = 0; row < 4; row++)
        {
            character = CHAR_HIRAGANA_A + row * 5;
            dst = gEasyChatScreen->groupNamePrintBuffer;
            for (groupIndex = 0; groupIndex < 2; groupIndex++)
            {
                for (charIndex = 0; charIndex < 5; charIndex++)
                    *dst++ = character++;

                *dst++ = CHAR_SPACE;
                character += (row != 3) ? 15 : 18;
            }

            if (row == 0)
            {
                dst[0] = CHAR_HIRAGANA_YA;
                dst[1] = CHAR_HIRAGANA_YU;
                dst[2] = CHAR_HIRAGANA_YO;
                dst[3] = CHAR_SPACE;
                dst[4] = CHAR_HIRAGANA_WA;
                dst += 5;
            }
            if (row == 1)
            {
                dst[0] = CHAR_HIRAGANA_SO;
                dst[1] = CHAR_HIRAGANA_NO;
                dst[2] = CHAR_HIRAGANA_TA;
                dst += 3;
            }

            while (dst < gEasyChatScreen->groupNamePrintBuffer + 0x15)
                *dst++ = CHAR_SPACE;
            *dst = EOS;
            PrintEasyChatTextAt(gEasyChatScreen->groupNamePrintBuffer, 2, 0xB + row * 2);
        }
    }
}

void RestoreKeyboardScrollOffset(void)
{
    ResetLowerWindowScroll();
    if (gEasyChatScreen->inAlphabetMode == 0)
        gEasyChatScreen->scrollOffset += gEasyChatScreen->keyboardScrollOffset * 16;
    PrintKeyboardText();
}

void ResetLowerWindowScroll(void)
{
    gEasyChatScreen->scrollOffset = 8;
}

void PrintEasyChatTextAt(const u8 *text, u16 left, u16 top)
{
    top = (top + 1) & 0x1F;
    Menu_PrintText(text, left, top);
}

void BufferEasyChatGroupNamesRow(register u8 *dest, u16 row)
{
    u16 column;
    u16 groupIndex = row * NUM_GROUP_NAME_COLUMNS;
    u16 i;

    for (column = 0; column < NUM_GROUP_NAME_COLUMNS; column++)
    {
        dest = CopyEasyChatGroupName(dest, gEasyChatScreen->unlockedGroupIds[row][column], 7);
        groupIndex++;
        if (groupIndex >= gEasyChatScreen->numUnlockedGroups)
        {
            i = (2 - column) * 7;
            while (i--)
                *dest++ = CHAR_SPACE;
            *dest = EOS;
            break;
        }
    }
}

void ClearWordSelectWindow(void)
{
    u16 i;

    BasicInitMenuWindow(33);
    for (i = 0; i < 16; i++)
        EraseWordSelectRows(i);
}

static void PrintWordSelectText(u16 scrollOffset)
{
    u16 i;

    EraseWordSelectRows(scrollOffset);
    StringFill(gEasyChatScreen->wordPrintBuffer, CHAR_SPACE, 2);
    if (gEasyChatScreen->restrictLongWords != 0)
    {
        for (i = 0; i < gEasyChatScreen->wordSelectRowLengths[scrollOffset]; i++)
        {
            if (GetEasyChatWordStringLength(gEasyChatScreen->selectedGroupWords[scrollOffset][i]) == 7)
                BasicInitMenuWindow(34);
            else
                BasicInitMenuWindow(33);
            CopyEasyChatWordPadded(gEasyChatScreen->wordPrintBuffer + 2,
                gEasyChatScreen->selectedGroupWords[scrollOffset][i], 7);
            PrintEasyChatTextAt(gEasyChatScreen->wordPrintBuffer, i * 9 + 1, 0xB + scrollOffset * 2);
        }
    }
    else
    {
        BasicInitMenuWindow(33);
        for (i = 0; i < gEasyChatScreen->wordSelectRowLengths[scrollOffset]; i++)
        {
            CopyEasyChatWordPadded(gEasyChatScreen->wordPrintBuffer + 2,
                gEasyChatScreen->selectedGroupWords[scrollOffset][i], 7);
            PrintEasyChatTextAt(gEasyChatScreen->wordPrintBuffer, i * 9 + 1, 0xB + scrollOffset * 2);
        }
    }
}

static void EraseWordSelectRows(u16 scrollOffset)
{
    PrintEasyChatTextAt(gEasyChatScreen->wordSelectClearText, 1, 0xB + scrollOffset * 2);
}

void PrintInitialWordSelectText(void)
{
    u16 rowsToPrint = min(gEasyChatScreen->numWordSelectRows, NUM_WORD_SELECT_ROWS);
    u16 i;

    for (i = 0; i < rowsToPrint; i++)
        PrintWordSelectText(gEasyChatScreen->wordSelectScrollOffset + i);
    while (i < NUM_WORD_SELECT_ROWS)
        EraseWordSelectRows(i++);
}

void PrintWordSelectRowsDuringScroll(void)
{
    u16 rowsToPrint;
    u16 row;

    if (gEasyChatScreen->scrollChange > 0)
    {
        rowsToPrint = gEasyChatScreen->scrollChange;
        row = gEasyChatScreen->wordSelectScrollOffset + NUM_WORD_SELECT_ROWS;
    }
    else
    {
        rowsToPrint = -gEasyChatScreen->scrollChange;
        row = gEasyChatScreen->wordSelectScrollOffset - rowsToPrint;
    }
    while (--rowsToPrint != 0xFFFF)
        PrintWordSelectText(row++);
}

void PrintKeyboardRowsDuringScroll(void)
{
    u16 rowsToPrint;
    u16 row;
    u16 top;
    u16 i;

    BasicInitMenuWindow(33);
    if (gEasyChatScreen->scrollChange < 0)
    {
        rowsToPrint = -gEasyChatScreen->scrollChange;
        row = gEasyChatScreen->keyboardScrollOffset - rowsToPrint;
    }
    else
    {
        rowsToPrint = gEasyChatScreen->scrollChange;
        row = gEasyChatScreen->keyboardScrollOffset + NUM_GROUP_NAME_ROWS;
    }

    top = 0xB + row * 2;
    for (i = 0; i < rowsToPrint; i++)
    {
        BufferEasyChatGroupNamesRow(gEasyChatScreen->groupNamePrintBuffer, row);
        PrintEasyChatTextAt(gEasyChatScreen->groupNamePrintBuffer, 2, top);
        top += 2;
        row++;
    }
}

void InitLowerWindowScroll(u8 speed)
{
    gEasyChatScreen->scrollDest = (gEasyChatScreen->scrollOffset + gEasyChatScreen->scrollChange * 16) & 0xFF;
    gEasyChatScreen->scrollSpeed = (gEasyChatScreen->scrollChange < 0) ? -speed : speed;
}

bool8 UpdateLowerWindowScroll(void)
{
    gEasyChatScreen->scrollOffset = (gEasyChatScreen->scrollOffset + gEasyChatScreen->scrollSpeed) & 0xFF;
    return (gEasyChatScreen->scrollOffset == gEasyChatScreen->scrollDest);
}

void DrawKeyboardCorner(void)
{
    WriteRectCpu(BG_SCREEN_ADDR(26), 24, 9, gEasyChatScreen->wordGroupTilemapBuffer, 24, 9, 6, 3, 30);
}

void ResetLowerWindowAnimState(void)
{
    gEasyChatScreen->lowerWindowAnimState = 0;
}

bool8 RunKeyboardOpenAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        InitLowerWindowExpandHorizontalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
        {
            InitKeyboardExpandVerticalAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 2:
        if (UpdateLowerWindowAnim() != 0)
        {
            InitKeyboardRightPanelExpandAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 3:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 4:
        gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 5:
        return TRUE;
    }
    return FALSE;
}

bool8 RunKeyboardCloseAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        DrawKeyboardCorner();
        InitKeyboardRightPanelCollapseAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 2:
        InitKeyboardCollapseVerticalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 3:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 4:
        InitLowerWindowCollapseHorizontalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 5:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 6:
        return TRUE;
    }
    return FALSE;
}

bool8 RunKeyboardModeSwitchCloseAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        DrawKeyboardCorner();
        InitKeyboardCollapseVerticalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
            return TRUE;
        break;
    }
    return FALSE;
}

bool8 RunKeyboardModeSwitchOpenAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        InitKeyboardExpandVerticalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
            return TRUE;
        break;
    }
    return FALSE;
}

bool8 RunWordSelectOpenAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        DrawKeyboardCorner();
        InitKeyboardRightPanelCollapseAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 1:
        if (UpdateLowerWindowAnim() != 0)
        {
            InitWordSelectRevealAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 2:
        UpdateEasyChatFramePaletteBlend(1);
        if (UpdateLowerWindowAnim() != 0)
        {
            InitWordSelectRevealFinishAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 3:
        UpdateEasyChatFramePaletteBlend(1);
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}

bool8 RunReturnToKeyboardAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        InitWordSelectHideAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        UpdateEasyChatFramePaletteBlend(-1);
        if (UpdateLowerWindowAnim() != 0)
        {
            InitKeyboardRestoreAfterWordSelectAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 2:
        UpdateEasyChatFramePaletteBlend(-1);
        if (UpdateLowerWindowAnim() != 0)
        {
            InitKeyboardRightPanelExpandAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 3:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}

bool8 RunWordSelectCloseAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        InitWordSelectCollapseVerticalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 2:
        ResetEasyChatFramePaletteBlend();
        return TRUE;
    }
    return FALSE;
}

static bool8 UpdateLowerWindowAnim(void)
{
    u16 i;

    if (gEasyChatScreen->lowerWindowAnimFramesRemaining != 0)
    {
        for (i = 0; i < gEasyChatScreen->lowerWindowAnimRectCount; i++)
        {
            UpdateLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[i]);
            UpdateLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[i]);
        }
        gEasyChatScreen->lowerWindowAnimDirty = 1;
        gEasyChatScreen->lowerWindowAnimFramesRemaining--;
        return FALSE;
    }
    return TRUE;
}

void InitLowerWindowExpandHorizontalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 13, 14, 13, 15, -2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 12, 14, 12, 15, 0, 0, 2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 30, 0, -2, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 13, 15, 13, 16, -2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 9, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 12, 15, 12, 16, 0, 0, 2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 30, 9, -2, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 4;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 6;
}

void InitLowerWindowCollapseHorizontalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 1, 14, 13, 15, 2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 12, 14, 24, 15, 0, 0, -2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 18, 0, 2, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 1, 15, 13, 16, 2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 9, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 12, 15, 24, 16, 0, 0, -2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 18, 9, 2, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[4], 1, 14, 1, 15, 0, 0, 2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[4], 1, 14, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[5], 24, 14, 24, 15, -2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[5], 24, 14, -2, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[6], 1, 15, 1, 16, 0, 0, 2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[6], 1, 15, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[7], 24, 15, 24, 16, -2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[7], 24, 15, -2, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 8;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 6;
}

void InitKeyboardExpandVerticalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 1, 14, 13, 15, 0, -1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 12, 14, 24, 15, 0, -1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 18, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 1, 15, 13, 16, 0, 0, 0, 1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 9, 0, -1, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 12, 15, 24, 16, 0, 0, 0, 1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 18, 9, 0, -1, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 4;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 4;
}

void InitKeyboardCollapseVerticalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 1, 10, 13, 15, 0, 1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 12, 10, 24, 15, 0, 1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 18, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 1, 15, 13, 20, 0, 0, 0, -1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 5, 0, 1, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 12, 15, 24, 20, 0, 0, 0, -1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 18, 5, 0, 1, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[4], 1, 10, 24, 10, 0, 0, 0, 1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[4], 1, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[5], 1, 20, 24, 20, 0, -1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[5], 1, 20, 0, -1, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 6;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 4;
}

void InitKeyboardRightPanelExpandAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 24, 12, 25, 20, 0, 0, 1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 5, 0, -1, 0, gEasyChatScreen->buttonTilemapBuffer, 6);

    gEasyChatScreen->lowerWindowAnimRectCount = 1;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 5;
}

void InitKeyboardRightPanelCollapseAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 24, 12, 30, 20, 0, 0, -1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 1, 0, gEasyChatScreen->buttonTilemapBuffer, 6);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 30, 12, 31, 20, -1, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 30, 12, -1, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 2;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 6;
}

void InitWordSelectRevealAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 12, 10, 24, 20, 0, 0, 1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 18, 0, -1, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 1;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 5;
}

void InitWordSelectRevealFinishAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 0, 10, 30, 20, 0, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 1;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 1;
}

void InitWordSelectHideAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 0, 10, 2, 20, 1, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 28, 10, 30, 20, 0, 0, -1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 28, 0, 1, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 0, 10, 0, 20, 0, 0, 1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 30, 10, 30, 20, -1, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 30, 10, -1, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 4;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 1;
}

void InitKeyboardRestoreAfterWordSelectAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 22, 10, 29, 20, 0, 0, -1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 23, 0, 1, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 29, 10, 29, 20, -1, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 29, 10, -1, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 2;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 5;
}

void InitWordSelectCollapseVerticalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 0, 10, 30, 15, 0, 1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 0, 15, 30, 20, 0, 0, 0, -1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 0, 5, 0, 1, gEasyChatScreen->inputSelectTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 0, 10, 30, 10, 0, 0, 0, 1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 0, 20, 30, 20, 0, -1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 0, 20, 0, -1, gEasyChatScreen->wordGroupTilemapBuffer, 30);

    gEasyChatScreen->lowerWindowAnimRectCount = 4;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 5;
}

void InitLowerWindowAnimRect(u16 *rect, u16 left, u16 top, u16 right, u16 bottom, u16 leftStep, u16 topStep, u16 rightStep, u16 bottomStep)
{
    rect[0] = left;
    rect[1] = right;
    rect[2] = top;
    rect[3] = bottom;
    rect[4] = leftStep;
    rect[5] = rightStep;
    rect[6] = topStep;
    rect[7] = bottomStep;
}

void UpdateLowerWindowAnimRect(u16 *rect)
{
    rect[0] += rect[4];
    rect[1] += rect[5];
    rect[2] += rect[6];
    rect[3] += rect[7];
}

void InitLowerWindowAnimSource(struct EasyChatWindowAnimSource *source, u16 tilemapX, u16 tilemapY, u16 tilemapXStep, u16 tilemapYStep, void *tilemap, u16 tilemapWidth)
{
    source->tilemapX = tilemapX;
    source->tilemapY = tilemapY;
    source->tilemapXStep = tilemapXStep;
    source->tilemapYStep = tilemapYStep;
    source->tilemap = tilemap;
    source->tilemapWidth = tilemapWidth;
}

void UpdateLowerWindowAnimSource(struct EasyChatWindowAnimSource *source)
{
    source->tilemapX += source->tilemapXStep;
    source->tilemapY += source->tilemapYStep;
}

void CopyLowerWindowAnimToVram(void)
{
    u16 i;

    if (gEasyChatScreen->lowerWindowAnimDirty != 0)
    {
        for (i = 0; i < gEasyChatScreen->lowerWindowAnimRectCount; i++)
            CopyLowerWindowAnimRectToVram(BG_SCREEN_ADDR(26), gEasyChatScreen->lowerWindowAnimRects[i], &gEasyChatScreen->lowerWindowAnimSources[i]);
        gEasyChatScreen->lowerWindowAnimDirty = 0;
    }
}

void CopyLowerWindowAnimRectToVram(void *destTilemap, u16 *rect, struct EasyChatWindowAnimSource *source)
{
    s16 width = rect[1] - rect[0];
    s16 height = rect[3] - rect[2];

    if (width > 0 && height > 0)
        WriteRectCpu(destTilemap, rect[0], rect[2], source->tilemap, source->tilemapX, source->tilemapY, width, height, source->tilemapWidth);
}

void ClearLowerWindowAnimRect(void *tilemap, u16 *bounds)
{
    s16 width = bounds[1] - bounds[0];
    s16 height = bounds[3] - bounds[2];

    if (width > 0 && height > 0)
        ClearTilemapRectDma(tilemap, bounds[0], bounds[2], width, height);
}

#include "data/easy_chat/easy_chat_groups.h"

static const u8 *const sEasyChatGroupNamePointers[EC_NUM_GROUPS] __attribute__((section(".rodata.sEasyChatGroupNamePointers"))) = {
    [EC_GROUP_POKEMON]          = gEasyChatGroupName_Pokemon,
    [EC_GROUP_TRAINER]          = gEasyChatGroupName_Trainer,
    [EC_GROUP_STATUS]           = gEasyChatGroupName_Status,
    [EC_GROUP_BATTLE]           = gEasyChatGroupName_Battle,
    [EC_GROUP_GREETINGS]        = gEasyChatGroupName_Greetings,
    [EC_GROUP_PEOPLE]           = gEasyChatGroupName_People,
    [EC_GROUP_VOICES]           = gEasyChatGroupName_Voices,
    [EC_GROUP_SPEECH]           = gEasyChatGroupName_Speech,
    [EC_GROUP_ENDINGS]          = gEasyChatGroupName_Endings,
    [EC_GROUP_FEELINGS]         = gEasyChatGroupName_Feelings,
    [EC_GROUP_CONDITIONS]       = gEasyChatGroupName_Conditions,
    [EC_GROUP_ACTIONS]          = gEasyChatGroupName_Actions,
    [EC_GROUP_LIFESTYLE]        = gEasyChatGroupName_Lifestyle,
    [EC_GROUP_HOBBIES]          = gEasyChatGroupName_Hobbies,
    [EC_GROUP_TIME]             = gEasyChatGroupName_Time,
    [EC_GROUP_MISC]             = gEasyChatGroupName_Misc,
    [EC_GROUP_ADJECTIVES]       = gEasyChatGroupName_Adjectives,
    [EC_GROUP_EVENTS]           = gEasyChatGroupName_Events,
    [EC_GROUP_MOVE_1]           = gEasyChatGroupName_Move1,
    [EC_GROUP_MOVE_2]           = gEasyChatGroupName_Move2,
    [EC_GROUP_TRENDY_SAYING]    = gEasyChatGroupName_TrendySaying,
    [EC_GROUP_POKEMON_NATIONAL] = gEasyChatGroupName_Pokemon2,
};

u8 *CopyEasyChatGroupName(u8 *dest, u8 groupId, int minWidth)
{
    u16 width = (u16)minWidth;
    u8 *end = StringCopy(dest, sEasyChatGroupNamePointers[groupId]);
    u16 nameLength = (u16)(end - dest);

    while (nameLength < width)
    {
        *end++ = CHAR_SPACE;
        nameLength++;
    }
    *end = EOS;
    return end;
}

bool8 IsEasyChatGroupUnlocked(u8 groupId)
{
    switch (groupId)
    {
    case EC_GROUP_TRENDY_SAYING:
        return FlagGet(FLAG_UNLOCKED_TRENDY_SAYINGS);
    case EC_GROUP_EVENTS:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        return FlagGet(FLAG_SYS_GAME_CLEAR);
    case EC_GROUP_POKEMON_NATIONAL:
        return EasyChatIsNationalPokedexEnabled();
    default:
        return TRUE;
    }
}

static UNUSED bool8 IsEasyChatIndexAndGroupUnlocked(u8 groupId, u16 wordIndex)
{
    switch (groupId)
    {
    case EC_GROUP_TRENDY_SAYING:
        if (gEasyChatScreen->optionalGroupUnlocked[groupId - EC_GROUP_EVENTS] == 0)
            return FALSE;
        return IsTrendySayingUnlocked(wordIndex);
    case EC_GROUP_POKEMON:
        return GetSetPokedexFlag(SpeciesToNationalPokedexNum(wordIndex), FLAG_GET_SEEN);
    case EC_GROUP_EVENTS:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        if (gEasyChatScreen->optionalGroupUnlocked[groupId - EC_GROUP_EVENTS] == 0)
            return FALSE;
        return TRUE;
    case EC_GROUP_POKEMON_NATIONAL:
        return EasyChatIsNationalPokedexEnabled();
    default:
        return TRUE;
    }
}

u16 EasyChat_GetNumWordsInGroup(u8 groupId)
{
    switch (groupId)
    {
    case EC_GROUP_POKEMON:
        return GetHoennPokedexCount(FLAG_GET_SEEN);
    case EC_GROUP_TRENDY_SAYING:
        return GetNumTrendySayingsUnlocked();
    default:
        if (IsEasyChatGroupUnlocked(groupId))
            return gEasyChatGroupSizes[groupId];
        return FALSE;
    }
}

#ifdef NONMATCHING
void SetUnlockedWordsByAlphabet(void)
{
    u16 i;

    for (i = 0; i < EC_NUM_GROUPS; i++)
        gEasyChatScreen->wordSortCounts[i] = 0;

    for (i = 0; i < EC_NUM_ALPHABET_GROUPS; i++)
    {
        u16 wordListIndex = gEasyChatWordsByLetter[i];
        u16 nextLetterWordIndex = gEasyChatWordsByLetter[i + 1];
        u16 index = 0;

        while (wordListIndex < nextLetterWordIndex)
        {
            u8 group = gEasyChatWordsAlphabetized[wordListIndex++];
            bool8 isDuplicate = (group == 0xFF);
            bool8 hasUnlockedWord = FALSE;
            u16 wordsRemaining;

            if (wordListIndex == nextLetterWordIndex)
                break;

            // A run lists consecutive words in one group. A duplicate set
            // lists one group per word and displays only the first unlocked one.
            wordsRemaining = gEasyChatWordsAlphabetized[wordListIndex++];
            while (wordsRemaining-- != 0)
            {
                u16 word;

                if (isDuplicate)
                    group = gEasyChatWordsAlphabetized[wordListIndex++];

                word = gEasyChatScreen->wordSortCounts[group]++;
                if (isDuplicate && hasUnlockedWord)
                    continue;

                if (group == EC_GROUP_POKEMON
                 || group == EC_GROUP_POKEMON_NATIONAL
                 || group == EC_GROUP_MOVE_1
                 || group == EC_GROUP_MOVE_2)
                    word = ((const u16 *)gEasyChatGroupWords[group])[word];

                if (IsEasyChatIndexAndGroupUnlocked(group, word))
                {
                    gEasyChatScreen->unlockedAlphabetWords[i][index++] = EC_WORD(group, word);
                    hasUnlockedWord = TRUE;
                }
            }
        }
        gEasyChatScreen->numUnlockedAlphabetWords[i] = index;
    }
}
#else
NAKED
void SetUnlockedWordsByAlphabet(void)
{
    asm_unified(
        ".L_easy_chat_asm_010:\n"
        "	push	{r4, r5, r6, r7, lr}\n"
        ".L_easy_chat_asm_011:\n"
        "	mov	r7, sl\n"
        ".L_easy_chat_asm_012:\n"
        "	mov	r6, r9\n"
        ".L_easy_chat_asm_013:\n"
        "	mov	r5, r8\n"
        ".L_easy_chat_asm_014:\n"
        "	push	{r5, r6, r7}\n"
        ".L_easy_chat_asm_015:\n"
        "	sub	sp, #36\n"
        ".L_easy_chat_asm_016:\n"
        "	movs	r5, #0\n"
        ".L_easy_chat_asm_017:\n"
        "	ldr	r0, [pc, #200]\n"
        ".L_easy_chat_asm_018:\n"
        "	ldr	r0, [r0, #0]\n"
        ".L_easy_chat_asm_019:\n"
        "	ldr	r2, [pc, #200]\n"
        ".L_easy_chat_asm_020:\n"
        "	adds	r1, r0, r2\n"
        ".L_easy_chat_asm_021:\n"
        "	movs	r2, #0\n"
        ".L_easy_chat_asm_022:\n"
        "	lsls	r0, r5, #1\n"
        ".L_easy_chat_asm_023:\n"
        "	adds	r0, r1, r0\n"
        ".L_easy_chat_asm_024:\n"
        "	strh	r2, [r0, #0]\n"
        ".L_easy_chat_asm_025:\n"
        "	adds	r0, r5, #1\n"
        ".L_easy_chat_asm_026:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_027:\n"
        "	lsrs	r5, r0, #16\n"
        ".L_easy_chat_asm_028:\n"
        "	cmp	r5, #21\n"
        ".L_easy_chat_asm_029:\n"
        "	bls.n	.L_easy_chat_asm_022\n"
        ".L_easy_chat_asm_030:\n"
        "	movs	r5, #0\n"
        ".L_easy_chat_asm_031:\n"
        "	ldr	r3, [pc, #172]\n"
        ".L_easy_chat_asm_032:\n"
        "	ldr	r0, [r3, #0]\n"
        ".L_easy_chat_asm_033:\n"
        "	ldr	r4, [pc, #176]\n"
        ".L_easy_chat_asm_034:\n"
        "	adds	r4, r0, r4\n"
        ".L_easy_chat_asm_035:\n"
        "	str	r4, [sp, #8]\n"
        ".L_easy_chat_asm_036:\n"
        "	ldr	r1, [pc, #172]\n"
        ".L_easy_chat_asm_037:\n"
        "	lsls	r2, r5, #1\n"
        ".L_easy_chat_asm_038:\n"
        "	adds	r3, r2, r1\n"
        ".L_easy_chat_asm_039:\n"
        "	adds	r4, r5, #1\n"
        ".L_easy_chat_asm_040:\n"
        "	lsls	r0, r4, #1\n"
        ".L_easy_chat_asm_041:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_042:\n"
        "	ldrh	r0, [r0, #0]\n"
        ".L_easy_chat_asm_043:\n"
        "	str	r0, [sp, #4]\n"
        ".L_easy_chat_asm_044:\n"
        "	ldrh	r3, [r3, #0]\n"
        ".L_easy_chat_asm_045:\n"
        "	mov	r8, r3\n"
        ".L_easy_chat_asm_046:\n"
        "	movs	r7, #0\n"
        ".L_easy_chat_asm_047:\n"
        "	str	r7, [sp, #0]\n"
        ".L_easy_chat_asm_048:\n"
        "	ldr	r1, [sp, #8]\n"
        ".L_easy_chat_asm_049:\n"
        "	adds	r0, r1, r2\n"
        ".L_easy_chat_asm_050:\n"
        "	strh	r7, [r0, #0]\n"
        ".L_easy_chat_asm_051:\n"
        "	str	r2, [sp, #20]\n"
        ".L_easy_chat_asm_052:\n"
        "	str	r4, [sp, #16]\n"
        ".L_easy_chat_asm_053:\n"
        "	ldr	r4, [sp, #4]\n"
        ".L_easy_chat_asm_054:\n"
        "	cmp	r8, r4\n"
        ".L_easy_chat_asm_055:\n"
        "	bcc.n	.L_easy_chat_asm_057\n"
        ".L_easy_chat_asm_056:\n"
        "	b.n	.L_easy_chat_asm_353\n"
        ".L_easy_chat_asm_057:\n"
        "	lsls	r0, r5, #4\n"
        ".L_easy_chat_asm_058:\n"
        "	subs	r0, r0, r5\n"
        ".L_easy_chat_asm_059:\n"
        "	lsls	r0, r0, #4\n"
        ".L_easy_chat_asm_060:\n"
        "	str	r0, [sp, #12]\n"
        ".L_easy_chat_asm_061:\n"
        "	ldr	r2, [pc, #128]\n"
        ".L_easy_chat_asm_062:\n"
        "	mov	r1, r8\n"
        ".L_easy_chat_asm_063:\n"
        "	adds	r0, r1, #1\n"
        ".L_easy_chat_asm_064:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_065:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_066:\n"
        "	mov	r8, r0\n"
        ".L_easy_chat_asm_067:\n"
        "	adds	r1, r1, r2\n"
        ".L_easy_chat_asm_068:\n"
        "	ldrb	r4, [r1, #0]\n"
        ".L_easy_chat_asm_069:\n"
        "	cmp	r4, #255\n"
        ".L_easy_chat_asm_070:\n"
        "	beq.n	.L_easy_chat_asm_072\n"
        ".L_easy_chat_asm_071:\n"
        "	b.n	.L_easy_chat_asm_190\n"
        ".L_easy_chat_asm_072:\n"
        "	mov	r9, r2\n"
        ".L_easy_chat_asm_073:\n"
        "	movs	r3, #0\n"
        ".L_easy_chat_asm_074:\n"
        "	mov	r0, r8\n"
        ".L_easy_chat_asm_075:\n"
        "	adds	r1, r0, #1\n"
        ".L_easy_chat_asm_076:\n"
        "	lsls	r1, r1, #16\n"
        ".L_easy_chat_asm_077:\n"
        "	lsrs	r1, r1, #16\n"
        ".L_easy_chat_asm_078:\n"
        "	mov	r8, r1\n"
        ".L_easy_chat_asm_079:\n"
        "	adds	r0, r0, r2\n"
        ".L_easy_chat_asm_080:\n"
        "	ldrb	r6, [r0, #0]\n"
        ".L_easy_chat_asm_081:\n"
        "	subs	r0, r6, #1\n"
        ".L_easy_chat_asm_082:\n"
        "	lsls	r0, r0, #24\n"
        ".L_easy_chat_asm_083:\n"
        "	lsrs	r6, r0, #24\n"
        ".L_easy_chat_asm_084:\n"
        "	cmp	r6, #255\n"
        ".L_easy_chat_asm_085:\n"
        "	beq.n	.L_easy_chat_asm_175\n"
        ".L_easy_chat_asm_086:\n"
        "	ldr	r7, [pc, #60]\n"
        ".L_easy_chat_asm_087:\n"
        "	mov	r1, r8\n"
        ".L_easy_chat_asm_088:\n"
        "	adds	r0, r1, #1\n"
        ".L_easy_chat_asm_089:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_090:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_091:\n"
        "	mov	r8, r0\n"
        ".L_easy_chat_asm_092:\n"
        "	add	r1, r9\n"
        ".L_easy_chat_asm_093:\n"
        "	ldrb	r4, [r1, #0]\n"
        ".L_easy_chat_asm_094:\n"
        "	cmp	r3, #0\n"
        ".L_easy_chat_asm_095:\n"
        "	bne.n	.L_easy_chat_asm_162\n"
        ".L_easy_chat_asm_096:\n"
        "	cmp	r4, #0\n"
        ".L_easy_chat_asm_097:\n"
        "	beq.n	.L_easy_chat_asm_104\n"
        ".L_easy_chat_asm_098:\n"
        "	cmp	r4, #21\n"
        ".L_easy_chat_asm_099:\n"
        "	beq.n	.L_easy_chat_asm_104\n"
        ".L_easy_chat_asm_100:\n"
        "	cmp	r4, #18\n"
        ".L_easy_chat_asm_101:\n"
        "	beq.n	.L_easy_chat_asm_104\n"
        ".L_easy_chat_asm_102:\n"
        "	cmp	r4, #19\n"
        ".L_easy_chat_asm_103:\n"
        "	bne.n	.L_easy_chat_asm_118\n"
        ".L_easy_chat_asm_104:\n"
        "	ldr	r1, [pc, #44]\n"
        ".L_easy_chat_asm_105:\n"
        "	lsls	r0, r4, #2\n"
        ".L_easy_chat_asm_106:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_107:\n"
        "	ldr	r2, [r0, #0]\n"
        ".L_easy_chat_asm_108:\n"
        "	ldr	r0, [r7, #0]\n"
        ".L_easy_chat_asm_109:\n"
        "	lsls	r1, r4, #1\n"
        ".L_easy_chat_asm_110:\n"
        "	ldr	r5, [pc, #16]\n"
        ".L_easy_chat_asm_111:\n"
        "	adds	r0, r0, r5\n"
        ".L_easy_chat_asm_112:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_113:\n"
        "	ldrh	r0, [r0, #0]\n"
        ".L_easy_chat_asm_114:\n"
        "	lsls	r0, r0, #1\n"
        ".L_easy_chat_asm_115:\n"
        "	adds	r0, r0, r2\n"
        ".L_easy_chat_asm_116:\n"
        "	b.n	.L_easy_chat_asm_123\n"
        ".L_easy_chat_asm_117:\n"
        "	movs	r0, r0\n"
        "	.word gEasyChatScreen\n"
        "	.word 0x00000E7C\n"
        "	.word 0x000038D8\n"
        "	.word gEasyChatWordsByLetter\n"
        "	.word gEasyChatWordsAlphabetized\n"
        "	.word gEasyChatGroupWords\n"
        ".L_easy_chat_asm_118:\n"
        "	ldr	r0, [r7, #0]\n"
        ".L_easy_chat_asm_119:\n"
        "	lsls	r1, r4, #1\n"
        ".L_easy_chat_asm_120:\n"
        "	ldr	r2, [pc, #332]\n"
        ".L_easy_chat_asm_121:\n"
        "	adds	r0, r0, r2\n"
        ".L_easy_chat_asm_122:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_123:\n"
        "	ldrh	r5, [r0, #0]\n"
        ".L_easy_chat_asm_124:\n"
        "	adds	r0, r4, #0\n"
        ".L_easy_chat_asm_125:\n"
        "	adds	r1, r5, #0\n"
        ".L_easy_chat_asm_126:\n"
        "	str	r3, [sp, #28]\n"
        ".L_easy_chat_asm_127:\n"
        "	bl	IsEasyChatIndexAndGroupUnlocked\n"
        ".L_easy_chat_asm_128:\n"
        "	lsls	r0, r0, #24\n"
        ".L_easy_chat_asm_129:\n"
        "	ldr	r3, [sp, #28]\n"
        ".L_easy_chat_asm_130:\n"
        "	cmp	r0, #0\n"
        ".L_easy_chat_asm_131:\n"
        "	beq.n	.L_easy_chat_asm_162\n"
        ".L_easy_chat_asm_132:\n"
        "	ldr	r2, [r7, #0]\n"
        ".L_easy_chat_asm_133:\n"
        "	ldr	r1, [sp, #0]\n"
        ".L_easy_chat_asm_134:\n"
        "	adds	r0, r1, #1\n"
        ".L_easy_chat_asm_135:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_136:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_137:\n"
        "	str	r0, [sp, #0]\n"
        ".L_easy_chat_asm_138:\n"
        "	lsls	r1, r1, #1\n"
        ".L_easy_chat_asm_139:\n"
        "	ldr	r3, [sp, #12]\n"
        ".L_easy_chat_asm_140:\n"
        "	adds	r1, r1, r3\n"
        ".L_easy_chat_asm_141:\n"
        "	ldr	r0, [pc, #292]\n"
        ".L_easy_chat_asm_142:\n"
        "	adds	r3, r2, r0\n"
        ".L_easy_chat_asm_143:\n"
        "	adds	r3, r3, r1\n"
        ".L_easy_chat_asm_144:\n"
        "	mov	sl, r3\n"
        ".L_easy_chat_asm_145:\n"
        "	movs	r0, #127\n"
        ".L_easy_chat_asm_146:\n"
        "	ands	r0, r4\n"
        ".L_easy_chat_asm_147:\n"
        "	lsls	r0, r0, #9\n"
        ".L_easy_chat_asm_148:\n"
        "	ldr	r3, [pc, #284]\n"
        ".L_easy_chat_asm_149:\n"
        "	adds	r1, r3, #0\n"
        ".L_easy_chat_asm_150:\n"
        "	ands	r5, r1\n"
        ".L_easy_chat_asm_151:\n"
        "	orrs	r0, r5\n"
        ".L_easy_chat_asm_152:\n"
        "	mov	r5, sl\n"
        ".L_easy_chat_asm_153:\n"
        "	strh	r0, [r5, #0]\n"
        ".L_easy_chat_asm_154:\n"
        "	ldr	r0, [pc, #276]\n"
        ".L_easy_chat_asm_155:\n"
        "	adds	r2, r2, r0\n"
        ".L_easy_chat_asm_156:\n"
        "	ldr	r1, [sp, #20]\n"
        ".L_easy_chat_asm_157:\n"
        "	adds	r2, r2, r1\n"
        ".L_easy_chat_asm_158:\n"
        "	ldrh	r0, [r2, #0]\n"
        ".L_easy_chat_asm_159:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_160:\n"
        "	strh	r0, [r2, #0]\n"
        ".L_easy_chat_asm_161:\n"
        "	movs	r3, #1\n"
        ".L_easy_chat_asm_162:\n"
        "	ldr	r1, [r7, #0]\n"
        ".L_easy_chat_asm_163:\n"
        "	lsls	r0, r4, #1\n"
        ".L_easy_chat_asm_164:\n"
        "	ldr	r2, [pc, #244]\n"
        ".L_easy_chat_asm_165:\n"
        "	adds	r1, r1, r2\n"
        ".L_easy_chat_asm_166:\n"
        "	adds	r1, r1, r0\n"
        ".L_easy_chat_asm_167:\n"
        "	ldrh	r0, [r1, #0]\n"
        ".L_easy_chat_asm_168:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_169:\n"
        "	strh	r0, [r1, #0]\n"
        ".L_easy_chat_asm_170:\n"
        "	subs	r0, r6, #1\n"
        ".L_easy_chat_asm_171:\n"
        "	lsls	r0, r0, #24\n"
        ".L_easy_chat_asm_172:\n"
        "	lsrs	r6, r0, #24\n"
        ".L_easy_chat_asm_173:\n"
        "	cmp	r6, #255\n"
        ".L_easy_chat_asm_174:\n"
        "	bne.n	.L_easy_chat_asm_087\n"
        ".L_easy_chat_asm_175:\n"
        "	ldr	r3, [sp, #4]\n"
        ".L_easy_chat_asm_176:\n"
        "	cmp	r8, r3\n"
        ".L_easy_chat_asm_177:\n"
        "	bcc.n	.L_easy_chat_asm_179\n"
        ".L_easy_chat_asm_178:\n"
        "	b.n	.L_easy_chat_asm_353\n"
        ".L_easy_chat_asm_179:\n"
        "	mov	r1, r8\n"
        ".L_easy_chat_asm_180:\n"
        "	adds	r0, r1, #1\n"
        ".L_easy_chat_asm_181:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_182:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_183:\n"
        "	mov	r8, r0\n"
        ".L_easy_chat_asm_184:\n"
        "	add	r1, r9\n"
        ".L_easy_chat_asm_185:\n"
        "	ldrb	r4, [r1, #0]\n"
        ".L_easy_chat_asm_186:\n"
        "	ldr	r2, [pc, #216]\n"
        ".L_easy_chat_asm_187:\n"
        "	cmp	r4, #255\n"
        ".L_easy_chat_asm_188:\n"
        "	bne.n	.L_easy_chat_asm_190\n"
        ".L_easy_chat_asm_189:\n"
        "	b.n	.L_easy_chat_asm_073\n"
        ".L_easy_chat_asm_190:\n"
        "	ldr	r5, [sp, #4]\n"
        ".L_easy_chat_asm_191:\n"
        "	cmp	r8, r5\n"
        ".L_easy_chat_asm_192:\n"
        "	bcc.n	.L_easy_chat_asm_194\n"
        ".L_easy_chat_asm_193:\n"
        "	b.n	.L_easy_chat_asm_353\n"
        ".L_easy_chat_asm_194:\n"
        "	mov	r1, r8\n"
        ".L_easy_chat_asm_195:\n"
        "	adds	r0, r1, #1\n"
        ".L_easy_chat_asm_196:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_197:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_198:\n"
        "	mov	r8, r0\n"
        ".L_easy_chat_asm_199:\n"
        "	adds	r1, r1, r2\n"
        ".L_easy_chat_asm_200:\n"
        "	ldrb	r6, [r1, #0]\n"
        ".L_easy_chat_asm_201:\n"
        "	cmp	r4, #0\n"
        ".L_easy_chat_asm_202:\n"
        "	beq.n	.L_easy_chat_asm_209\n"
        ".L_easy_chat_asm_203:\n"
        "	cmp	r4, #21\n"
        ".L_easy_chat_asm_204:\n"
        "	beq.n	.L_easy_chat_asm_209\n"
        ".L_easy_chat_asm_205:\n"
        "	cmp	r4, #18\n"
        ".L_easy_chat_asm_206:\n"
        "	beq.n	.L_easy_chat_asm_209\n"
        ".L_easy_chat_asm_207:\n"
        "	cmp	r4, #19\n"
        ".L_easy_chat_asm_208:\n"
        "	bne.n	.L_easy_chat_asm_284\n"
        ".L_easy_chat_asm_209:\n"
        "	ldr	r0, [pc, #172]\n"
        ".L_easy_chat_asm_210:\n"
        "	lsls	r1, r4, #2\n"
        ".L_easy_chat_asm_211:\n"
        "	adds	r1, r1, r0\n"
        ".L_easy_chat_asm_212:\n"
        "	ldr	r1, [r1, #0]\n"
        ".L_easy_chat_asm_213:\n"
        "	mov	r9, r1\n"
        ".L_easy_chat_asm_214:\n"
        "	subs	r0, r6, #1\n"
        ".L_easy_chat_asm_215:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_216:\n"
        "	lsrs	r6, r0, #16\n"
        ".L_easy_chat_asm_217:\n"
        "	ldr	r7, [pc, #160]\n"
        ".L_easy_chat_asm_218:\n"
        "	cmp	r6, r7\n"
        ".L_easy_chat_asm_219:\n"
        "	bne.n	.L_easy_chat_asm_221\n"
        ".L_easy_chat_asm_220:\n"
        "	b.n	.L_easy_chat_asm_349\n"
        ".L_easy_chat_asm_221:\n"
        "	ldr	r0, [pc, #156]\n"
        ".L_easy_chat_asm_222:\n"
        "	ldr	r0, [r0, #0]\n"
        ".L_easy_chat_asm_223:\n"
        "	str	r0, [sp, #32]\n"
        ".L_easy_chat_asm_224:\n"
        "	lsls	r0, r4, #1\n"
        ".L_easy_chat_asm_225:\n"
        "	ldr	r2, [sp, #32]\n"
        ".L_easy_chat_asm_226:\n"
        "	ldr	r3, [pc, #120]\n"
        ".L_easy_chat_asm_227:\n"
        "	adds	r1, r2, r3\n"
        ".L_easy_chat_asm_228:\n"
        "	adds	r5, r1, r0\n"
        ".L_easy_chat_asm_229:\n"
        "	ldr	r7, [pc, #124]\n"
        ".L_easy_chat_asm_230:\n"
        "	adds	r0, r2, r7\n"
        ".L_easy_chat_asm_231:\n"
        "	ldr	r1, [sp, #20]\n"
        ".L_easy_chat_asm_232:\n"
        "	adds	r3, r0, r1\n"
        ".L_easy_chat_asm_233:\n"
        "	lsls	r2, r4, #24\n"
        ".L_easy_chat_asm_234:\n"
        "	mov	sl, r2\n"
        ".L_easy_chat_asm_235:\n"
        "	ldrh	r0, [r5, #0]\n"
        ".L_easy_chat_asm_236:\n"
        "	lsls	r0, r0, #1\n"
        ".L_easy_chat_asm_237:\n"
        "	add	r0, r9\n"
        ".L_easy_chat_asm_238:\n"
        "	ldrh	r1, [r0, #0]\n"
        ".L_easy_chat_asm_239:\n"
        "	mov	r7, sl\n"
        ".L_easy_chat_asm_240:\n"
        "	lsrs	r0, r7, #24\n"
        ".L_easy_chat_asm_241:\n"
        "	str	r3, [sp, #28]\n"
        ".L_easy_chat_asm_242:\n"
        "	bl	IsEasyChatIndexAndGroupUnlocked\n"
        ".L_easy_chat_asm_243:\n"
        "	lsls	r0, r0, #24\n"
        ".L_easy_chat_asm_244:\n"
        "	ldr	r3, [sp, #28]\n"
        ".L_easy_chat_asm_245:\n"
        "	cmp	r0, #0\n"
        ".L_easy_chat_asm_246:\n"
        "	beq.n	.L_easy_chat_asm_275\n"
        ".L_easy_chat_asm_247:\n"
        "	movs	r2, #127\n"
        ".L_easy_chat_asm_248:\n"
        "	ands	r2, r4\n"
        ".L_easy_chat_asm_249:\n"
        "	lsls	r2, r2, #9\n"
        ".L_easy_chat_asm_250:\n"
        "	ldrh	r0, [r5, #0]\n"
        ".L_easy_chat_asm_251:\n"
        "	lsls	r0, r0, #1\n"
        ".L_easy_chat_asm_252:\n"
        "	add	r0, r9\n"
        ".L_easy_chat_asm_253:\n"
        "	ldrh	r1, [r0, #0]\n"
        ".L_easy_chat_asm_254:\n"
        "	ldr	r7, [pc, #68]\n"
        ".L_easy_chat_asm_255:\n"
        "	adds	r0, r7, #0\n"
        ".L_easy_chat_asm_256:\n"
        "	ands	r1, r0\n"
        ".L_easy_chat_asm_257:\n"
        "	orrs	r2, r1\n"
        ".L_easy_chat_asm_258:\n"
        "	ldr	r1, [sp, #0]\n"
        ".L_easy_chat_asm_259:\n"
        "	adds	r0, r1, #1\n"
        ".L_easy_chat_asm_260:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_261:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_262:\n"
        "	str	r0, [sp, #0]\n"
        ".L_easy_chat_asm_263:\n"
        "	lsls	r1, r1, #1\n"
        ".L_easy_chat_asm_264:\n"
        "	ldr	r0, [sp, #12]\n"
        ".L_easy_chat_asm_265:\n"
        "	adds	r1, r1, r0\n"
        ".L_easy_chat_asm_266:\n"
        "	mov	ip, r1\n"
        ".L_easy_chat_asm_267:\n"
        "	ldr	r1, [sp, #32]\n"
        ".L_easy_chat_asm_268:\n"
        "	ldr	r7, [pc, #36]\n"
        ".L_easy_chat_asm_269:\n"
        "	adds	r0, r1, r7\n"
        ".L_easy_chat_asm_270:\n"
        "	add	r0, ip\n"
        ".L_easy_chat_asm_271:\n"
        "	strh	r2, [r0, #0]\n"
        ".L_easy_chat_asm_272:\n"
        "	ldrh	r0, [r3, #0]\n"
        ".L_easy_chat_asm_273:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_274:\n"
        "	strh	r0, [r3, #0]\n"
        ".L_easy_chat_asm_275:\n"
        "	ldrh	r0, [r5, #0]\n"
        ".L_easy_chat_asm_276:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_277:\n"
        "	strh	r0, [r5, #0]\n"
        ".L_easy_chat_asm_278:\n"
        "	subs	r0, r6, #1\n"
        ".L_easy_chat_asm_279:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_280:\n"
        "	lsrs	r6, r0, #16\n"
        ".L_easy_chat_asm_281:\n"
        "	ldr	r0, [pc, #32]\n"
        ".L_easy_chat_asm_282:\n"
        "	cmp	r6, r0\n"
        ".L_easy_chat_asm_283:\n"
        "	bne.n	.L_easy_chat_asm_235\n"
        "	.word 0x0000E052\n"
        "	.word 0x00000E7C\n"
        "	.word 0x00000EA8\n"
        "	.word 0x000001FF\n"
        "	.word 0x000038D8\n"
        "	.word gEasyChatWordsAlphabetized\n"
        "	.word gEasyChatGroupWords\n"
        "	.word 0x0000FFFF\n"
        "	.word gEasyChatScreen\n"
        ".L_easy_chat_asm_284:\n"
        "	movs	r0, #127\n"
        ".L_easy_chat_asm_285:\n"
        "	ands	r0, r4\n"
        ".L_easy_chat_asm_286:\n"
        "	lsls	r5, r0, #9\n"
        ".L_easy_chat_asm_287:\n"
        "	ldr	r1, [pc, #160]\n"
        ".L_easy_chat_asm_288:\n"
        "	ldr	r3, [r1, #0]\n"
        ".L_easy_chat_asm_289:\n"
        "	lsls	r1, r4, #1\n"
        ".L_easy_chat_asm_290:\n"
        "	ldr	r2, [pc, #156]\n"
        ".L_easy_chat_asm_291:\n"
        "	adds	r0, r3, r2\n"
        ".L_easy_chat_asm_292:\n"
        "	adds	r2, r0, r1\n"
        ".L_easy_chat_asm_293:\n"
        "	ldrh	r0, [r2, #0]\n"
        ".L_easy_chat_asm_294:\n"
        "	ldr	r7, [pc, #152]\n"
        ".L_easy_chat_asm_295:\n"
        "	adds	r1, r7, #0\n"
        ".L_easy_chat_asm_296:\n"
        "	ands	r0, r1\n"
        ".L_easy_chat_asm_297:\n"
        "	orrs	r5, r0\n"
        ".L_easy_chat_asm_298:\n"
        "	subs	r0, r6, #1\n"
        ".L_easy_chat_asm_299:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_300:\n"
        "	lsrs	r6, r0, #16\n"
        ".L_easy_chat_asm_301:\n"
        "	ldr	r0, [pc, #144]\n"
        ".L_easy_chat_asm_302:\n"
        "	cmp	r6, r0\n"
        ".L_easy_chat_asm_303:\n"
        "	beq.n	.L_easy_chat_asm_349\n"
        ".L_easy_chat_asm_304:\n"
        "	adds	r7, r2, #0\n"
        ".L_easy_chat_asm_305:\n"
        "	ldr	r1, [pc, #140]\n"
        ".L_easy_chat_asm_306:\n"
        "	adds	r0, r3, r1\n"
        ".L_easy_chat_asm_307:\n"
        "	ldr	r1, [sp, #20]\n"
        ".L_easy_chat_asm_308:\n"
        "	adds	r2, r0, r1\n"
        ".L_easy_chat_asm_309:\n"
        "	lsls	r4, r4, #24\n"
        ".L_easy_chat_asm_310:\n"
        "	mov	r9, r4\n"
        ".L_easy_chat_asm_311:\n"
        "	ldrh	r1, [r7, #0]\n"
        ".L_easy_chat_asm_312:\n"
        "	mov	r4, r9\n"
        ".L_easy_chat_asm_313:\n"
        "	lsrs	r0, r4, #24\n"
        ".L_easy_chat_asm_314:\n"
        "	str	r2, [sp, #24]\n"
        ".L_easy_chat_asm_315:\n"
        "	str	r3, [sp, #28]\n"
        ".L_easy_chat_asm_316:\n"
        "	bl	IsEasyChatIndexAndGroupUnlocked\n"
        ".L_easy_chat_asm_317:\n"
        "	lsls	r0, r0, #24\n"
        ".L_easy_chat_asm_318:\n"
        "	ldr	r2, [sp, #24]\n"
        ".L_easy_chat_asm_319:\n"
        "	ldr	r3, [sp, #28]\n"
        ".L_easy_chat_asm_320:\n"
        "	cmp	r0, #0\n"
        ".L_easy_chat_asm_321:\n"
        "	beq.n	.L_easy_chat_asm_337\n"
        ".L_easy_chat_asm_322:\n"
        "	ldr	r1, [sp, #0]\n"
        ".L_easy_chat_asm_323:\n"
        "	adds	r0, r1, #1\n"
        ".L_easy_chat_asm_324:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_325:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_326:\n"
        "	str	r0, [sp, #0]\n"
        ".L_easy_chat_asm_327:\n"
        "	lsls	r1, r1, #1\n"
        ".L_easy_chat_asm_328:\n"
        "	ldr	r0, [sp, #12]\n"
        ".L_easy_chat_asm_329:\n"
        "	adds	r1, r1, r0\n"
        ".L_easy_chat_asm_330:\n"
        "	ldr	r4, [pc, #92]\n"
        ".L_easy_chat_asm_331:\n"
        "	adds	r0, r3, r4\n"
        ".L_easy_chat_asm_332:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_333:\n"
        "	strh	r5, [r0, #0]\n"
        ".L_easy_chat_asm_334:\n"
        "	ldrh	r0, [r2, #0]\n"
        ".L_easy_chat_asm_335:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_336:\n"
        "	strh	r0, [r2, #0]\n"
        ".L_easy_chat_asm_337:\n"
        "	ldrh	r0, [r7, #0]\n"
        ".L_easy_chat_asm_338:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_339:\n"
        "	strh	r0, [r7, #0]\n"
        ".L_easy_chat_asm_340:\n"
        "	adds	r0, r5, #1\n"
        ".L_easy_chat_asm_341:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_342:\n"
        "	lsrs	r5, r0, #16\n"
        ".L_easy_chat_asm_343:\n"
        "	subs	r0, r6, #1\n"
        ".L_easy_chat_asm_344:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_345:\n"
        "	lsrs	r6, r0, #16\n"
        ".L_easy_chat_asm_346:\n"
        "	ldr	r0, [pc, #52]\n"
        ".L_easy_chat_asm_347:\n"
        "	cmp	r6, r0\n"
        ".L_easy_chat_asm_348:\n"
        "	bne.n	.L_easy_chat_asm_311\n"
        ".L_easy_chat_asm_349:\n"
        "	ldr	r1, [sp, #4]\n"
        ".L_easy_chat_asm_350:\n"
        "	cmp	r8, r1\n"
        ".L_easy_chat_asm_351:\n"
        "	bcs.n	.L_easy_chat_asm_353\n"
        ".L_easy_chat_asm_352:\n"
        "	b.n	.L_easy_chat_asm_061\n"
        ".L_easy_chat_asm_353:\n"
        "	ldr	r2, [sp, #16]\n"
        ".L_easy_chat_asm_354:\n"
        "	lsls	r0, r2, #16\n"
        ".L_easy_chat_asm_355:\n"
        "	lsrs	r5, r0, #16\n"
        ".L_easy_chat_asm_356:\n"
        "	cmp	r5, #44\n"
        ".L_easy_chat_asm_357:\n"
        "	bhi.n	.L_easy_chat_asm_359\n"
        ".L_easy_chat_asm_358:\n"
        "	b.n	.L_easy_chat_asm_036\n"
        ".L_easy_chat_asm_359:\n"
        "	add	sp, #36\n"
        ".L_easy_chat_asm_360:\n"
        "	pop	{r3, r4, r5}\n"
        ".L_easy_chat_asm_361:\n"
        "	mov	r8, r3\n"
        ".L_easy_chat_asm_362:\n"
        "	mov	r9, r4\n"
        ".L_easy_chat_asm_363:\n"
        "	mov	sl, r5\n"
        ".L_easy_chat_asm_364:\n"
        "	pop	{r4, r5, r6, r7}\n"
        ".L_easy_chat_asm_365:\n"
        "	pop	{r0}\n"
        ".L_easy_chat_asm_366:\n"
        "	bx	r0\n"
        "	.word gEasyChatScreen\n"
        "	.word 0x00000E7C\n"
        "	.word 0x000001FF\n"
        "	.word 0x0000FFFF\n"
        "	.word 0x000038D8\n"
        "	.word 0x00000EA8\n"
        ".L_easy_chat_asm_367:\n"
    );
}
#endif

// Index the packed strings. Species and moves use their own name tables.
void LoadEasyChatStrings(void)
{
    u16 group;
    u16 index;

    for (group = 0; group < EC_NUM_GROUPS; group++)
    {
        if (group != EC_GROUP_POKEMON
         && group != EC_GROUP_POKEMON_NATIONAL
         && group != EC_GROUP_MOVE_1
         && group != EC_GROUP_MOVE_2)
        {
            const u8 *wordText = gEasyChatGroupWords[group];

            index = 0;
            while (*wordText != EOS)
            {
                gEasyChatScreen->ecWordStrings[group][index] = wordText;

                // Find the end of the current word
                while (*wordText != EOS)
                    wordText++;
                // Skip over the EOS
                wordText++;

                index++;
            }
        }
    }
}

#ifdef NONMATCHING
void SetSelectedWordGroup(void)
{
    u16 row;
    u16 column;
    u16 wordIndex;

    if (gEasyChatScreen->inAlphabetMode == 0)
    {
        u16 groupId = gEasyChatScreen->selectedGroupId;

        gEasyChatScreen->numUnlockedWordsByGroup[groupId] = 0;
        row = 0;
        column = 0;

        if (groupId == EC_GROUP_POKEMON
         || groupId == EC_GROUP_POKEMON_NATIONAL
         || groupId == EC_GROUP_MOVE_1
         || groupId == EC_GROUP_MOVE_2)
        {
            const u16 *words = (const u16 *)gEasyChatGroupWords[groupId];

            for (wordIndex = 0; wordIndex < gEasyChatGroupSizes[groupId]; wordIndex++)
            {
                if (IsEasyChatIndexAndGroupUnlocked(groupId, words[wordIndex]))
                {
                    gEasyChatScreen->selectedGroupWords[row][column] = EC_WORD(groupId, words[wordIndex]);
                    gEasyChatScreen->numUnlockedWordsByGroup[groupId]++;
                    if (++column >= NUM_WORD_SELECT_COLUMNS)
                    {
                        column = 0;
                        row++;
                    }
                }
            }
        }
        else
        {
            for (wordIndex = 0; wordIndex < gEasyChatGroupSizes[groupId]; wordIndex++)
            {
                if (IsEasyChatIndexAndGroupUnlocked(groupId, wordIndex))
                {
                    gEasyChatScreen->selectedGroupWords[row][column] = EC_WORD(groupId, wordIndex);
                    gEasyChatScreen->numUnlockedWordsByGroup[groupId]++;
                    if (++column >= NUM_WORD_SELECT_COLUMNS)
                    {
                        column = 0;
                        row++;
                    }
                }
            }
        }
    }
    else
    {
        u8 groupId = gEasyChatScreen->selectedGroupId;
        u16 alphabetRow = 0;
        u16 alphabetColumn = 0;
        u16 wordIndex;

        for (wordIndex = 0; wordIndex < gEasyChatScreen->numUnlockedAlphabetWords[groupId]; wordIndex++)
        {
            gEasyChatScreen->selectedGroupWords[alphabetRow][alphabetColumn] = gEasyChatScreen->unlockedAlphabetWords[groupId][wordIndex];
            if (++alphabetColumn >= NUM_WORD_SELECT_COLUMNS)
            {
                alphabetColumn = 0;
                alphabetRow++;
            }
        }
    }
}
#else
NAKED
void SetSelectedWordGroup(void)
{
    asm_unified(
        ".L_easy_chat_asm_368:\n"
        "	push	{r4, r5, r6, r7, lr}\n"
        ".L_easy_chat_asm_369:\n"
        "	mov	r7, sl\n"
        ".L_easy_chat_asm_370:\n"
        "	mov	r6, r9\n"
        ".L_easy_chat_asm_371:\n"
        "	mov	r5, r8\n"
        ".L_easy_chat_asm_372:\n"
        "	push	{r5, r6, r7}\n"
        ".L_easy_chat_asm_373:\n"
        "	sub	sp, #8\n"
        ".L_easy_chat_asm_374:\n"
        "	ldr	r3, [pc, #220]\n"
        ".L_easy_chat_asm_375:\n"
        "	ldr	r4, [r3, #0]\n"
        ".L_easy_chat_asm_376:\n"
        "	adds	r0, r4, #0\n"
        ".L_easy_chat_asm_377:\n"
        "	adds	r0, #38\n"
        ".L_easy_chat_asm_378:\n"
        "	ldrb	r2, [r0, #0]\n"
        ".L_easy_chat_asm_379:\n"
        "	mov	sl, r3\n"
        ".L_easy_chat_asm_380:\n"
        "	cmp	r2, #0\n"
        ".L_easy_chat_asm_381:\n"
        "	beq.n	.L_easy_chat_asm_383\n"
        ".L_easy_chat_asm_382:\n"
        "	b.n	.L_easy_chat_asm_552\n"
        ".L_easy_chat_asm_383:\n"
        "	ldr	r0, [pc, #208]\n"
        ".L_easy_chat_asm_384:\n"
        "	adds	r5, r4, r0\n"
        ".L_easy_chat_asm_385:\n"
        "	ldrb	r6, [r5, #0]\n"
        ".L_easy_chat_asm_386:\n"
        "	lsls	r1, r6, #1\n"
        ".L_easy_chat_asm_387:\n"
        "	ldr	r7, [pc, #204]\n"
        ".L_easy_chat_asm_388:\n"
        "	adds	r0, r4, r7\n"
        ".L_easy_chat_asm_389:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_390:\n"
        "	strh	r2, [r0, #0]\n"
        ".L_easy_chat_asm_391:\n"
        "	movs	r0, #0\n"
        ".L_easy_chat_asm_392:\n"
        "	mov	r8, r0\n"
        ".L_easy_chat_asm_393:\n"
        "	mov	r9, r0\n"
        ".L_easy_chat_asm_394:\n"
        "	cmp	r6, #0\n"
        ".L_easy_chat_asm_395:\n"
        "	beq.n	.L_easy_chat_asm_402\n"
        ".L_easy_chat_asm_396:\n"
        "	cmp	r6, #21\n"
        ".L_easy_chat_asm_397:\n"
        "	beq.n	.L_easy_chat_asm_402\n"
        ".L_easy_chat_asm_398:\n"
        "	cmp	r6, #18\n"
        ".L_easy_chat_asm_399:\n"
        "	beq.n	.L_easy_chat_asm_402\n"
        ".L_easy_chat_asm_400:\n"
        "	cmp	r6, #19\n"
        ".L_easy_chat_asm_401:\n"
        "	bne.n	.L_easy_chat_asm_485\n"
        ".L_easy_chat_asm_402:\n"
        "	ldr	r1, [pc, #176]\n"
        ".L_easy_chat_asm_403:\n"
        "	lsls	r0, r6, #2\n"
        ".L_easy_chat_asm_404:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_405:\n"
        "	ldr	r0, [r0, #0]\n"
        ".L_easy_chat_asm_406:\n"
        "	str	r0, [sp, #0]\n"
        ".L_easy_chat_asm_407:\n"
        "	movs	r7, #0\n"
        ".L_easy_chat_asm_408:\n"
        "	ldr	r1, [pc, #168]\n"
        ".L_easy_chat_asm_409:\n"
        "	mov	r3, sl\n"
        ".L_easy_chat_asm_410:\n"
        "	ldr	r2, [r3, #0]\n"
        ".L_easy_chat_asm_411:\n"
        "	ldr	r5, [pc, #152]\n"
        ".L_easy_chat_asm_412:\n"
        "	adds	r0, r2, r5\n"
        ".L_easy_chat_asm_413:\n"
        "	ldrb	r0, [r0, #0]\n"
        ".L_easy_chat_asm_414:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_415:\n"
        "	ldrb	r0, [r0, #0]\n"
        ".L_easy_chat_asm_416:\n"
        "	cmp	r7, r0\n"
        ".L_easy_chat_asm_417:\n"
        "	bcc.n	.L_easy_chat_asm_419\n"
        ".L_easy_chat_asm_418:\n"
        "	b.n	.L_easy_chat_asm_599\n"
        ".L_easy_chat_asm_419:\n"
        "	adds	r0, r5, #0\n"
        ".L_easy_chat_asm_420:\n"
        "	adds	r0, r2, r0\n"
        ".L_easy_chat_asm_421:\n"
        "	str	r0, [sp, #4]\n"
        ".L_easy_chat_asm_422:\n"
        "	lsls	r1, r6, #24\n"
        ".L_easy_chat_asm_423:\n"
        "	mov	sl, r1\n"
        ".L_easy_chat_asm_424:\n"
        "	lsls	r0, r7, #1\n"
        ".L_easy_chat_asm_425:\n"
        "	ldr	r2, [sp, #0]\n"
        ".L_easy_chat_asm_426:\n"
        "	adds	r5, r0, r2\n"
        ".L_easy_chat_asm_427:\n"
        "	ldrh	r1, [r5, #0]\n"
        ".L_easy_chat_asm_428:\n"
        "	mov	r3, sl\n"
        ".L_easy_chat_asm_429:\n"
        "	lsrs	r0, r3, #24\n"
        ".L_easy_chat_asm_430:\n"
        "	bl	IsEasyChatIndexAndGroupUnlocked\n"
        ".L_easy_chat_asm_431:\n"
        "	lsls	r0, r0, #24\n"
        ".L_easy_chat_asm_432:\n"
        "	cmp	r0, #0\n"
        ".L_easy_chat_asm_433:\n"
        "	beq.n	.L_easy_chat_asm_474\n"
        ".L_easy_chat_asm_434:\n"
        "	ldr	r0, [pc, #100]\n"
        ".L_easy_chat_asm_435:\n"
        "	ldr	r3, [r0, #0]\n"
        ".L_easy_chat_asm_436:\n"
        "	mov	r1, r9\n"
        ".L_easy_chat_asm_437:\n"
        "	lsls	r0, r1, #1\n"
        ".L_easy_chat_asm_438:\n"
        "	add	r0, r9\n"
        ".L_easy_chat_asm_439:\n"
        "	add	r0, r8\n"
        ".L_easy_chat_asm_440:\n"
        "	lsls	r0, r0, #1\n"
        ".L_easy_chat_asm_441:\n"
        "	ldr	r2, [pc, #104]\n"
        ".L_easy_chat_asm_442:\n"
        "	adds	r4, r3, r2\n"
        ".L_easy_chat_asm_443:\n"
        "	adds	r4, r4, r0\n"
        ".L_easy_chat_asm_444:\n"
        "	movs	r0, #127\n"
        ".L_easy_chat_asm_445:\n"
        "	ands	r0, r6\n"
        ".L_easy_chat_asm_446:\n"
        "	lsls	r0, r0, #9\n"
        ".L_easy_chat_asm_447:\n"
        "	ldrh	r1, [r5, #0]\n"
        ".L_easy_chat_asm_448:\n"
        "	ldr	r5, [pc, #96]\n"
        ".L_easy_chat_asm_449:\n"
        "	adds	r2, r5, #0\n"
        ".L_easy_chat_asm_450:\n"
        "	ands	r1, r2\n"
        ".L_easy_chat_asm_451:\n"
        "	orrs	r0, r1\n"
        ".L_easy_chat_asm_452:\n"
        "	strh	r0, [r4, #0]\n"
        ".L_easy_chat_asm_453:\n"
        "	lsls	r0, r6, #1\n"
        ".L_easy_chat_asm_454:\n"
        "	ldr	r1, [pc, #68]\n"
        ".L_easy_chat_asm_455:\n"
        "	adds	r3, r3, r1\n"
        ".L_easy_chat_asm_456:\n"
        "	adds	r3, r3, r0\n"
        ".L_easy_chat_asm_457:\n"
        "	ldrh	r0, [r3, #0]\n"
        ".L_easy_chat_asm_458:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_459:\n"
        "	strh	r0, [r3, #0]\n"
        ".L_easy_chat_asm_460:\n"
        "	mov	r0, r8\n"
        ".L_easy_chat_asm_461:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_462:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_463:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_464:\n"
        "	mov	r8, r0\n"
        ".L_easy_chat_asm_465:\n"
        "	cmp	r0, #2\n"
        ".L_easy_chat_asm_466:\n"
        "	bls.n	.L_easy_chat_asm_474\n"
        ".L_easy_chat_asm_467:\n"
        "	movs	r2, #0\n"
        ".L_easy_chat_asm_468:\n"
        "	mov	r8, r2\n"
        ".L_easy_chat_asm_469:\n"
        "	mov	r0, r9\n"
        ".L_easy_chat_asm_470:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_471:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_472:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_473:\n"
        "	mov	r9, r0\n"
        ".L_easy_chat_asm_474:\n"
        "	adds	r0, r7, #1\n"
        ".L_easy_chat_asm_475:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_476:\n"
        "	lsrs	r7, r0, #16\n"
        ".L_easy_chat_asm_477:\n"
        "	ldr	r1, [pc, #28]\n"
        ".L_easy_chat_asm_478:\n"
        "	ldr	r3, [sp, #4]\n"
        ".L_easy_chat_asm_479:\n"
        "	ldrb	r0, [r3, #0]\n"
        ".L_easy_chat_asm_480:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_481:\n"
        "	ldrb	r0, [r0, #0]\n"
        ".L_easy_chat_asm_482:\n"
        "	cmp	r7, r0\n"
        ".L_easy_chat_asm_483:\n"
        "	bcc.n	.L_easy_chat_asm_424\n"
        ".L_easy_chat_asm_484:\n"
        "	b.n	.L_easy_chat_asm_599\n"
        "	.word gEasyChatScreen\n"
        "	.word 0x000001D1\n"
        "	.word 0x00003932\n"
        "	.word gEasyChatGroupWords\n"
        "	.word gEasyChatGroupSizes\n"
        "	.word 0x000091BA\n"
        "	.word 0x000001FF\n"
        ".L_easy_chat_asm_485:\n"
        "	movs	r7, #0\n"
        ".L_easy_chat_asm_486:\n"
        "	ldr	r1, [pc, #132]\n"
        ".L_easy_chat_asm_487:\n"
        "	ldrb	r0, [r5, #0]\n"
        ".L_easy_chat_asm_488:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_489:\n"
        "	ldrb	r0, [r0, #0]\n"
        ".L_easy_chat_asm_490:\n"
        "	cmp	r7, r0\n"
        ".L_easy_chat_asm_491:\n"
        "	bcs.n	.L_easy_chat_asm_599\n"
        ".L_easy_chat_asm_492:\n"
        "	mov	sl, r3\n"
        ".L_easy_chat_asm_493:\n"
        "	ldr	r0, [pc, #120]\n"
        ".L_easy_chat_asm_494:\n"
        "	adds	r5, r4, r0\n"
        ".L_easy_chat_asm_495:\n"
        "	movs	r0, #127\n"
        ".L_easy_chat_asm_496:\n"
        "	ands	r0, r6\n"
        ".L_easy_chat_asm_497:\n"
        "	lsls	r4, r0, #9\n"
        ".L_easy_chat_asm_498:\n"
        "	lsls	r0, r6, #24\n"
        ".L_easy_chat_asm_499:\n"
        "	lsrs	r0, r0, #24\n"
        ".L_easy_chat_asm_500:\n"
        "	adds	r1, r7, #0\n"
        ".L_easy_chat_asm_501:\n"
        "	bl	IsEasyChatIndexAndGroupUnlocked\n"
        ".L_easy_chat_asm_502:\n"
        "	lsls	r0, r0, #24\n"
        ".L_easy_chat_asm_503:\n"
        "	cmp	r0, #0\n"
        ".L_easy_chat_asm_504:\n"
        "	beq.n	.L_easy_chat_asm_542\n"
        ".L_easy_chat_asm_505:\n"
        "	mov	r1, sl\n"
        ".L_easy_chat_asm_506:\n"
        "	ldr	r3, [r1, #0]\n"
        ".L_easy_chat_asm_507:\n"
        "	mov	r2, r9\n"
        ".L_easy_chat_asm_508:\n"
        "	lsls	r0, r2, #1\n"
        ".L_easy_chat_asm_509:\n"
        "	add	r0, r9\n"
        ".L_easy_chat_asm_510:\n"
        "	add	r0, r8\n"
        ".L_easy_chat_asm_511:\n"
        "	lsls	r0, r0, #1\n"
        ".L_easy_chat_asm_512:\n"
        "	ldr	r2, [pc, #84]\n"
        ".L_easy_chat_asm_513:\n"
        "	adds	r1, r3, r2\n"
        ".L_easy_chat_asm_514:\n"
        "	adds	r1, r1, r0\n"
        ".L_easy_chat_asm_515:\n"
        "	ldr	r0, [pc, #84]\n"
        ".L_easy_chat_asm_516:\n"
        "	adds	r2, r0, #0\n"
        ".L_easy_chat_asm_517:\n"
        "	adds	r0, r7, #0\n"
        ".L_easy_chat_asm_518:\n"
        "	ands	r0, r2\n"
        ".L_easy_chat_asm_519:\n"
        "	orrs	r0, r4\n"
        ".L_easy_chat_asm_520:\n"
        "	strh	r0, [r1, #0]\n"
        ".L_easy_chat_asm_521:\n"
        "	lsls	r0, r6, #1\n"
        ".L_easy_chat_asm_522:\n"
        "	ldr	r1, [pc, #72]\n"
        ".L_easy_chat_asm_523:\n"
        "	adds	r3, r3, r1\n"
        ".L_easy_chat_asm_524:\n"
        "	adds	r3, r3, r0\n"
        ".L_easy_chat_asm_525:\n"
        "	ldrh	r0, [r3, #0]\n"
        ".L_easy_chat_asm_526:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_527:\n"
        "	strh	r0, [r3, #0]\n"
        ".L_easy_chat_asm_528:\n"
        "	mov	r0, r8\n"
        ".L_easy_chat_asm_529:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_530:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_531:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_532:\n"
        "	mov	r8, r0\n"
        ".L_easy_chat_asm_533:\n"
        "	cmp	r0, #2\n"
        ".L_easy_chat_asm_534:\n"
        "	bls.n	.L_easy_chat_asm_542\n"
        ".L_easy_chat_asm_535:\n"
        "	movs	r2, #0\n"
        ".L_easy_chat_asm_536:\n"
        "	mov	r8, r2\n"
        ".L_easy_chat_asm_537:\n"
        "	mov	r0, r9\n"
        ".L_easy_chat_asm_538:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_539:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_540:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_541:\n"
        "	mov	r9, r0\n"
        ".L_easy_chat_asm_542:\n"
        "	adds	r0, r7, #1\n"
        ".L_easy_chat_asm_543:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_544:\n"
        "	lsrs	r7, r0, #16\n"
        ".L_easy_chat_asm_545:\n"
        "	ldr	r1, [pc, #12]\n"
        ".L_easy_chat_asm_546:\n"
        "	ldrb	r0, [r5, #0]\n"
        ".L_easy_chat_asm_547:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_548:\n"
        "	ldrb	r0, [r0, #0]\n"
        ".L_easy_chat_asm_549:\n"
        "	cmp	r7, r0\n"
        ".L_easy_chat_asm_550:\n"
        "	bcc.n	.L_easy_chat_asm_498\n"
        ".L_easy_chat_asm_551:\n"
        "	b.n	.L_easy_chat_asm_599\n"
        "	.word gEasyChatGroupSizes\n"
        "	.word 0x000001D1\n"
        "	.word 0x000091BA\n"
        "	.word 0x000001FF\n"
        "	.word 0x00003932\n"
        ".L_easy_chat_asm_552:\n"
        "	ldr	r3, [pc, #108]\n"
        ".L_easy_chat_asm_553:\n"
        "	adds	r0, r4, r3\n"
        ".L_easy_chat_asm_554:\n"
        "	ldrb	r2, [r0, #0]\n"
        ".L_easy_chat_asm_555:\n"
        "	movs	r3, #0\n"
        ".L_easy_chat_asm_556:\n"
        "	movs	r6, #0\n"
        ".L_easy_chat_asm_557:\n"
        "	movs	r5, #0\n"
        ".L_easy_chat_asm_558:\n"
        "	lsls	r1, r2, #1\n"
        ".L_easy_chat_asm_559:\n"
        "	ldr	r7, [pc, #100]\n"
        ".L_easy_chat_asm_560:\n"
        "	adds	r0, r4, r7\n"
        ".L_easy_chat_asm_561:\n"
        "	adds	r1, r0, r1\n"
        ".L_easy_chat_asm_562:\n"
        "	ldrh	r0, [r1, #0]\n"
        ".L_easy_chat_asm_563:\n"
        "	cmp	r5, r0\n"
        ".L_easy_chat_asm_564:\n"
        "	bcs.n	.L_easy_chat_asm_599\n"
        ".L_easy_chat_asm_565:\n"
        "	ldr	r7, [pc, #92]\n"
        ".L_easy_chat_asm_566:\n"
        "	adds	r7, r7, r4\n"
        ".L_easy_chat_asm_567:\n"
        "	mov	r8, r7\n"
        ".L_easy_chat_asm_568:\n"
        "	lsls	r0, r2, #4\n"
        ".L_easy_chat_asm_569:\n"
        "	subs	r0, r0, r2\n"
        ".L_easy_chat_asm_570:\n"
        "	lsls	r7, r0, #4\n"
        ".L_easy_chat_asm_571:\n"
        "	ldr	r0, [pc, #84]\n"
        ".L_easy_chat_asm_572:\n"
        "	adds	r4, r4, r0\n"
        ".L_easy_chat_asm_573:\n"
        "	adds	r2, r1, #0\n"
        ".L_easy_chat_asm_574:\n"
        "	lsls	r1, r6, #1\n"
        ".L_easy_chat_asm_575:\n"
        "	adds	r1, r1, r6\n"
        ".L_easy_chat_asm_576:\n"
        "	adds	r1, r1, r3\n"
        ".L_easy_chat_asm_577:\n"
        "	lsls	r1, r1, #1\n"
        ".L_easy_chat_asm_578:\n"
        "	add	r1, r8\n"
        ".L_easy_chat_asm_579:\n"
        "	lsls	r0, r5, #1\n"
        ".L_easy_chat_asm_580:\n"
        "	adds	r0, r0, r7\n"
        ".L_easy_chat_asm_581:\n"
        "	adds	r0, r4, r0\n"
        ".L_easy_chat_asm_582:\n"
        "	ldrh	r0, [r0, #0]\n"
        ".L_easy_chat_asm_583:\n"
        "	strh	r0, [r1, #0]\n"
        ".L_easy_chat_asm_584:\n"
        "	adds	r0, r3, #1\n"
        ".L_easy_chat_asm_585:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_586:\n"
        "	lsrs	r3, r0, #16\n"
        ".L_easy_chat_asm_587:\n"
        "	cmp	r3, #2\n"
        ".L_easy_chat_asm_588:\n"
        "	bls.n	.L_easy_chat_asm_593\n"
        ".L_easy_chat_asm_589:\n"
        "	movs	r3, #0\n"
        ".L_easy_chat_asm_590:\n"
        "	adds	r0, r6, #1\n"
        ".L_easy_chat_asm_591:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_592:\n"
        "	lsrs	r6, r0, #16\n"
        ".L_easy_chat_asm_593:\n"
        "	adds	r0, r5, #1\n"
        ".L_easy_chat_asm_594:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_595:\n"
        "	lsrs	r5, r0, #16\n"
        ".L_easy_chat_asm_596:\n"
        "	ldrh	r1, [r2, #0]\n"
        ".L_easy_chat_asm_597:\n"
        "	cmp	r5, r1\n"
        ".L_easy_chat_asm_598:\n"
        "	bcc.n	.L_easy_chat_asm_574\n"
        ".L_easy_chat_asm_599:\n"
        "	add	sp, #8\n"
        ".L_easy_chat_asm_600:\n"
        "	pop	{r3, r4, r5}\n"
        ".L_easy_chat_asm_601:\n"
        "	mov	r8, r3\n"
        ".L_easy_chat_asm_602:\n"
        "	mov	r9, r4\n"
        ".L_easy_chat_asm_603:\n"
        "	mov	sl, r5\n"
        ".L_easy_chat_asm_604:\n"
        "	pop	{r4, r5, r6, r7}\n"
        ".L_easy_chat_asm_605:\n"
        "	pop	{r0}\n"
        ".L_easy_chat_asm_606:\n"
        "	bx	r0\n"
        ".L_easy_chat_asm_607:\n"
        "	movs	r0, r0\n"
        "	.word 0x000001D1\n"
        "	.word 0x000038D8\n"
        "	.word 0x000091BA\n"
        "	.word 0x00000EA8\n"
    );
}
#endif

u8 *CopyEasyChatWordPadded(u8 *dest, u16 easyChatWord, u16 totalChars)
{
    u8 *wordText;
    u16 length;

    if (IsEasyChatWordInvalid(easyChatWord))
    {
        return StringCopy(dest, gText_ThreeQuestionMarks);
    }
    else if (easyChatWord == EC_EMPTY_WORD)
    {
        *dest = EOS;
        return dest;
    }
    else
    {
        u16 groupId = EC_GROUP(easyChatWord);
        u16 index = EC_INDEX(easyChatWord);

        switch (groupId)
        {
        case EC_GROUP_POKEMON:
        case EC_GROUP_POKEMON_NATIONAL:
            wordText = StringCopy(dest, gSpeciesNames[index]);
            break;
        case EC_GROUP_MOVE_1:
        case EC_GROUP_MOVE_2:
            wordText = StringCopy(dest, gMoveNames[index]);
            break;
        default:
            wordText = StringCopy(dest, gEasyChatScreen->ecWordStrings[groupId][index]);
            break;
        }
    }

    length = wordText - dest;
    while (length < totalChars)
    {
        *wordText++ = CHAR_SPACE;
        length++;
    }
    *wordText = EOS;
    return wordText;
}

u16 GetEasyChatWordStringLength(u16 easyChatWord)
{
    const u8 *wordText;
    u16 length;

    if (IsEasyChatWordInvalid(easyChatWord))
    {
        return StringLength(gText_ThreeQuestionMarks);
    }
    else if (easyChatWord == EC_EMPTY_WORD)
    {
        return 0;
    }
    else
    {
        u16 groupId = EC_GROUP(easyChatWord);
        u16 index = EC_INDEX(easyChatWord);

        switch (groupId)
        {
        case EC_GROUP_POKEMON:
        case EC_GROUP_POKEMON_NATIONAL:
            wordText = gSpeciesNames[index];
            break;
        case EC_GROUP_MOVE_1:
        case EC_GROUP_MOVE_2:
            wordText = gMoveNames[index];
            break;
        default:
            wordText = gEasyChatScreen->ecWordStrings[groupId][index];
            break;
        }
    }

    length = 0;
    while (*wordText != EOS)
    {
        wordText++;
        length++;
    }
    return length;
}

static bool8 IsEasyChatWordInvalid(u16 easyChatWord)
{
    const u16 *list;
    u16 i;

    if (easyChatWord == EC_EMPTY_WORD)
    {
        return FALSE;
    }
    else
    {
        u16 groupId = EC_GROUP(easyChatWord);
        u16 index = EC_INDEX(easyChatWord);

        if (groupId < EC_NUM_GROUPS)
        {
            switch (groupId)
            {
            case EC_GROUP_POKEMON:
            case EC_GROUP_POKEMON_NATIONAL:
            case EC_GROUP_MOVE_1:
            case EC_GROUP_MOVE_2:
                list = (const u16 *)gEasyChatGroupWords[groupId];
                for (i = 0; i < gEasyChatGroupSizes[groupId]; i++)
                {
                    if (index == list[i])
                        return FALSE;
                }
                break;
            default:
                if (index < gEasyChatGroupSizes[groupId])
                    return FALSE;
                break;
            }
        }
        return TRUE;
    }
}

// Returns a pointer to the terminating EOS.
u8 *CopyEasyChatWord(u8 *dest, u16 easyChatWord)
{
    u16 groupId;
    u16 wordIndex;
    const u8 *src;
    u16 i;

    if (IsEasyChatWordInvalid(easyChatWord))
        return StringCopy(dest, gText_ThreeQuestionMarks);

    if (easyChatWord == EC_EMPTY_WORD)
    {
        *dest = EOS;
        return dest;
    }
    else
    {
        groupId = EC_GROUP(easyChatWord);
        wordIndex = EC_INDEX(easyChatWord);
        switch (groupId)
        {
        case EC_GROUP_POKEMON:
        case EC_GROUP_POKEMON_NATIONAL:
            dest = StringCopy(dest, gSpeciesNames[wordIndex]);
            break;
        case EC_GROUP_MOVE_1:
        case EC_GROUP_MOVE_2:
            dest = StringCopy(dest, gMoveNames[wordIndex]);
            break;
        default:
            src = gEasyChatGroupWords[groupId];
            for (i = wordIndex - 1; i != 0xFFFF; i--)
            {
                while (*src++ != EOS)
                    ;
            }
            dest = StringCopy(dest, src);
            break;
        }
        *dest = EOS;
        return dest;
    }
}

u8 *ConvertEasyChatWordsToString(u8 *dest, const u16 *src, u16 columns, u16 rows)
{
    u16 i, j;
    const u16 numColumns = columns - 1;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < numColumns; j++)
        {
            dest = CopyEasyChatWord(dest, *src);
            if (*src != EC_EMPTY_WORD)
            {
                *dest = CHAR_SPACE;
                dest++;
            }

            src++;
        }

        dest = CopyEasyChatWord(dest, *(src++));
        *dest = CHAR_NEWLINE;
        dest++;
    }

    dest--;
    *dest = EOS;
    return dest;
}

u16 GetEasyChatWordLengthForPhrase(u16 easyChatWord)
{
    const u8 *chars;
    u16 i;
    u16 length;
    int groupId, wordIndex;


    if (easyChatWord == EC_EMPTY_WORD)
        return 0;

    groupId = EC_GROUP(easyChatWord);
    wordIndex = EC_INDEX(easyChatWord);
    switch (groupId)
    {
    case EC_GROUP_POKEMON:
    case EC_GROUP_POKEMON_NATIONAL:
        chars = gSpeciesNames[wordIndex];
        break;
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        chars = gMoveNames[wordIndex];
        break;
    default:
        chars = gEasyChatGroupWords[groupId];
        for (i = wordIndex - 1; i != 0xFFFF; i--)
        {
            while (*chars++ != EOS)
                ;
        }
        break;
    }

    length = 0;
    while (*chars != EOS)
    {
        chars++;
        length++;
    }

    return length;
}

bool8 DoesEasyChatPhraseExceedWidth(const u16 *words, u8 numColumns, u8 numRows, u16 maxLength)
{
    u8 row, column;

    for (row = 0; row < numRows; row++)
    {
        u16 length = 0;

        for (column = 0; column < numColumns; column++)
            length += GetEasyChatWordLengthForPhrase(*words++);

        if (length > maxLength)
            return TRUE;
    }
    return FALSE;
}

void ClearTVShowEasyChatWords(u8 group, u16 showIndex)
{
    u16 *words;
    u16 wordCount;

    switch (group)
    {
    case EASY_CHAT_TYPE_INTERVIEW:
        wordCount = 6;
        words = gSaveBlock1.tvShows[showIndex].fanclubLetter.words;
        break;
    case EASY_CHAT_TYPE_FAN_CLUB:
        wordCount = 2;
        words = gSaveBlock1.tvShows[showIndex].fanclubOpinions.words;
        break;
    case EASY_CHAT_TYPE_DUMMY_SHOW:
        wordCount = 1;
        words = gSaveBlock1.tvShows[showIndex].dummy.words;
        break;
    default:
        return;
    }

    wordCount -= 1;
    while (wordCount != 0xFFFF)
    {
        *words = EC_EMPTY_WORD;
        words++;
        wordCount -= 1;
    }
}

void InitializeEasyChatWordArray(u16 *words, u16 length)
{
    u16 i;
    for (i = length - 1; i != EC_EMPTY_WORD; i--)
        *(words++) = EC_EMPTY_WORD;
}

u16 GetRandomEasyChatWordFromGroup(u16 groupId)
{
    u16 index = Random() % gEasyChatGroupSizes[groupId];

    if (groupId == EC_GROUP_POKEMON
     || groupId == EC_GROUP_POKEMON_NATIONAL
     || groupId == EC_GROUP_MOVE_1
     || groupId == EC_GROUP_MOVE_2)
    {
        index = ((const u16 *)gEasyChatGroupWords[groupId])[index];
    }

    return EC_WORD(groupId, index);
}

u16 GetRandomEasyChatWordFromUnlockedGroup(u16 groupId)
{
    if (!IsEasyChatGroupUnlocked(groupId))
        return EC_EMPTY_WORD;

    if (groupId != EC_GROUP_POKEMON)
    {
        if (groupId == EC_GROUP_TRENDY_SAYING)
            return GetRandomUnlockedTrendySaying();
    }
    else
    {
        return GetRandomUnlockedEasyChatPokemon();
    }

    return GetRandomEasyChatWordFromGroup(groupId);
}

void ShowEasyChatProfile(void)
{
    u16 *easyChatWords;
    u16 columns, rows;

    switch (gSpecialVar_0x8004)
    {
    case EASY_CHAT_TYPE_PROFILE:
        easyChatWords = gSaveBlock1.easyChatProfile;
        columns = 2;
        rows = 2;
        break;
    case EASY_CHAT_TYPE_BATTLE_START:
        easyChatWords = gSaveBlock1.easyChatBattleStart;
        if (DoesEasyChatPhraseExceedWidth(gSaveBlock1.easyChatBattleStart, 3, 2, 20))
        {
            columns = 2;
            rows = 3;
        }
        else
        {
            columns = 3;
            rows = 2;
        }
        break;
    case EASY_CHAT_TYPE_BATTLE_WON:
        easyChatWords = gSaveBlock1.easyChatBattleWon;
        columns = 3;
        rows = 2;
        break;
    case EASY_CHAT_TYPE_BATTLE_LOST:
        easyChatWords = gSaveBlock1.easyChatBattleLost;
        columns = 3;
        rows = 2;
        break;
    default:
        return;
    }

    ConvertEasyChatWordsToString(gStringVar4, easyChatWords, columns, rows);
    ShowFieldAutoScrollMessage(gStringVar4);
}

void BufferDeepLinkPhrase(void)
{
    int groupId = Random() & 1 ? EC_GROUP_HOBBIES : EC_GROUP_LIFESTYLE;
    u16 easyChatWord = GetRandomEasyChatWordFromUnlockedGroup(groupId);
    CopyEasyChatWord(gStringVar2, easyChatWord);
}

static bool8 IsTrendySayingUnlocked(u8 wordIndex)
{
    int byteOffset = wordIndex / 8;
    int shift = wordIndex % 8;
    return (gSaveBlock1.unlockedTrendySayings[byteOffset] >> shift) & 1;
}

void UnlockTrendySaying(u8 wordIndex)
{
    if (wordIndex < NUM_TRENDY_SAYINGS)
    {
        int byteOffset = wordIndex / 8;
        int shift = wordIndex % 8;
        gSaveBlock1.unlockedTrendySayings[byteOffset] |= 1 << shift;
    }
}

static u8 GetNumTrendySayingsUnlocked(void)
{
    u8 i;
    u8 numUnlocked;

    for (i = 0, numUnlocked = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (IsTrendySayingUnlocked(i))
            numUnlocked++;
    }

    return numUnlocked;
}

u16 UnlockRandomTrendySaying(void)
{
    u16 i;
    u16 numToSkip;
    u8 numUnlocked = GetNumTrendySayingsUnlocked();
    if (numUnlocked == NUM_TRENDY_SAYINGS)
        return EC_EMPTY_WORD;

    numToSkip = Random() % (NUM_TRENDY_SAYINGS - numUnlocked);
    for (i = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (!IsTrendySayingUnlocked(i))
        {
            if (numToSkip)
            {
                // Skip the first n locked words, as determined by the Random call above.
                numToSkip--;
            }
            else
            {
                UnlockTrendySaying(i);
                return EC_WORD(EC_GROUP_TRENDY_SAYING, i);
            }
        }
    }

    // The initial count and the loop use the same unlock flags, so a locked word should have been found.
    return EC_EMPTY_WORD;
}

static u16 GetRandomUnlockedTrendySaying(void)
{
    u16 i;
    u16 n = GetNumTrendySayingsUnlocked();
    if (n == 0)
        return EC_EMPTY_WORD;

    n = Random() % n;
    for (i = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (IsTrendySayingUnlocked(i))
        {
            if (n)
                n--;
            else
                return EC_WORD(EC_GROUP_TRENDY_SAYING, i);
        }
    }

    return EC_EMPTY_WORD;
}

static bool8 EasyChatIsNationalPokedexEnabled(void)
{
    return IsNationalPokedexEnabled();
}

static u16 GetRandomUnlockedEasyChatPokemon(void)
{
    const u16 *species;
    u16 index;
    u16 i;
    u8 numWords;

    index = EasyChat_GetNumWordsInGroup(EC_GROUP_POKEMON);

    if (index == 0)
        return EC_EMPTY_WORD;

    index = Random() % index;
    species = (const u16 *)gEasyChatGroupWords[EC_GROUP_POKEMON];
    for (i = 0, numWords = gEasyChatGroupSizes[EC_GROUP_POKEMON]; i < numWords; i++)
    {
        const u16 dexNum = SpeciesToNationalPokedexNum(*species);
        const u8 isSeen = GetSetPokedexFlag(dexNum, FLAG_GET_SEEN);

        if (isSeen)
        {
            if (index == 0)
                return EC_WORD(EC_GROUP_POKEMON, *species);
            index--;
        }
        species++;
    }

    return EC_EMPTY_WORD;
}
