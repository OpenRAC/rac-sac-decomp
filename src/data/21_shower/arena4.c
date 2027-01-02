MobyTypeInfo Arena4Controller_typeInfo[1] = {
#include "data_inc/Arena4Controller_typeInfo.inc"
};

MobyTypeInfo Arena4Drain_typeInfo[1] = {
#include "data_inc/Arena4Drain_typeInfo.inc"
};

MobyTypeInfo Arena4Sudzer_typeInfo[1] = {
#include "data_inc/Arena4Sudzer_typeInfo.inc"
};

MobyTypeInfo Arena4SwarmTube_typeInfo[1] = {
#include "data_inc/Arena4SwarmTube_typeInfo.inc"
};

MobyTypeInfo Arena4TowelBin_typeInfo[1] = {
#include "data_inc/Arena4TowelBin_typeInfo.inc"
};

MobyTypeInfo Arena4Towel_typeInfo[1] = {
#include "data_inc/Arena4Towel_typeInfo.inc"
};

MobyTypeInfo Arena4WaveHazards_typeInfo[1] = {
#include "data_inc/Arena4WaveHazards_typeInfo.inc"
};

MobyTypeInfo Arena4WaveTube_typeInfo[1] = {
#include "data_inc/Arena4WaveTube_typeInfo.inc"
};

/* Set while only kills by the environment count. */
u8 arena4_environment_kills_only[1] = {0}; /* D_L21_0028D188 */

/* Set once the camera has shown the swarm come in. */
u8 arena4_swarm_camera_shown[1] = {0}; /* D_L21_0028D189 */

/* Set once the camera has shown an enemy at the entrance. */
u8 arena4_entrance_camera_shown[1] = {0}; /* D_L21_0028D18A */

/* Whether the camera shakes during an entry. */
u8 arena4_entry_camera_shakes[1] = {0}; /* D_L21_0028D18B */

/* Frames left of the entry camera. */
u32 arena4_entry_camera_frames[1] = {0}; /* D_L21_0028D18C */

/* Heat of the arena, that burns the player when it is high. */
f32 arena4_heat[1] = {0}; /* D_L21_0028D190 */

/* Heat that the arena moves towards. */
f32 arena4_heat_target[1] = {0}; /* D_L21_0028D194 */

/* Damage by the heat each second. */
f32 arena4_heat_damage[1] = {
#include "data_inc/D_L21_0028D198.inc"
};

/* Set when an enemy was not killed by the environment. */
u8 arena4_environment_challenge_failed[4] = {0}; /* D_L21_0028D19C */

/* Kills made by the environment in this challenge. */
u32 arena4_environment_kills[1] = {0}; /* D_L21_0028D1A0 */

/* Frames left until the next snapshot can be taken. */
s32 arena4_snapshot_frames[1] = {0}; /* D_L21_0028D1A4 */

u32 arena4_snapshot_count[1] = {0}; /* D_L21_0028D1A8 */

u8 arena4_shame_challenge_active[4] = {0}; /* D_L21_0028D1AC */

/* Slide that the player gathers on the wet floor. */
Vec3 arena4_player_slide[1] = {0}; /* D_L21_0028D1B0 */

/* Texts that float in the arena. */
u32 arena4_text_count[1] = {0}; /* D_L21_0028D1BC */

s32 arena4_text_ids[4] = {0}; /* D_L21_0028D1C0 */

/* Time left of each floating text. */
f32 arena4_text_times[4] = {0}; /* D_L21_0028D1D0 */

f32 arena4_text_scales[4] = {
#include "data_inc/D_L21_0028D1E0.inc"
};

/* Splash when an enemy loses its suds. */
SoapSplashConfig arena4_fling_suds_splash[1] = {
#include "data_inc/D_L21_0028D1F0.inc"
};

/* Foam of an enemy that is covered in suds. */
SoapSplashConfig arena4_add_suds_splash[1] = {
#include "data_inc/D_L21_0028D1F8.inc"
};

/* Particle system of the foam. */
s32 arena4_sudzer_foam_system[1] = {
#include "data_inc/D_L21_0028D2E4.inc"
};

/* Foam of a sudzer brush. */
DUST_Config arena4_sudzer_foam[1] = {
#include "data_inc/D_L21_0028D2E8.inc"
};

/* Pieces of a smashed sudzer. */
LWSHRAPNEL_Config arena4_sudzer_shrapnel[1] = {
#include "data_inc/D_L21_0028D320.inc"
};

char arena4_controller_class_name[24] = {
#include "data_inc/D_L21_002C7800.inc"
};

/* Jump table of a switch. */
u32 switch_arena4_controller_update[10] = {
#include "data_inc/D_L21_002C7880.inc"
};

char arena4_drain_class_name[16] = {
#include "data_inc/D_L21_002C78A8.inc"
};

/* Jump table of a switch. */
u32 switch_arena4_drain_update[12] = {
#include "data_inc/D_L21_002C7920.inc"
};

char arena4_sudzer_class_name[16] = {
#include "data_inc/D_L21_002C7AD8.inc"
};

char arena4_swarm_tube_class_name[16] = {
#include "data_inc/D_L21_002C7B50.inc"
};

char arena4_towel_class_name[16] = {
#include "data_inc/D_L21_002C7BC8.inc"
};

char arena4_towel_bin_class_name[16] = {
#include "data_inc/D_L21_002C7C40.inc"
};

char arena4_wave_hazards_class_name[24] = {
#include "data_inc/D_L21_002C7D30.inc"
};

char arena4_wave_tube_class_name[16] = {
#include "data_inc/D_L21_002C7DB0.inc"
};

char arena4_controller_pvars_name[24] = {
#include "data_inc/D_L21_002CC0A0.inc"
};

char arena4_wave_hazards_pvars_name[24] = {
#include "data_inc/D_L21_002CC160.inc"
};

char arena4_swarm_tube_pvars_name[24] = {
#include "data_inc/D_L21_002CC178.inc"
};

char arena4_wave_tube_pvars_name[24] = {
#include "data_inc/D_L21_002CC1A8.inc"
};

char arena4_towel_pvars_name[24] = {
#include "data_inc/D_L21_002CC1D8.inc"
};

/* Place of the light that shows the heat. */
VectorSlot arena4_heat_light_position[1] = {
#include "data_inc/D_L21_002CC298.inc"
};

/* Colors of the floating texts. */
u32 arena4_text_colors[16] = {
#include "data_inc/D_L21_002CC2A8.inc"
};

/* Size of the towel and place of the censor bar for each kind of enemy. */
TowelConfig arena4_towel[4] = {
#include "data_inc/D_L21_002CC2E8.inc"
};

/* Flames on a player in the hot arena. */
MobyFlameConfigSlot arena4_heat_flame[1] = {
#include "data_inc/D_L21_002CC368.inc"
};

char arena4_drain_pvars_name[24] = {
#include "data_inc/D_L21_002CC380.inc"
};

/* Animation of a caught enemy, by kind. */
CaughtAnimation arena4_drain_caught_animations[5] = {
#include "data_inc/D_L21_002CC398.inc"
};

char arena4_sudzer_pvars_name[24] = {
#include "data_inc/D_L21_002CC528.inc"
};

VectorSlot arena4_sudzer_foam_offset[1] = {
#include "data_inc/D_L21_002CC540.inc"
};

char arena4_towel_bin_pvars_name[24] = {
#include "data_inc/D_L21_002CC550.inc"
};

VirtualEntry _vt$19Arena4CameraContent[7] = {
#include "data_inc/_vt$19Arena4CameraContent.inc"
};
