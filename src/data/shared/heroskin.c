/* Skin chosen for the hero. */
s32 single_player_skin[1] = {0}; /* D_L01_00254140 */

/* World that holds the loaded skin. */
DataAddress hero_skin_world[SIZE_hero_skin_world] = {0}; /* D_L01_00254144 */

/* By skin number. */
TextAddress hero_skin_names[26] = {
#include "data_inc/D_L01_00254148.inc"
};

char geom_def_allocator_name[80] = {
#include "data_inc/D_L01_00293418.inc"
};

char skin_name_ratchet_jail[16] = {
#include "data_inc/D_L01_00293468.inc"
};

char skin_name_ratchet_shower[16] = {
#include "data_inc/D_L01_00293478.inc"
};

char hero_skin_name_7[16] = {
#include "data_inc/D_L01_00293488.inc"
};

char hero_skin_name_8[16] = {
#include "data_inc/D_L01_00293498.inc"
};

char hero_skin_name_9[16] = {
#include "data_inc/D_L01_002934A8.inc"
};

char hero_skin_name_10[8] = {
#include "data_inc/D_L01_002934B8.inc"
};

char skin_name_clank[8] = {
#include "data_inc/D_L01_002934C0.inc"
};

char skin_name_clank_cowboy[16] = {
#include "data_inc/D_L01_002934C8.inc"
};

char hero_skin_name_13[8] = {
#include "data_inc/D_L01_002934D8.inc"
};

char hero_skin_name_14[16] = {
#include "data_inc/D_L01_002934E0.inc"
};

char hero_skin_name_15[16] = {
#include "data_inc/D_L01_002934F0.inc"
};

char hero_skin_name_16[16] = {
#include "data_inc/D_L01_00293500.inc"
};

char hero_skin_name_17[8] = {
#include "data_inc/D_L01_00293510.inc"
};

char skin_name_qwark[8] = {
#include "data_inc/D_L01_00293518.inc"
};

char skin_name_qwark_cowboy[16] = {
#include "data_inc/D_L01_00293520.inc"
};

char hero_skin_name_20[16] = {
#include "data_inc/D_L01_00293530.inc"
};

char hero_skin_name_21[16] = {
#include "data_inc/D_L01_00293540.inc"
};

char skin_name_giant_qwark[16] = {
#include "data_inc/D_L01_00293550.inc"
};

char hero_skin_name_25[16] = {
#include "data_inc/D_L01_00293560.inc"
};

char heroskin_load_source_text[104] = {
#include "data_inc/D_L01_00293570.inc"
};

char heroskin_mesh_missing_message[32] = {
#include "data_inc/D_L01_002935D8.inc"
};

char geom_instance_allocator_name[96] = {
#include "data_inc/D_L01_002935F8.inc"
};

char heroskin_mesh_found_message[40] = {
#include "data_inc/D_L01_00293658.inc"
};

char heroskin_get_mesh_source_text[64] = {
#include "data_inc/D_L01_00293680.inc"
};

char heroskin_mesh_failed_message[40] = {
#include "data_inc/D_L01_002936C0.inc"
};

char cooked_name_ratchet_jail[24] = {
#include "data_inc/D_L01_002936E8.inc"
};

char cooked_name_klunk_ratchet[32] = {
#include "data_inc/D_L01_00293700.inc"
};

char cooked_name_ratchet_kung_fu[24] = {
#include "data_inc/D_L01_00293720.inc"
};

char cooked_name_ratchet_zombie[24] = {
#include "data_inc/D_L01_00293738.inc"
};

char cooked_name_dan[16] = {
#include "data_inc/D_L01_00293750.inc"
};

char cooked_name_ratchet_shower[24] = {
#include "data_inc/D_L01_00293760.inc"
};

char cooked_name_clank[16] = {
#include "data_inc/D_L01_00293778.inc"
};

char cooked_name_clank_seventies[24] = {
#include "data_inc/D_L01_00293788.inc"
};

char cooked_name_clank_cop[16] = {
#include "data_inc/D_L01_002937A0.inc"
};

char cooked_name_clank_blender[24] = {
#include "data_inc/D_L01_002937B0.inc"
};

char cooked_name_clank_cowboy[24] = {
#include "data_inc/D_L01_002937C8.inc"
};

char cooked_name_klunk[16] = {
#include "data_inc/D_L01_002937E0.inc"
};

char cooked_name_zoni[16] = {
#include "data_inc/D_L01_002937F0.inc"
};

char cooked_name_qwark[16] = {
#include "data_inc/D_L01_00293800.inc"
};

char cooked_name_qwark_maid[16] = {
#include "data_inc/D_L01_00293810.inc"
};

char cooked_name_qwark_luchador[24] = {
#include "data_inc/D_L01_00293820.inc"
};

char cooked_name_qwark_cowboy[24] = {
#include "data_inc/D_L01_00293838.inc"
};

char cooked_name_giant_qwark[24] = {
#include "data_inc/D_L01_00293850.inc"
};

char heroskin_cooked_name_source_text[56] = {
#include "data_inc/D_L01_00293868.inc"
};

char heroskin_unknown_skin_message[24] = {
#include "data_inc/D_L01_002938A0.inc"
};

char actor_path_format[16] = {
#include "data_inc/D_L01_002938B8.inc"
};

u32 D_L01_002938C8[2] = {0}; /* D_L01_002938C8 */

/* Jump table of a switch. */
u32 switch_heroskin_get_cooked_char_name[26] = {
#include "data_inc/D_L01_002938D0.inc"
};

char hero_cooked_path_format[16] = {
#include "data_inc/D_L01_00293938.inc"
};

char hero_model_path_format[8] = {
#include "data_inc/D_L01_00293948.inc"
};

char heroskin_default_source_text[48] = {
#include "data_inc/D_L01_00293950.inc"
};

/* Jump table of a switch. */
u32 switch_heroskin_get_default_skin[26] = {
#include "data_inc/D_L01_00293980.inc"
};

DataAddress _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst[1] = {0}; /* _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst */

VirtualEntry _vt$t12ApeTFreeList1Z10ApeGeomDef[7] = {
#include "data_inc/_vt$t12ApeTFreeList1Z10ApeGeomDef.inc"
};
