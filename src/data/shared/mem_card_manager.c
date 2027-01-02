s32 save_menu_selection[1] = {0}; /* D_L01_00256814 */

u8 save_menu_completed[1] = {0}; /* D_L01_00256818 */

u8 save_menu_slots_loaded[1] = {0}; /* D_L01_00256819 */

u8 save_menu_attempts[2] = {0}; /* D_L01_0025681A */

f32 save_menu_write_wait[1] = {0}; /* D_L01_0025681C */

u8 D_L01_00256820[4] = {0}; /* D_L01_00256820 */

f32 save_menu_icon_wait[1] = {0}; /* D_L01_00256824 */

u32 save_menu_slot_color[1] = {
#include "data_inc/D_L01_00256828.inc"
};

u32 save_menu_highlight_color[1] = {
#include "data_inc/D_L01_0025682C.inc"
};

u32 save_menu_outline_color[1] = {
#include "data_inc/D_L01_00256830.inc"
};

s16 save_menu_slot_x[1] = {
#include "data_inc/D_L01_00256834.inc"
};

s16 save_menu_slot_y[1] = {
#include "data_inc/D_L01_00256836.inc"
};

s16 save_menu_row_gap[1] = {
#include "data_inc/D_L01_00256838.inc"
};

s16 save_menu_column_gap[1] = {0}; /* D_L01_0025683A */

s16 save_menu_picture_width[1] = {
#include "data_inc/D_L01_0025683C.inc"
};

s16 save_menu_picture_height[1] = {
#include "data_inc/D_L01_0025683E.inc"
};

s16 save_menu_box_width[1] = {
#include "data_inc/D_L01_00256840.inc"
};

s16 save_menu_outline_width[1] = {
#include "data_inc/D_L01_00256842.inc"
};

f32 save_menu_highlight_time[1] = {0}; /* D_L01_00256844 */

f32 save_menu_highlight_period[1] = {
#include "data_inc/D_L01_00256848.inc"
};

u8 save_menu_highlight_rising[2] = {
#include "data_inc/D_L01_0025684C.inc"
};

s16 save_menu_title_x[1] = {
#include "data_inc/D_L01_0025684E.inc"
};

s16 save_menu_title_y[1] = {
#include "data_inc/D_L01_00256850.inc"
};

s16 save_menu_hint_x[1] = {
#include "data_inc/D_L01_00256852.inc"
};

s16 save_menu_hint_y[1] = {
#include "data_inc/D_L01_00256854.inc"
};

s16 save_menu_cancel_x[1] = {
#include "data_inc/D_L01_00256856.inc"
};

f32 save_menu_detail_scale[1] = {
#include "data_inc/D_L01_00256858.inc"
};

f32 save_menu_planet_scale[1] = {
#include "data_inc/D_L01_0025685C.inc"
};

s16 save_menu_date_x[1] = {
#include "data_inc/D_L01_00256860.inc"
};

s16 save_menu_date_y[1] = {
#include "data_inc/D_L01_00256862.inc"
};

s16 save_menu_time_x[1] = {
#include "data_inc/D_L01_00256864.inc"
};

s16 save_menu_time_y[1] = {
#include "data_inc/D_L01_00256866.inc"
};

s16 save_menu_bolts_x[1] = {
#include "data_inc/D_L01_00256868.inc"
};

s16 save_menu_bolts_y[1] = {
#include "data_inc/D_L01_0025686A.inc"
};

s16 save_menu_icon_x[1] = {
#include "data_inc/D_L01_0025686C.inc"
};

s16 save_menu_icon_y[1] = {
#include "data_inc/D_L01_0025686E.inc"
};

s16 save_menu_planet_x[1] = {
#include "data_inc/D_L01_00256870.inc"
};

s16 save_menu_planet_y[1] = {
#include "data_inc/D_L01_00256872.inc"
};

u16 save_menu_icon_size[1] = {
#include "data_inc/D_L01_00256874.inc"
};

s16 save_menu_empty_text_y[1] = {
#include "data_inc/D_L01_00256876.inc"
};

/* First code and first character of the digits and letters. */
SjisCode sjis_character_ranges[4] = {
#include "data_inc/D_L01_00256878.inc"
};

/* Codes of the characters that are no digits and no letters. */
SjisCode sjis_symbols[34] = {
#include "data_inc/D_L01_00256888.inc"
};

char memcard_product_prefix[8] = {
#include "data_inc/D_L01_0029C0A0.inc"
};

char memcard_product_number[8] = {
#include "data_inc/D_L01_0029C0A8.inc"
};

char memcard_save_suffix[8] = {
#include "data_inc/D_L01_0029C0B0.inc"
};

char mcman_module_name[16] = {
#include "data_inc/D_L01_0029C0B8.inc"
};

char mcserv_module_name[16] = {
#include "data_inc/D_L01_0029C0C8.inc"
};

char memcard_init_failed_message[40] = {
#include "data_inc/D_L01_0029C0D8.inc"
};

/* Jump table of a switch. */
u32 switch_mem_card_manager_update_logics_state_2[42] = {
#include "data_inc/D_L01_0029C100.inc"
};

char memcard_root_path[8] = {
#include "data_inc/D_L01_0029C1A8.inc"
};

char memcard_folder_format[8] = {
#include "data_inc/D_L01_0029C1B0.inc"
};

char memcard_view_icon_name[16] = {
#include "data_inc/D_L01_0029C1B8.inc"
};

char memcard_view_icon_path[24] = {
#include "data_inc/D_L01_0029C1C8.inc"
};

char memcard_copy_icon_name[16] = {
#include "data_inc/D_L01_0029C1E0.inc"
};

char memcard_copy_icon_path[24] = {
#include "data_inc/D_L01_0029C1F0.inc"
};

char memcard_delete_icon_name[16] = {
#include "data_inc/D_L01_0029C208.inc"
};

char memcard_delete_icon_path[24] = {
#include "data_inc/D_L01_0029C218.inc"
};

char memcard_title[24] = {
#include "data_inc/D_L01_0029C230.inc"
};

char save_date_format[16] = {
#include "data_inc/D_L01_0029C248.inc"
};

char save_time_format[16] = {
#include "data_inc/D_L01_0029C258.inc"
};

char save_empty_date[16] = {
#include "data_inc/D_L01_0029C268.inc"
};

char save_empty_time[8] = {
#include "data_inc/D_L01_0029C278.inc"
};

char save_menu_bolts_format[8] = {
#include "data_inc/D_L01_0029C280.inc"
};

char save_empty_bolts[8] = {
#include "data_inc/D_L01_0029C288.inc"
};

/* Jump table of a switch. */
u32 switch_mem_card_manager_update_load_save_game_menu_2[24] = {
#include "data_inc/D_L01_0029C290.inc"
};

char memcard_bad_character_message[24] = {
#include "data_inc/D_L01_0029C2F0.inc"
};

char save_picture_museum[24] = {
#include "data_inc/D_L01_0029C308.inc"
};

char save_picture_skyscrapers[24] = {
#include "data_inc/D_L01_0029C320.inc"
};

char save_picture_ski_resort[24] = {
#include "data_inc/D_L01_0029C338.inc"
};

char save_picture_rio_planet[24] = {
#include "data_inc/D_L01_0029C350.inc"
};

char save_picture_casino[24] = {
#include "data_inc/D_L01_0029C368.inc"
};

char save_picture_canal_world[24] = {
#include "data_inc/D_L01_0029C380.inc"
};

char save_picture_foundry[24] = {
#include "data_inc/D_L01_0029C398.inc"
};

char save_picture_graveyard[24] = {
#include "data_inc/D_L01_0029C3B0.inc"
};

char save_picture_dam_planet[24] = {
#include "data_inc/D_L01_0029C3C8.inc"
};

char save_picture_underwater_base[32] = {
#include "data_inc/D_L01_0029C3E0.inc"
};

char save_picture_treehouse[24] = {
#include "data_inc/D_L01_0029C400.inc"
};

char save_picture_path_format[24] = {
#include "data_inc/D_L01_0029C418.inc"
};

/* Jump table of a switch. */
u32 switch_mem_card_manager_get_save_level_texture_name[32] = {
#include "data_inc/D_L01_0029C430.inc"
};

/* Jump table of a switch. */
u32 switch_mem_card_manager_get_save_level_texture_name_hash[32] = {
#include "data_inc/D_L01_0029C4B0.inc"
};

char memcard_icon_file_name[16] = {
#include "data_inc/D_L01_0029C530.inc"
};

char memcard_check_file_name[16] = {
#include "data_inc/D_L01_0029C540.inc"
};

char memcard_path_format[8] = {
#include "data_inc/D_L01_0029C550.inc"
};

char mem_card_asset_group_name_default[8] = {
#include "data_inc/D_L01_0029F398.inc"
};

char mem_card_asset_group_name_gde[8] = {
#include "data_inc/D_L01_0029F3A0.inc"
};

char mem_card_asset_group_name_skies[8] = {
#include "data_inc/D_L01_0029F3A8.inc"
};

char mem_card_asset_group_name_coll[8] = {
#include "data_inc/D_L01_0029F3B0.inc"
};

char mem_card_asset_group_name_bog[8] = {
#include "data_inc/D_L01_0029F3B8.inc"
};

char mem_card_asset_group_name_snd[8] = {
#include "data_inc/D_L01_0029F3C0.inc"
};

char mem_card_asset_group_name_mobys[8] = {
#include "data_inc/D_L01_0029F3C8.inc"
};

char mem_card_asset_group_name_ties[8] = {
#include "data_inc/D_L01_0029F3D0.inc"
};

char mem_card_asset_group_name_shrubs[8] = {
#include "data_inc/D_L01_0029F3D8.inc"
};

char mem_card_asset_group_name_textures[16] = {
#include "data_inc/D_L01_0029F3E0.inc"
};

char mem_card_asset_group_name_particles[16] = {
#include "data_inc/D_L01_0029F3F0.inc"
};

char mem_card_asset_group_name_ui[8] = {
#include "data_inc/D_L01_0029F400.inc"
};

char mem_card_asset_group_name_global[8] = {
#include "data_inc/D_L01_0029F408.inc"
};

char mem_card_asset_group_name_nav[8] = {
#include "data_inc/D_L01_0029F410.inc"
};

/* Jump table of a switch. */
u32 switch_mem_card_manager_update_load_save_game_menu_4[24] = {
#include "data_inc/D_L03_002C5130.inc"
};

/* Jump table of a switch. */
u32 switch_mem_card_manager_update_load_save_game_menu_8[24] = {
#include "data_inc/D_L11_002B5690.inc"
};

/* Jump table of a switch. */
u32 switch_mem_card_manager_update_load_save_game_menu_10[24] = {
#include "data_inc/D_L24_0024E910.inc"
};

TextAddress _14MemCardManager$s_LOAD_MENU_TITLE[1] = {0}; /* _14MemCardManager$s_LOAD_MENU_TITLE */

TextAddress _14MemCardManager$s_NEWGAME_MENU_TITLE[1] = {0}; /* _14MemCardManager$s_NEWGAME_MENU_TITLE */

TextAddress _14MemCardManager$s_SAVE_MENU_TITLE[1] = {0}; /* _14MemCardManager$s_SAVE_MENU_TITLE */

DataAddress _14MemCardManager$s_singletonInstance[1] = {0}; /* _14MemCardManager$s_singletonInstance */

/* Functions of every memory card task. */
MemCardTask _14MemCardManager$s_taskTable[12] = {
#include "data_inc/_14MemCardManager$s_taskTable.inc"
};
