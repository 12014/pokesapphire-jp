	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.section .rodata

	.align 2
gEnemyMonShadowSpriteSheet:: @ 81FAF24
	obj_tiles gEnemyMonShadow_Gfx, 128, 0xD759

	.align 2
gOamData_AffineOff_ObjNormal_32x8:: @ 81FAF2C
	.2byte 0x4000
	.2byte 0x4000
	.2byte 0x0C00

	.align 2
gBattleGfxSfxUtilSpriteTemplate001:: @ 81FAF34
	spr_template 55129, 55039, gOamData_AffineOff_ObjNormal_32x8, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCB_SetInvisible

	.align 2
gMonSpriteGfx_Sprite_ptr:: @ 81FAF4C
	.4byte gSharedMem + 0x8000
	.4byte gSharedMem + 0xA000
	.4byte gSharedMem + 0xC000
	.4byte gSharedMem + 0xE000
