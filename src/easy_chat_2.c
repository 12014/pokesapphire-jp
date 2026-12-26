#include "global.h"
#include "constants/easy_chat.h"
#include "constants/event_objects.h"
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
#include "random.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "trig.h"
#include "scanline_effect.h"


extern void UnusedWriteRectCpu(void *, u16, u16, const void *, u16, u16, u16, u16, u16);
extern void QueueStorageTileCopyRequest(void *, u16, u16, const void *, u16, u16, u16, u16);

extern const u8 gWordgroupLayoutTilemap[];
extern const u8 gEasyChatBgFrameTilemap[];
extern const u8 gEasyChat2x2FrameTilemap[];
extern const u8 gEasyChat3x2FrameTilemap[];
extern const u8 gEasyChat3x3FrameTilemap[];
extern const u8 gEasyChat1x1FrameTilemap[];
extern const u8 gEasyChat2x1FrameTilemap[];
extern const u8 gEasyChatSelectFrameTilemap[];
extern const u8 gEasyChatSelectSubFrameTilemap[];

#define EasyChat_Prompt(index) (gEasyChatStruct->unk9C80 + (index) * 0x17)
#define EasyChat_CaptionBuffer (gEasyChatStruct->unk9549)
#define EasyChatCategoryBuffer (gEasyChatStruct->unk947F)
#define EasyChatCategoryCount (*(s8 *)((u8 *)gEasyChatStruct + 0x1CF))
#define EasyChatScrollOffset (gEasyChatStruct->unk1BA)
#define EasyChatKanaA 0x01
#define EasyChatKanaYa 0x24
#define EasyChatKanaYu 0x25
#define EasyChatKanaYo 0x26
#define EasyChatKanaWa 0x2C
#define EasyChatKanaSo 0x0F
#define EasyChatKanaNo 0x19
#define EasyChatKanaTa 0x10

void CreateSpriteFinish(void);
void SetEasyChatStructBattleLoad(struct Sprite *);
void StartSpriteAnimCallback(void);
void HandleEasyChatRowLocalized(struct Sprite *);
void SetEasyChatStructStringCopy(struct Sprite *);
void CreateSpriteInitialize(void);
void HandleEasyChatRowOffset(struct Sprite *);
void ChooseBoxMenu_CreateSprites(void);
void SetEasyChatStructFinish(struct Sprite *);
void HandleVAL(void);
void HandleStateStatePrintE(u8);
void HandleEasyChatPrompt(u8);
void EasyChat_DrawMainFrame(void);
void EasyChat_DrawEditArea(void);
void EasyChat_DrawEditAreaRows(u16, u16);
void EasyChat_DrawEditAreaConfirmationRows(u16, u16);
void HandleStateRawEditArea(void);
void HandleMenuPrintTextWait(const u8 *, u16, u16);
void CopyEasyChatGroupNameInitialize(u8 *, u16);
void HandleBasicInitMenuWindowWait(void);
void HandleEasyChatStruct(u16);
u8 IsEasyChatStructInitialize(void);
void SetEasyChatStructWait(void);
void SetEasyChatStructPrepare(void);
void SetEasyChatStructCleanup(void);
void SetEasyChatStructInput(void);
void SetEasyChatStructState(void);
void SetEasyChatStructCallback(void);
void SetEasyChatStructMain(void);
void SetEasyChatStructLastMoves(void);
void SetEasyChatStructHISTORY(void);
void SetEasyChatStructBattleParty(void);
void SetEasyChatStructInitSingle(void);
void HandleStateHISTORY(u16 *, u16, u16, u16, u16, u16, u16, u16, u16);
void HandleStateStateCopyWord(u16 *);
void HandleStateBattleParty(struct UnknownEasyChatStruct1 *, u16, u16, u16, u16, void *, u16);
void HandleStateEasyChat(struct UnknownEasyChatStruct1 *);
void HandleUnusedWriteRectCpu(void *, u16 *, struct UnknownEasyChatStruct1 *);
void IsStorageCopyRequestQueue(void *, u16, u16, u16, u16);
void FillEasyChatTilemapRect(void *, u16, u16, u16, u16);
u8 *CopyEasyChatGroupName(u8 *dest, u8 groupId, int minWidth);
u8 *HandleAsmUnifiedCleanup(u8 *, u16, u16);
u16 HandleGROUP(u16);
bool8 IsEasyChatGroupWords(u16);
bool8 InitSaveBlockUpdate(u8);
u8 GetIsNationalPokedexEnabled(void);

EWRAM_DATA u8 gEasyChatModeAnimation = 0;

const u16 InterviewPalette_0[] __attribute__((section(".rodata.InterviewPalette_0"))) = INCBIN_U16("graphics/misc/interview_pal0.gbapal");
const u16 InterviewPalette_1[] __attribute__((section(".rodata.InterviewPalette_1"))) = INCBIN_U16("graphics/misc/interview_pal1.gbapal");
const u8 gInterviewOutlineCursorTiles[] = INCBIN_U8("graphics/misc/interview_outline_cursor.4bpp");
#define InterviewArrowTiles (gInterviewOutlineCursorTiles + 0x600)
const u8 InterviewButtonTiles[] = INCBIN_U8("graphics/misc/interview_buttons.4bpp");
const u16 gMenuInterviewFrame_Pal[] = INCBIN_U16("graphics/misc/interview_frame.gbapal");
const u8 gMenuInterviewFrame_Gfx[] = INCBIN_U8("graphics/misc/interview_frame.4bpp.lz");
const u8 InterviewTriangleCursorTiles[] = INCBIN_U8("graphics/misc/interview_triangle_cursor.4bpp");
const u16 gMenuWordGroupIndicator_Pal[] = INCBIN_U16("graphics/easy_chat/word_group/frame.gbapal");
const u8 gMenuWordGroupIndicator_Gfx[] = INCBIN_U8("graphics/interface/wordgroup_indicator.4bpp.lz");

void LoadSpriteSheetsUpdate(void)
{
    struct SpriteSheet interviewSpriteSheets[] =
    {
        {InterviewTriangleCursorTiles, 0x20, 0},
        {gInterviewOutlineCursorTiles, 0x600, 1},
        {InterviewArrowTiles, 0x100, 2},
        {InterviewButtonTiles, 0x100, 3},
        {NULL, 0, 0},
    };
    struct SpritePalette interviewSpritePalettes[] =
    {
        {InterviewPalette_0, 0},
        {InterviewPalette_1, 1},
        {NULL, 0},
    };

    LoadSpriteSheets(interviewSpriteSheets);
    LoadSpritePalettes(interviewSpritePalettes);
    CreateSpriteFinish();
    CreateSpriteInitialize();
    ChooseBoxMenu_CreateSprites();
}

const struct OamData gOamData_AffineOff_ObjNormal_8x8_14 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 0,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate sEasyChatSpriteTemplate1 =
{
    .tileTag = 0,
    .paletteTag = 0,
    .oam = &gOamData_AffineOff_ObjNormal_8x8_14,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SetEasyChatStructBattleLoad,
};

const struct OamData gOamData_AffineOff_ObjBlend_32x16_2 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 1,
    .mosaic = 0,
    .bpp = 0,
    .shape = 1,
    .x = 0,
    .matrixNum = 0,
    .size = 2,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

void CreateSpriteFinish(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sEasyChatSpriteTemplate1, 0, 0, 0);
    gSprites[spriteId].y = gEasyChatStruct->unk8A * 8 + 8;
    gSprites[spriteId].x = gEasyChatStruct->unk88 * 8 + 4;
    gSprites[spriteId].data[0] = 0;
    gSprites[spriteId].data[1] = 0;
    gEasyChatStruct->unk98 = &gSprites[spriteId];
}

void SetEasyChatStructBattleLoad(struct Sprite *sprite)
{
    if (sprite->data[1] == 0)
    {
        if (gEasyChatStruct->unk87)
        {
            u16 r5 = gEasyChatStruct->unk86;
            u16 r4 = gEasyChatStruct->unk85;
            u16 r7 = 0;
            u16 i;

            for (i = 0; i < r4; i++)
                r7 += gEasyChatStruct->unk8C[r5][i];

            if (r5 == gEasyChatStruct->unk84)
            {
                sprite->y = 88;
                sprite->x = (r4 * 7  + 3) * 8 + 4;
            }
            else
            {
                sprite->y = (gEasyChatStruct->unk8A + r5 * 2) * 8 + 8;
                sprite->x = (gEasyChatStruct->unk88 + r7 + r4 * 7) * 8 + 4;
            }

            sprite->x2 = -6;
            sprite->data[0] = 0;
        }
        else
        {
            if (++sprite->data[0] > 2)
            {
                sprite->data[0] = 0;
                if (++sprite->x2 > 0)
                    sprite->x2 = -6;
            }
        }
    }
}

void SetEasyChatStruct(u8 a)
{
    switch (a)
    {
    case 0:
        gEasyChatStruct->unk98->data[1] = a;
        gEasyChatStruct->unk98->x2 = a;
        gEasyChatStruct->unk98->invisible = FALSE;
        break;
    case 1:
        gEasyChatStruct->unk98->data[1] = a;
        gEasyChatStruct->unk98->x2 = 0;
        gEasyChatStruct->unk98->invisible = FALSE;
        break;
    case 2:
        gEasyChatStruct->unk98->data[1] = 1;
        gEasyChatStruct->unk98->x2 = 0;
        gEasyChatStruct->unk98->invisible = TRUE;
        break;
    }
}

const union AnimCmd gEasyChat2SpriteAnim001[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim002[] =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim003[] =
{
    ANIMCMD_FRAME(16, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim004[] =
{
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim005[] =
{
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim006[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim007[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim008[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sEasyChatSpriteAnimTable1[] =
{
    gEasyChat2SpriteAnim001,
    gEasyChat2SpriteAnim002,
    gEasyChat2SpriteAnim003,
    gEasyChat2SpriteAnim004,
};

const union AnimCmd *const sEasyChatSpriteAnimTable2[] =
{
    gEasyChat2SpriteAnim005,
    gEasyChat2SpriteAnim006,
    gEasyChat2SpriteAnim007,
    gEasyChat2SpriteAnim008,
};

void HandleIndexOfSpritePaletteInitialize(void)
{
    struct SpriteTemplate cursorSpriteTemplate =
    {
        .tileTag = 1,
        .paletteTag = 1,
        .oam = &gOamData_AffineOff_ObjBlend_32x16_2,
        .anims = sEasyChatSpriteAnimTable1,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = HandleEasyChatRowLocalized,
    };
    u8 spriteId;

    spriteId = CreateSprite(&cursorSpriteTemplate, 0, 0, 3);
    gEasyChatStruct->unk9C = &gSprites[spriteId];

    cursorSpriteTemplate.anims = sEasyChatSpriteAnimTable2;
    cursorSpriteTemplate.callback = SetEasyChatStructStringCopy;
    spriteId = CreateSprite(&cursorSpriteTemplate, 0, 0, 4);
    gEasyChatStruct->unkA0 = &gSprites[spriteId];

    gEasyChatStruct->unk9C->data[0] = 0;
    gEasyChatStruct->unkA0->data[0] = 0;

    gEasyChatStruct->unk9C->data[3] = 0x0101 + IndexOfSpritePaletteTag(1) * 16;
    StartSpriteAnimCallback();
    gEasyChatStruct->unk96 = 1;
    REG_BLDCNT = 0x3F40;
}

void DestroySpriteInitialize(void)
{
    DestroySprite(gEasyChatStruct->unk9C);
    DestroySprite(gEasyChatStruct->unkA0);
}

void StartSpriteAnimCallback(void)
{
    if (*(s8 *)((u8 *)gEasyChatStruct + 0x1D0) != 0)
        gEasyChatModeAnimation = 1;
    else if (gEasyChatStruct->unk26 == 0)
        gEasyChatModeAnimation = 0;
    else if (*(u16 *)((u8 *)gEasyChatStruct + 0x1C4) == 0x0A01)
        gEasyChatModeAnimation = 2;
    else
        gEasyChatModeAnimation = 3;

    gEasyChatStruct->unk9C->data[2] = gEasyChatModeAnimation;
    gEasyChatStruct->unkA0->data[2] = gEasyChatModeAnimation;

    StartSpriteAnim(gEasyChatStruct->unk9C, gEasyChatModeAnimation);
    StartSpriteAnim(gEasyChatStruct->unkA0, gEasyChatModeAnimation);

    gEasyChatStruct->unk9C->data[5] = 8;
    gEasyChatStruct->unk9C->data[6] = 8;
    gEasyChatStruct->unk9C->data[1] = 0;
}

void HandleEasyChatRowLocalized(struct Sprite *sprite)
{
#define sKeyboardColumn (*(s8 *)((u8 *)gEasyChatStruct + 0x1C5))

    register u16 zero asm("r6");
    u32 blendIndex;

    sprite->data[0]++;
    if (sprite->data[0] & 1)
        sprite->data[5] = 8 + (gSineTable[sprite->data[1]] >> 5);
    else
        sprite->data[6] = 8 - (gSineTable[sprite->data[1]] >> 5);

    blendIndex = (u16)sprite->data[1] + 5;
    asm volatile("movs r6, #0" : "=r"(zero) : : "memory");
    sprite->data[1] = blendIndex & 0xFF;

    REG_BLDALPHA = (sprite->data[6] << 8) | sprite->data[5];

    if (gEasyChatStruct->unk96 != 0)
    {
        StartSpriteAnimCallback();

        gEasyChatStruct->unk9C->data[5] = 8;
        gEasyChatStruct->unk9C->data[6] = 8;
        gEasyChatStruct->unk9C->data[1] = zero;

        switch (sprite->data[2])
        {
        case 0:
            sprite->x = sKeyboardColumn * 56 + 32;
            sprite->y = (gEasyChatStruct->unk1A8 - gEasyChatStruct->unk1B5) * 16 + 96;
            break;
        case 1:
            sprite->x = 216;
            sprite->y = gEasyChatStruct->unk1A8 * 16 + 96;
            break;
        case 2:
            sprite->x = 128;
            sprite->y = 112;
            break;
        case 3:
            sprite->data[4] = zero;
            if (sKeyboardColumn > 4)
                sprite->data[4] = 1;
            if (sKeyboardColumn > 9)
                sprite->data[4]++;
            if (sKeyboardColumn > 12)
                sprite->data[4]++;
            sprite->x = (sKeyboardColumn + sprite->data[4]) * 8 + 32;
            sprite->y = (gEasyChatStruct->unk1A8 - gEasyChatStruct->unk1B5) * 16 + 96;
            break;
        }
    }

#undef sKeyboardColumn
}

void SetEasyChatStructStringCopy(struct Sprite *sprite)
{
    if (gEasyChatStruct->unk96 != 0 && sprite->data[2] == 0)
    {
        sprite->x = gEasyChatStruct->unk9C->x + 32;
        sprite->y = gEasyChatStruct->unk9C->y;
    }
}

void SetEasyChatStructALT(u8 a)
{
    gEasyChatStruct->unkA8->data[1] = (a == 0);
    gEasyChatStruct->unkA8->x2 = 0;
}

void SetEasyChatStructInitLink(u8 a)
{
    gEasyChatStruct->unkA8->invisible = (a == 0);
    SetEasyChatStructALT(a);
    if (a != 0)
        gEasyChatStruct->unk1B9 = 1;
}

void CreateSpriteInitialize(void)
{
    u8 spriteId = CreateSprite(&sEasyChatSpriteTemplate1, 0, 0, 0);

    gSprites[spriteId].data[0] = 0;
    gSprites[spriteId].data[1] = 0;
    gEasyChatStruct->unkA8 = &gSprites[spriteId];
    gEasyChatStruct->unkA8->callback = HandleEasyChatRowOffset;
    SetEasyChatStructInitLink(0);
}

void HandleEasyChatRowOffset(struct Sprite *sprite)
{
#define sWordSelectRow (*(s8 *)((u8 *)gEasyChatStruct + 0x9160))
#define sWordSelectColumn (*(s8 *)((u8 *)gEasyChatStruct + 0x9161))
#define sEasyChatRowOffset (*(s8 *)((u8 *)gEasyChatStruct + 0x91B9))

    if (sprite->data[1] == 0)
    {
        if (gEasyChatStruct->unk1B9 != 0)
        {
            sprite->x = sWordSelectColumn * 72 + 20;
            sprite->y = (sWordSelectRow - sEasyChatRowOffset) * 16 + 96;
            sprite->x2 = -6;
            sprite->data[0] = 0;
        }
        else
        {
            sprite->data[0]++;
            if (sprite->data[0] > 2)
            {
                sprite->data[0] = 0;
                sprite->x2++;
                if (sprite->x2 > 0)
                    sprite->x2 = -6;
            }
        }
    }

#undef sWordSelectRow
#undef sWordSelectColumn
#undef sEasyChatRowOffset
}

void SetEasyChatStructSetBattle(void)
{
    u16 i;

    for (i = 0; i < 2; i++)
    {
        gEasyChatStruct->unkAC[i]->invisible = TRUE;
        gEasyChatStruct->unkAC[i]->data[1] = 0;
        gEasyChatStruct->unkB4[i]->invisible = TRUE;
        gEasyChatStruct->unkB4[i]->data[1] = 0;
    }
    gEasyChatStruct->unk9C70 = 0;
}

void StartSpriteAnimCleanup(u8 animNum)
{
    s16 r9;
    u16 i;

    if (animNum == 0)
    {
        r9 = 100;
        gEasyChatStruct->unk9C6C = &gEasyChatStruct->unk1B5;
        if (gEasyChatStruct->unk26 == 0)
            gEasyChatStruct->unk9C71 = gEasyChatStruct->unk1B6 - 4;
        else
            gEasyChatStruct->unk9C71 = 0;
    }
    else
    {
        r9 = 120;
        gEasyChatStruct->unk9C6C = &gEasyChatStruct->unk9A29;
        gEasyChatStruct->unk9C71 = gEasyChatStruct->unk9A28 - 4;
        for (i = 0; i < 2; i++)
        {
            gEasyChatStruct->unkB4[i]->invisible = FALSE;
            gEasyChatStruct->unkB4[i]->data[1] = 1;
        }
    }

    if (gEasyChatStruct->unk9C71 < 0)
        gEasyChatStruct->unk9C71 = 0;

    for (i = 0; i < 2; i++)
    {
        gEasyChatStruct->unkAC[i]->x = r9;
        gEasyChatStruct->unkAC[i]->invisible = FALSE;
        gEasyChatStruct->unkAC[i]->data[1] = 1;
        StartSpriteAnim(gEasyChatStruct->unkAC[i], animNum);
    }

    gEasyChatStruct->unk9C70 = 1;
}

const struct OamData gOamData_AffineOff_ObjNormal_16x16_9 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 1,
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd gEasyChat2SpriteAnim013[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim014[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sEasyChatSpriteAnimTable3[] =
{
    gEasyChat2SpriteAnim013,
    gEasyChat2SpriteAnim014,
};

const union AnimCmd gEasyChat2SpriteAnim015[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim016[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd *const sEasyChatSpriteAnimTable4[] =
{
    gEasyChat2SpriteAnim015,
    gEasyChat2SpriteAnim016,
};

void ChooseBoxMenu_CreateSprites(void)
{
    struct SpriteTemplate modeSpriteTemplate =
    {
        .tileTag = 2,
        .paletteTag = 0,
        .oam = &gOamData_AffineOff_ObjNormal_16x16_9,
        .anims = sEasyChatSpriteAnimTable3,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SetEasyChatStructFinish,
    };
    u16 i;
    u8 spriteId;

    for (i = 0; i < 2; i++)
    {
        spriteId = CreateSprite(&modeSpriteTemplate, 0, 84 + i * 72 , 0);
        gEasyChatStruct->unkAC[i] = &gSprites[spriteId];
        gEasyChatStruct->unkAC[i]->data[0] = i;
        gEasyChatStruct->unkAC[i]->vFlip = i;
    }

    modeSpriteTemplate.tileTag = 3;
    modeSpriteTemplate.anims = sEasyChatSpriteAnimTable4;

    for (i = 0; i < 2; i++)
    {
        spriteId = CreateSprite(&modeSpriteTemplate, 166 + i * 40, 80, 0);
        gEasyChatStruct->unkB4[i] = &gSprites[spriteId];
        gEasyChatStruct->unkB4[i]->data[0] = i;
        gEasyChatStruct->unkB4[i]->oam.shape = 1;
        gEasyChatStruct->unkB4[i]->oam.size = 1;
        StartSpriteAnim(gEasyChatStruct->unkB4[i], i);
    }

    StartSpriteAnimCleanup(0);
    SetEasyChatStructSetBattle();
}

void SetEasyChatStructFinish(struct Sprite *sprite)
{
    bool8 invisible;

    if (gEasyChatStruct->unk9C70 != 0 && sprite->data[1] != 0)
    {
        if (sprite->data[0] == 0)
        {
            invisible = FALSE;
            if (*gEasyChatStruct->unk9C6C == 0)
                invisible = TRUE;
            sprite->invisible = invisible;
        }
        else
        {
            invisible = FALSE;
            if (*gEasyChatStruct->unk9C6C == gEasyChatStruct->unk9C71)
                invisible = TRUE;
            sprite->invisible = invisible;
        }
    }
}

// defined below
extern const struct SpriteTemplate sEasyChatSpriteTemplate2;

void InitEasyChatInterviewFrame(u8 reporter, u8 b)
{
    struct CompressedSpriteSheet sEasyChatInterviewFrameSpriteSheet = {gMenuInterviewFrame_Gfx, 2048, 0x0006};
    struct SpritePalette sEasyChatInterviewFrameSpritePalette = {gMenuInterviewFrame_Pal, 0x0004};
    s16 x;
    s16 y;
    u16 gabbyTyGfxId;
    u8 spriteId;

    switch (b)
    {
    case 2:
    default:
        x = 64;
        y = 40;
        break;
    case 5:
        x = 36;
        y = 48;
        break;
    }

    switch (reporter)
    {
    case 0:  // Gabby
    default:
        gabbyTyGfxId = OBJ_EVENT_GFX_REPORTER_M;
        break;
    case 1:  // Ty
        gabbyTyGfxId = OBJ_EVENT_GFX_REPORTER_F;
        break;
    }

    LoadCompressedObjectPic(&sEasyChatInterviewFrameSpriteSheet);
    LoadSpritePalette(&sEasyChatInterviewFrameSpritePalette);
    CreateSprite(&sEasyChatSpriteTemplate2, x, y, 1);

    spriteId = AddPseudoObjectEvent(
      (gSaveBlock2.playerGender == MALE) ? OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL : OBJ_EVENT_GFX_RIVAL_MAY_NORMAL,
      SpriteCallbackDummy, x - 12, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 3);
    }

    spriteId = AddPseudoObjectEvent(gabbyTyGfxId, SpriteCallbackDummy, x + 12, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 2);
    }
}

const struct OamData gOamData_AffineOff_ObjNormal_64x64_5 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 0,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate sEasyChatSpriteTemplate2 =
{
    .tileTag = 6,
    .paletteTag = 4,
    .oam = &gOamData_AffineOff_ObjNormal_64x64_5,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

const struct CompressedSpriteSheet gEasyChatWordGroupIndicatorSpriteSheet = {gMenuWordGroupIndicator_Gfx, 4096, 0x0007};

const struct SpritePalette gEasyChatWordGroupIndicatorSpritePalette = {gMenuWordGroupIndicator_Pal, 0x0005};

const struct OamData gOamData_AffineOff_ObjNormal_64x32_8 =
{
    .y = 0,
    .affineMode = 0,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = 1,
    .x = 0,
    .matrixNum = 0,
    .size = 3,
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd gEasyChat2SpriteAnim017[] =
{
    ANIMCMD_FRAME(96, 3),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim018[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(96, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim019[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(96, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(32, 4),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim020[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(32, 2),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim021[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_END,
};

const union AnimCmd gEasyChat2SpriteAnim022[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(96, 2),
    ANIMCMD_END,
};

const union AnimCmd *const sEasyChatSpriteAnimTable5[] =
{
    gEasyChat2SpriteAnim017,
    gEasyChat2SpriteAnim018,
    gEasyChat2SpriteAnim019,
    gEasyChat2SpriteAnim020,
    gEasyChat2SpriteAnim021,
    gEasyChat2SpriteAnim022,
};

const struct SpriteTemplate sEasyChatSpriteTemplate3 =
{
    .tileTag = 7,
    .paletteTag = 5,
    .oam = &gOamData_AffineOff_ObjNormal_64x32_8,
    .anims = sEasyChatSpriteAnimTable5,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

const u8 gUiExtraPalette02[] = INCBIN_U8("graphics/unknown/unknown_3DBE40.gbapal");
const u16 gEasyChatExtraPalette0[] = INCBIN_U16("graphics/unknown/unknown_3DBDFC.gbapal");
const u8 gUiExtraTilemap15[] = INCBIN_U8("graphics/unknown/gUiExtraTilemap15.bin");
const u16 sEasyChatWindowTilemap[] = INCBIN_U16("graphics/easy_chat/easy_chat_data_017.tilemap.bin");
const u8 gUiExtraTilemap16Header[] = INCBIN_U8("graphics/unknown/ui_extra_tilemap_16_header.bin");
const u8 gUiExtraTilemap16[] = INCBIN_U8("graphics/unknown/unknown_E9AB60.bin.lz");

void LoadCompressedObjectPicInitialize(void)
{
    u8 spriteId;

    LoadCompressedObjectPic(&gEasyChatWordGroupIndicatorSpriteSheet);
    LoadSpritePalette(&gEasyChatWordGroupIndicatorSpritePalette);

    spriteId = CreateSprite(&sEasyChatSpriteTemplate3, 224, 88, 0);
    if (spriteId != MAX_SPRITES)
        (*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)) = &gSprites[spriteId];
    else
        (*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)) = NULL;
}

void StartSpriteAnimInput(void)
{
    if ((*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)) != NULL)
    {
        if (gEasyChatStruct->unk26 == 0)
            StartSpriteAnim((*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)), 1);
        else
            StartSpriteAnim((*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)), 2);
    }
}

void StartSpriteAnimState(u8 a)
{
    if ((*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)) != NULL)
    {
        if (a != 0)
        {
            if (gEasyChatStruct->unk26 == 0)
                StartSpriteAnim((*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)), 3);
            else
                StartSpriteAnim((*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)), 4);
        }
        else
        {
            StartSpriteAnim((*(struct Sprite **)((u8 *)gEasyChatStruct + 0x9400)), 5);
        }
    }
}

const u16 gEasyChatMenuCornerTilemap[] =
{
    0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x300, 0x300, 0x300, 0x300,
};

const u16 gEasyChatExtraPalette1[] = INCBIN_U16("graphics/unknown/unknown_3DBE40.gbapal");
const u16 gMenuWordGroupFrame1_Pal[] = INCBIN_U16("graphics/easy_chat/word_group/frame1.gbapal");
const u16 gMenuWordGroupFrame2_Pal[] = INCBIN_U16("graphics/easy_chat/word_group/frame.gbapal");
const u8 gMenuWordGroupFrame_Gfx[] = INCBIN_U8("graphics/easy_chat/word_group/frame.4bpp.lz");
const u8 gEasyChatBgFrameTilemap[] = INCBIN_U8("graphics/easy_chat/word_group/bg_tilemap.bin.lz");
const u8 gEasyChat2x2FrameTilemap[] = INCBIN_U8("graphics/easy_chat/word_group/frame_2x2_tilemap.bin.lz");
const u8 gEasyChat3x2FrameTilemap[] = INCBIN_U8("graphics/easy_chat/word_group/frame_3x2_tilemap.bin.lz");
const u8 gEasyChat3x3FrameTilemap[] = INCBIN_U8("graphics/easy_chat/word_group/frame_3x3_tilemap.bin.lz");
const u8 gEasyChat1x1FrameTilemap[] = INCBIN_U8("graphics/easy_chat/word_group/frame_1x1_tilemap.bin.lz");
const u8 gEasyChat2x1FrameTilemap[] = INCBIN_U8("graphics/easy_chat/word_group/frame_2x1_tilemap.bin.lz");
const u8 gEasyChatSelectFrameTilemap[] = INCBIN_U8("graphics/easy_chat/word_group/select_tilemap.bin.lz");
const u8 gEasyChatSelectSubFrameTilemap[] = INCBIN_U8("graphics/easy_chat/word_group/select_sub_tilemap.bin.lz");
const u16 gUnusedEasyChatTilemap[] = INCBIN_U16("graphics/easy_chat/word_group/tail_tilemap.bin");

void LoadBerryFixGraphics(void)
{
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 8;

    REG_BG0CNT = 0x9F00;
    REG_BG1CNT = 0x1A09;

    LZ77UnCompWram(gEasyChatBgFrameTilemap, (u8 *)gEasyChatStruct + 0x1E0);
    LZ77UnCompWram(gEasyChat2x2FrameTilemap, (u8 *)gEasyChatStruct + 0x690);
    LZ77UnCompWram(gEasyChat3x2FrameTilemap, (u8 *)gEasyChatStruct + 0x780);
    LZ77UnCompWram(gEasyChat3x3FrameTilemap, (u8 *)gEasyChatStruct + 0x8E8);
    LZ77UnCompWram(gEasyChat1x1FrameTilemap, (u8 *)gEasyChatStruct + 0xB68);
    LZ77UnCompWram(gEasyChat2x1FrameTilemap, (u8 *)gEasyChatStruct + 0xAC8);
    LZ77UnCompWram(gEasyChatSelectFrameTilemap, (u8 *)gEasyChatStruct + 0xBC0);
    LZ77UnCompWram(gEasyChatSelectSubFrameTilemap, (u8 *)gEasyChatStruct + 0xE18);

    LZ77UnCompVram(gMenuWordGroupFrame_Gfx, (void *)(VRAM + 0x8000));
    UnusedWriteRectCpu((void *)(VRAM + 0xD000), 0, 0, (u8 *)gEasyChatStruct + 0x1E0, 0, 0, 30, 20, 30);
    LoadPalette(gMenuWordGroupFrame1_Pal, 64, 64);

    REG_BG2CNT = 0x0E02;

    DmaClear16(3, (void *)(VRAM + 0x7000), 0x800);
    DmaCopy16Defvars(3, gUiExtraTilemap15, (void *)(VRAM + 0x6000), 64);
    LZ77UnCompVram(gUiExtraTilemap16, (void *)(VRAM + 0x7000));
    LoadPalette(gUiExtraPalette02, 0, 32);
    LoadPalette(gEasyChatExtraPalette0, 16, 32);

    REG_BG3CNT = 0x0F03;

    DmaClear32(3, (void *)(VRAM + 0x7800), 0x800);
    LoadPalette(gEasyChatExtraPalette1, 32, 32);
    gPlttBufferUnfaded[63] = RGB(31, 31, 31);
    gPlttBufferUnfaded[49] = RGB(27, 26, 27);
    gPlttBufferUnfaded[56] = RGB(28, 28, 28);
    gPlttBufferFaded[63] = RGB(31, 31, 31);
    gPlttBufferFaded[49] = RGB(27, 26, 27);
    gPlttBufferFaded[56] = RGB(28, 28, 28);

    gEasyChatStruct->unkBC = 0;
    HandleVAL();
        EasyChat_DrawMainFrame();
    HandleEasyChatPrompt(0);
    EasyChat_DrawEditArea();

    REG_BLDCNT = 0;
}

// The components are ORed in the reverse order from the normal RGB macro
#define RGB_(r, g, b) ((((b) & 0x1F) << 10) | (((g) & 0x1F) << 5) | ((r) & 0x1F))

#define R_VAL(color) ((color) & 0x1F)
#define G_VAL(color) (((color) >> 5) & 0x1F)
#define B_VAL(color) (((color) >> 10) & 0x1F)

void HandleVAL(void)
{
    u16 i;
    u16 colorComponent;
    u16 blendStep;
    s32 base[3];
    s32 target[3];
    s32 delta[3];

    for (i = 0; i < 3; i++)
    {
        base[0] = R_VAL(gMenuWordGroupFrame1_Pal[i + 17]) << 8;
        target[0] = R_VAL(gMenuWordGroupFrame1_Pal[i + 20]) << 8;
        base[1] = G_VAL(gMenuWordGroupFrame1_Pal[i + 17]) << 8;
        target[1] = G_VAL(gMenuWordGroupFrame1_Pal[i + 20]) << 8;
        base[2] = B_VAL(gMenuWordGroupFrame1_Pal[i + 17]) << 8;
        target[2] = B_VAL(gMenuWordGroupFrame1_Pal[i + 20]) << 8;

        for (colorComponent = 0; colorComponent < 3; colorComponent++)
            delta[colorComponent] = (target[colorComponent] - base[colorComponent]) / 8;

        for (blendStep = 0; blendStep < 8; blendStep++)
        {
            gEasyChatStruct->unk9C34[i][blendStep] = RGB_(base[0] >> 8, base[1] >> 8, base[2] >> 8);
            for (colorComponent = 0; colorComponent < 3; colorComponent++)
                base[colorComponent] += delta[colorComponent];
        }
        gEasyChatStruct->unk9C34[i][blendStep] = RGB_(target[0] >> 8, target[1] >> 8, target[2] >> 8);
    }
    gEasyChatStruct->unk9C32 = 0;
}

void InitPlttBufferFaded(s8 a)
{
    u16 i;

    gEasyChatStruct->unk9C32 += a;
    for (i = 0; i < 3; i++)
    {
        gPlttBufferUnfaded[81 + i] = gEasyChatStruct->unk9C34[i][gEasyChatStruct->unk9C32];
        gPlttBufferFaded[81 + i] = gEasyChatStruct->unk9C34[i][gEasyChatStruct->unk9C32];
    }
}

void SetEasyChatStructLinkOpponent(void)
{
    gEasyChatStruct->unk9C32 = 0;
    InitPlttBufferFaded(0);
}

void HandleEasyChatPrompt(u8 a)
{
    BasicInitMenuWindow(8);

    if (a == 10)
    {
        Menu_EraseWindowRect(3, 14, 26, 19);
        return;
    }

    Menu_DrawStdWindowFrame(3, 14, 26, 19);
    switch (a)
    {
    case 0:
        Menu_PrintText(EasyChat_Prompt(0), 4, 15);
        Menu_PrintText(EasyChat_Prompt(1), 4, 17);
        break;
    case 1:
        Menu_PrintText(EasyChat_Prompt(2), 4, 15);
        Menu_PrintText(EasyChat_Prompt(3), 4, 17);
        break;
    case 2:
        Menu_PrintText(gOtherText_TextDeletedConfirmPage1, 4, 15);
        Menu_PrintText(gOtherText_TextDeletedConfirmPage2, 4, 17);
        break;
    case 3:
        switch (gEasyChatStruct->unk8)
        {
        case 9:
            Menu_PrintText(gOtherText_QuitGivingInfo, 4, 15);
            break;
        case 4:
            Menu_PrintText(gOtherText_StopGivingMail, 4, 15);
            break;
        default:
            Menu_PrintText(gOtherText_QuitEditing, 4, 15);
            break;
        }
        break;
    case 4:
        Menu_PrintText(gOtherText_EditedTextNoSavePage1, 4, 15);
        Menu_PrintText(gOtherText_EditedTextNoSavePage2, 4, 17);
        break;
    case 5:
        Menu_PrintText(gOtherText_EnterAPhraseOrWord, 4, 15);
        break;
    case 6:
        Menu_PrintText(gOtherText_TextNoDelete, 4, 15);
        break;
    case 7:
        Menu_PrintText(gOtherText_OnlyOnePhrase, 4, 15);
        Menu_PrintText(gOtherText_OriginalSongRestored, 4, 17);
        break;
    case 8:
        Menu_PrintText(gOtherText_TrendyAlready, 4, 15);
        break;
    case 9:
        Menu_PrintText(gOtherText_CombineTwoPhrases, 4, 15);
        break;
    }
}

void EasyChat_PrintCaption(u8 a)
{
    const u8 *captionText;
    u16 xOffset;

    switch (a)
    {
    case 0:
        captionText = gOtherText_Profile;
        break;
    case 1:
        captionText = gOtherText_AtBattleStart;
        break;
    case 2:
        captionText = gOtherText_UponWinningBattle;
        break;
    case 3:
        captionText = gOtherText_UponLosingBattle;
        break;
    case 6:
        captionText = gOtherText_TheBardsSong;
        break;
    case 9:
        captionText = gOtherText_WhatsHipHappening;
        break;
    case 5:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
        captionText = gOtherText_Interview;
        break;
    case 13:
        captionText = gOtherText_GoodSaying;
        break;
    default:
        captionText = NULL;
        break;
    }

    EasyChat_CaptionBuffer[0] = EXT_CTRL_CODE_BEGIN;
    EasyChat_CaptionBuffer[1] = EXT_CTRL_CODE_PALETTE;
    EasyChat_CaptionBuffer[2] = 1;
    StringFill(EasyChat_CaptionBuffer + 3, CHAR_SPACE, 30);

    if (captionText != NULL)
    {
        xOffset = (30 - StringLength(captionText)) / 2;
        xOffset += 3;
        captionText = StringCopy(EasyChat_CaptionBuffer + xOffset, captionText);
        *(u8 *)captionText = CHAR_SPACE;
    }

    BasicInitMenuWindow(51);
    Menu_PrintText(EasyChat_CaptionBuffer, 0, 0);
    BasicInitMenuWindow(8);
}

void EasyChat_DrawMainFrame(void)
{
    switch (gEasyChatStruct->unk9)
    {
    case 4:
        UnusedWriteRectCpu((void *)(VRAM + 0xD000), 5, 3, (u8 *)gEasyChatStruct + 0x690, 0, 0, 20, 6, 20);
        break;
    case 5:
        UnusedWriteRectCpu((void *)(VRAM + 0xD000), 9, 3, (u8 *)gEasyChatStruct + 0x690, 0, 0, 20, 6, 20);
        break;
    case 0:
        UnusedWriteRectCpu((void *)(VRAM + 0xD000), 0, 3, (u8 *)gEasyChatStruct + 0x780, 0, 0, 30, 6, 30);
        break;
    case 1:
        UnusedWriteRectCpu((void *)(VRAM + 0xD000), 0, 1, (u8 *)gEasyChatStruct + 0x8E8, 0, 0, 30, 8, 30);
        break;
    case 2:
        UnusedWriteRectCpu((void *)(VRAM + 0xD000), 15, 3, (u8 *)gEasyChatStruct + 0xB68, 0, 0, 11, 4, 11);
        break;
    case 3:
        UnusedWriteRectCpu((void *)(VRAM + 0xD000), 5, 2, (u8 *)gEasyChatStruct + 0xAC8, 0, 0, 20, 4, 20);
        break;
    }
}

void EasyChat_DrawEditArea(void)
{
    BasicInitMenuWindow(51);
    switch (gEasyChatStruct->unk9)
    {
    case 4:
        EasyChat_DrawEditAreaRows(4, 8);
        break;
    case 5:
        EasyChat_DrawEditAreaRows(4, 12);
        break;
    case 0:
        EasyChat_DrawEditAreaRows(4, 3);
        break;
    case 1:
        EasyChat_DrawEditAreaRows(2, 3);
        break;
    case 2:
        EasyChat_DrawEditAreaRows(4, 18);
        break;
    case 3:
        EasyChat_DrawEditAreaRows(3, 8);
        break;
    }
    BasicInitMenuWindow(8);
}

void EasyChat_DrawEditAreaRows(u16 top, u16 left)
{
    u16 j;
    u16 i;
    u16 tileX;
    u16 tileY;
    u16 phraseWordIndex = 0;

    tileY = top;
    for (i = 0; i < gEasyChatStruct->unk84; i++)
    {
        tileX = left;
        for (j = 0; j < gEasyChatStruct->unk83; j++)
        {
            if (gEasyChatStruct->unkC[phraseWordIndex] != 0xFFFF)
            {
                HandleAsmUnifiedCleanup((u8 *)gEasyChatStruct + 0x9495, gEasyChatStruct->unkC[phraseWordIndex], 9);
                Menu_PrintText((u8 *)gEasyChatStruct + 0x9495, tileX, tileY);
                tileX += 7 + gEasyChatStruct->unk8C[i][j];
            }
            else
            {
                UnusedWriteRectCpu((void *)(VRAM + 0x7000), tileX, tileY, gEasyChatMenuCornerTilemap, 0, 0, 9, 2, 9);
                tileX += 7;
            }
            phraseWordIndex++;
        }
        tileY += 2;
    }
}

void EasyChat_DrawEditAreaConfirmation(void)
{
    BasicInitMenuWindow(51);
    switch (gEasyChatStruct->unk9)
    {
    case 4:
        EasyChat_DrawEditAreaConfirmationRows(4, 8);
        break;
    case 5:
        EasyChat_DrawEditAreaConfirmationRows(4, 12);
        break;
    case 0:
        EasyChat_DrawEditAreaConfirmationRows(4, 3);
        break;
    case 1:
        EasyChat_DrawEditAreaConfirmationRows(2, 3);
        break;
    case 2:
        EasyChat_DrawEditAreaConfirmationRows(4, 18);
        break;
    case 3:
        EasyChat_DrawEditAreaConfirmationRows(3, 8);
        break;
    }
    BasicInitMenuWindow(8);
}

void EasyChat_DrawEditAreaConfirmationRows(u16 top, u16 left)
{
    u8 *dest;
    u8 wordIndex;
    u8 column;
    u8 row;
    u16 padding;

    wordIndex = 0;
    for (row = 0; row < gEasyChatStruct->unk84; row++)
    {
        dest = (u8 *)gEasyChatStruct + 0x94A9;
        for (column = 0; column < gEasyChatStruct->unk83; column++)
        {
            if (gEasyChatStruct->unkC[wordIndex] != 0xFFFF)
            {
                dest = HandleAsmUnifiedCleanup(dest, gEasyChatStruct->unkC[wordIndex], 0);
                *dest++ = CHAR_SPACE;
            }
            wordIndex++;
        }

        padding = gEasyChatStruct->unk83 * 9;
        padding -= dest - ((u8 *)gEasyChatStruct + 0x94A9);
        StringFill(dest, CHAR_SPACE, padding);
        Menu_PrintText((u8 *)gEasyChatStruct + 0x94A9, left, top);

        top += 2;
    }
}

void ClearPhraseText(void)
{
    register struct Shared1000 *work asm("r5");
    u16 top, numRows, rowOffset;

    BasicInitMenuWindow(51);
    switch (gEasyChatStruct->unk9)
    {
    case 4:
    case 5:
    case 0:
        top = 4;
        numRows = 2;
        break;
    case 1:
        top = 2;
        numRows = 3;
        break;
    case 2:
        top = 4;
        numRows = 1;
        break;
    case 3:
        top = 3;
        numRows = 1;
        break;
    default:
        return;
    }

    work = gEasyChatStruct;
    StringFill((u8 *)work + 0x94A9, CHAR_SPACE, 30);
    for (rowOffset = 0; rowOffset < numRows; rowOffset++)
    {
        u8 displayRow = top;
        Menu_PrintText((u8 *)work + 0x94A9, 0, displayRow);
        top += 2;
    }

    BasicInitMenuWindow(8);
}

void HandleBasicInitMenuWindowUpdate(void)
{
    u8 character;
    u8 *dst;
    u16 groupIndex;
    u16 charIndex;
    u16 row;

    BasicInitMenuWindow(33);
    if (gEasyChatStruct->unk26 == 0)
    {
        for (row = 0; row < EasyChatCategoryCount; row++)
        {
            CopyEasyChatGroupNameInitialize(EasyChatCategoryBuffer, row);
            HandleMenuPrintTextWait(EasyChatCategoryBuffer, 2, 0xB + row * 2);
        }
    }
    else
    {
        for (row = 0; row < 4; row++)
        {
            character = EasyChatKanaA + row * 5;
            dst = EasyChatCategoryBuffer;
            for (groupIndex = 0; groupIndex < 2; groupIndex++)
            {
                for (charIndex = 0; charIndex < 5; charIndex++)
                    *dst++ = character++;

                *dst++ = CHAR_SPACE;
                character += (row != 3) ? 15 : 18;
            }

            if (row == 0)
            {
                dst[0] = EasyChatKanaYa;
                dst[1] = EasyChatKanaYu;
                dst[2] = EasyChatKanaYo;
                dst[3] = CHAR_SPACE;
                dst[4] = EasyChatKanaWa;
                dst += 5;
            }
            if (row == 1)
            {
                dst[0] = EasyChatKanaSo;
                dst[1] = EasyChatKanaNo;
                dst[2] = EasyChatKanaTa;
                dst += 3;
            }

            while (dst < EasyChatCategoryBuffer + 0x15)
                *dst++ = CHAR_SPACE;
            *dst = EOS;
            HandleMenuPrintTextWait(EasyChatCategoryBuffer, 2, 0xB + row * 2);
        }
    }
}

void SetEasyChatStructInitialize(void)
{
    HandleStateRawEditArea();
    if (gEasyChatStruct->unk26 == 0)
        EasyChatScrollOffset += *(s8 *)((u8 *)gEasyChatStruct + 0x1CE) * 16;
    HandleBasicInitMenuWindowUpdate();
}

void HandleStateRawEditArea(void)
{
    EasyChatScrollOffset = 8;
}

void HandleMenuPrintTextWait(const u8 *text, u16 left, u16 top)
{
    top = (top + 1) & 0x1F;
    Menu_PrintText(text, left, top);
}

void CopyEasyChatGroupNameInitialize(register u8 *dest, u16 row)
{
    u16 column;
    u16 groupIndex = row * 3;
    u16 i;

    for (column = 0; column < 3; column++)
    {
        dest = CopyEasyChatGroupName(dest, gEasyChatStruct->unk2A[row][column], 7);
        groupIndex++;
        if (groupIndex >= gEasyChatStruct->unk28)
        {
            i = (2 - column) * 7;
            while (i--)
                *dest++ = CHAR_SPACE;
            *dest = EOS;
            break;
        }
    }
}

void HandleBasicInitMenuWindowWait(void)
{
    u16 i;

    BasicInitMenuWindow(33);
    for (i = 0; i < 16; i++)
        HandleEasyChatStruct(i);
}

void HandleStringFill(u16 scrollOffset)
{
    u16 i;

    HandleEasyChatStruct(scrollOffset);
    StringFill(gEasyChatStruct->unk9495, CHAR_SPACE, 2);
    if (gEasyChatStruct->unk7D != 0)
    {
        for (i = 0; i < gEasyChatStruct->unk9162[scrollOffset]; i++)
        {
            if (HandleGROUP(gEasyChatStruct->unk9A2A[scrollOffset][i]) == 7)
                BasicInitMenuWindow(34);
            else
                BasicInitMenuWindow(33);
            HandleAsmUnifiedCleanup(gEasyChatStruct->unk9495 + 2,
                gEasyChatStruct->unk9A2A[scrollOffset][i], 7);
            HandleMenuPrintTextWait(gEasyChatStruct->unk9495, i * 9 + 1, 0xB + scrollOffset * 2);
        }
    }
    else
    {
        BasicInitMenuWindow(33);
        for (i = 0; i < gEasyChatStruct->unk9162[scrollOffset]; i++)
        {
            HandleAsmUnifiedCleanup(gEasyChatStruct->unk9495 + 2,
                gEasyChatStruct->unk9A2A[scrollOffset][i], 7);
            HandleMenuPrintTextWait(gEasyChatStruct->unk9495, i * 9 + 1, 0xB + scrollOffset * 2);
        }
    }
}

void HandleEasyChatStruct(u16 a)
{
    HandleMenuPrintTextWait(gEasyChatStruct->unk9529, 1, 0xB + a * 2);
}

void InitEasyChatStruct(void)
{
    u16 r5 = min(gEasyChatStruct->unk9A28, 4);
    u16 i;

    for (i = 0; i < r5; i++)
        HandleStringFill(gEasyChatStruct->unk9A29 + i);
    while (i < 4)
        HandleEasyChatStruct(i++);
}

void InitEasyChatStructInitialize(void)
{
    u16 r4;
    u16 r5;

    if (gEasyChatStruct->unk1C0 > 0)
    {
        r4 = gEasyChatStruct->unk1C0;
        r5 = gEasyChatStruct->unk9A29 + 4;
    }
    else
    {
        r4 = -gEasyChatStruct->unk1C0;
        r5 = gEasyChatStruct->unk9A29 - r4;
    }
    while (--r4 != 0xFFFF)
        HandleStringFill(r5++);
}

void HandleBasicInitMenuWindowFinish(void)
{
    u16 numRows;
    u16 row;
    u16 top;
    u16 i;

    BasicInitMenuWindow(33);
    if (*(s8 *)((u8 *)gEasyChatStruct + 0x1DA) < 0)
    {
        numRows = -*(s8 *)((u8 *)gEasyChatStruct + 0x1DA);
        row = *(s8 *)((u8 *)gEasyChatStruct + 0x1CE) - numRows;
    }
    else
    {
        numRows = *(s8 *)((u8 *)gEasyChatStruct + 0x1DA);
        row = *(s8 *)((u8 *)gEasyChatStruct + 0x1CE) + 4;
    }

    top = 0xB + row * 2;
    for (i = 0; i < numRows; i++)
    {
        CopyEasyChatGroupNameInitialize(EasyChatCategoryBuffer, row);
        HandleMenuPrintTextWait(EasyChatCategoryBuffer, 2, top);
        top += 2;
        row++;
    }
}

void SetEasyChatStructBattleController(u8 a)
{
    gEasyChatStruct->unk1BC =
        (EasyChatScrollOffset + gEasyChatStruct->unk1C0 * 16) & 0xFF;
    gEasyChatStruct->unk1BF =
        (gEasyChatStruct->unk1C0 < 0) ? -a : a;
}

bool8 IsEasyChatStructState(void)
{
    EasyChatScrollOffset = (EasyChatScrollOffset + gEasyChatStruct->unk1BF) & 0xFF;
    return EasyChatScrollOffset == gEasyChatStruct->unk1BC;
}

void EasyChat_LoadMenuCornerTilemap(void)
{
    UnusedWriteRectCpu((void *)(VRAM + 0xD000), 24, 9, (u8 *)gEasyChatStruct + 0x1E0, 24, 9, 6, 3, 30);
}

void SetEasyChatStructBattleGfx(void)
{
    gEasyChatStruct->unkBE = 0;
}

bool8 IsEasyChatStructWait(void)
{
    switch (gEasyChatStruct->unkBE)
    {
    case 0:
        SetEasyChatStructWait();
        gEasyChatStruct->unkBE++;
        // fall through
    case 1:
        if (IsEasyChatStructInitialize() != 0)
        {
            SetEasyChatStructCleanup();
            gEasyChatStruct->unkBE++;
        }
        break;
    case 2:
        if (IsEasyChatStructInitialize() != 0)
        {
            SetEasyChatStructState();
            gEasyChatStruct->unkBE++;
        }
        break;
    case 3:
        if (IsEasyChatStructInitialize() != 0)
            gEasyChatStruct->unkBE++;
        break;
    case 4:
        gEasyChatStruct->unkBE++;
        break;
    case 5:
        return TRUE;
    }
    return FALSE;
}

bool8 IsEasyChatStructUpdate(void)
{
    switch (gEasyChatStruct->unkBE)
    {
    case 0:
        EasyChat_LoadMenuCornerTilemap();
        SetEasyChatStructCallback();
        gEasyChatStruct->unkBE++;
        // fall through
    case 1:
        if (IsEasyChatStructInitialize() != 0)
            gEasyChatStruct->unkBE++;
        break;
    case 2:
        SetEasyChatStructInput();
        gEasyChatStruct->unkBE++;
        // fall through
    case 3:
        if (IsEasyChatStructInitialize() != 0)
            gEasyChatStruct->unkBE++;
        break;
    case 4:
        SetEasyChatStructPrepare();
        gEasyChatStruct->unkBE++;
        // fall through
    case 5:
        if (IsEasyChatStructInitialize() != 0)
            gEasyChatStruct->unkBE++;
        break;
    case 6:
        return TRUE;
    }
    return FALSE;
}

bool8 IsEasyChatStructFinish(void)
{
    switch (gEasyChatStruct->unkBE)
    {
    case 0:
        EasyChat_LoadMenuCornerTilemap();
        SetEasyChatStructInput();
        gEasyChatStruct->unkBE++;
        // fall through
    case 1:
        if (IsEasyChatStructInitialize() != 0)
            return TRUE;
        break;
    }
    return FALSE;
}

bool8 IsEasyChatStructPrepare(void)
{
    switch (gEasyChatStruct->unkBE)
    {
    case 0:
        SetEasyChatStructCleanup();
        gEasyChatStruct->unkBE++;
        // fall through
    case 1:
        if (IsEasyChatStructInitialize() != 0)
            return TRUE;
        break;
    }
    return FALSE;
}

bool8 IsEasyChatStruct(void)
{
    switch (gEasyChatStruct->unkBE)
    {
    case 0:
        EasyChat_LoadMenuCornerTilemap();
        SetEasyChatStructCallback();
        gEasyChatStruct->unkBE++;
        break;
    case 1:
        if (IsEasyChatStructInitialize() != 0)
        {
            SetEasyChatStructMain();
            gEasyChatStruct->unkBE++;
        }
        break;
    case 2:
        InitPlttBufferFaded(1);
        if (IsEasyChatStructInitialize() != 0)
        {
            SetEasyChatStructLastMoves();
            gEasyChatStruct->unkBE++;
        }
        break;
    case 3:
        InitPlttBufferFaded(1);
        if (IsEasyChatStructInitialize() != 0)
            gEasyChatStruct->unkBE++;
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}

bool8 IsEasyChatStructCleanup(void)
{
    switch (gEasyChatStruct->unkBE)
    {
    case 0:
        SetEasyChatStructHISTORY();
        gEasyChatStruct->unkBE++;
        // fall through
    case 1:
        InitPlttBufferFaded(-1);
        if (IsEasyChatStructInitialize() != 0)
        {
            SetEasyChatStructBattleParty();
            gEasyChatStruct->unkBE++;
        }
        break;
    case 2:
        InitPlttBufferFaded(-1);
        if (IsEasyChatStructInitialize() != 0)
        {
            SetEasyChatStructState();
            gEasyChatStruct->unkBE++;
        }
        break;
    case 3:
        if (IsEasyChatStructInitialize() != 0)
            gEasyChatStruct->unkBE++;
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}

bool8 IsEasyChatStructInput(void)
{
    switch (gEasyChatStruct->unkBE)
    {
    case 0:
        SetEasyChatStructInitSingle();
        gEasyChatStruct->unkBE++;
        // fall through
    case 1:
        if (IsEasyChatStructInitialize() != 0)
            gEasyChatStruct->unkBE++;
        break;
    case 2:
        SetEasyChatStructLinkOpponent();
        return TRUE;
    }
    return FALSE;
}

bool8 IsEasyChatStructInitialize(void)
{
    u16 i;

    if (gEasyChatStruct->unkC4 != 0)
    {
        for (i = 0; i < gEasyChatStruct->unkC2; i++)
        {
            HandleStateStateCopyWord(gEasyChatStruct->unkC8[i]);
            HandleStateEasyChat(&gEasyChatStruct->unk148[i]);
        }
        gEasyChatStruct->unkBC = 1;
        gEasyChatStruct->unkC4--;
        return FALSE;
    }
    return TRUE;
}

void SetEasyChatStructWait(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 13, 14, 13, 15, -2, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 0, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[1], 12, 14, 12, 15, 0, 0, 2, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[1], 30, 0, -2, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[2], 13, 15, 13, 16, -2, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[2], 0, 9, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[3], 12, 15, 12, 16, 0, 0, 2, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[3], 30, 9, -2, 0, gEasyChatStruct->unk6C8, 30);

    gEasyChatStruct->unkC2 = 4;
    gEasyChatStruct->unkC4 = 6;
}

void SetEasyChatStructPrepare(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 1, 14, 13, 15, 2, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 0, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[1], 12, 14, 24, 15, 0, 0, -2, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[1], 18, 0, 2, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[2], 1, 15, 13, 16, 2, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[2], 0, 9, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[3], 12, 15, 24, 16, 0, 0, -2, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[3], 18, 9, 2, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[4], 1, 14, 1, 15, 0, 0, 2, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[4], 1, 14, 0, 0, gEasyChatStruct->unk1C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[5], 24, 14, 24, 15, -2, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[5], 24, 14, -2, 0, gEasyChatStruct->unk1C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[6], 1, 15, 1, 16, 0, 0, 2, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[6], 1, 15, 0, 0, gEasyChatStruct->unk1C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[7], 24, 15, 24, 16, -2, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[7], 24, 15, -2, 0, gEasyChatStruct->unk1C8, 30);

    gEasyChatStruct->unkC2 = 8;
    gEasyChatStruct->unkC4 = 6;
}

void SetEasyChatStructCleanup(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 1, 14, 13, 15, 0, -1, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 0, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[1], 12, 14, 24, 15, 0, -1, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[1], 18, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[2], 1, 15, 13, 16, 0, 0, 0, 1);
    HandleStateBattleParty(&gEasyChatStruct->unk148[2], 0, 9, 0, -1, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[3], 12, 15, 24, 16, 0, 0, 0, 1);
    HandleStateBattleParty(&gEasyChatStruct->unk148[3], 18, 9, 0, -1, gEasyChatStruct->unk6C8, 30);

    gEasyChatStruct->unkC2 = 4;
    gEasyChatStruct->unkC4 = 4;
}

void SetEasyChatStructInput(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 1, 10, 13, 15, 0, 1, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 0, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[1], 12, 10, 24, 15, 0, 1, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[1], 18, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[2], 1, 15, 13, 20, 0, 0, 0, -1);
    HandleStateBattleParty(&gEasyChatStruct->unk148[2], 0, 5, 0, 1, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[3], 12, 15, 24, 20, 0, 0, 0, -1);
    HandleStateBattleParty(&gEasyChatStruct->unk148[3], 18, 5, 0, 1, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[4], 1, 10, 24, 10, 0, 0, 0, 1);
    HandleStateBattleParty(&gEasyChatStruct->unk148[4], 1, 10, 0, 0, gEasyChatStruct->unk1C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[5], 1, 20, 24, 20, 0, -1, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[5], 1, 20, 0, -1, gEasyChatStruct->unk1C8, 30);

    gEasyChatStruct->unkC2 = 6;
    gEasyChatStruct->unkC4 = 4;
}

void SetEasyChatStructState(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 24, 12, 25, 20, 0, 0, 1, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 5, 0, -1, 0, gEasyChatStruct->unkE18, 6);

    gEasyChatStruct->unkC2 = 1;
    gEasyChatStruct->unkC4 = 5;
}

void SetEasyChatStructCallback(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 24, 12, 30, 20, 0, 0, -1, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 0, 0, 1, 0, gEasyChatStruct->unkE18, 6);

    HandleStateHISTORY(gEasyChatStruct->unkC8[1], 30, 12, 31, 20, -1, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[1], 30, 12, -1, 0, gEasyChatStruct->unk1C8, 30);

    gEasyChatStruct->unkC2 = 2;
    gEasyChatStruct->unkC4 = 6;
}

void SetEasyChatStructMain(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 12, 10, 24, 20, 0, 0, 1, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 18, 0, -1, 0, gEasyChatStruct->unk6C8, 30);

    gEasyChatStruct->unkC2 = 1;
    gEasyChatStruct->unkC4 = 5;
}

void SetEasyChatStructLastMoves(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 0, 10, 30, 20, 0, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 0, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    gEasyChatStruct->unkC2 = 1;
    gEasyChatStruct->unkC4 = 1;
}

void SetEasyChatStructHISTORY(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 0, 10, 2, 20, 1, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 0, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[1], 28, 10, 30, 20, 0, 0, -1, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[1], 28, 0, 1, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[2], 0, 10, 0, 20, 0, 0, 1, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[2], 0, 10, 0, 0, gEasyChatStruct->unk1C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[3], 30, 10, 30, 20, -1, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[3], 30, 10, -1, 0, gEasyChatStruct->unk1C8, 30);

    gEasyChatStruct->unkC2 = 4;
    gEasyChatStruct->unkC4 = 1;
}

void SetEasyChatStructBattleParty(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 22, 10, 29, 20, 0, 0, -1, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 23, 0, 1, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[1], 29, 10, 29, 20, -1, 0, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[1], 29, 10, -1, 0, gEasyChatStruct->unk1C8, 30);

    gEasyChatStruct->unkC2 = 2;
    gEasyChatStruct->unkC4 = 5;
}

void SetEasyChatStructInitSingle(void)
{
    HandleStateHISTORY(gEasyChatStruct->unkC8[0], 0, 10, 30, 15, 0, 1, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[0], 0, 0, 0, 0, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[1], 0, 15, 30, 20, 0, 0, 0, -1);
    HandleStateBattleParty(&gEasyChatStruct->unk148[1], 0, 5, 0, 1, gEasyChatStruct->unk6C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[2], 0, 10, 30, 10, 0, 0, 0, 1);
    HandleStateBattleParty(&gEasyChatStruct->unk148[2], 0, 10, 0, 0, gEasyChatStruct->unk1C8, 30);

    HandleStateHISTORY(gEasyChatStruct->unkC8[3], 0, 20, 30, 20, 0, -1, 0, 0);
    HandleStateBattleParty(&gEasyChatStruct->unk148[3], 0, 20, 0, -1, gEasyChatStruct->unk1C8, 30);

    gEasyChatStruct->unkC2 = 4;
    gEasyChatStruct->unkC4 = 5;
}

void HandleStateHISTORY(u16 *a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u16 h, u16 i)
{
    a[0] = b;
    a[1] = d;
    a[2] = c;
    a[3] = e;
    a[4] = f;
    a[5] = h;
    a[6] = g;
    a[7] = i;
}

void HandleStateStateCopyWord(u16 *a)
{
    a[0] += a[4];
    a[1] += a[5];
    a[2] += a[6];
    a[3] += a[7];
}

void HandleStateBattleParty(struct UnknownEasyChatStruct1 *a, u16 b, u16 c, u16 d, u16 e, void *f, u16 g)
{
    a->unk0 = b;
    a->unk2 = c;
    a->unk4 = d;
    a->unk6 = e;
    a->unk8 = f;
    a->unkC = g;
}

void HandleStateEasyChat(struct UnknownEasyChatStruct1 *a)
{
    a->unk0 += a->unk4;
    a->unk2 += a->unk6;
}

void SetEasyChatStructUpdate(void)
{
    u16 i;

    if (gEasyChatStruct->unkBC != 0)
    {
        for (i = 0; i < gEasyChatStruct->unkC2; i++)
            HandleUnusedWriteRectCpu((void *)(VRAM + 0xD000), gEasyChatStruct->unkC8[i], &gEasyChatStruct->unk148[i]);
        gEasyChatStruct->unkBC = 0;
    }
}

void HandleUnusedWriteRectCpu(void *a, u16 *b, struct UnknownEasyChatStruct1 *c)
{
    s16 r6 = b[1] - b[0];
    s16 r5 = b[3] - b[2];

    if (r6 > 0 && r5 > 0)
        UnusedWriteRectCpu(a, b[0], b[2], c->unk8, c->unk0, c->unk2, r6, r5, c->unkC);
}

void FillEasyChatTilemapRectInitialize(void *tilemap, u16 *bounds)
{
    s16 width = bounds[1] - bounds[0];
    s16 height = bounds[3] - bounds[2];

    if (width > 0 && height > 0)
        FillEasyChatTilemapRect(tilemap, bounds[0], bounds[2], width, height);
}

u8 *CopyEasyChatGroupName(u8 *dest, u8 groupId, int minWidth)
{
    u16 width = (u16)minWidth;
    u8 *end = StringCopy(dest, gEasyChatGroupNames[groupId]);
    u16 nameLength = (u16)(end - dest);

    while (nameLength < width)
    {
        *end++ = CHAR_SPACE;
        nameLength++;
    }
    *end = EOS;
    return end;
}

static u16 HandleRandomInitialize(void);
static u16 HandleSpeciesToNationalPokedex(void);

bool8 IsEasyChatGroupUnlocked(u8 group)
{
    switch (group)
    {
    case EC_GROUP_TRENDY_SAYING:
        return FlagGet(FLAG_SYS_HIPSTER_MEET);
    case EC_GROUP_EVENTS:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        return FlagGet(FLAG_SYS_GAME_CLEAR);
    case EC_GROUP_POKEMON_2:
        return GetIsNationalPokedexEnabled();
    default:
        return TRUE;
    }
}

static UNUSED u8 IsEasyChatWordEnabled(u8 group, u16 word)
{
    switch (group)
    {
    case EC_GROUP_TRENDY_SAYING:
        if (gEasyChatStruct->unk40[2][11 + group] == 0)
            return FALSE;
        return InitSaveBlockUpdate(word);
    case EC_GROUP_POKEMON_1:
        return GetSetPokedexFlag(SpeciesToNationalPokedexNum(word), 0);
    case EC_GROUP_EVENTS:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        if (gEasyChatStruct->unk40[2][11 + group] == 0)
            return FALSE;
        return TRUE;
    case EC_GROUP_POKEMON_2:
        return GetIsNationalPokedexEnabled();
    default:
        return TRUE;
    }
}

u16 GetHoennPokedexCountInitialize(u8 group)
{
    switch (group)
    {
    case EC_GROUP_POKEMON_1:
        return GetHoennPokedexCount(0);
    case EC_GROUP_TRENDY_SAYING:
        return HandleState();
    default:
        if (IsEasyChatGroupUnlocked(group))
            return gEasyChatGroupSizes[group];
        return FALSE;
    }
}

#ifdef NONMATCHING
void HandleAsmUnifiedWait(void)
{
    u16 i;

    for (i = 0; i < EC_NUM_GROUPS; i++)
        gEasyChatStruct->wordSortCounts[i] = 0;

    for (i = 0; i < EC_NUM_ALPHABET_GROUPS; i++)
    {
        u16 wordListIndex = gEasyChatGroupOrders[i];
        u16 nextLetterWordIndex = gEasyChatGroupOrders[i + 1];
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

                word = gEasyChatStruct->wordSortCounts[group]++;
                if (isDuplicate && hasUnlockedWord)
                    continue;

                if (group == EC_GROUP_POKEMON_1
                 || group == EC_GROUP_POKEMON_2
                 || group == EC_GROUP_MOVE_1
                 || group == EC_GROUP_MOVE_2)
                    word = ((const u16 *)gEasyChatGroupWords[group])[word];

                if (IsEasyChatWordEnabled(group, word))
                {
                    gEasyChatStruct->unlockedAlphabetWords[i][index++] = EC_WORD(group, word);
                    hasUnlockedWord = TRUE;
                }
            }
        }
        gEasyChatStruct->numUnlockedAlphabetWords[i] = index;
    }
}
#else
NAKED
void HandleAsmUnifiedWait(void)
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
        "	.word gEasyChatStruct\n"
        "	.word 0x00000E7C\n"
        "	.word 0x000038D8\n"
        "	.word gEasyChatGroupOrders\n"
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
        "	bl	IsEasyChatWordEnabled\n"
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
        "	bl	IsEasyChatWordEnabled\n"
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
        "	.word gEasyChatStruct\n"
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
        "	bl	IsEasyChatWordEnabled\n"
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
        "	.word gEasyChatStruct\n"
        "	.word 0x00000E7C\n"
        "	.word 0x000001FF\n"
        "	.word 0x0000FFFF\n"
        "	.word 0x000038D8\n"
        "	.word 0x00000EA8\n"
        ".L_easy_chat_asm_367:\n"
    );
}
#endif

// loads strings of all easy chat words except for the species and move names.
void LoadEasyChatStrings(void)
{
    u16 group;
    u16 index;

    for (group = 0; group <= EC_GROUP_POKEMON_2; group++)
    {
        if (group != EC_GROUP_POKEMON_1
         && group != EC_GROUP_POKEMON_2
         && group != EC_GROUP_MOVE_1
         && group != EC_GROUP_MOVE_2)
        {
            const u8 *wordText = gEasyChatGroupWords[group];

            index = 0;
            while (*wordText != EOS)
            {
                gEasyChatStruct->ecWordStrings[group][index] = wordText;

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
void HandleAsmUnifiedPrepare(void)
{
    u16 row;
    u16 column;
    u16 wordIndex;

    if (gEasyChatStruct->unk26 == 0)
    {
        u16 group = gEasyChatStruct->unk1B8;

        gEasyChatStruct->unk4178[group] = 0;
        row = 0;
        column = 0;

        if (group == EC_GROUP_POKEMON_1
         || group == EC_GROUP_POKEMON_2
         || group == EC_GROUP_MOVE_1
         || group == EC_GROUP_MOVE_2)
        {
            const u16 *words = (const u16 *)gEasyChatGroupWords[group];

            for (wordIndex = 0; wordIndex < gEasyChatGroupSizes[group]; wordIndex++)
            {
                if (IsEasyChatWordEnabled(group, words[wordIndex]))
                {
                    gEasyChatStruct->unk9A2A[row][column] = ((group & 0x7F) << 9) | (words[wordIndex] & 0x1FF);
                    gEasyChatStruct->unk4178[group]++;
                    if (++column > 2)
                    {
                        column = 0;
                        row++;
                    }
                }
            }
        }
        else
        {
            for (wordIndex = 0; wordIndex < gEasyChatGroupSizes[group]; wordIndex++)
            {
                if (IsEasyChatWordEnabled(group, wordIndex))
                {
                    gEasyChatStruct->unk9A2A[row][column] = ((group & 0x7F) << 9) | (wordIndex & 0x1FF);
                    gEasyChatStruct->unk4178[group]++;
                    if (++column > 2)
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
        u8 group = gEasyChatStruct->unk1B8;
        u16 row = 0;
        u16 column = 0;
        u16 wordIndex;

        for (wordIndex = 0; wordIndex < gEasyChatStruct->numUnlockedAlphabetWords[group]; wordIndex++)
        {
            gEasyChatStruct->unk9A2A[row][column] = gEasyChatStruct->unlockedAlphabetWords[group][wordIndex];
            if (++column > 2)
            {
                column = 0;
                row++;
            }
        }
    }
}
#else
NAKED
void HandleAsmUnifiedPrepare(void)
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
        "	bl	IsEasyChatWordEnabled\n"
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
        "	.word gEasyChatStruct\n"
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
        "	bl	IsEasyChatWordEnabled\n"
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

#ifdef NONMATCHING
u8 *HandleAsmUnifiedCleanup(u8 *dest, u16 easyChatWord, u16 c)
{
    u8 *wordText;

    if (IsEasyChatGroupWords(easyChatWord))
    {
        wordText = StringCopy(dest, gEasyChatUnusedTrailingText);
    }
    else if (easyChatWord == 0xFFFF)
    {
        wordText = dest;
        wordText[0] = EOS;  // Why? It's going to get overwritten.
    }
    else
    {
        u16 group = EC_GROUP(easyChatWord);
        u16 index = EC_INDEX(easyChatWord);

        switch (group)
        {
        case EC_GROUP_POKEMON_1:
        case EC_GROUP_POKEMON_2:
            wordText = StringCopy(dest, gSpeciesNames[index]);
            break;
        case EC_GROUP_MOVE_1:
        case EC_GROUP_MOVE_2:
            wordText = StringCopy(dest, gMoveNames[index]);
            break;
        default:
            wordText = StringCopy(dest, gEasyChatStruct->ecWordStrings[group][index]);
            break;
        }
    }

    wordText[0] = EXT_CTRL_CODE_BEGIN;
    wordText[1] = 0x13;
    wordText[2] = c * 8;
    wordText += 3;

    *wordText = EOS;

    return wordText;
}
#else
NAKED
u8 *HandleAsmUnifiedCleanup(u8 *dest, u16 easyChatWord, u16 c)
{
    asm_unified(
        ".L_easy_chat_asm_608:\n"
        "	push	{r4, r5, r6, r7, lr}\n"
        ".L_easy_chat_asm_609:\n"
        "	mov	r7, r8\n"
        ".L_easy_chat_asm_610:\n"
        "	push	{r7}\n"
        ".L_easy_chat_asm_611:\n"
        "	adds	r5, r0, #0\n"
        ".L_easy_chat_asm_612:\n"
        "	lsls	r6, r1, #16\n"
        ".L_easy_chat_asm_613:\n"
        "	lsrs	r4, r6, #16\n"
        ".L_easy_chat_asm_614:\n"
        "	mov	r8, r4\n"
        ".L_easy_chat_asm_615:\n"
        "	lsls	r2, r2, #16\n"
        ".L_easy_chat_asm_616:\n"
        "	lsrs	r7, r2, #16\n"
        ".L_easy_chat_asm_617:\n"
        "	adds	r0, r4, #0\n"
        ".L_easy_chat_asm_618:\n"
        "	bl	IsEasyChatGroupWords\n"
        ".L_easy_chat_asm_619:\n"
        "	lsls	r0, r0, #24\n"
        ".L_easy_chat_asm_620:\n"
        "	cmp	r0, #0\n"
        ".L_easy_chat_asm_621:\n"
        "	beq.n	.L_easy_chat_asm_626\n"
        ".L_easy_chat_asm_622:\n"
        "	ldr	r1, [pc, #8]\n"
        ".L_easy_chat_asm_623:\n"
        "	adds	r0, r5, #0\n"
        ".L_easy_chat_asm_624:\n"
        "	bl	StringCopy\n"
        ".L_easy_chat_asm_625:\n"
        "	b.n	.L_easy_chat_asm_686\n"
        "	.word gEasyChatUnusedTrailingText\n"
        ".L_easy_chat_asm_626:\n"
        "	ldr	r0, [pc, #12]\n"
        ".L_easy_chat_asm_627:\n"
        "	cmp	r4, r0\n"
        ".L_easy_chat_asm_628:\n"
        "	bne.n	.L_easy_chat_asm_634\n"
        ".L_easy_chat_asm_629:\n"
        "	movs	r0, #255\n"
        ".L_easy_chat_asm_630:\n"
        "	strb	r0, [r5, #0]\n"
        ".L_easy_chat_asm_631:\n"
        "	adds	r0, r5, #0\n"
        ".L_easy_chat_asm_632:\n"
        "	b.n	.L_easy_chat_asm_686\n"
        ".L_easy_chat_asm_633:\n"
        "	movs	r0, r0\n"
        "	.word 0x0000FFFF\n"
        ".L_easy_chat_asm_634:\n"
        "	lsrs	r2, r6, #25\n"
        ".L_easy_chat_asm_635:\n"
        "	ldr	r3, [pc, #20]\n"
        ".L_easy_chat_asm_636:\n"
        "	mov	r0, r8\n"
        ".L_easy_chat_asm_637:\n"
        "	ands	r3, r0\n"
        ".L_easy_chat_asm_638:\n"
        "	cmp	r2, #19\n"
        ".L_easy_chat_asm_639:\n"
        "	bgt.n	.L_easy_chat_asm_646\n"
        ".L_easy_chat_asm_640:\n"
        "	cmp	r2, #18\n"
        ".L_easy_chat_asm_641:\n"
        "	bge.n	.L_easy_chat_asm_654\n"
        ".L_easy_chat_asm_642:\n"
        "	cmp	r2, #0\n"
        ".L_easy_chat_asm_643:\n"
        "	beq.n	.L_easy_chat_asm_648\n"
        ".L_easy_chat_asm_644:\n"
        "	b.n	.L_easy_chat_asm_658\n"
        ".L_easy_chat_asm_645:\n"
        "	movs	r0, r0\n"
        "	.word 0x000001FF\n"
        ".L_easy_chat_asm_646:\n"
        "	cmp	r2, #21\n"
        ".L_easy_chat_asm_647:\n"
        "	bne.n	.L_easy_chat_asm_658\n"
        ".L_easy_chat_asm_648:\n"
        "	lsls	r1, r3, #1\n"
        ".L_easy_chat_asm_649:\n"
        "	adds	r1, r1, r3\n"
        ".L_easy_chat_asm_650:\n"
        "	lsls	r1, r1, #1\n"
        ".L_easy_chat_asm_651:\n"
        "	ldr	r0, [pc, #4]\n"
        ".L_easy_chat_asm_652:\n"
        "	adds	r1, r1, r0\n"
        ".L_easy_chat_asm_653:\n"
        "	b.n	.L_easy_chat_asm_667\n"
        "	.word gSpeciesNames\n"
        ".L_easy_chat_asm_654:\n"
        "	lsls	r1, r3, #3\n"
        ".L_easy_chat_asm_655:\n"
        "	ldr	r0, [pc, #4]\n"
        ".L_easy_chat_asm_656:\n"
        "	adds	r1, r1, r0\n"
        ".L_easy_chat_asm_657:\n"
        "	b.n	.L_easy_chat_asm_667\n"
        "	.word gMoveNames\n"
        ".L_easy_chat_asm_658:\n"
        "	ldr	r0, [pc, #64]\n"
        ".L_easy_chat_asm_659:\n"
        "	ldr	r0, [r0, #0]\n"
        ".L_easy_chat_asm_660:\n"
        "	lsls	r1, r3, #2\n"
        ".L_easy_chat_asm_661:\n"
        "	lsls	r2, r2, #10\n"
        ".L_easy_chat_asm_662:\n"
        "	adds	r1, r1, r2\n"
        ".L_easy_chat_asm_663:\n"
        "	ldr	r2, [pc, #60]\n"
        ".L_easy_chat_asm_664:\n"
        "	adds	r0, r0, r2\n"
        ".L_easy_chat_asm_665:\n"
        "	adds	r0, r0, r1\n"
        ".L_easy_chat_asm_666:\n"
        "	ldr	r1, [r0, #0]\n"
        ".L_easy_chat_asm_667:\n"
        "	adds	r0, r5, #0\n"
        ".L_easy_chat_asm_668:\n"
        "	bl	StringCopy\n"
        ".L_easy_chat_asm_669:\n"
        "	adds	r1, r0, #0\n"
        ".L_easy_chat_asm_670:\n"
        "	subs	r0, r1, r5\n"
        ".L_easy_chat_asm_671:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_672:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_673:\n"
        "	cmp	r0, r7\n"
        ".L_easy_chat_asm_674:\n"
        "	bcs.n	.L_easy_chat_asm_683\n"
        ".L_easy_chat_asm_675:\n"
        "	movs	r2, #0\n"
        ".L_easy_chat_asm_676:\n"
        "	strb	r2, [r1, #0]\n"
        ".L_easy_chat_asm_677:\n"
        "	adds	r1, #1\n"
        ".L_easy_chat_asm_678:\n"
        "	adds	r0, #1\n"
        ".L_easy_chat_asm_679:\n"
        "	lsls	r0, r0, #16\n"
        ".L_easy_chat_asm_680:\n"
        "	lsrs	r0, r0, #16\n"
        ".L_easy_chat_asm_681:\n"
        "	cmp	r0, r7\n"
        ".L_easy_chat_asm_682:\n"
        "	bcc.n	.L_easy_chat_asm_676\n"
        ".L_easy_chat_asm_683:\n"
        "	movs	r0, #255\n"
        ".L_easy_chat_asm_684:\n"
        "	strb	r0, [r1, #0]\n"
        ".L_easy_chat_asm_685:\n"
        "	adds	r0, r1, #0\n"
        ".L_easy_chat_asm_686:\n"
        "	pop	{r3}\n"
        ".L_easy_chat_asm_687:\n"
        "	mov	r8, r3\n"
        ".L_easy_chat_asm_688:\n"
        "	pop	{r4, r5, r6, r7}\n"
        ".L_easy_chat_asm_689:\n"
        "	pop	{r1}\n"
        ".L_easy_chat_asm_690:\n"
        "	bx	r1\n"
        "	.word gEasyChatStruct\n"
        "	.word 0x00003960\n"
    );
}
#endif

u16 HandleGROUP(u16 word)
{
    const u8 *wordText;
    u16 length;

    if (IsEasyChatGroupWords(word))
    {
        return StringLength(gEasyChatUnusedTrailingText);
    }
    else if (word == 0xFFFF)
    {
        return 0;
    }
    else
    {
        u16 group = EC_GROUP(word);
        u16 index = EC_INDEX(word);

        switch (group)
        {
        case EC_GROUP_POKEMON_1:
        case EC_GROUP_POKEMON_2:
            wordText = gSpeciesNames[index];
            break;
        case EC_GROUP_MOVE_1:
        case EC_GROUP_MOVE_2:
            wordText = gMoveNames[index];
            break;
        default:
            wordText = gEasyChatStruct->ecWordStrings[group][index];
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

bool8 IsEasyChatGroupWords(u16 word)
{
    const u16 *r4;
    u16 i;

    if (word == 0xFFFF)
    {
        return FALSE;
    }
    else
    {
        u16 group = EC_GROUP(word);
        u16 index = EC_INDEX(word);

        if (group <= EC_GROUP_POKEMON_2)
        {
            switch (group)
            {
            case EC_GROUP_POKEMON_1:
            case EC_GROUP_POKEMON_2:
            case EC_GROUP_MOVE_1:
            case EC_GROUP_MOVE_2:
                r4 = (u16 *)gEasyChatGroupWords[group];
                for (i = 0; i < gEasyChatGroupSizes[group]; i++)
                {
                    if (index == r4[i])
                        return FALSE;
                }
                break;
            default:
                if (index < gEasyChatGroupSizes[group])
                    return FALSE;
                break;
            }
        }
        return TRUE;
    }
}

// returns the end of the destination buffer text
u8 *EasyChat_GetWordText(u8 *dst, u16 word)
{
    u16 group;
    u16 wordIndex;
    const u8 *src;
    u16 i;

    if (IsEasyChatGroupWords(word))
        return StringCopy(dst, gEasyChatUnusedTrailingText);

    if (word == 0xFFFF)
    {
        *dst = EOS;
        return dst;
    }
    else
    {
        group = EC_GROUP(word);
        wordIndex = EC_INDEX(word);
        switch (group)
        {
        case EC_GROUP_POKEMON_1: // 0
        case EC_GROUP_POKEMON_2: // 21
            dst = StringCopy(dst, gSpeciesNames[wordIndex]);
            break;
        case EC_GROUP_MOVE_1: // 18
        case EC_GROUP_MOVE_2: // 19
            dst = StringCopy(dst, gMoveNames[wordIndex]);
            break;
        default:
            src = gEasyChatGroupWords[group];
            for (i = wordIndex - 1; i != 0xFFFF; i--)
            {
                while (*src++ != EOS)
                    ;
            }
            dst = StringCopy(dst, src);
            break;
        }
        *dst = EOS;
        return dst;
    }
}

u8 *ConvertEasyChatWordsToString(u8 *dst, u16 *words, u16 arg2, u16 arg3)
{
    u16 i;
    u16 n;

    const u16 i1 = arg2 - 1;

    for (i = 0; i < arg3; i++)
    {
        u16 word;

        for (n = 0; n < i1; n++)
        {
            dst = EasyChat_GetWordText(dst, words[0]);

            if (words[0] != 0xFFFF)
            {
                dst[0] = CHAR_SPACE;
                dst++;
            }

            words++;
        }

        word = words[0];
        words++;
        dst = EasyChat_GetWordText(dst, word);

        dst[0] = CHAR_NEWLINE;
        dst++;
    }

    dst--;
    dst[0] = EOS;

    return dst;
}

u16 EasyChat_GetWordTextLength(u16 arg0)
{
    const u8 *chars;
    u16 i;
    u16 length;
    int group, word;

    if (arg0 == 0xFFFF)
        return 0;

    group = EC_GROUP(arg0);
    word = EC_INDEX(arg0);
    switch (group)
    {
    case EC_GROUP_POKEMON_1: // 0
    case EC_GROUP_POKEMON_2: // 21
        chars = gSpeciesNames[word];
        break;
    case EC_GROUP_MOVE_1: // 18
    case EC_GROUP_MOVE_2: // 19
        chars = gMoveNames[word];
        break;
    default:
        chars = gEasyChatGroupWords[group];
        for (i = word - 1; i != 0xFFFF; i--)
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

#ifdef NONMATCHING
bool8 IsTionEasyChat(u16 *words, u16 arg1, u16 arg2, u16 arg3)
{
    u16 i;
    u16 n;

    const u16 i1 = arg2 - 1;

    for (i = 0; i < arg3; i++)
    {
        u16 word;

        for (n = 0; n < i1; n++)
        {
            dst = EasyChat_GetWordText(dst, words[0]);

            if (words[0] != 0xFFFF)
            {
                dst[0] = CHAR_SPACE;
                dst++;
            }

            words++;
        }

        word = words[0];
        words++;
        dst = EasyChat_GetWordText(dst, word);

        // Only difference with ConvertEasyChatWordsToString
        dst[0] = (i == 0) ? CHAR_NEWLINE : CHAR_PROMPT_SCROLL;
        dst++;
    }

    dst--;
    dst[0] = EOS;

    return dst;
}
#else
NAKED
bool8 IsTionEasyChat(u16 *words, u16 arg1, u16 arg2, u16 arg3)
{
    asm_unified(
        ".L_easy_chat_asm_691:\n"

        "	push	{r4, r5, r6, r7, lr}\n"

        ".L_easy_chat_asm_692:\n"

        "	mov	r7, r9\n"

        ".L_easy_chat_asm_693:\n"

        "	mov	r6, r8\n"

        ".L_easy_chat_asm_694:\n"

        "	push	{r6, r7}\n"

        ".L_easy_chat_asm_695:\n"

        "	sub	sp, #4\n"

        ".L_easy_chat_asm_696:\n"

        "	adds	r6, r0, #0\n"

        ".L_easy_chat_asm_697:\n"

        "	lsls	r1, r1, #24\n"

        ".L_easy_chat_asm_698:\n"

        "	lsrs	r1, r1, #24\n"

        ".L_easy_chat_asm_699:\n"

        "	lsls	r2, r2, #24\n"

        ".L_easy_chat_asm_700:\n"

        "	lsrs	r2, r2, #24\n"

        ".L_easy_chat_asm_701:\n"

        "	mov	r8, r2\n"

        ".L_easy_chat_asm_702:\n"

        "	lsls	r3, r3, #16\n"

        ".L_easy_chat_asm_703:\n"

        "	lsrs	r3, r3, #16\n"

        ".L_easy_chat_asm_704:\n"

        "	mov	r9, r3\n"

        ".L_easy_chat_asm_705:\n"

        "	movs	r7, #0\n"

        ".L_easy_chat_asm_706:\n"

        "	cmp	r7, r8\n"

        ".L_easy_chat_asm_707:\n"

        "	bcs.n	.L_easy_chat_asm_734\n"

        ".L_easy_chat_asm_708:\n"

        "	movs	r5, #0\n"

        ".L_easy_chat_asm_709:\n"

        "	movs	r4, #0\n"

        ".L_easy_chat_asm_710:\n"

        "	cmp	r5, r1\n"

        ".L_easy_chat_asm_711:\n"

        "	bcs.n	.L_easy_chat_asm_725\n"

        ".L_easy_chat_asm_712:\n"

        "	ldrh	r0, [r6, #0]\n"

        ".L_easy_chat_asm_713:\n"

        "	adds	r6, #2\n"

        ".L_easy_chat_asm_714:\n"

        "	str	r1, [sp, #0]\n"

        ".L_easy_chat_asm_715:\n"

        "	bl	EasyChat_GetWordTextLength\n"

        ".L_easy_chat_asm_716:\n"

        "	adds	r0, r5, r0\n"

        ".L_easy_chat_asm_717:\n"

        "	lsls	r0, r0, #16\n"

        ".L_easy_chat_asm_718:\n"

        "	lsrs	r5, r0, #16\n"

        ".L_easy_chat_asm_719:\n"

        "	adds	r0, r4, #1\n"

        ".L_easy_chat_asm_720:\n"

        "	lsls	r0, r0, #24\n"

        ".L_easy_chat_asm_721:\n"

        "	lsrs	r4, r0, #24\n"

        ".L_easy_chat_asm_722:\n"

        "	ldr	r1, [sp, #0]\n"

        ".L_easy_chat_asm_723:\n"

        "	cmp	r4, r1\n"

        ".L_easy_chat_asm_724:\n"

        "	bcc.n	.L_easy_chat_asm_712\n"

        ".L_easy_chat_asm_725:\n"

        "	cmp	r5, r9\n"

        ".L_easy_chat_asm_726:\n"

        "	bls.n	.L_easy_chat_asm_729\n"

        ".L_easy_chat_asm_727:\n"

        "	movs	r0, #1\n"

        ".L_easy_chat_asm_728:\n"

        "	b.n	.L_easy_chat_asm_735\n"

        ".L_easy_chat_asm_729:\n"

        "	adds	r0, r7, #1\n"

        ".L_easy_chat_asm_730:\n"

        "	lsls	r0, r0, #24\n"

        ".L_easy_chat_asm_731:\n"

        "	lsrs	r7, r0, #24\n"

        ".L_easy_chat_asm_732:\n"

        "	cmp	r7, r8\n"

        ".L_easy_chat_asm_733:\n"

        "	bcc.n	.L_easy_chat_asm_708\n"

        ".L_easy_chat_asm_734:\n"

        "	movs	r0, #0\n"

        ".L_easy_chat_asm_735:\n"

        "	add	sp, #4\n"

        ".L_easy_chat_asm_736:\n"

        "	pop	{r3, r4}\n"

        ".L_easy_chat_asm_737:\n"

        "	mov	r8, r3\n"

        ".L_easy_chat_asm_738:\n"

        "	mov	r9, r4\n"

        ".L_easy_chat_asm_739:\n"

        "	pop	{r4, r5, r6, r7}\n"
        "	pop	{r1}\n"
        "	bx	r1\n"
    );
}
#endif

void EasyChat_ClearTvShowPhrase(u8 arg0, u16 arg1)
{
    u16 *ptr;
    u16 c;

    // FIXME: find actual tv shows used
    switch (arg0)
    {
    case 5:
        c = 6;
        ptr = (u16*)((void *)&gSaveBlock1.tvShows[arg1] + 0x04);
        break;
    case 7:
        c = 2;
        ptr = (u16*)((void *)&gSaveBlock1.tvShows[arg1] + 0x1C);
        break;
    case 8:
        c = 1;
        ptr = (u16*)((void *)&gSaveBlock1.tvShows[arg1] + 0x02);
        break;
    default:
        return;
    }

    c -= 1;
    while (c != 0xFFFF)
    {
        *ptr = -1;
        ptr++;
        c -= 1;
    }
}

void HandleStateStateBattleParty(u16 *arg0, u16 arg1)
{
    u16 i;

    for (i = arg1 - 1; i != 0xFFFF; i--)
    {
        *arg0 = 0xFFFF;
        arg0++;
    }

}

u16 GetRandomEasyChatWordFromGroup(u16 group)
{
    u16 local1 = Random() % gEasyChatGroupSizes[group];

    if (group == EC_GROUP_POKEMON_1
     || group == EC_GROUP_POKEMON_2
     || group == EC_GROUP_MOVE_1
     || group == EC_GROUP_MOVE_2)
    {
        local1 = ((u16 *) gEasyChatGroupWords[group])[local1];
    }

    return ((group & 0x7F) << 9) | (local1 & 0x1FF);
}

u16 HandleStateEasyChatGroup(u16 group)
{
    if (!IsEasyChatGroupUnlocked(group))
        return -1;

    if (group != EC_GROUP_POKEMON_1)
    {
        if (group == EC_GROUP_TRENDY_SAYING)
            return HandleRandomInitialize();
    }
    else
    {
        return HandleSpeciesToNationalPokedex();
    }

    return GetRandomEasyChatWordFromGroup(group);
}

void ShowEasyChatProfile(void)
{
    u16 *words;
    u16 arg1, arg2;

    switch (gSpecialVar_0x8004)
    {
    case 0:
        words = gSaveBlock1.easyChats.unk2B1C;
        arg1 = 2;
        arg2 = 2;
        break;
    case 1:
        words = gSaveBlock1.easyChats.unk2B28;
        if (IsTionEasyChat(gSaveBlock1.easyChats.unk2B28, 3, 2, 20))
        {
            arg1 = 2;
            arg2 = 3;
        }
        else
        {
            arg1 = 3;
            arg2 = 2;
        }
        break;
    case 2:
        words = gSaveBlock1.easyChats.unk2B34;
        arg1 = 3;
        arg2 = 2;
        break;
    case 3:
        words = gSaveBlock1.easyChats.unk2B40;
        arg1 = 3;
        arg2 = 2;
        break;
    default:
        return;
    }

    ConvertEasyChatWordsToString(gStringVar4, words, arg1, arg2);
    ShowFieldAutoScrollMessage(gStringVar4);
}

void BufferRandomHobbyOrLifestyleString(void)
{
    u16 group, local2;

    if (Random() & 1)
        group = EC_GROUP_HOBBIES;
    else
        group = EC_GROUP_LIFESTYLE;

    local2 = HandleStateEasyChatGroup(group);
    EasyChat_GetWordText(gStringVar2, local2);
}

u8 InitSaveBlockUpdate(u8 arg0)
{
    int offset;
    int index;

    index = arg0 / 8;
    offset = arg0 % 8;
    return (gSaveBlock1.unk2D8C[index] >> offset) & 1;
}

void UnlockTrendySaying(u8 arg0)
{
    int offset;
    int index;

    if (arg0 < 33)
    {
        index = arg0 / 8;
        offset = arg0 % 8;
        gSaveBlock1.unk2D8C[index] |= 1 << offset;
    }
}

u8 HandleState(void)
{
    u8 i, count;

    for (i = 0, count = 0; i < 33; i++)
    {
        if (InitSaveBlockUpdate(i))
            count++;
    }
    return count;
}

u16 HandleUnlockTrendySaying(void)
{
    u16 i;
    u16 local1, local2;

    local1 = HandleState();
    if (local1 == 33)
        return -1;

    local2 = Random() % (33 - local1);
    for (i = 0; i < 33; i++)
    {
        if (InitSaveBlockUpdate(i) == 0)
        {
            if (local2 == 0)
            {
                UnlockTrendySaying(i);
                return (i & 0x1FF) | 0x2800;
            }
            local2--;
        }
    }
    return -1;
}

static u16 HandleRandomInitialize(void)
{
    u16 i;
    u16 local1;

    local1 = HandleState();
    if (local1 == 0)
        return -1;

    local1 = Random() % local1;
    for (i = 0; i < 33; i++)
    {
        if (InitSaveBlockUpdate(i))
        {
            if (local1 == 0)
                return (i & 0x1FF) | 0x2800;
            local1--;
        }
    }

    return -1;
}

u8 GetIsNationalPokedexEnabled(void)
{
    return IsNationalPokedexEnabled();
}

static u16 HandleSpeciesToNationalPokedex(void)
{
    u16 *speciesList;
    u16 local1;
    u16 i;
    u8 topsize;

    local1 = GetHoennPokedexCountInitialize(0);

    if (local1 == 0)
        return -1;

    local1 = Random() % local1;
    speciesList = (u16 *)gEasyChatGroupWords[EC_GROUP_POKEMON_1];
    for (i = 0, topsize = gEasyChatGroupSizes[EC_GROUP_POKEMON_1]; i < topsize; i++)
    {
        const u16 dexNum = SpeciesToNationalPokedexNum(*speciesList);
        const u8 local2 = GetSetPokedexFlag(dexNum, 0);

        if (local2)
        {
            if (local1 == 0)
                return *speciesList & 0x1FF;
            local1--;
        }
        speciesList++;
    }
    return -1;
}

#include "data/text/easy_chat/group_words.h"
#include "data/easy_chat/easy_chat_words_by_letter.h"
#include "data/text/easy_chat/group_orders.h"
#include "data/text/easy_chat/group_sizes.h"
#include "data/text/easy_chat/group_name_table.h"
