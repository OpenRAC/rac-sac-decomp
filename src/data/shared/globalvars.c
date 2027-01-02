/* Frames left before the chosen volume comes back. */
s32 volume_override_frames[1] = {0}; /* D_L01_002535B4 */

/* Identifiers of the doors that stay open. */
u32 open_doors[64] = {0}; /* D_L01_002535B8 */

/* Copy made at a continue point. */
u32 saved_open_doors[64] = {0}; /* D_L01_002536B8 */

/* Keeps one death from being recorded twice. */
f32 last_death_x[1] = {0}; /* D_L01_00253E7C */

f32 last_death_y[1] = {0}; /* D_L01_00253E80 */

f32 last_death_z[1] = {0}; /* D_L01_00253E84 */

/* Titanium bolts of each level. */
u32 titanium_bolt_counts[32] = {
#include "data_inc/D_L01_00293D30.inc"
};

/* Alien codes of each level. */
u32 alien_code_counts[32] = {
#include "data_inc/D_L01_00293DB0.inc"
};

/* Kills that reach the next stage of the multiplier. */
u32 bolt_multiplier_kill_counts[12] = {
#include "data_inc/D_L01_00293E30.inc"
};

/* Highest level in the first and in later plays. */
s32 player_level_limits[2] = {
#include "data_inc/D_L01_00293E60.inc"
};

/* Number of levels in the first and in later plays. */
s32 clank_level_limits[2] = {
#include "data_inc/D_L01_00293E68.inc"
};
