/* Pickup whose scene is running. */
MobyAddress weapon_pickup_active_moby[1] = {0}; /* D_L01_0026CB8C */

char weapon_pickup_class_name[16] = {
#include "data_inc/D_L01_002AA108.inc"
};

/* Jump table of a switch. */
u32 switch_weapon_pickup_update[6] = {
#include "data_inc/D_L01_002AA180.inc"
};

char agency_delivery_first_hint[32] = {
#include "data_inc/D_L01_002AA198.inc"
};

char agency_delivery_pool1_hint[32] = {
#include "data_inc/D_L01_002AA1B8.inc"
};

char agency_delivery_pool2_hint[40] = {
#include "data_inc/D_L01_002AA1D8.inc"
};

/* Jump table of a switch. */
u32 switch_weapon_pickup_update_show_delivery[8] = {
#include "data_inc/D_L01_002AA200.inc"
};

/* Jump table of a switch. */
u32 switch_weapon_pickup_give_weapon[10] = {
#include "data_inc/D_L01_002AA220.inc"
};

char weapon_pickup_pvars_name[24] = {
#include "data_inc/D_L01_002AC0B0.inc"
};

char ratchet_usage_help_name[24] = {
#include "data_inc/D_L01_002AE610.inc"
};

/* Gadget, place, model and help of every weapon pickup. */
WeaponPickupTable weapon_pickups[1] = {
#include "data_inc/D_L01_002AE628.inc"
};

u32 weapon_pickup_glow_colors[2] = {
#include "data_inc/D_L01_002AE840.inc"
};

/* Where the search for the floor starts, in front of the object. */
Vec4 weapon_pickup_floor_offset[1] = {
#include "data_inc/D_L01_002AE848.inc"
};

/* Turning speed of the two glows. */
f32 weapon_pickup_glow_spins[2] = {
#include "data_inc/D_L01_002AE858.inc"
};

/* Smallest size of the two glows. */
f32 weapon_pickup_glow_min_sizes[2] = {
#include "data_inc/D_L01_002AE860.inc"
};

/* Largest size of the two glows. */
f32 weapon_pickup_glow_max_sizes[2] = {
#include "data_inc/D_L01_002AE868.inc"
};

/* Pulsing speed of the two glows. */
f32 weapon_pickup_glow_pulse_rates[2] = {
#include "data_inc/D_L01_002AE870.inc"
};

MobyTypeInfo WeaponPickup_typeInfo[1] = {
#include "data_inc/WeaponPickup_typeInfo.inc"
};
