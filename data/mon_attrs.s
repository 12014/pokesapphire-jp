@ the second big chunk of data

#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"
	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.section .rodata

	.align 2
gPokemon2SpriteImageTable001:: @ 81E7A10
	obj_frame_tiles gSharedMem + 0x8000, 0x800
	obj_frame_tiles gSharedMem + 0x8800, 0x800
	obj_frame_tiles gSharedMem + 0x9000, 0x800
	obj_frame_tiles gSharedMem + 0x9800, 0x800

	.align 2
gPokemon2SpriteImageTable002:: @ 81E7A30
	obj_frame_tiles gSharedMem + 0xA000, 0x800
	obj_frame_tiles gSharedMem + 0xA800, 0x800
	obj_frame_tiles gSharedMem + 0xB000, 0x800
	obj_frame_tiles gSharedMem + 0xB800, 0x800

	.align 2
gPokemon2SpriteImageTable003:: @ 81E7A50
	obj_frame_tiles gSharedMem + 0xC000, 0x800
	obj_frame_tiles gSharedMem + 0xC800, 0x800
	obj_frame_tiles gSharedMem + 0xD000, 0x800
	obj_frame_tiles gSharedMem + 0xD800, 0x800

	.align 2
gPokemon2SpriteImageTable004:: @ 81E7A70
	obj_frame_tiles gSharedMem + 0xE000, 0x800
	obj_frame_tiles gSharedMem + 0xE800, 0x800
	obj_frame_tiles gSharedMem + 0xF000, 0x800
	obj_frame_tiles gSharedMem + 0xF800, 0x800

	.align 2
gMonAttrsSpriteAnim001:: @ 81E7A90
	obj_image_anim_frame 0, 0
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnim002:: @ 81E7A98
	obj_image_anim_frame 3, 0
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAffineAnim001:: @ 81E7AA0
	obj_rot_scal_anim_frame 0x100, 0x100, 0, 0
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim002:: @ 81E7AB0
	obj_rot_scal_anim_frame 0xFF00, 0x100, 0, 0
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim003:: @ 81E7AC0
	obj_rot_scal_anim_frame 0x28, 0x28, 0, 0
	obj_rot_scal_anim_frame 0x12, 0x12, 0, 12
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim004:: @ 81E7AD8
	obj_rot_scal_anim_frame 0xFFFE, 0xFFFE, 0, 18
	obj_rot_scal_anim_frame 0xFFF0, 0xFFF0, 0, 15
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim005:: @ 81E7AF0
	obj_rot_scal_anim_frame 0xA0, 0x100, 0, 0
	obj_rot_scal_anim_frame 0x4, 0x0, 0, 8
	obj_rot_scal_anim_frame 0xFFFC, 0x0, 0, 8
	obj_rot_scal_anim_jump 1

	.align 2
gMonAttrsSpriteAffineAnim006:: @ 81E7B10
	obj_rot_scal_anim_frame 0x2, 0x2, 0, 20
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim007:: @ 81E7B20
	obj_rot_scal_anim_frame 0xFFFE, 0xFFFE, 0, 20
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim008:: @ 81E7B30
	obj_rot_scal_anim_frame 0x100, 0x100, 0, 0
	obj_rot_scal_anim_frame 0xFFF0, 0xFFF0, 0, 9
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim009:: @ 81E7B48
	obj_rot_scal_anim_frame 0x4, 0x4, 0, 63
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim010:: @ 81E7B58
	obj_rot_scal_anim_frame 0x0, 0x0, -3, 5
	obj_rot_scal_anim_frame 0x0, 0x0, 3, 5
	obj_rot_scal_anim_end

	.align 2
gPokemon2SpriteAffineAnimTable001:: @ 81E7B70
	.4byte gMonAttrsSpriteAffineAnim001
	.4byte gMonAttrsSpriteAffineAnim003
	.4byte gMonAttrsSpriteAffineAnim004
	.4byte gMonAttrsSpriteAffineAnim005
	.4byte gMonAttrsSpriteAffineAnim006
	.4byte gMonAttrsSpriteAffineAnim007
	.4byte gMonAttrsSpriteAffineAnim009
	.4byte gMonAttrsSpriteAffineAnim010
	.4byte gMonAttrsSpriteAffineAnim008

	.align 2
gMonAttrsSpriteAffineAnim011:: @ 81E7B94
	obj_rot_scal_anim_frame 0xFFFC, 0xFFFC, 4, 63
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim012:: @ 81E7BA4
	obj_rot_scal_anim_frame 0x0, 0x0, 3, 5
	obj_rot_scal_anim_frame 0x0, 0x0, -3, 5
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim013:: @ 81E7BBC
	obj_rot_scal_anim_frame 0x0, 0x0, -5, 20
	obj_rot_scal_anim_frame 0x0, 0x0, 0, 20
	obj_rot_scal_anim_frame 0x0, 0x0, 5, 20
	obj_rot_scal_anim_end

	.align 2
gMonAttrsSpriteAffineAnim014:: @ 81E7BDC
	obj_rot_scal_anim_frame 0x0, 0x0, 9, 110
	obj_rot_scal_anim_end

	.align 2
gAffineAnims_BattleSpriteOpponentSide:: @ 81E7BEC
	.4byte gMonAttrsSpriteAffineAnim001
	.4byte gMonAttrsSpriteAffineAnim003
	.4byte gMonAttrsSpriteAffineAnim004
	.4byte gMonAttrsSpriteAffineAnim005
	.4byte gMonAttrsSpriteAffineAnim006
	.4byte gMonAttrsSpriteAffineAnim007
	.4byte gMonAttrsSpriteAffineAnim011
	.4byte gMonAttrsSpriteAffineAnim012
	.4byte gMonAttrsSpriteAffineAnim013
	.4byte gMonAttrsSpriteAffineAnim008
	.4byte gMonAttrsSpriteAffineAnim014

	.align 2
gAffineAnims_BattleSpriteContest:: @ 81E7C18
	.4byte gMonAttrsSpriteAffineAnim002
	.4byte gMonAttrsSpriteAffineAnim003
	.4byte gMonAttrsSpriteAffineAnim004
	.4byte gMonAttrsSpriteAffineAnim005
	.4byte gMonAttrsSpriteAffineAnim006
	.4byte gMonAttrsSpriteAffineAnim007
	.4byte gMonAttrsSpriteAffineAnim011
	.4byte gMonAttrsSpriteAffineAnim012
	.4byte gMonAttrsSpriteAffineAnim013
	.4byte gMonAttrsSpriteAffineAnim008
	.4byte gMonAttrsSpriteAffineAnim014

	.align 2
gMonAttrsSpriteAnim003:: @ 81E7C44
	obj_image_anim_frame 0, 0
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnim004:: @ 81E7C4C
	obj_image_anim_frame 1, 0
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnim005:: @ 81E7C54
	obj_image_anim_frame 2, 0
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnim006:: @ 81E7C5C
	obj_image_anim_frame 3, 0
	obj_image_anim_end

	.align 2
gHallOfFameSpriteAnimTable001:: @ 81E7C64
	.4byte gMonAttrsSpriteAnim003
	.4byte gMonAttrsSpriteAnim004
	.4byte gMonAttrsSpriteAnim005
	.4byte gMonAttrsSpriteAnim006

@ 81E7C74
	.include "data/graphics/pokemon/front_pic_coords.inc"

@ 81E8354
	.include "data/graphics/pokemon/front_pic_table.inc"

@ 81E9114
	.include "data/graphics/pokemon/back_pic_coords.inc"

@ 81E97F4
	.include "data/graphics/pokemon/back_pic_table.inc"

@ 81EA5B4
	.include "data/graphics/pokemon/palette_table.inc"

@ 81EB374
	.include "data/graphics/pokemon/shiny_palette_table.inc"

	.align 2
gMonAttrsSpriteAnim007:: @ 81EC134
	obj_image_anim_frame 0, 7
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnim008:: @ 81EC13C
	obj_image_anim_frame 0, 2
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnim009:: @ 81EC144
	obj_image_anim_frame 0, 2
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnimTable001:: @ 81EC14C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable002:: @ 81EC150
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable003:: @ 81EC154
	.4byte gMonAttrsSpriteAnim001
	.4byte gMonAttrsSpriteAnim007

	.align 2
gMonAttrsSpriteAnimTable004:: @ 81EC15C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable005:: @ 81EC160
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable006:: @ 81EC164
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable007:: @ 81EC168
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable008:: @ 81EC16C
	.4byte gMonAttrsSpriteAnim001
	.4byte gMonAttrsSpriteAnim008

	.align 2
gMonAttrsSpriteAnimTable009:: @ 81EC174
	.4byte gMonAttrsSpriteAnim001
	.4byte gMonAttrsSpriteAnim009

	.align 2
gMonAttrsSpriteAnimTable010:: @ 81EC17C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable011:: @ 81EC180
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable012:: @ 81EC184
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable013:: @ 81EC188
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable014:: @ 81EC18C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable015:: @ 81EC190
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable016:: @ 81EC194
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable017:: @ 81EC198
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable018:: @ 81EC19C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable019:: @ 81EC1A0
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable020:: @ 81EC1A4
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable021:: @ 81EC1A8
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable022:: @ 81EC1AC
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable023:: @ 81EC1B0
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable024:: @ 81EC1B4
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable025:: @ 81EC1B8
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable026:: @ 81EC1BC
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable027:: @ 81EC1C0
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable028:: @ 81EC1C4
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable029:: @ 81EC1C8
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable030:: @ 81EC1CC
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable031:: @ 81EC1D0
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable032:: @ 81EC1D4
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable033:: @ 81EC1D8
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable034:: @ 81EC1DC
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable035:: @ 81EC1E0
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable036:: @ 81EC1E4
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable037:: @ 81EC1E8
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable038:: @ 81EC1EC
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable039:: @ 81EC1F0
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable040:: @ 81EC1F4
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable041:: @ 81EC1F8
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable042:: @ 81EC1FC
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable043:: @ 81EC200
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable044:: @ 81EC204
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable045:: @ 81EC208
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable046:: @ 81EC20C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable047:: @ 81EC210
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable048:: @ 81EC214
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable049:: @ 81EC218
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable050:: @ 81EC21C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable051:: @ 81EC220
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable052:: @ 81EC224
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable053:: @ 81EC228
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable054:: @ 81EC22C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable055:: @ 81EC230
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable056:: @ 81EC234
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable057:: @ 81EC238
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable058:: @ 81EC23C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable059:: @ 81EC240
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable060:: @ 81EC244
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable061:: @ 81EC248
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable062:: @ 81EC24C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable063:: @ 81EC250
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable064:: @ 81EC254
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable065:: @ 81EC258
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable066:: @ 81EC25C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable067:: @ 81EC260
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable068:: @ 81EC264
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable069:: @ 81EC268
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable070:: @ 81EC26C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable071:: @ 81EC270
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable072:: @ 81EC274
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable073:: @ 81EC278
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable074:: @ 81EC27C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable075:: @ 81EC280
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable076:: @ 81EC284
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable077:: @ 81EC288
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable078:: @ 81EC28C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable079:: @ 81EC290
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable080:: @ 81EC294
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable081:: @ 81EC298
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable082:: @ 81EC29C
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonAttrsSpriteAnimTable083:: @ 81EC2A0
	.4byte gMonAttrsSpriteAnim001

	.align 2
gMonFrontSpriteAnimTables:: @ 81EC2A4
	.4byte gMonAttrsSpriteAnimTable001
	.4byte gMonAttrsSpriteAnimTable002
	.4byte gMonAttrsSpriteAnimTable003
	.4byte gMonAttrsSpriteAnimTable004
	.4byte gMonAttrsSpriteAnimTable005
	.4byte gMonAttrsSpriteAnimTable006
	.4byte gMonAttrsSpriteAnimTable007
	.4byte gMonAttrsSpriteAnimTable008
	.4byte gMonAttrsSpriteAnimTable009
	.4byte gMonAttrsSpriteAnimTable010
	.4byte gMonAttrsSpriteAnimTable011
	.4byte gMonAttrsSpriteAnimTable012
	.4byte gMonAttrsSpriteAnimTable013
	.4byte gMonAttrsSpriteAnimTable014
	.4byte gMonAttrsSpriteAnimTable015
	.4byte gMonAttrsSpriteAnimTable016
	.4byte gMonAttrsSpriteAnimTable017
	.4byte gMonAttrsSpriteAnimTable018
	.4byte gMonAttrsSpriteAnimTable019
	.4byte gMonAttrsSpriteAnimTable020
	.4byte gMonAttrsSpriteAnimTable021
	.4byte gMonAttrsSpriteAnimTable022
	.4byte gMonAttrsSpriteAnimTable023
	.4byte gMonAttrsSpriteAnimTable024
	.4byte gMonAttrsSpriteAnimTable025
	.4byte gMonAttrsSpriteAnimTable026
	.4byte gMonAttrsSpriteAnimTable027
	.4byte gMonAttrsSpriteAnimTable028
	.4byte gMonAttrsSpriteAnimTable029
	.4byte gMonAttrsSpriteAnimTable030
	.4byte gMonAttrsSpriteAnimTable031
	.4byte gMonAttrsSpriteAnimTable032
	.4byte gMonAttrsSpriteAnimTable033
	.4byte gMonAttrsSpriteAnimTable034
	.4byte gMonAttrsSpriteAnimTable035
	.4byte gMonAttrsSpriteAnimTable036
	.4byte gMonAttrsSpriteAnimTable037
	.4byte gMonAttrsSpriteAnimTable038
	.4byte gMonAttrsSpriteAnimTable039
	.4byte gMonAttrsSpriteAnimTable040
	.4byte gMonAttrsSpriteAnimTable041
	.4byte gMonAttrsSpriteAnimTable042
	.4byte gMonAttrsSpriteAnimTable043
	.4byte gMonAttrsSpriteAnimTable044
	.4byte gMonAttrsSpriteAnimTable045
	.4byte gMonAttrsSpriteAnimTable046
	.4byte gMonAttrsSpriteAnimTable047
	.4byte gMonAttrsSpriteAnimTable048
	.4byte gMonAttrsSpriteAnimTable049
	.4byte gMonAttrsSpriteAnimTable050
	.4byte gMonAttrsSpriteAnimTable051
	.4byte gMonAttrsSpriteAnimTable052
	.4byte gMonAttrsSpriteAnimTable053
	.4byte gMonAttrsSpriteAnimTable054
	.4byte gMonAttrsSpriteAnimTable055
	.4byte gMonAttrsSpriteAnimTable056
	.4byte gMonAttrsSpriteAnimTable057
	.4byte gMonAttrsSpriteAnimTable058
	.4byte gMonAttrsSpriteAnimTable059
	.4byte gMonAttrsSpriteAnimTable060
	.4byte gMonAttrsSpriteAnimTable061
	.4byte gMonAttrsSpriteAnimTable062
	.4byte gMonAttrsSpriteAnimTable063
	.4byte gMonAttrsSpriteAnimTable064
	.4byte gMonAttrsSpriteAnimTable065
	.4byte gMonAttrsSpriteAnimTable066
	.4byte gMonAttrsSpriteAnimTable067
	.4byte gMonAttrsSpriteAnimTable068
	.4byte gMonAttrsSpriteAnimTable069
	.4byte gMonAttrsSpriteAnimTable070
	.4byte gMonAttrsSpriteAnimTable071
	.4byte gMonAttrsSpriteAnimTable072
	.4byte gMonAttrsSpriteAnimTable073
	.4byte gMonAttrsSpriteAnimTable074
	.4byte gMonAttrsSpriteAnimTable075
	.4byte gMonAttrsSpriteAnimTable076
	.4byte gMonAttrsSpriteAnimTable077
	.4byte gMonAttrsSpriteAnimTable078
	.4byte gMonAttrsSpriteAnimTable079
	.4byte gMonAttrsSpriteAnimTable080
	.4byte gMonAttrsSpriteAnimTable081
	.4byte gMonAttrsSpriteAnimTable082
	.4byte gMonAttrsSpriteAnimTable083

@ 81EC3F0
	.include "data/graphics/trainers/front_pic_coords.inc"

@ 81EC53C
	.include "data/graphics/trainers/front_pic_table.inc"

@ 81EC7D4
	.include "data/graphics/trainers/front_pic_palette_table.inc"

	.align 2
gMonAttrsSpriteAnim010:: @ 81ECA6C
	obj_image_anim_frame 0, 24
	obj_image_anim_frame 1, 9
	obj_image_anim_frame 2, 24
	obj_image_anim_frame 0, 9
	obj_image_anim_frame 3, 50
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnim011:: @ 81ECA84
	obj_image_anim_frame 0, 24
	obj_image_anim_frame 1, 9
	obj_image_anim_frame 2, 24
	obj_image_anim_frame 0, 9
	obj_image_anim_frame 3, 50
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnim012:: @ 81ECA9C
	obj_image_anim_frame 0, 24
	obj_image_anim_frame 1, 9
	obj_image_anim_frame 2, 24
	obj_image_anim_frame 0, 9
	obj_image_anim_frame 3, 50
	obj_image_anim_end

	.align 2
gMonAttrsSpriteAnimTable084:: @ 81ECAB4
	.4byte gMonAttrsSpriteAnim002
	.4byte gMonAttrsSpriteAnim010

	.align 2
gMonAttrsSpriteAnimTable085:: @ 81ECABC
	.4byte gMonAttrsSpriteAnim002
	.4byte gMonAttrsSpriteAnim011

	.align 2
gMonAttrsSpriteAnimTable086:: @ 81ECAC4
	.4byte gMonAttrsSpriteAnim002
	.4byte gMonAttrsSpriteAnim012

	.align 2
gMonBackSpriteAnimTables:: @ 81ECACC
	.4byte gMonAttrsSpriteAnimTable084
	.4byte gMonAttrsSpriteAnimTable085
	.4byte gMonAttrsSpriteAnimTable086
