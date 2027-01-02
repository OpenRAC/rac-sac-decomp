/* Particle system of the screen flash. */
s32 giant_blaster_flash_system[1] = {
#include "data_inc/D_L05_00203390.inc"
};

/* Vertices of the cylinders of the mega blaster. */
DataAddress giant_blaster_cylinder_vertices[1] = {0}; /* D_L05_00203394 */

/* Smoke rings of the bolts before the scale of the level. */
GENPAR_QwarkBlasterSmokeRingConfig giant_blaster_smoke_ring_config[1] = {
#include "data_inc/D_L05_00203398.inc"
};

/* Whether strafing was on before the mega blaster turned it off. */
u8 giant_blaster_strafe_saved[4] = {0}; /* D_L05_00203410 */

char giant_qwark_blaster_class_name[8] = {
#include "data_inc/D_L05_002372B0.inc"
};

VectorSlot giant_blaster_muzzle[1] = {
#include "data_inc/D_L05_00238630.inc"
};

VectorSlot giant_blaster_beam_start[1] = {
#include "data_inc/D_L05_00238640.inc"
};

VectorSlot giant_blaster_first_person_offset[1] = {
#include "data_inc/D_L05_00238650.inc"
};

CylinderConfig giant_blaster_first_cylinder_config[1] = {
#include "data_inc/D_L05_00238660.inc"
};

CylinderConfig giant_blaster_second_cylinder_config[1] = {
#include "data_inc/D_L05_00238680.inc"
};

/* Streaks of the bolts before the scale of the level. */
STREAK_ConfigSlot giant_blaster_streak_config[1] = {
#include "data_inc/D_L05_002386A0.inc"
};

PLAYER_AutoAimConfigSlot giant_blaster_auto_aim_config[1] = {
#include "data_inc/D_L05_002386D0.inc"
};

MobyTypeInfo GiantQwarkBlaster_typeInfo[1] = {
#include "data_inc/GiantQwarkBlaster_typeInfo.inc"
};
