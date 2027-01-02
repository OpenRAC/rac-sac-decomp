/* Bytes that the states of a waitress keep between two frames. */
s32 waitress_state_data_size[1] = {0}; /* D_L13_0025FA18 */

BALLPHYSICS_ConfigSlot waitress_tray_physics[1] = {
#include "data_inc/D_L13_0025FA20.inc"
};

/* Angles of the places for the drinks, by place. */
f32 waitress_tray_angles[4] = {
#include "data_inc/D_L13_0025FA78.inc"
};

/* Places of the drinks on the tray. */
Vec3 waitress_tray_drink_offsets[4] = {
#include "data_inc/D_L13_0025FA88.inc"
};

s32 waitress_tray_spark_system[1] = {
#include "data_inc/D_L13_0025FAB8.inc"
};

char waitress_pvars_name[16] = {
#include "data_inc/D_L13_0029DE58.inc"
};

/* Place of a drink in the hand of the waitress. */
VectorSlot waitress_held_drink_offset[1] = {
#include "data_inc/D_L13_0029F928.inc"
};

/* Places of the drinks on the tables, by table. */
Vec3 waitress_table_positions[6] = {
#include "data_inc/D_L13_0029F938.inc"
};

NavigateParams waitress_walk_navigation[1] = {
#include "data_inc/D_L13_0029F980.inc"
};

NavigateParams waitress_run_navigation[1] = {
#include "data_inc/D_L13_0029F9B0.inc"
};

BasicActivatedIdleConfig waitress_idle[1] = {
#include "data_inc/D_L13_0029F9E0.inc"
};

EnemyPatrolConfig waitress_patrol[1] = {
#include "data_inc/D_L13_0029F9E8.inc"
};

BasicPlayAnimConfig waitress_surprise[1] = {
#include "data_inc/D_L13_0029FA08.inc"
};

EnemyPatrolConfig waitress_hysterical_run[1] = {
#include "data_inc/D_L13_0029FA20.inc"
};

/* Circle of sparks over the tray while it is refilled. */
SpriteEmitParams waitress_tray_sparks[1] = {
#include "data_inc/D_L13_0029FA40.inc"
};

VectorSlot waitress_tray_throw_velocity[1] = {
#include "data_inc/D_L13_0029FA90.inc"
};

MobyTypeInfo WaitressTray_typeInfo[1] = {
#include "data_inc/WaitressTray_typeInfo.inc"
};

MobyTypeInfo Waitress_typeInfo[1] = {
#include "data_inc/Waitress_typeInfo.inc"
};

VirtualEntry _vt$12WaitressIdle[16] = {
#include "data_inc/_vt$12WaitressIdle.inc"
};

VirtualEntry _vt$14WaitressPatrol[19] = {
#include "data_inc/_vt$14WaitressPatrol.inc"
};

VirtualEntry _vt$15WaitressContent[7] = {
#include "data_inc/_vt$15WaitressContent.inc"
};

VirtualEntry _vt$16WaitressSurprise[16] = {
#include "data_inc/_vt$16WaitressSurprise.inc"
};

VirtualEntry _vt$18WaitressHysterical[18] = {
#include "data_inc/_vt$18WaitressHysterical.inc"
};

VirtualEntry _vt$18WaitressRefillTray[16] = {
#include "data_inc/_vt$18WaitressRefillTray.inc"
};
