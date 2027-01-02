MobyTypeInfo Arena1CameraStand_typeInfo[1] = {
#include "data_inc/Arena1CameraStand_typeInfo.inc"
};

MobyTypeInfo Arena1CellBridge_typeInfo[1] = {
#include "data_inc/Arena1CellBridge_typeInfo.inc"
};

MobyTypeInfo Arena1CellCollection_typeInfo[1] = {
#include "data_inc/Arena1CellCollection_typeInfo.inc"
};

MobyTypeInfo Arena1CellDoor_typeInfo[1] = {
#include "data_inc/Arena1CellDoor_typeInfo.inc"
};

MobyTypeInfo Arena1CellblockCtrl_typeInfo[1] = {
#include "data_inc/Arena1CellblockCtrl_typeInfo.inc"
};

MobyTypeInfoSlot Arena1Controller_typeInfo[1] = {
#include "data_inc/Arena1Controller_typeInfo.inc"
};

MobyTypeInfo Arena1FanCover_typeInfo[1] = {
#include "data_inc/Arena1FanCover_typeInfo.inc"
};

MobyTypeInfo Arena1Screwlevator_typeInfo[1] = {
#include "data_inc/Arena1Screwlevator_typeInfo.inc"
};

MobyTypeInfo Arena1WaveHazards_typeInfo[1] = {
#include "data_inc/Arena1WaveHazards_typeInfo.inc"
};

LWSHRAPNEL_Config arena1_camera_stand_shrapnel[1] = {
#include "data_inc/D_L03_00294800.inc"
};

u8 arena1_hunter_mode[8] = {0}; /* D_L03_00294880 */

char arena1_dialog_text[256] = {0}; /* D_L03_00294888 */

char arena1_camera_stand_class_name[24] = {
#include "data_inc/D_L03_002CF608.inc"
};

char arena1_cellblock_ctrl_class_name[24] = {
#include "data_inc/D_L03_002CF688.inc"
};

char arena1_cell_bridge_class_name[24] = {
#include "data_inc/D_L03_002CF708.inc"
};

char arena1_cell_collection_class_name[24] = {
#include "data_inc/D_L03_002CF788.inc"
};

char arena1_cell_door_class_name[16] = {
#include "data_inc/D_L03_002CF808.inc"
};

char arena1_controller_class_name[24] = {
#include "data_inc/D_L03_002CF968.inc"
};

/* Jump table of a switch. */
u32 switch_arena1_controller_update[12] = {
#include "data_inc/D_L03_002CF9F0.inc"
};

char arena1_fan_cover_class_name[16] = {
#include "data_inc/D_L03_002CFA98.inc"
};

char arena1_screwlevator_class_name[24] = {
#include "data_inc/D_L03_002CFB10.inc"
};

char arena1_wave_hazards_class_name[24] = {
#include "data_inc/D_L03_002CFB90.inc"
};

char arena1_camera_stand_pvars_name[24] = {
#include "data_inc/D_L03_002D3F88.inc"
};

char arena1_cell_collection_pvars_name[32] = {
#include "data_inc/D_L03_002D3FB8.inc"
};

char arena1_cellblock_ctrl_pvars_name[32] = {
#include "data_inc/D_L03_002D3FD8.inc"
};

char arena1_screwlevator_pvars_name[24] = {
#include "data_inc/D_L03_002D3FF8.inc"
};

char arena1_cell_bridge_pvars_name[24] = {
#include "data_inc/D_L03_002D4010.inc"
};

char arena1_cell_door_pvars_name[24] = {
#include "data_inc/D_L03_002D4028.inc"
};

/* Name hashes of the sounds. */
u32 arena_cellblock_control_sounds[4] = {
#include "data_inc/D_L03_002D4040.inc"
};

char arena1_controller_pvars_name[24] = {
#include "data_inc/D_L03_002D4050.inc"
};

char arena1_wave_hazards_pvars_name[24] = {
#include "data_inc/D_L03_002D4078.inc"
};

char arena1_fan_cover_pvars_name[24] = {
#include "data_inc/D_L03_002D4158.inc"
};

/* Chance that a chunk of the screw is there, by mode. */
f32 arena_screw_chunk_chances[4] = {
#include "data_inc/D_L03_002D4170.inc"
};
