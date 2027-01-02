/* Name hash of the model that the vendor shows for each gadget. */
u32 vendor_gadget_forms[40] = {
#include "data_inc/D_L01_00265788.inc"
};

/* Display settings of an item that the tables lack. */
VendorItemInfo vendor_default_item_info[1] = {
#include "data_inc/D_L01_00265828.inc"
};

/* Display settings of each gadget on sale. */
VendorItemInfo vendor_gadget_item_infos[23] = {
#include "data_inc/D_L01_00265848.inc"
};

/* Display settings of each weapon modification on sale. */
VendorItemInfo vendor_mod_item_infos[8] = {
#include "data_inc/D_L01_00265B28.inc"
};

/* Display settings of the ammunition of each weapon. */
VendorItemInfo vendor_ammo_item_infos[17] = {
#include "data_inc/D_L01_00265C28.inc"
};

/* State of the vendor screen. */
s32 vendor_state[1] = {0}; /* D_L01_00265E48 */

/* Whether the player can pay for the selected item. */
u8 vendor_can_buy[4] = {0}; /* D_L01_00265E4C */

/* Price of the selected item or quantity. */
u32 vendor_price[1] = {0}; /* D_L01_00265E50 */

/* Quantity of ammunition to buy. */
s32 vendor_quantity[1] = {0}; /* D_L01_00265E54 */

/* Whether the menu holds something on sale. */
u8 vendor_has_items[1] = {0}; /* D_L01_00265E58 */

/* Requests a save when the screen closes. */
u8 vendor_bought_something[1] = {0}; /* D_L01_00265E59 */

u8 vendor_has_affordable_item[1] = {0}; /* D_L01_00265E5A */

/* Requests the price of the selected item again. */
u8 vendor_refresh_price[1] = {
#include "data_inc/D_L01_00265E5B.inc"
};

u32 vendor_exit_callback[1] = {0}; /* D_L01_00265E5C */

s32 vendor_exit_callback_argument[1] = {0}; /* D_L01_00265E60 */

/* Visible fraction of the screen while it opens and closes. */
f32 vendor_fade[1] = {0}; /* D_L01_00265E64 */

/* Gadget that was shown last. */
u32 vendor_last_gadget[2] = {0}; /* D_L01_00265E68 */

/* Text buffer of the purchase question. */
char vendor_question_text[256] = {0}; /* D_L01_00265E70 */

/* Storage of the items of the vendor menu. */
u8 vendor_menu_buffer[4096] = {0}; /* D_L01_00265F70 */

/* Menu item whose description is on display. */
DataAddress vendor_last_item[1] = {0}; /* D_L01_00266F70 */

/* Name hash of the type of the shown model. */
u32 vendor_shown_type[1] = {0}; /* D_L01_00266F74 */

/* Name hash of the form of the shown model. */
u32 vendor_shown_form[1] = {0}; /* D_L01_00266F78 */

/* Whether the shown model stands for ammunition. */
u8 vendor_shows_ammo[4] = {0}; /* D_L01_00266F7C */

/* Name of the picture of an unknown item. */
TextAddress vendor_default_picture_name[1] = {
#include "data_inc/D_L01_00266F80.inc"
};

char vendor_melee_finisher_hint[24] = {
#include "data_inc/D_L01_002A0808.inc"
};

/* Jump table of a switch. */
u32 switch_scrnvendor_process_purchase[12] = {
#include "data_inc/D_L01_002A0820.inc"
};

/* Jump table of a switch. */
u32 switch_scrnvendor_update[8] = {
#include "data_inc/D_L01_002A0850.inc"
};

/* Jump table of a switch. */
u32 switch_scrnvendor_render[6] = {
#include "data_inc/D_L01_002A0870.inc"
};

char vendor_ammo_type_name[16] = {
#include "data_inc/D_L01_002A0888.inc"
};

char vendor_picture_path_format[16] = {
#include "data_inc/D_L01_002A0898.inc"
};

char vendor_default_picture_name_text[16] = {
#include "data_inc/D_L01_002A08A8.inc"
};

char vendor_picture_name_format[8] = {
#include "data_inc/D_L01_002A08B8.inc"
};

char vendor_titan_prefix[8] = {
#include "data_inc/D_L01_002A08C0.inc"
};

char vendor_picture_throw_tie[16] = {
#include "data_inc/D_L01_002A08C8.inc"
};

char vendor_picture_cuff_link[16] = {
#include "data_inc/D_L01_002A08D8.inc"
};

char vendor_picture_tangle_vine[24] = {
#include "data_inc/D_L01_002A08E8.inc"
};

char vendor_picture_fountain_pen[16] = {
#include "data_inc/D_L01_002A0900.inc"
};

char vendor_picture_flamethrower_pen[16] = {
#include "data_inc/D_L01_002A0910.inc"
};

char vendor_picture_holo_knuckles[16] = {
#include "data_inc/D_L01_002A0920.inc"
};

char vendor_picture_umbrella[16] = {
#include "data_inc/D_L01_002A0930.inc"
};

char vendor_picture_dual_lacerators[16] = {
#include "data_inc/D_L01_002A0940.inc"
};

char vendor_picture_shard_gun[16] = {
#include "data_inc/D_L01_002A0950.inc"
};

char vendor_picture_bee_mine[8] = {
#include "data_inc/D_L01_002A0960.inc"
};

char vendor_picture_shock_rocket[16] = {
#include "data_inc/D_L01_002A0968.inc"
};

char vendor_picture_walloper[16] = {
#include "data_inc/D_L01_002A0978.inc"
};

char vendor_picture_plasma_whip[16] = {
#include "data_inc/D_L01_002A0988.inc"
};

char vendor_picture_pork_bomb[16] = {
#include "data_inc/D_L01_002A0998.inc"
};

char vendor_picture_mine_launcher[16] = {
#include "data_inc/D_L01_002A09A8.inc"
};

char vendor_picture_ryno[8] = {
#include "data_inc/D_L01_002A09B8.inc"
};

char vendor_picture_pda[8] = {
#include "data_inc/D_L01_002A09C0.inc"
};

char vendor_picture_bolt_transfer[16] = {
#include "data_inc/D_L01_002A09C8.inc"
};

char vendor_picture_hypno_watch[16] = {
#include "data_inc/D_L01_002A09D8.inc"
};

char vendor_picture_super_kick[16] = {
#include "data_inc/D_L01_002A09E8.inc"
};

char vendor_picture_kick_blast[16] = {
#include "data_inc/D_L01_002A09F8.inc"
};

char vendor_picture_kicksplosion[16] = {
#include "data_inc/D_L01_002A0A08.inc"
};

char vendor_picture_bolt_grabber[16] = {
#include "data_inc/D_L01_002A0A18.inc"
};

char vendor_picture_tie_ammo[16] = {
#include "data_inc/D_L01_002A0A28.inc"
};

char vendor_picture_cuff_ammo[16] = {
#include "data_inc/D_L01_002A0A38.inc"
};

char vendor_picture_vine_ammo[16] = {
#include "data_inc/D_L01_002A0A48.inc"
};

char vendor_picture_knuckle_ammo[24] = {
#include "data_inc/D_L01_002A0A58.inc"
};

char vendor_picture_umbrella_ammo[16] = {
#include "data_inc/D_L01_002A0A70.inc"
};

char vendor_picture_flamethrower_ammo[24] = {
#include "data_inc/D_L01_002A0A80.inc"
};

char vendor_picture_money_clip_ammo[16] = {
#include "data_inc/D_L01_002A0A98.inc"
};

char vendor_picture_default_ammo[24] = {
#include "data_inc/D_L01_002A0AA8.inc"
};

char vendor_picture_holo_monocle[16] = {
#include "data_inc/D_L01_002A0AC0.inc"
};

char vendor_picture_thermoptic_glasses[24] = {
#include "data_inc/D_L01_002A0AD0.inc"
};

char vendor_picture_jet_boots[16] = {
#include "data_inc/D_L01_002A0AE8.inc"
};

char vendor_picture_omni_key[8] = {
#include "data_inc/D_L01_002A0AF8.inc"
};

char vendor_picture_map_o_matic[16] = {
#include "data_inc/D_L01_002A0B00.inc"
};

char vendor_picture_box_breaker[16] = {
#include "data_inc/D_L01_002A0B10.inc"
};

char vendor_picture_max_ammo[8] = {
#include "data_inc/D_L01_002A0B20.inc"
};

char vendor_picture_seeker_mod[16] = {
#include "data_inc/D_L01_002A0B28.inc"
};

char vendor_picture_hunter_mod[16] = {
#include "data_inc/D_L01_002A0B38.inc"
};

char vendor_picture_icy_mod[8] = {
#include "data_inc/D_L01_002A0B48.inc"
};

char vendor_picture_explosive_mod[24] = {
#include "data_inc/D_L01_002A0B50.inc"
};

char vendor_picture_killer_honey_mod[16] = {
#include "data_inc/D_L01_002A0B68.inc"
};

char vendor_picture_static_charge_mod[16] = {
#include "data_inc/D_L01_002A0B78.inc"
};

char vendor_picture_taser_mod[16] = {
#include "data_inc/D_L01_002A0B88.inc"
};

char vendor_picture_light_speed_mod[16] = {
#include "data_inc/D_L01_002A0B98.inc"
};

char vendor_picture_flame_trail_mod[16] = {
#include "data_inc/D_L01_002A0BA8.inc"
};

char vendor_picture_fire_snake_mod[16] = {
#include "data_inc/D_L01_002A0BB8.inc"
};

char vendor_picture_war_pig_mod[16] = {
#include "data_inc/D_L01_002A0BC8.inc"
};

char vendor_picture_tasty_pig_mod[16] = {
#include "data_inc/D_L01_002A0BD8.inc"
};

char vendor_picture_ordnance_mod[16] = {
#include "data_inc/D_L01_002A0BE8.inc"
};

char vendor_picture_persistence_mod[16] = {
#include "data_inc/D_L01_002A0BF8.inc"
};

char vendor_picture_fountain_pen_ammo[16] = {
#include "data_inc/D_L01_002A0C08.inc"
};

char vendor_picture_hypno_watch_ammo[16] = {
#include "data_inc/D_L01_002A0C18.inc"
};

char vendor_picture_pork_bomb_ammo[16] = {
#include "data_inc/D_L01_002A0C28.inc"
};

char vendor_picture_lacerators_ammo[16] = {
#include "data_inc/D_L01_002A0C38.inc"
};

char vendor_picture_mine_launcher_ammo[16] = {
#include "data_inc/D_L01_002A0C48.inc"
};

char vendor_picture_bee_mine_ammo[16] = {
#include "data_inc/D_L01_002A0C58.inc"
};

char vendor_picture_plasma_whip_ammo[16] = {
#include "data_inc/D_L01_002A0C68.inc"
};

char vendor_picture_shard_gun_ammo[16] = {
#include "data_inc/D_L01_002A0C78.inc"
};

char vendor_picture_shock_rocket_ammo[16] = {
#include "data_inc/D_L01_002A0C88.inc"
};

char vendor_picture_walloper_ammo[24] = {
#include "data_inc/D_L01_002A0C98.inc"
};

/* Jump table of a switch. */
u32 switch_scrnvendor_to_stream_txt_id[24] = {
#include "data_inc/D_L01_002A0CB0.inc"
};

/* Jump table of a switch. */
u32 switch_scrnvendor_to_stream_txt_id_2[18] = {
#include "data_inc/D_L01_002A0D10.inc"
};

/* Jump table of a switch. */
u32 switch_scrnvendor_render_3[6] = {
#include "data_inc/D_L03_002C9710.inc"
};

/* Jump table of a switch. */
u32 switch_scrnvendor_render_5[6] = {
#include "data_inc/D_L11_002B9C70.inc"
};

/* Jump table of a switch. */
u32 switch_scrnvendor_render_6[6] = {
#include "data_inc/D_L24_00252EF0.inc"
};
