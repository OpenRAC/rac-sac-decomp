/* Number of the level whose world the module loads. */
s32 level05_highstakes_start_level[2] = {
#include "data_inc/D_L15_0023B28C.inc"
};

/* Electric arcs of a shocked henchbot. */
Electric_ConfigSlot henchbot_highstakes_shock[1] = {
#include "data_inc/D_L15_00259728.inc"
};

NavigateParams henchbot_highstakes_walk_navigation[1] = {
#include "data_inc/D_L15_00259780.inc"
};

NavigateParams henchbot_highstakes_run_navigation[1] = {
#include "data_inc/D_L15_002597B0.inc"
};

/* The moby of the sexy bot. */
u32 sexy_bot_instance[1] = {0}; /* D_L15_0025A2F0 */

/* Time at which the module was built, for the memory report. */
char level05_highstakes_build_time[16] = {
#include "data_inc/D_L15_0027F138.inc"
};

char sexy_bot_class_name[8] = {
#include "data_inc/D_L15_00295ED8.inc"
};

/* Names of the five effects that are drawn over the picture. */
char highstakes_post_process_effect_names[64] = {
#include "data_inc/D_L15_002968E0.inc"
};

char cam_fad_ob_llvl05_table_leg01_form_name[32] = {
#include "data_inc/D_L15_00296A80.inc"
};

char clank_cowboy_form_name[16] = {
#include "data_inc/D_L15_00296AB0.inc"
};

char ninja_form_name_l15[8] = {
#include "data_inc/D_L15_00296B10.inc"
};

u32 henchbot_highstakes_sounds[2] = {
#include "data_inc/D_L15_002982B8.inc"
};

MobyTableEntry LEVEL05_HIGHSTAKES_s_mobyTable[74] = {
#include "data_inc/LEVEL05_HIGHSTAKES_s_mobyTable.inc"
};

s32 LEVEL05_HIGHSTAKES_s_nMobyTableEntries[1] = {
#include "data_inc/LEVEL05_HIGHSTAKES_s_nMobyTableEntries.inc"
};

char LEVEL05_HIGHSTAKES_s_wadFilename[48] = {
#include "data_inc/LEVEL05_HIGHSTAKES_s_wadFilename.inc"
};

/* Material of the back of a card. */
u32 g_HSCard_backMat[1] = {
#include "data_inc/g_HSCard_backMat.inc"
};

/* Materials of the card faces, by atlas. */
u32 g_HSCard_texAtlas[9] = {
#include "data_inc/g_HSCard_texAtlas.inc"
};

IceShardsConfig g_HSClank_IceConfig[1] = {
#include "data_inc/g_HSClank_IceConfig.inc"
};

TEntryVTable g_HenchbotHS_targetControllerVTBL[1] = {
#include "data_inc/g_HenchbotHS_targetControllerVTBL.inc"
};

IceShardsConfig g_l5cgc_IceConfig[1] = {
#include "data_inc/g_l5cgc_IceConfig.inc"
};
