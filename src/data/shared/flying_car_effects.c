/* Particle system of the jets of the gondola cars. */
s32 gondola_jet_system[2] = {
#include "data_inc/D_L01_0026B988.inc"
};

GENPAR_FlyingCarJetsConfig gondola_jet_config[1] = {
#include "data_inc/D_L01_0026B990.inc"
};

/* Nozzle of the detailed gondola car. */
VectorSlot gondola_jet_nozzle[1] = {
#include "data_inc/D_L01_0026B9E8.inc"
};

/* Nozzle of the simple gondola car. */
Vec3 gondola_low_jet_nozzle[1] = {
#include "data_inc/D_L01_0026B9F8.inc"
};

/* Fraction of a particle that is still to emit. */
f32 gondola_jet_count[1] = {0}; /* D_L01_0026BA04 */

s32 generic_car_jet_system[2] = {
#include "data_inc/D_L01_0026BA08.inc"
};

GENPAR_FlyingCarJetsConfig generic_car_jet_config[1] = {
#include "data_inc/D_L01_0026BA10.inc"
};

Vec3 generic_car_jet_nozzles[2] = {
#include "data_inc/D_L01_0026BA68.inc"
};

/* Fraction of a particle that is still to emit. */
f32 generic_car_jet_count[1] = {0}; /* D_L01_0026BA80 */
