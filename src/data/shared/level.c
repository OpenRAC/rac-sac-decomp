/* Handle of the mesh that holds the terrain. */
u32 level_static_mesh[1] = {
#include "data_inc/D_L01_0024D210.inc"
};

/* One bit for each sky layer that is drawn. */
u32 level_sky_visibility[1] = {
#include "data_inc/D_L01_0024D214.inc"
};

/* Counted while the sky files are loaded. */
u8 level_sky_layer_count[4] = {0}; /* D_L01_0024D218 */

/* Drawn with the static mesh. */
DataAddress level_curved_surface[1] = {0}; /* D_L01_0024D21C */

/* One bit for each group of the level that is drawn. */
u64 level_visibility_mask[1] = {
#include "data_inc/D_L01_0024D220.inc"
};

/* A reset brings back the objects destroyed since the continue point. */
u8 level_clear_destroyed_mobys[8] = {
#include "data_inc/D_L01_0024D228.inc"
};

/* Inside a trigger its groups are visible. */
LevelRegion level_regions[32] = {0}; /* D_L01_0024D230 */

u32 level_region_count[2] = {0}; /* D_L01_0024D430 */

/* Groups hidden in the next update. */
u64 level_groups_forced_off[1] = {0}; /* D_L01_0024D438 */

/* Groups shown in the next update. */
u64 level_groups_forced_on[1] = {0}; /* D_L01_0024D440 */

/* Keeps the help message of the level from coming back. */
u8 level_help_shown[4] = {0}; /* D_L01_0024D448 */

/* Copies of the placed objects and the bits of those that do not come back. */
DataAddress level_backup[1] = {0}; /* D_L01_0024D44C */

u8 level_regions_enabled[1] = {
#include "data_inc/D_L01_0024D450.inc"
};

/* Level to enter when the change is done; negative when there is none. */
s32 level_change_target[1] = {
#include "data_inc/D_L01_0024D61C.inc"
};

/* Frames left before the screen fades out. */
s32 level_change_delay[2] = {0}; /* D_L01_0024D658 */

/* Names of the asset groups of a level. */
TextAddress level_exec_asset_group_names[14] = {
#include "data_inc/D_L01_0026A708.inc"
};

char level_def_map_name[96] = {
#include "data_inc/D_L01_0028E488.inc"
};

char main_text_database_path[24] = {
#include "data_inc/D_L01_00291C18.inc"
};

char help_text_database_path[24] = {
#include "data_inc/D_L01_00291C30.inc"
};

char level_render_profile_name[16] = {
#include "data_inc/D_L01_00291C48.inc"
};

char level_post_render_profile_name[24] = {
#include "data_inc/D_L01_00291C58.inc"
};

/* Jump table of a switch. */
u32 switch_level_get_hero_skin_to_load[25] = {
#include "data_inc/D_L01_00291C70.inc"
};

char level_xml_path_format[24] = {
#include "data_inc/D_L01_00292570.inc"
};

char level_load_profile_name[48] = {
#include "data_inc/D_L01_002929D0.inc"
};

/* Game type of each level. */
s32 level_game_types[34] = {
#include "data_inc/D_L01_00293B90.inc"
};

/* Experience that each level gives. */
LevelExperience level_experience_totals[31] = {
#include "data_inc/D_L01_00293C18.inc"
};

char level_changer_class_name[16] = {
#include "data_inc/D_L01_002A8590.inc"
};

char level_changer_pvars_name[24] = {
#include "data_inc/D_L01_002AC658.inc"
};

s32 level_settings_link_count[1] = {0}; /* D_L03_00295BB4 */

char level_settings_class_name[16] = {
#include "data_inc/D_L03_002D1AB0.inc"
};

char level_settings_pvars_name[24] = {
#include "data_inc/D_L03_002D7018.inc"
};

char level_start_cam_class_name[16] = {
#include "data_inc/D_L07_00296708.inc"
};

char level_start_cam_pvars_name[24] = {
#include "data_inc/D_L07_00299AD0.inc"
};

/* Set by the continue points of the level. */
u8 G_bLevelHasCP[1] = {0}; /* G_bLevelHasCP */

f32 G_levelMusicDefaultDuckVolume[1] = {
#include "data_inc/G_levelMusicDefaultDuckVolume.inc"
};

MobyTypeInfo LevelChanger_typeInfo[1] = {
#include "data_inc/LevelChanger_typeInfo.inc"
};

MobyTypeInfo LevelSettings_typeInfo[1] = {
#include "data_inc/LevelSettings_typeInfo.inc"
};

MobyTypeInfo LevelStartCam_typeInfo[1] = {
#include "data_inc/LevelStartCam_typeInfo.inc"
};

/* Experience that each level needs and the hitpoints that it gives. */
HeroLevelTable g_LevelProgressionExperienceData_Clank[1] = {
#include "data_inc/g_LevelProgressionExperienceData_Clank.inc"
};

/* Experience that each level needs and the hitpoints that it gives. */
HeroLevel g_LevelProgressionExperienceData_Ratchet[71] = {
#include "data_inc/g_LevelProgressionExperienceData_Ratchet.inc"
};

/* Object that plays the entry and exit animations of the level. */
DataAddress g_levelEntryExitAnimation[1] = {0}; /* g_levelEntryExitAnimation */

DataAddress g_pLevelWadData[1] = {0}; /* g_pLevelWadData */
