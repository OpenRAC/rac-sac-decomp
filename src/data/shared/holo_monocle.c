s32 holo_monocle_battery_visible[1] = {
#include "data_inc/D_L01_0026A608.inc"
};

/* Filled fraction of the bar. */
f32 holo_monocle_battery_charge[1] = {
#include "data_inc/D_L01_0026A60C.inc"
};

/* Updates that the battery stays on screen. */
u32 holo_monocle_battery_frames[1] = {0}; /* D_L01_0026A610 */

u32 holo_monocle_battery_bottom_color[1] = {
#include "data_inc/D_L01_0026A614.inc"
};

u32 holo_monocle_battery_top_color[1] = {
#include "data_inc/D_L01_0026A618.inc"
};

u32 holo_monocle_battery_caption_visible[1] = {0}; /* D_L01_0026A61C */

/* Pictures of the variants of each enemy that the monocle can scan. */
MonocleEnemyPictures monocle_enemy_pictures[32] = {
#include "data_inc/D_L01_0026BD68.inc"
};

s32 holo_monocle_first_texture[1] = {0}; /* D_L01_0026C168 */

s32 holo_monocle_second_texture[1] = {0}; /* D_L01_0026C16C */

s32 holo_monocle_third_texture[1] = {0}; /* D_L01_0026C170 */

s32 holo_monocle_reticle_texture[1] = {0}; /* D_L01_0026C174 */

char level_empty_text[8] = {0}; /* D_L01_002A4D20 */

char monocle_picture_expatspy_name[16] = {
#include "data_inc/D_L01_002A7D80.inc"
};

char monocle_picture_expatscuba_name[16] = {
#include "data_inc/D_L01_002A7D90.inc"
};

char monocle_picture_robotninja_name[16] = {
#include "data_inc/D_L01_002A7DA0.inc"
};

char monocle_picture_chuninninja_name[16] = {
#include "data_inc/D_L01_002A7DB0.inc"
};

char monocle_picture_doppelganger_revealed_name[32] = {
#include "data_inc/D_L01_002A7DC0.inc"
};

char monocle_picture_henchbot_name[16] = {
#include "data_inc/D_L01_002A7DE0.inc"
};

char monocle_picture_nightwatchman_name[24] = {
#include "data_inc/D_L01_002A7DF0.inc"
};

char monocle_picture_tankman_name[16] = {
#include "data_inc/D_L01_002A7E08.inc"
};

char monocle_picture_tankmandiver_name[24] = {
#include "data_inc/D_L01_002A7E18.inc"
};

char monocle_picture_boltthief_name[16] = {
#include "data_inc/D_L01_002A7E30.inc"
};

char monocle_picture_gooslinger_name[16] = {
#include "data_inc/D_L01_002A7E40.inc"
};

char monocle_picture_tourist_male_name[24] = {
#include "data_inc/D_L01_002A7E50.inc"
};

char monocle_picture_tourist_female_name[24] = {
#include "data_inc/D_L01_002A7E68.inc"
};

char monocle_picture_waitress_name[16] = {
#include "data_inc/D_L01_002A7E80.inc"
};

char monocle_picture_casinowatchman_w_name[24] = {
#include "data_inc/D_L01_002A7E90.inc"
};

char monocle_picture_casinowatchman_b_name[24] = {
#include "data_inc/D_L01_002A7EA8.inc"
};

char monocle_picture_staticmidge_name[16] = {
#include "data_inc/D_L01_002A7EC0.inc"
};

char monocle_picture_kingpin_name[16] = {
#include "data_inc/D_L01_002A7ED0.inc"
};

char monocle_picture_spiderbotscuba_name[24] = {
#include "data_inc/D_L01_002A7EE0.inc"
};

char monocle_picture_amoeboid_med_g_name[24] = {
#include "data_inc/D_L01_002A7EF8.inc"
};

char monocle_picture_amoeboid_sm_g_name[24] = {
#include "data_inc/D_L01_002A7F10.inc"
};

char monocle_picture_securitydog_name[16] = {
#include "data_inc/D_L01_002A7F28.inc"
};

char monocle_picture_drone_name[16] = {
#include "data_inc/D_L01_002A7F38.inc"
};

char monocle_picture_jack_name[16] = {
#include "data_inc/D_L01_002A7F48.inc"
};

char monocle_picture_deepseasharktigator_name[24] = {
#include "data_inc/D_L01_002A7F58.inc"
};

char monocle_picture_spore_name[16] = {
#include "data_inc/D_L01_002A7F70.inc"
};

char monocle_picture_klunk_name[16] = {
#include "data_inc/D_L01_002A7F80.inc"
};

char monocle_picture_roboratchet_name[16] = {
#include "data_inc/D_L01_002A7F90.inc"
};

char monocle_picture_nefarious_name[16] = {
#include "data_inc/D_L01_002A7FA0.inc"
};

char holo_monocle_good_side_hint[24] = {
#include "data_inc/D_L01_002A8028.inc"
};

char holo_monocle_ten_pounds_hint[24] = {
#include "data_inc/D_L01_002A8040.inc"
};

char holo_monocle_closeup_hint[16] = {
#include "data_inc/D_L01_002A8058.inc"
};

char holo_monocle_bad_angles_hint[24] = {
#include "data_inc/D_L01_002A8068.inc"
};

/* Jump table of a switch. */
u32 switch_holo_monocle_meat_and_potatoes[6] = {
#include "data_inc/D_L01_002A8080.inc"
};

u32 holo_monocle_sounds[6] = {
#include "data_inc/D_L01_002AC480.inc"
};

/* Origin of the glance in the frame of the monocle. */
Vec4 holo_monocle_eye_offset[1] = {
#include "data_inc/D_L01_002AC498.inc"
};

/* Place of the gadget in the first person view. */
VectorSlot holo_monocle_first_person_offset[1] = {0}; /* D_L01_002AC4A8 */

/* Sizes of the turning rings of the panels. */
s32 holo_monocle_ring_sizes[12] = {
#include "data_inc/D_L01_002AC4B8.inc"
};

/* Places of the turning rings of the panels. */
ScreenPoint holo_monocle_ring_positions[12] = {
#include "data_inc/D_L01_002AC4E8.inc"
};

u32 D_L04_002C87F8[2] = {0}; /* D_L04_002C87F8 */

MobyTypeInfo HoloMonocle_typeInfo[1] = {
#include "data_inc/HoloMonocle_typeInfo.inc"
};
