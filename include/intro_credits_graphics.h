#ifndef GUARD_INTRO_CREDITS_GRAPHICS_H
#define GUARD_INTRO_CREDITS_GRAPHICS_H

extern const struct CompressedSpriteSheet sIntroCreditsBrendanSpriteSheet[];
extern const struct CompressedSpriteSheet sIntroCreditsMaySpriteSheet[];
extern const struct CompressedSpriteSheet sIntroCreditsBicycleSpriteSheet[];
extern const struct CompressedSpriteSheet sIntroCreditsLatiosSpriteSheet[];
extern const struct CompressedSpriteSheet sIntroCreditsLatiasSpriteSheet[];
extern const struct SpritePalette sIntroCreditsSpritePalettes[];
extern const struct CompressedSpriteSheet sIntroCreditsMayBikeSpriteSheet[];
extern const struct CompressedSpriteSheet sIntroCreditsBrendanBikeSpriteSheet[];

void load_intro_part2_graphics(u8 a);
void Intro_StateFunc028(u8 a);
void IntroCredits_StateFunc004(u8);
void IntroCredits_StateFunc005(u8);
u8 Intro_StateFunc027(u8 a, u16 b, u16 c, u16 d);
void IntroCredits_StateFunc006(u8);
void CycleSceneryPalette(u8);
u8 intro_create_brendan_sprite(s16 a, s16 b);
u8 intro_create_may_sprite(s16 a, s16 b);
u8 intro_create_latios_sprite(s16 a, s16 b);
u8 intro_create_latias_sprite(s16 a, s16 b);

#endif // GUARD_INTRO_CREDITS_GRAPHICS_H
