MobyTypeAddress dam_sponge_attack_moby_type[1] = {0}; /* D_L27_0020BAAC */

/* Particle system of the sparks. */
s32 dam_sponge_attack_spark_system[1] = {
#include "data_inc/D_L27_0020BAB0.inc"
};

/* Particle system of the dust wave. */
s32 dam_sponge_attack_dust_system[1] = {
#include "data_inc/D_L27_0020BAB4.inc"
};

s32 dam_sponge_attack_debris_system[2] = {
#include "data_inc/D_L27_0020BAB8.inc"
};

GENPAR_UVColorRotVelGravConfig dam_sponge_attack_spark_config[1] = {
#include "data_inc/D_L27_0020BAC0.inc"
};

char dam_sponge_attack_class_name[16] = {
#include "data_inc/D_L27_002412C0.inc"
};

DUST_Config dam_sponge_attack_dust_config[1] = {
#include "data_inc/D_L27_00242AC0.inc"
};

DEBRIS_ConfigSlot dam_sponge_attack_debris_config[1] = {
#include "data_inc/D_L27_00242AF8.inc"
};

MobyTypeInfo DamSpongeAttack_typeInfo[1] = {
#include "data_inc/DamSpongeAttack_typeInfo.inc"
};
