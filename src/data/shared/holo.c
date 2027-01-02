/* Mesh of the box around a lock. */
DataAddress holo_lock_vertices[1] = {0}; /* D_L01_0026BD64 */

/* Mark that sits on a scanned enemy. */
MobyAddress holo_monocle_mark_moby[1] = {0}; /* D_L01_0026C178 */

char holo_knuckle_akimbo_class_name[24] = {
#include "data_inc/D_L01_002A7C60.inc"
};

char secondary_weapon_suffix[16] = {
#include "data_inc/D_L01_002A7CE0.inc"
};

ClankPunchAnimConfig holo_knuckle_akimbo_punch[1] = {
#include "data_inc/D_L01_002AC2C0.inc"
};

char holo_lock_class_name[16] = {
#include "data_inc/D_L13_00299DF8.inc"
};

Vec2 holo_lock_texture_scale[1] = {
#include "data_inc/D_L13_00299E70.inc"
};

char holo_lock_pvars_name[16] = {
#include "data_inc/D_L13_0029E068.inc"
};

u32 holo_lock_sounds[2] = {
#include "data_inc/D_L13_0029E090.inc"
};

MobyTypeInfo HoloKnuckleAkimbo_typeInfo[1] = {
#include "data_inc/HoloKnuckleAkimbo_typeInfo.inc"
};

MobyTypeInfo HoloLock_typeInfo[1] = {
#include "data_inc/HoloLock_typeInfo.inc"
};

MobyTypeInfo HoloMonocleMark_typeInfo[1] = {
#include "data_inc/HoloMonocleMark_typeInfo.inc"
};

VirtualEntry _vt$14HoloMonocleAim[6] = {
#include "data_inc/_vt$14HoloMonocleAim.inc"
};

VirtualEntry _vt$21HoloMonocleMarkEffect[6] = {
#include "data_inc/_vt$21HoloMonocleMarkEffect.inc"
};

GadgetLevel g_HoloKnucklesDef0[1] = {
#include "data_inc/g_HoloKnucklesDef0.inc"
};

GadgetLevel g_HoloKnucklesDef1[1] = {
#include "data_inc/g_HoloKnucklesDef1.inc"
};

GadgetLevel g_HoloKnucklesDef2[1] = {
#include "data_inc/g_HoloKnucklesDef2.inc"
};

GadgetLevel g_HoloKnucklesDef3[1] = {
#include "data_inc/g_HoloKnucklesDef3.inc"
};

GadgetLevel g_HoloKnucklesDef4[1] = {
#include "data_inc/g_HoloKnucklesDef4.inc"
};

GadgetLevel g_HoloKnucklesDef5[1] = {
#include "data_inc/g_HoloKnucklesDef5.inc"
};

GadgetLevel g_HoloKnucklesDef6[1] = {
#include "data_inc/g_HoloKnucklesDef6.inc"
};

GadgetLevel g_HoloKnucklesDef7[1] = {
#include "data_inc/g_HoloKnucklesDef7.inc"
};

GadgetLevel g_holoMonocle0[1] = {
#include "data_inc/g_holoMonocle0.inc"
};
