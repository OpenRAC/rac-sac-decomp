/* Chooses the quarter of the circle that the next pickup flies to. */
s32 powerup_ammo_bounce_count[1] = {0}; /* D_L01_0026C724 */

MobyTypeAddress powerup_ammo_moby_type[1] = {0}; /* D_L01_0026C728 */

char powerup_ammo_class_name[16] = {
#include "data_inc/D_L01_002A9140.inc"
};

u32 D_L01_002A91B8[2] = {0}; /* D_L01_002A91B8 */

/* Jump table of a switch. */
u32 switch_powerup_ammo_update[6] = {
#include "data_inc/D_L01_002A91C0.inc"
};

Vec3 powerup_bounce_gravity[1] = {
#include "data_inc/D_L01_002A91D8.inc"
};

f32 powerup_homing_side_mean[1] = {
#include "data_inc/D_L01_002A91E4.inc"
};

char powerup_ammo_pvars_name[24] = {
#include "data_inc/D_L01_002AAA60.inc"
};

/* Glow by kind of ammunition. */
AmmoGlow powerup_ammo_glows[22] = {
#include "data_inc/D_L01_002AD7B0.inc"
};

MobyTypeInfo PowerupAmmo_typeInfo[1] = {
#include "data_inc/PowerupAmmo_typeInfo.inc"
};
