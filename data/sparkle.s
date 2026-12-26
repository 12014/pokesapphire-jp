	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.section .rodata

	.align 2
gSparkleSpriteAnim001:: @ 83930D8
	obj_image_anim_frame 0, 3
	obj_image_anim_frame 16, 3
	obj_image_anim_frame 32, 3
	obj_image_anim_frame 48, 3
	obj_image_anim_frame 64, 3
	obj_image_anim_end

	.align 2
gSparkleSpriteAnimTable001:: @ 83930F0
	.4byte gSparkleSpriteAnim001

	.align 2
gSparkleData001:: @ 83930F4
	spr_template 10071, 10071, gOamData_AffineDouble_ObjNormal_32x16, gSparkleSpriteAnimTable001, NULL, gDummySpriteAffineAnimTable, AnimSpinningSparkle
