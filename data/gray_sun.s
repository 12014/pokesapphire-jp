	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.section .rodata

	.align 2
gGraySunSpriteAnim001:: @ 839309C
	obj_image_anim_frame 0, 3
	obj_image_anim_jump 0

	.align 2
gGraySunSpriteAnimTable001:: @ 83930A4
	.4byte gGraySunSpriteAnim001

	.align 2
gGraySunData001:: @ 83930A8
	spr_template 10283, 10283, gOamData_AffineDouble_ObjNormal_32x16, gGraySunSpriteAnimTable001, NULL, gDummySpriteAffineAnimTable, AnimWeatherBallUp

	.align 2
gGraySunData002:: @ 83930C0
	spr_template 10283, 10283, gOamData_AffineDouble_ObjNormal_32x16, gGraySunSpriteAnimTable001, NULL, gDummySpriteAffineAnimTable, AnimWeatherBallDown
