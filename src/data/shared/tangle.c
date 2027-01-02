MobyTypeAddress tangle_vine_moby_type[1] = {0}; /* D_L01_0026CA84 */

/* Whether the level holds the type that the weapon aims at first. */
u8 tangle_vine_weapon_level_has_targets[4] = {0}; /* D_L01_0026CAD0 */

/* Frame that the next throw waits for. */
u32 tangle_vine_weapon_ready_frame[1] = {0}; /* D_L01_0026CAD4 */

Confetti_EmitterConfig tangle_growth_leaves[1] = {
#include "data_inc/D_L01_0026CF20.inc"
};

char tangle_vine_class_name[16] = {
#include "data_inc/D_L01_002A9948.inc"
};

char tangle_vine_roots_class_name[16] = {
#include "data_inc/D_L01_002A9A90.inc"
};

char tangle_vine_weapon_class_name[24] = {
#include "data_inc/D_L01_002A9BD0.inc"
};

char tangle_vine_roots_pvars_name[24] = {
#include "data_inc/D_L01_002ADD30.inc"
};

/* Place of the gadget in the first person view. */
VectorSlot tangle_vine_weapon_first_person_offset[1] = {
#include "data_inc/D_L01_002ADE68.inc"
};

/* Where its shots and its aim start. */
VectorSlot tangle_vine_weapon_muzzle_offset[1] = {0}; /* D_L01_002ADE78 */

/* Place of a blossom in the hand. */
VectorSlot tangle_vine_weapon_hand_offset[1] = {
#include "data_inc/D_L01_002ADE88.inc"
};

ACTOR_Type tangle_growth_actor_type[1] = {
#include "data_inc/D_L01_002AF358.inc"
};

GloveConfig G_tangleVineBlossomConfig[1] = {
#include "data_inc/G_tangleVineBlossomConfig.inc"
};

/* Used with the first-person camera. */
GloveConfig G_tangleVineBlossomConfigFP[1] = {
#include "data_inc/G_tangleVineBlossomConfigFP.inc"
};

MobyTypeInfo TangleVineRoots_typeInfo[1] = {
#include "data_inc/TangleVineRoots_typeInfo.inc"
};

MobyTypeInfo TangleVineWeapon_typeInfo[1] = {
#include "data_inc/TangleVineWeapon_typeInfo.inc"
};

MobyTypeInfo TangleVine_typeInfo[1] = {
#include "data_inc/TangleVine_typeInfo.inc"
};

VirtualEntry _vt$16TangleGrowthType[7] = {
#include "data_inc/_vt$16TangleGrowthType.inc"
};

GadgetLevel g_TangleVineDef0[1] = {
#include "data_inc/g_TangleVineDef0.inc"
};

GadgetLevel g_TangleVineDef1[1] = {
#include "data_inc/g_TangleVineDef1.inc"
};

GadgetLevel g_TangleVineDef2[1] = {
#include "data_inc/g_TangleVineDef2.inc"
};

GadgetLevel g_TangleVineDef3[1] = {
#include "data_inc/g_TangleVineDef3.inc"
};

GadgetLevel g_TangleVineDef4[1] = {
#include "data_inc/g_TangleVineDef4.inc"
};

GadgetLevel g_TangleVineDef5[1] = {
#include "data_inc/g_TangleVineDef5.inc"
};

GadgetLevel g_TangleVineDef6[1] = {
#include "data_inc/g_TangleVineDef6.inc"
};

GadgetLevel g_TangleVineDef7[1] = {
#include "data_inc/g_TangleVineDef7.inc"
};
