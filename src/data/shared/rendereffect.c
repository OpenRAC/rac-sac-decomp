/* Time since the effect of a second visit began. */
f32 revisit_text_time[1] = {
#include "data_inc/D_L01_00255080.inc"
};

u8 super_bloom_on[1] = {0}; /* D_L01_00255084 */

u8 film_noise_setup_pending[3] = {
#include "data_inc/D_L01_00255085.inc"
};

u8 vignette_strength[4] = {
#include "data_inc/D_L01_00255088.inc"
};

u32 film_tint_opacity[1] = {
#include "data_inc/D_L01_0025508C.inc"
};

/* Jump table of a switch. */
u32 switch_rendereffect_replay_text[26] = {
#include "data_inc/D_L01_002984D0.inc"
};

/* One of them is chosen at random. */
u32 render_effect_tint_colors[4] = {
#include "data_inc/D_L01_00298538.inc"
};

u32 g_RENDEREFFECT_BLOOM_enabled[1] = {0}; /* g_RENDEREFFECT_BLOOM_enabled */
