/* Number of siphon effects that are alive. */
u32 cart_siphon_effect_count[1] = {0}; /* D_L09_00294EE4 */

u32 cart_siphon_stream_material[1] = {
#include "data_inc/D_L09_00294EE8.inc"
};

u32 cart_siphon_vortex_material[1] = {
#include "data_inc/D_L09_00294EEC.inc"
};

u32 cart_siphon_colors[4] = {
#include "data_inc/D_L09_00294EF0.inc"
};

u32 cart_siphon_splash_system[1] = {
#include "data_inc/D_L09_00294F28.inc"
};

VirtualEntry _vt$15ArenaCartSiphon[6] = {
#include "data_inc/_vt$15ArenaCartSiphon.inc"
};

VirtualEntry _vt$19ArenaCartSiphonType[7] = {
#include "data_inc/_vt$19ArenaCartSiphonType.inc"
};

u32 g_ArenaSteamyAcidShouldAddCalllback[1] = {
#include "data_inc/g_ArenaSteamyAcidShouldAddCalllback.inc"
};
