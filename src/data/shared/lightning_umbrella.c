/* Storm that a full charge calls. */
LightningStormConfig lightning_umbrella_storm[1] = {
#include "data_inc/D_L01_0026C4B8.inc"
};

char lightning_umbrella_class_name[24] = {
#include "data_inc/D_L01_002A8690.inc"
};

DUST_Config lightning_umbrella_charge_cloud[1] = {
#include "data_inc/D_L01_002AC670.inc"
};

DUST_Config lightning_umbrella_release_cloud[1] = {
#include "data_inc/D_L01_002AC6A8.inc"
};

/* What enemies hear of a strike. */
AudioEventParams lightning_umbrella_noise[1] = {
#include "data_inc/D_L01_002AC700.inc"
};

/* Place of the gadget in the first person view. */
VectorSlot lightning_umbrella_first_person_offset[1] = {
#include "data_inc/D_L01_002AC718.inc"
};

u32 lightning_umbrella_sounds[4] = {
#include "data_inc/D_L01_002AC728.inc"
};

MobyTypeInfo LightningUmbrella_typeInfo[1] = {
#include "data_inc/LightningUmbrella_typeInfo.inc"
};

/* Cloud along the ribs while the weapon is charged. */
DUST_ConeEmitter g_lightningUmbrella_cloudEmitter[1] = {
#include "data_inc/g_lightningUmbrella_cloudEmitter.inc"
};

/* Cloud at the tip when the charge is released. */
DUST_ConeEmitter g_lightningUmbrella_cloudEmitter2[1] = {
#include "data_inc/g_lightningUmbrella_cloudEmitter2.inc"
};
