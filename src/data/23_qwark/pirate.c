MobyTypeAddress pirate_cannon_shot_moby_type[1] = {0}; /* D_L23_0020C754 */

MobyTypeAddress pirate_gun_shot_moby_type[1] = {0}; /* D_L23_0020C760 */

/* Particle system of the two trails of a shot. */
s32 pirate_gun_shot_trail_system[1] = {
#include "data_inc/D_L23_0020C764.inc"
};

s32 pirate_gun_shot_glow_system[2] = {
#include "data_inc/D_L23_0020C768.inc"
};

/* Trail of a plain and of a charged shot. */
GENPAR_ForceGateTrailConfig pirate_gun_shot_trails[2] = {
#include "data_inc/D_L23_0020C770.inc"
};

/* Turning glow of a plain and of a charged shot. */
GENPAR_UVColorRotConfig pirate_gun_shot_glows[2] = {
#include "data_inc/D_L23_0020C7B0.inc"
};

/* Particle system of the smoke and the gas. */
s32 pirate_spawner_smoke_system[1] = {
#include "data_inc/D_L23_0020C810.inc"
};

char pirate_cannoneer_class_name[16] = {
#include "data_inc/D_L23_00242E10.inc"
};

char pirate_cannon_shot_class_name[24] = {
#include "data_inc/D_L23_00242E88.inc"
};

char pirate_gun_shot_class_name[16] = {
#include "data_inc/D_L23_00242F80.inc"
};

char pirate_spawner_class_name[16] = {
#include "data_inc/D_L23_00243070.inc"
};

char pirate_spawner_pvars_name[24] = {
#include "data_inc/D_L23_00243A00.inc"
};

char pirate_cannon_pvars_name[24] = {
#include "data_inc/D_L23_00243A80.inc"
};

char pirate_cannoneer_pvars_name[24] = {
#include "data_inc/D_L23_00243C80.inc"
};

FloatRange pirate_cannon_idle_target_distances[1] = {
#include "data_inc/D_L23_00244310.inc"
};

FloatRange pirate_cannon_fire_delays[1] = {
#include "data_inc/D_L23_00244318.inc"
};

SpringParamsSlot pirate_cannon_yaw_spring[1] = {
#include "data_inc/D_L23_00244320.inc"
};

SpringParamsSlot pirate_cannon_pitch_spring[1] = {
#include "data_inc/D_L23_00244330.inc"
};

/* Turn of the base of the cannon about the vertical. */
SpringParamsSlot pirate_cannon_base_spring[1] = {
#include "data_inc/D_L23_00244340.inc"
};

/* How the gas cloud grows. */
SpringParamsSlot pirate_spawner_gas_growth[1] = {
#include "data_inc/D_L23_00244420.inc"
};

PESTICIDE_Config pirate_spawner_gas_cloud[1] = {
#include "data_inc/D_L23_00244430.inc"
};

PESTICIDE_Config pirate_spawner_puff[1] = {
#include "data_inc/D_L23_00244480.inc"
};

BasicIdleConfig pirate_idle[1] = {
#include "data_inc/D_L23_00244B88.inc"
};

/* Turn of a pirate towards its target. */
SpringParamsSlot pirate_turn_spring[1] = {
#include "data_inc/D_L23_00244B98.inc"
};

/* Range of the wait at a point. */
FloatRange pirate_wander_waits[1] = {
#include "data_inc/D_L23_00244BA8.inc"
};

/* Range of the upward speed of a pirate sent flying. */
FloatRange pirate_fly_lift[1] = {
#include "data_inc/D_L23_00244BB0.inc"
};

/* Range of the speed along the ground of a pirate sent flying. */
FloatRange pirate_fly_speeds[1] = {
#include "data_inc/D_L23_00244BB8.inc"
};

FloatRange pirate_fly_spins[1] = {
#include "data_inc/D_L23_00244BC0.inc"
};

MobyTypeInfo PirateCannonShot_typeInfo[1] = {
#include "data_inc/PirateCannonShot_typeInfo.inc"
};

MobyTypeInfo PirateCannon_typeInfo[1] = {
#include "data_inc/PirateCannon_typeInfo.inc"
};

MobyTypeInfo PirateCannoneer_typeInfo[1] = {
#include "data_inc/PirateCannoneer_typeInfo.inc"
};

MobyTypeInfo PirateGunShot_typeInfo[1] = {
#include "data_inc/PirateGunShot_typeInfo.inc"
};

MobyTypeInfo PirateSpawner_typeInfo[1] = {
#include "data_inc/PirateSpawner_typeInfo.inc"
};

VirtualEntry _vt$10PirateIdle[16] = {
#include "data_inc/_vt$10PirateIdle.inc"
};

VirtualEntry _vt$11PirateAlert[16] = {
#include "data_inc/_vt$11PirateAlert.inc"
};

VirtualEntry _vt$11PirateDeath[16] = {
#include "data_inc/_vt$11PirateDeath.inc"
};

VirtualEntry _vt$11PirateSpawn[16] = {
#include "data_inc/_vt$11PirateSpawn.inc"
};

VirtualEntry _vt$12PirateWander[16] = {
#include "data_inc/_vt$12PirateWander.inc"
};

VirtualEntry _vt$16PirateGoToTarget[16] = {
#include "data_inc/_vt$16PirateGoToTarget.inc"
};

VirtualEntry _vt$20PirateGunShotContent[4] = {
#include "data_inc/_vt$20PirateGunShotContent.inc"
};

VirtualEntry _vt$23PirateCannonShotContent[4] = {
#include "data_inc/_vt$23PirateCannonShotContent.inc"
};

VirtualEntry _vt$9PirateFly[16] = {
#include "data_inc/_vt$9PirateFly.inc"
};

VirtualEntry _vt$9PiratePop[16] = {
#include "data_inc/_vt$9PiratePop.inc"
};
