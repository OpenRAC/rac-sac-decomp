MobyTypeInfo ClankHoverBoat_typeInfo[1] = {
#include "data_inc/ClankHoverBoat_typeInfo.inc"
};

ClankVehicleHoverConfig clank_hover_boat_config[1] = {
#include "data_inc/D_L17_001F9F80.inc"
};

GENPAR_BoatSprayConfig clank_hover_boat_spray_particles[1] = {
#include "data_inc/D_L17_001FA018.inc"
};

SoundCrossfaderConfig clank_hover_boat_engine_crossfade[1] = {
#include "data_inc/D_L17_001FA058.inc"
};

/* Step by which the sinking boat fades out. */
f32 clank_hover_boat_sink_fade_step[1] = {
#include "data_inc/D_L17_001FA064.inc"
};

char clank_hover_boat_class_name[16] = {
#include "data_inc/D_L17_0022D4B8.inc"
};

char clank_hover_boat_ram_help[24] = {
#include "data_inc/D_L17_0022D530.inc"
};

/* Place of the spray while the hull is in the water. */
VectorSlot clank_hover_boat_spray_offset[1] = {
#include "data_inc/D_L17_0022F220.inc"
};

/* Place of the spray while the boat rides on its foils. */
VectorSlot clank_hover_boat_foil_spray_offset[1] = {
#include "data_inc/D_L17_0022F230.inc"
};

/* Trail behind the boat. */
BoatTrailConfig clank_hover_boat_trail[1] = {
#include "data_inc/D_L17_0022F240.inc"
};

RIBBON_LinearSettings clank_hover_boat_trail_ribbon[1] = {
#include "data_inc/D_L17_00231280.inc"
};
