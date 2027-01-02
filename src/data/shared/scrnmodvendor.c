/* State of the weapon modification vendor. */
s32 mod_vendor_state[1] = {0}; /* D_L01_00266F84 */

/* Whether the player can pay for the selected modification. */
u8 mod_vendor_can_buy[4] = {0}; /* D_L01_00266F88 */

/* Price of the selected modification. */
u32 mod_vendor_price[1] = {0}; /* D_L01_00266F8C */

/* Whether a modification is on sale. */
u8 mod_vendor_has_items[1] = {0}; /* D_L01_00266F90 */

/* Requests a save when the screen closes. */
u8 mod_vendor_bought_something[1] = {0}; /* D_L01_00266F91 */

u8 mod_vendor_has_affordable_item[2] = {0}; /* D_L01_00266F92 */

/* Modification slot whose description is on display. */
s32 mod_vendor_last_slot[1] = {0}; /* D_L01_00266F94 */

/* Visible fraction of the screen while it opens. */
f32 mod_vendor_fade[2] = {0}; /* D_L01_00266F98 */

/* Text buffer of the purchase question. */
char mod_vendor_question_text[256] = {0}; /* D_L01_00266FA0 */

/* Map buffer that holds the items of the menu. */
DataAddress mod_vendor_buffer[1] = {0}; /* D_L01_002670A0 */

/* Whether the purchase question is open. */
s32 mod_vendor_asks[1] = {0}; /* D_L01_002670A4 */

/* Menu item whose description is on display. */
DataAddress mod_vendor_last_item[2] = {0}; /* D_L01_002670A8 */
