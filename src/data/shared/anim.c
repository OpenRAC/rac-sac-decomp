/* Last temporary bone component that was given out. */
s32 bone_component_cursor[1] = {0}; /* D_L01_00254F04 */

/* Signatures of the bones tried first. */
u32 big_head_bone_hashes[6] = {
#include "data_inc/D_L01_00254F10.inc"
};

u32 big_head_bone_count[2] = {
#include "data_inc/D_L01_00254F28.inc"
};

/* Signatures of the bones tried when the first ones are not there. */
u32 big_head_second_bone_hashes[13] = {
#include "data_inc/D_L01_00254F30.inc"
};

u32 big_head_second_bone_count[1] = {
#include "data_inc/D_L01_00254F64.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_museum[6] = {
#include "data_inc/D_L01_002925F0.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_timing[3] = {
#include "data_inc/D_L01_00292620.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_skyscrapers[6] = {
#include "data_inc/D_L01_00292638.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_giant[5] = {
#include "data_inc/D_L01_00292668.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_countess[7] = {
#include "data_inc/D_L01_00292690.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_snowboard[6] = {
#include "data_inc/D_L01_002926C8.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_carnival[6] = {
#include "data_inc/D_L01_002926F8.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_gondola[7] = {
#include "data_inc/D_L01_00292728.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_casino[7] = {
#include "data_inc/D_L01_00292760.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_highstakes[5] = {
#include "data_inc/D_L01_00292798.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_lab[5] = {
#include "data_inc/D_L01_002927C0.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_race[4] = {
#include "data_inc/D_L01_002927E8.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_qwark_opera[5] = {
#include "data_inc/D_L01_00292808.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_foundry[6] = {
#include "data_inc/D_L01_00292830.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_foundry_gadgebot[2] = {
#include "data_inc/D_L01_00292860.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_graveyard[7] = {
#include "data_inc/D_L01_00292870.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_qwark_space[6] = {
#include "data_inc/D_L01_002928A8.inc"
};

/* Animation cursor pools shared by two levels. */
ANIM_CursorPoolConfig anim_cursor_pools_giantclank[3] = {
#include "data_inc/D_L01_002928D8.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_damrace[5] = {
#include "data_inc/D_L01_002928F0.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_qwarkdam[8] = {
#include "data_inc/D_L01_00292918.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_base_gadgebot[2] = {
#include "data_inc/D_L01_00292958.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_base[6] = {
#include "data_inc/D_L01_00292968.inc"
};

/* Animation cursor pools of this level. */
ANIM_CursorPoolConfig anim_cursor_pools_boss[2] = {
#include "data_inc/D_L01_00292998.inc"
};

/* Animation cursor pools of a level without an own set. */
ANIM_CursorPoolConfig anim_cursor_pools_default[1] = {
#include "data_inc/D_L01_002929A8.inc"
};

/* Animation cursor pools shared by the prison levels. */
ANIM_CursorPoolConfig anim_cursor_pools_prison[4] = {
#include "data_inc/D_L01_002929B0.inc"
};

char anim_scale_allocator_name[88] = {
#include "data_inc/D_L01_002979A0.inc"
};

/* Allocator names of the other animation channels. */
char anim_channel_allocator_names[368] = {
#include "data_inc/D_L01_002979F8.inc"
};

char big_head_no_skeleton_message[104] = {
#include "data_inc/D_L01_00297FD8.inc"
};

char big_head_no_bone_message[136] = {
#include "data_inc/D_L01_00298040.inc"
};

char anim_compositor_allocator_name[104] = {
#include "data_inc/D_L01_00298320.inc"
};

char anim_def_map_name[96] = {
#include "data_inc/D_L01_002A7760.inc"
};

/* Field and class names of the animation streams and nodes, with allocator signatures. */
char anim_class_static_text[840] = {
#include "data_inc/D_L01_002B8610.inc"
};

/* Signatures of the allocator functions of the animation channels. */
char anim_channel_allocator_signatures[904] = {
#include "data_inc/D_L01_002BA430.inc"
};

/* Stands for no animation. */
AnimData g_AnimData_None[2] = {
#include "data_inc/g_AnimData_None.inc"
};

u32 g_animLODLevel[1] = {0}; /* g_animLODLevel */
