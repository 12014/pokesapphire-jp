//

//

#ifndef POKERUBY_FIELD_EFFECT_OBJECTS_H
#define POKERUBY_FIELD_EFFECT_OBJECTS_H

const struct SpritePalette gFieldEffectObjectPaletteInfo0 = {gFieldEffectObjectPalette0, 0x1004};

const struct SpritePalette gFieldEffectObjectPaletteInfo1 = {gFieldEffectObjectPalette1, 0x1005};

const union AnimCmd sAnim_Shadow[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_Shadow[] = {
    sAnim_Shadow
};

const struct SpriteFrameImage gFieldEffectPicTable_ShadowSmall[] = {
    overworld_frame(gFieldEffectPic_ShadowSmall, 1, 1, 0)
};

const struct SpriteFrameImage gFieldEffectPicTable_ShadowMedium[] = {
    overworld_frame(gFieldEffectPic_ShadowMedium, 2, 1, 0)
};

const struct SpriteFrameImage gFieldEffectPicTable_ShadowLarge[] = {
    overworld_frame(gFieldEffectPic_ShadowLarge, 4, 1, 0)
};

const struct SpriteFrameImage gFieldEffectPicTable_ShadowExtraLarge[] = {
    overworld_frame(gFieldEffectPic_ShadowExtraLarge, 8, 4, 0)
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_ShadowSmall = {0xFFFF, 0xFFFF, &gFieldOamData_8x8, gFieldEffectAnimTable_Shadow, gFieldEffectPicTable_ShadowSmall, gDummySpriteAffineAnimTable, UpdateShadowFieldEffect};

const struct SpriteTemplate gFieldEffectSpriteTemplate_ShadowMedium = {0xFFFF, 0xFFFF, &gFieldOamData_16x8, gFieldEffectAnimTable_Shadow, gFieldEffectPicTable_ShadowMedium, gDummySpriteAffineAnimTable, UpdateShadowFieldEffect};

const struct SpriteTemplate gFieldEffectSpriteTemplate_ShadowLarge = {0xFFFF, 0xFFFF, &gFieldOamData_32x8, gFieldEffectAnimTable_Shadow, gFieldEffectPicTable_ShadowLarge, gDummySpriteAffineAnimTable, UpdateShadowFieldEffect};

const struct SpriteTemplate gFieldEffectSpriteTemplate_ShadowExtraLarge = {0xFFFF, 0xFFFF, &gFieldOamData_64x32, gFieldEffectAnimTable_Shadow, gFieldEffectPicTable_ShadowExtraLarge, gDummySpriteAffineAnimTable, UpdateShadowFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_TallGrass[] = {
    overworld_frame(gFieldEffectPic_TallGrass, 2, 2, 0),
    overworld_frame(gFieldEffectPic_TallGrass, 2, 2, 1),
    overworld_frame(gFieldEffectPic_TallGrass, 2, 2, 2),
    overworld_frame(gFieldEffectPic_TallGrass, 2, 2, 3),
    overworld_frame(gFieldEffectPic_TallGrass, 2, 2, 4)
};

const union AnimCmd sAnim_TallGrass[] = {
    ANIMCMD_FRAME(1, 10),
    ANIMCMD_FRAME(2, 10),
    ANIMCMD_FRAME(3, 10),
    ANIMCMD_FRAME(4, 10),
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_TallGrass[] = {
    sAnim_TallGrass
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_TallGrass = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_TallGrass, gFieldEffectPicTable_TallGrass, gDummySpriteAffineAnimTable, UpdateTallGrassFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_Ripple[] = {
    overworld_frame(gFieldEffectPic_Ripple, 2, 2, 0),
    overworld_frame(gFieldEffectPic_Ripple, 2, 2, 1),
    overworld_frame(gFieldEffectPic_Ripple, 2, 2, 2),
    overworld_frame(gFieldEffectPic_Ripple, 2, 2, 3),
    overworld_frame(gFieldEffectPic_Ripple, 2, 2, 4)
};

const union AnimCmd sAnim_Ripple[] = {
    ANIMCMD_FRAME(0, 12),
    ANIMCMD_FRAME(1, 9),
    ANIMCMD_FRAME(2, 9),
    ANIMCMD_FRAME(3, 9),
    ANIMCMD_FRAME(0, 9),
    ANIMCMD_FRAME(1, 9),
    ANIMCMD_FRAME(2, 11),
    ANIMCMD_FRAME(4, 11),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_Ripple[] = {
    sAnim_Ripple
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Ripple = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_Ripple, gFieldEffectPicTable_Ripple, gDummySpriteAffineAnimTable, WaitFieldEffectSpriteAnim};

const struct SpriteFrameImage gFieldEffectPicTable_Ash[] = {
    overworld_frame(gFieldEffectPic_Ash, 2, 2, 0),
    overworld_frame(gFieldEffectPic_Ash, 2, 2, 1),
    overworld_frame(gFieldEffectPic_Ash, 2, 2, 2),
    overworld_frame(gFieldEffectPic_Ash, 2, 2, 3),
    overworld_frame(gFieldEffectPic_Ash, 2, 2, 4)
};

const union AnimCmd sAnim_Ash[] = {
    ANIMCMD_FRAME(0, 12),
    ANIMCMD_FRAME(1, 12),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 12),
    ANIMCMD_FRAME(4, 12),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_Ash[] = {
    sAnim_Ash
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Ash = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_Ash, gFieldEffectPicTable_Ash, gDummySpriteAffineAnimTable, UpdateAshFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_SurfBlob[] = {
    overworld_frame(gFieldEffectPic_SurfBlob, 4, 4, 0),
    overworld_frame(gFieldEffectPic_SurfBlob, 4, 4, 1),
    overworld_frame(gFieldEffectPic_SurfBlob, 4, 4, 2)
};

const union AnimCmd sSurfBlobAnim_FaceSouth[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_JUMP(0)
};

const union AnimCmd sSurfBlobAnim_FaceNorth[] = {
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_JUMP(0)
};

const union AnimCmd sSurfBlobAnim_FaceWest[] = {
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_JUMP(0)
};

const union AnimCmd sSurfBlobAnim_FaceEast[] = {
    ANIMCMD_FRAME(2, 1, .hFlip = TRUE),
    ANIMCMD_JUMP(0)
};

const union AnimCmd *const gFieldEffectAnimTable_SurfBlob[] = {
    sSurfBlobAnim_FaceSouth,
    sSurfBlobAnim_FaceNorth,
    sSurfBlobAnim_FaceWest,
    sSurfBlobAnim_FaceEast
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_SurfBlob = {0xFFFF, 0xFFFF, &gFieldOamData_32x32, gFieldEffectAnimTable_SurfBlob, gFieldEffectPicTable_SurfBlob, gDummySpriteAffineAnimTable, UpdateSurfBlobFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_Arrow[] = {
    overworld_frame(gFieldEffectPic_Arrow, 2, 2, 0),
    overworld_frame(gFieldEffectPic_Arrow, 2, 2, 1),
    overworld_frame(gFieldEffectPic_Arrow, 2, 2, 2),
    overworld_frame(gFieldEffectPic_Arrow, 2, 2, 3),
    overworld_frame(gFieldEffectPic_Arrow, 2, 2, 4),
    overworld_frame(gFieldEffectPic_Arrow, 2, 2, 5),
    overworld_frame(gFieldEffectPic_Arrow, 2, 2, 6),
    overworld_frame(gFieldEffectPic_Arrow, 2, 2, 7)
};

const union AnimCmd sArrowAnim_South[] = {
    ANIMCMD_FRAME(3, 32),
    ANIMCMD_FRAME(7, 32),
    ANIMCMD_JUMP(0)
};

const union AnimCmd sArrowAnim_North[] = {
    ANIMCMD_FRAME(0, 32),
    ANIMCMD_FRAME(4, 32),
    ANIMCMD_JUMP(0)
};

const union AnimCmd sArrowAnim_West[] = {
    ANIMCMD_FRAME(1, 32),
    ANIMCMD_FRAME(5, 32),
    ANIMCMD_JUMP(0)
};

const union AnimCmd sArrowAnim_East[] = {
    ANIMCMD_FRAME(2, 32),
    ANIMCMD_FRAME(6, 32),
    ANIMCMD_JUMP(0)
};

const union AnimCmd *const gFieldEffectAnimTable_Arrow[] = {
    sArrowAnim_South,
    sArrowAnim_North,
    sArrowAnim_West,
    sArrowAnim_East
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Arrow = {0xFFFF, 0xFFFF, &gFieldOamData_16x16, gFieldEffectAnimTable_Arrow, gFieldEffectPicTable_Arrow, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

const struct SpriteFrameImage gFieldEffectPicTable_Dust[] = {
    overworld_frame(gFieldEffectPic_Dust, 2, 1, 0),
    overworld_frame(gFieldEffectPic_Dust, 2, 1, 1),
    overworld_frame(gFieldEffectPic_Dust, 2, 1, 2)
};

const union AnimCmd sAnim_GroundImpactDust[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_Dust[] = {
    sAnim_GroundImpactDust
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Dust = {0xFFFF, 0x1004, &gFieldOamData_16x8, gFieldEffectAnimTable_Dust, gFieldEffectPicTable_Dust, gDummySpriteAffineAnimTable, UpdateJumpLandingFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_JumpTallGrass[] = {
    overworld_frame(gFieldEffectPic_JumpTallGrass, 2, 1, 0),
    overworld_frame(gFieldEffectPic_JumpTallGrass, 2, 1, 1),
    overworld_frame(gFieldEffectPic_JumpTallGrass, 2, 1, 2),
    overworld_frame(gFieldEffectPic_JumpTallGrass, 2, 1, 3)
};

const union AnimCmd sAnim_JumpTallGrass[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_JumpTallGrass[] = {
    sAnim_JumpTallGrass
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_JumpTallGrass = {0xFFFF, 0x1005, &gFieldOamData_16x8, gFieldEffectAnimTable_JumpTallGrass, gFieldEffectPicTable_JumpTallGrass, gDummySpriteAffineAnimTable, UpdateJumpLandingFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_SandFootprints[] = {
    overworld_frame(gFieldEffectPic_SandFootprints, 2, 2, 0),
    overworld_frame(gFieldEffectPic_SandFootprints, 2, 2, 1)
};

const union AnimCmd sSandFootprintsAnim_South[] = {
    ANIMCMD_FRAME(0, 1, .vFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sSandFootprintsAnim_North[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

const union AnimCmd sSandFootprintsAnim_West[] = {
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END
};

const union AnimCmd sSandFootprintsAnim_East[] = {
    ANIMCMD_FRAME(1, 1, .hFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_SandFootprints[] = {
    sSandFootprintsAnim_South,
    sSandFootprintsAnim_South,
    sSandFootprintsAnim_North,
    sSandFootprintsAnim_West,
    sSandFootprintsAnim_East
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_SandFootprints = {0xFFFF, 0x1004, &gFieldOamData_16x16, gFieldEffectAnimTable_SandFootprints, gFieldEffectPicTable_SandFootprints, gDummySpriteAffineAnimTable, UpdateFootprintsTireTracksFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_DeepSandFootprints[] = {
    overworld_frame(gFieldEffectPic_DeepSandFootprints, 2, 2, 0),
    overworld_frame(gFieldEffectPic_DeepSandFootprints, 2, 2, 1)
};

const union AnimCmd sDeepSandFootprintsAnim_South[] = {
    ANIMCMD_FRAME(0, 1, .vFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sDeepSandFootprintsAnim_North[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

const union AnimCmd sDeepSandFootprintsAnim_West[] = {
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END
};

const union AnimCmd sDeepSandFootprintsAnim_East[] = {
    ANIMCMD_FRAME(1, 1, .hFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_DeepSandFootprints[] = {
    sDeepSandFootprintsAnim_South,
    sDeepSandFootprintsAnim_South,
    sDeepSandFootprintsAnim_North,
    sDeepSandFootprintsAnim_West,
    sDeepSandFootprintsAnim_East
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_DeepSandFootprints = {0xFFFF, 0x1004, &gFieldOamData_16x16, gFieldEffectAnimTable_DeepSandFootprints, gFieldEffectPicTable_DeepSandFootprints, gDummySpriteAffineAnimTable, UpdateFootprintsTireTracksFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_BikeTireTracks[] = {
    overworld_frame(gFieldEffectPic_BikeTireTracks, 2, 2, 0),
    overworld_frame(gFieldEffectPic_BikeTireTracks, 2, 2, 1),
    overworld_frame(gFieldEffectPic_BikeTireTracks, 2, 2, 2),
    overworld_frame(gFieldEffectPic_BikeTireTracks, 2, 2, 3)
};

const union AnimCmd sBikeTireTracksAnim_South[] = {
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_END
};

const union AnimCmd sBikeTireTracksAnim_North[] = {
    ANIMCMD_FRAME(2, 1),
    ANIMCMD_END
};

const union AnimCmd sBikeTireTracksAnim_West[] = {
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END
};

const union AnimCmd sBikeTireTracksAnim_East[] = {
    ANIMCMD_FRAME(1, 1),
    ANIMCMD_END
};

const union AnimCmd sBikeTireTracksAnim_SECornerTurn[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

const union AnimCmd sBikeTireTracksAnim_SWCornerTurn[] = {
    ANIMCMD_FRAME(0, 1, .hFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sBikeTireTracksAnim_NWCornerTurn[] = {
    ANIMCMD_FRAME(3, 1, .hFlip = TRUE),
    ANIMCMD_END
};

const union AnimCmd sBikeTireTracksAnim_NECornerTurn[] = {
    ANIMCMD_FRAME(3, 1),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_BikeTireTracks[] = {
    sBikeTireTracksAnim_South,
    sBikeTireTracksAnim_South,
    sBikeTireTracksAnim_North,
    sBikeTireTracksAnim_West,
    sBikeTireTracksAnim_East,
    sBikeTireTracksAnim_SECornerTurn,
    sBikeTireTracksAnim_SWCornerTurn,
    sBikeTireTracksAnim_NWCornerTurn,
    sBikeTireTracksAnim_NECornerTurn
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_BikeTireTracks = {0xFFFF, 0x1004, &gFieldOamData_16x16, gFieldEffectAnimTable_BikeTireTracks, gFieldEffectPicTable_BikeTireTracks, gDummySpriteAffineAnimTable, UpdateFootprintsTireTracksFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_JumpBigSplash[] = {
    overworld_frame(gFieldEffectPic_JumpBigSplash, 2, 2, 0),
    overworld_frame(gFieldEffectPic_JumpBigSplash, 2, 2, 1),
    overworld_frame(gFieldEffectPic_JumpBigSplash, 2, 2, 2),
    overworld_frame(gFieldEffectPic_JumpBigSplash, 2, 2, 3)
};

const union AnimCmd sAnim_JumpBigSplash[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_JumpBigSplash[] = {
    sAnim_JumpBigSplash
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_JumpBigSplash = {0xFFFF, 0x1004, &gFieldOamData_16x16, gFieldEffectAnimTable_JumpBigSplash, gFieldEffectPicTable_JumpBigSplash, gDummySpriteAffineAnimTable, UpdateJumpLandingFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_Splash[] = {
    overworld_frame(gFieldEffectPic_Splash, 2, 1, 0),
    overworld_frame(gFieldEffectPic_Splash, 2, 1, 1)
};

const union AnimCmd sAnim_Splash_0[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_END
};

const union AnimCmd sAnim_Splash_1[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_JUMP(0)
};

const union AnimCmd *const gFieldEffectAnimTable_Splash[] = {
    sAnim_Splash_0,
    sAnim_Splash_1
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Splash = {0xFFFF, 0x1004, &gFieldOamData_16x8, gFieldEffectAnimTable_Splash, gFieldEffectPicTable_Splash, gDummySpriteAffineAnimTable, UpdateSplashFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_JumpSmallSplash[] = {
    overworld_frame(gFieldEffectPic_JumpSmallSplash, 2, 1, 0),
    overworld_frame(gFieldEffectPic_JumpSmallSplash, 2, 1, 1),
    overworld_frame(gFieldEffectPic_JumpSmallSplash, 2, 1, 2)
};

const union AnimCmd sAnim_JumpSmallSplash[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_JumpSmallSplash[] = {
    sAnim_JumpSmallSplash
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_JumpSmallSplash = {0xFFFF, 0x1004, &gFieldOamData_16x8, gFieldEffectAnimTable_JumpSmallSplash, gFieldEffectPicTable_JumpSmallSplash, gDummySpriteAffineAnimTable, UpdateJumpLandingFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_LongGrass[] = {
    overworld_frame(gFieldEffectPic_LongGrass, 2, 2, 0),
    overworld_frame(gFieldEffectPic_LongGrass, 2, 2, 1),
    overworld_frame(gFieldEffectPic_LongGrass, 2, 2, 2),
    overworld_frame(gFieldEffectPic_LongGrass, 2, 2, 3)
};

const union AnimCmd sAnim_LongGrass[] = {
    ANIMCMD_FRAME(1, 3),
    ANIMCMD_FRAME(2, 3),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_LongGrass[] = {
    sAnim_LongGrass
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_LongGrass = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_LongGrass, gFieldEffectPicTable_LongGrass, gDummySpriteAffineAnimTable, UpdateLongGrassFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_JumpLongGrass[] = {
    overworld_frame(gFieldEffectPic_JumpLongGrass, 2, 2, 0),
    overworld_frame(gFieldEffectPic_JumpLongGrass, 2, 2, 1),
    overworld_frame(gFieldEffectPic_JumpLongGrass, 2, 2, 2),
    overworld_frame(gFieldEffectPic_JumpLongGrass, 2, 2, 3),
    overworld_frame(gFieldEffectPic_JumpLongGrass, 2, 2, 4),
    overworld_frame(gFieldEffectPic_JumpLongGrass, 2, 2, 6)
};

const union AnimCmd sAnim_JumpLongGrass[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(5, 8),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_JumpLongGrass[] = {
    sAnim_JumpLongGrass
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_JumpLongGrass = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_JumpLongGrass, gFieldEffectPicTable_JumpLongGrass, gDummySpriteAffineAnimTable, UpdateJumpLandingFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_UnusedGrassAlt[] = {
    overworld_frame(gFieldEffectPic_JumpLongGrass, 2, 2, 6),
    overworld_frame(gFieldEffectPic_UnusedGrassAlt, 2, 2, 0),
    overworld_frame(gFieldEffectPic_UnusedGrassAlt, 2, 2, 1),
    overworld_frame(gFieldEffectPic_UnusedGrassAlt, 2, 2, 2),
    overworld_frame(gFieldEffectPic_UnusedGrassAlt, 2, 2, 3),
    overworld_frame(gFieldEffectPic_UnusedGrassAlt, 2, 2, 4),
    overworld_frame(gFieldEffectPic_UnusedGrassAlt, 2, 2, 5),
    overworld_frame(gFieldEffectPic_UnusedGrassAlt, 2, 2, 6),
    overworld_frame(gFieldEffectPic_UnusedGrassAlt, 2, 2, 7)
};

const union AnimCmd sAnim_UnusedGrass[] = {
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_FRAME(7, 4),
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_JUMP(7)
};

const union AnimCmd *const gFieldEffectAnimTable_UnusedGrassAlt[] = {
    sAnim_UnusedGrass
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_UnusedGrassAlt = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_UnusedGrassAlt, gFieldEffectPicTable_UnusedGrassAlt, gDummySpriteAffineAnimTable, WaitFieldEffectSpriteAnim};

const struct SpriteFrameImage gFieldEffectPicTable_UnusedGrass2[] = {
    overworld_frame(gFieldEffectPic_UnusedGrass2, 2, 2, 0),
    overworld_frame(gFieldEffectPic_UnusedGrass2, 2, 2, 1),
    overworld_frame(gFieldEffectPic_UnusedGrass2, 2, 2, 2),
    overworld_frame(gFieldEffectPic_UnusedGrass2, 2, 2, 3)
};

const union AnimCmd sAnim_UnusedGrass2[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_JUMP(0)
};

const union AnimCmd *const gFieldEffectAnimTable_UnusedGrass2[] = {
    sAnim_UnusedGrass2
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_UnusedGrass2 = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_UnusedGrass2, gFieldEffectPicTable_UnusedGrass2, gDummySpriteAffineAnimTable, WaitFieldEffectSpriteAnim};

const struct SpriteFrameImage gFieldEffectPicTable_UnusedSand[] = {
    overworld_frame(gFieldEffectPic_UnusedSand, 2, 2, 0),
    overworld_frame(gFieldEffectPic_UnusedSand, 2, 2, 1),
    overworld_frame(gFieldEffectPic_UnusedSand, 2, 2, 2),
    overworld_frame(gFieldEffectPic_UnusedSand, 2, 2, 3)
};

const union AnimCmd sAnim_UnusedSand[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_JUMP(0)
};

const union AnimCmd *const gFieldEffectAnimTable_UnusedSand[] = {
    sAnim_UnusedSand
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_UnusedSand = {0xFFFF, 0x1004, &gFieldOamData_16x16, gFieldEffectAnimTable_UnusedSand, gFieldEffectPicTable_UnusedSand, gDummySpriteAffineAnimTable, WaitFieldEffectSpriteAnim};

const struct SpriteFrameImage gFieldEffectPicTable_SandPile[] = {
    overworld_frame(gFieldEffectPic_SandPile, 2, 1, 0),
    overworld_frame(gFieldEffectPic_SandPile, 2, 1, 1),
    overworld_frame(gFieldEffectPic_SandPile, 2, 1, 2)
};

const union AnimCmd sAnim_SandPile[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_SandPile[] = {
    sAnim_SandPile
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_SandPile = {0xFFFF, 0x1004, &gFieldOamData_16x8, gFieldEffectAnimTable_SandPile, gFieldEffectPicTable_SandPile, gDummySpriteAffineAnimTable, UpdateSandPileFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_WaterSurfacing[] = {
    overworld_frame(gFieldEffectPic_WaterSurfacing, 2, 2, 0),
    overworld_frame(gFieldEffectPic_WaterSurfacing, 2, 2, 1),
    overworld_frame(gFieldEffectPic_WaterSurfacing, 2, 2, 2),
    overworld_frame(gFieldEffectPic_WaterSurfacing, 2, 2, 3)
};

const union AnimCmd sAnim_WaterSurfacing[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_JUMP(0)
};

const union AnimCmd *const gFieldEffectAnimTable_WaterSurfacing[] = {
    sAnim_WaterSurfacing
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_WaterSurfacing = {0xFFFF, 0x1004, &gFieldOamData_16x16, gFieldEffectAnimTable_WaterSurfacing, gFieldEffectPicTable_WaterSurfacing, gDummySpriteAffineAnimTable, WaitFieldEffectSpriteAnim};

const union AffineAnimCmd gFieldEffectAffineAnim_WavyReflection[] = {
    AFFINEANIMCMD_FRAME(0xFF00, 0x100, -128, 0),
    AFFINEANIMCMD_FRAME( 1, 0, 0, 4),
    AFFINEANIMCMD_FRAME( 0, 0, 0, 8),
    AFFINEANIMCMD_FRAME(-1, 0, 0, 4),
    AFFINEANIMCMD_FRAME( 0, 0, 0, 8),
    AFFINEANIMCMD_FRAME(-1, 0, 0, 4),
    AFFINEANIMCMD_FRAME( 0, 0, 0, 8),
    AFFINEANIMCMD_FRAME( 1, 0, 0, 4),
    AFFINEANIMCMD_FRAME( 0, 0, 0, 8),
    AFFINEANIMCMD_JUMP(1)
};

const union AffineAnimCmd gFieldEffectAffineAnim_WavyReflectionFlipped[] = {
    AFFINEANIMCMD_FRAME(0x100, 0x100, -128, 0),
    AFFINEANIMCMD_FRAME(-1, 0, 0, 4),
    AFFINEANIMCMD_FRAME( 0, 0, 0, 8),
    AFFINEANIMCMD_FRAME( 1, 0, 0, 4),
    AFFINEANIMCMD_FRAME( 0, 0, 0, 8),
    AFFINEANIMCMD_FRAME( 1, 0, 0, 4),
    AFFINEANIMCMD_FRAME( 0, 0, 0, 8),
    AFFINEANIMCMD_FRAME(-1, 0, 0, 4),
    AFFINEANIMCMD_FRAME( 0, 0, 0, 8),
    AFFINEANIMCMD_JUMP(1)
};

const union AffineAnimCmd *const gFieldEffectAffineAnimTable_Reflection[] = {
    gFieldEffectAffineAnim_WavyReflection,
    gFieldEffectAffineAnim_WavyReflectionFlipped
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Reflection = {0x0, 0xFFFF, &gDummyOamData, gDummySpriteAnimTable, NULL, gFieldEffectAffineAnimTable_Reflection, SpriteCallbackDummy};

const struct SpriteFrameImage gFieldEffectPicTable_BerryTreeGrowthSparkle[] = {
    overworld_frame(gFieldEffectPic_BerryTreeGrowthSparkle, 2, 2, 0),
    overworld_frame(gFieldEffectPic_BerryTreeGrowthSparkle, 2, 2, 1),
    overworld_frame(gFieldEffectPic_BerryTreeGrowthSparkle, 2, 2, 2),
    overworld_frame(gFieldEffectPic_BerryTreeGrowthSparkle, 2, 2, 3),
    overworld_frame(gFieldEffectPic_BerryTreeGrowthSparkle, 2, 2, 4),
    overworld_frame(gFieldEffectPic_BerryTreeGrowthSparkle, 2, 2, 5)
};

const union AnimCmd sAnim_Sparkle[] = {
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(5, 8),
    ANIMCMD_LOOP(0),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_LOOP(3),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(3, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(5, 8),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_BerryTreeGrowthSparkle[] = {
    sAnim_Sparkle
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_BerryTreeGrowthSparkle = {0xFFFF, 0xFFFF, &gFieldOamData_16x16, gFieldEffectAnimTable_BerryTreeGrowthSparkle, gFieldEffectPicTable_BerryTreeGrowthSparkle, gDummySpriteAffineAnimTable, WaitFieldEffectSpriteAnim};

const struct SpriteFrameImage gFieldEffectPicTable_TreeDisguise[] = {
    overworld_frame(gFieldEffectPic_TreeDisguise, 2, 4, 0),
    overworld_frame(gFieldEffectPic_TreeDisguise, 2, 4, 1),
    overworld_frame(gFieldEffectPic_TreeDisguise, 2, 4, 2),
    overworld_frame(gFieldEffectPic_TreeDisguise, 2, 4, 3),
    overworld_frame(gFieldEffectPic_TreeDisguise, 2, 4, 4),
    overworld_frame(gFieldEffectPic_TreeDisguise, 2, 4, 5),
    overworld_frame(gFieldEffectPic_TreeDisguise, 2, 4, 6)
};

const union AnimCmd sAnim_TreeDisguise[] = {
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_END
};

const union AnimCmd sAnim_TreeDisguiseReveal[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_TreeDisguise[] = {
    sAnim_TreeDisguise,
    sAnim_TreeDisguiseReveal
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_TreeDisguise = {0xFFFF, 0xFFFF, &gFieldOamData_16x32, gFieldEffectAnimTable_TreeDisguise, gFieldEffectPicTable_TreeDisguise, gDummySpriteAffineAnimTable, UpdateDisguiseFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_MountainDisguise[] = {
    overworld_frame(gFieldEffectPic_MountainDisguise, 2, 4, 0),
    overworld_frame(gFieldEffectPic_MountainDisguise, 2, 4, 1),
    overworld_frame(gFieldEffectPic_MountainDisguise, 2, 4, 2),
    overworld_frame(gFieldEffectPic_MountainDisguise, 2, 4, 3),
    overworld_frame(gFieldEffectPic_MountainDisguise, 2, 4, 4),
    overworld_frame(gFieldEffectPic_MountainDisguise, 2, 4, 5),
    overworld_frame(gFieldEffectPic_MountainDisguise, 2, 4, 6)
};

const union AnimCmd sAnim_MountainDisguise[] = {
    ANIMCMD_FRAME(0, 16),
    ANIMCMD_END
};

const union AnimCmd sAnim_MountainDisguiseReveal[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 4),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_MountainDisguise[] = {
    sAnim_MountainDisguise,
    sAnim_MountainDisguiseReveal
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_MountainDisguise = {0xFFFF, 0xFFFF, &gFieldOamData_16x32, gFieldEffectAnimTable_MountainDisguise, gFieldEffectPicTable_MountainDisguise, gDummySpriteAffineAnimTable, UpdateDisguiseFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_SandDisguise[] = {
    overworld_frame(gFieldEffectPic_SandDisguise, 2, 4, 0),
    overworld_frame(gFieldEffectPic_SandDisguise, 2, 4, 1),
    overworld_frame(gFieldEffectPic_SandDisguise, 2, 4, 2),
    overworld_frame(gFieldEffectPic_SandDisguise, 2, 4, 3),
    overworld_frame(gFieldEffectPic_SandDisguise, 2, 4, 4),
    overworld_frame(gFieldEffectPic_SandDisguise, 2, 4, 5),
    overworld_frame(gFieldEffectPic_SandDisguise, 2, 4, 6)
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_SandDisguise = {0xFFFF, 0xFFFF, &gFieldOamData_16x32, gFieldEffectAnimTable_TreeDisguise, gFieldEffectPicTable_SandDisguise, gDummySpriteAffineAnimTable, UpdateDisguiseFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_Bird[] = {
    overworld_frame(gFieldEffectPic_Bird, 4, 4, 0)
};

const union AnimCmd sAnim_Bird[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_Bird[] = {
    sAnim_Bird
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Bird = {0xFFFF, 0xFFFF, &gFieldOamData_32x32, gFieldEffectAnimTable_Bird, gFieldEffectPicTable_Bird, gDummySpriteAffineAnimTable, SpriteCallbackDummy};

const struct SpriteFrameImage gFieldEffectPicTable_ShortGrass[] = {
    overworld_frame(gFieldEffectPic_ShortGrass, 2, 2, 0),
    overworld_frame(gFieldEffectPic_ShortGrass, 2, 2, 1)
};

const union AnimCmd sAnim_ShortGrass[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_ShortGrass[] = {
    sAnim_ShortGrass
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_ShortGrass = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_ShortGrass, gFieldEffectPicTable_ShortGrass, gDummySpriteAffineAnimTable, UpdateShortGrassFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_HotSpringsWater[] = {
    overworld_frame(gFieldEffectPic_HotSpringsWater, 2, 2, 0)
};

const union AnimCmd sAnim_HotSpringsWater[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_HotSpringsWater[] = {
    sAnim_HotSpringsWater
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_HotSpringsWater = {0xFFFF, 0x1005, &gFieldOamData_16x16, gFieldEffectAnimTable_HotSpringsWater, gFieldEffectPicTable_HotSpringsWater, gDummySpriteAffineAnimTable, UpdateHotSpringsWaterFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_PopOutOfAsh[] = {
    overworld_frame(gFieldEffectPic_PopOutOfAsh, 2, 2, 0),
    overworld_frame(gFieldEffectPic_PopOutOfAsh, 2, 2, 1),
    overworld_frame(gFieldEffectPic_PopOutOfAsh, 2, 2, 2),
    overworld_frame(gFieldEffectPic_PopOutOfAsh, 2, 2, 3),
    overworld_frame(gFieldEffectPic_PopOutOfAsh, 2, 2, 4)
};

const union AnimCmd sAnim_AshPuff[] = {
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_PopOutOfAsh[] = {
    sAnim_AshPuff
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_PopOutOfAsh = {0xFFFF, 0x100D, &gFieldOamData_16x16, gFieldEffectAnimTable_PopOutOfAsh, gFieldEffectPicTable_PopOutOfAsh, gDummySpriteAffineAnimTable, SpriteCB_AshPuff};

const struct SpritePalette gFieldEffectObjectPaletteInfo2 = {gFieldEffectObjectPalette2, 0x100D};

const struct SpriteFrameImage gFieldEffectPicTable_LavaridgeGymWarp[] = {
    overworld_frame(gFieldEffectPic_LavaridgeGymWarp, 2, 2, 0),
    overworld_frame(gFieldEffectPic_LavaridgeGymWarp, 2, 2, 1),
    overworld_frame(gFieldEffectPic_LavaridgeGymWarp, 2, 2, 2),
    overworld_frame(gFieldEffectPic_LavaridgeGymWarp, 2, 2, 3),
    overworld_frame(gFieldEffectPic_LavaridgeGymWarp, 2, 2, 4)
};

const union AnimCmd sAnim_AshLaunch[] = {
    ANIMCMD_FRAME(0, 6),
    ANIMCMD_FRAME(1, 6),
    ANIMCMD_FRAME(2, 6),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_LavaridgeGymWarp[] = {
    sAnim_AshLaunch
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_LavaridgeGymWarp = {0xFFFF, 0x100D, &gFieldOamData_16x16, gFieldEffectAnimTable_LavaridgeGymWarp, gFieldEffectPicTable_LavaridgeGymWarp, gDummySpriteAffineAnimTable, SpriteCB_AshLaunch};

const struct SpriteFrameImage gFieldEffectPicTable_Bubbles[] = {
    overworld_frame(gFieldEffectPic_Bubbles, 2, 4, 0),
    overworld_frame(gFieldEffectPic_Bubbles, 2, 4, 1),
    overworld_frame(gFieldEffectPic_Bubbles, 2, 4, 2),
    overworld_frame(gFieldEffectPic_Bubbles, 2, 4, 3),
    overworld_frame(gFieldEffectPic_Bubbles, 2, 4, 4),
    overworld_frame(gFieldEffectPic_Bubbles, 2, 4, 5),
    overworld_frame(gFieldEffectPic_Bubbles, 2, 4, 6),
    overworld_frame(gFieldEffectPic_Bubbles, 2, 4, 7)
};

const union AnimCmd sAnim_Bubbles[] = {
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(3, 6),
    ANIMCMD_FRAME(4, 6),
    ANIMCMD_FRAME(5, 4),
    ANIMCMD_FRAME(6, 4),
    ANIMCMD_FRAME(7, 4),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_Bubbles[] = {
    sAnim_Bubbles
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Bubbles = {0xFFFF, 0x1004, &gFieldOamData_16x32, gFieldEffectAnimTable_Bubbles, gFieldEffectPicTable_Bubbles, gDummySpriteAffineAnimTable, UpdateBubblesFieldEffect};

const struct SpriteFrameImage gFieldEffectPicTable_Sparkle[] = {
    overworld_frame(gFieldEffectPic_Sparkle, 2, 2, 0),
    overworld_frame(gFieldEffectPic_Sparkle, 2, 2, 1)
};

const union AnimCmd sAnim_SmallSparkle[] = {
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(1, 5),
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

const union AnimCmd *const gFieldEffectAnimTable_Sparkle[] = {
    sAnim_SmallSparkle
};

const struct SpriteTemplate gFieldEffectSpriteTemplate_Sparkle = {0xFFFF, 0x100F, &gFieldOamData_16x16, gFieldEffectAnimTable_Sparkle, gFieldEffectPicTable_Sparkle, gDummySpriteAffineAnimTable, UpdateSparkleFieldEffect};

const struct SpritePalette gFieldEffectObjectPaletteInfo3 = {gFieldEffectObjectPalette3, 0x100F};

#endif //POKERUBY_FIELD_EFFECT_OBJECTS_H
