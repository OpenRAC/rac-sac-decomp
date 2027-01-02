ClankVehicleHoverAutoAimConfig clank_vehicle_hover_auto_aim[1] = {
#include "data_inc/D_L17_001FABD8.inc"
};

SoundCrossfaderConfig clank_vehicle_hover_engine_crossfade[1] = {
#include "data_inc/D_L17_001FABF0.inc"
};

/* Jump table of a switch. */
u32 switch_clank_vehicle_hover_update_anim[8] = {
#include "data_inc/D_L17_0022ECF0.inc"
};

char clank_vehicle_mine_help[24] = {
#include "data_inc/D_L17_0022ED10.inc"
};

VectorSlot clank_vehicle_mine_drop_offset[1] = {
#include "data_inc/D_L17_00230E98.inc"
};

/* Launch places of the torpedoes of one salvo, in the order of the shots. */
Vec3 clank_vehicle_torpedo_launch_offsets[4] = {
#include "data_inc/D_L17_00230EA8.inc"
};

/* Frame of each shot of a salvo. */
s32 clank_vehicle_torpedo_launch_frames[4] = {
#include "data_inc/D_L17_00230ED8.inc"
};

ReticleParams clank_vehicle_hover_reticle[1] = {
#include "data_inc/D_L17_00230EE8.inc"
};

VirtualEntry _vt$17ClankVehicleHover[6] = {
#include "data_inc/_vt$17ClankVehicleHover.inc"
};
