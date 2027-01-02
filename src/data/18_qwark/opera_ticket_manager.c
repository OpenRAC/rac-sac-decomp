MobyTypeAddress opera_ticket_manager_moby_type[1] = {0}; /* D_L18_002144F4 */

s32 opera_ticket_score[1] = {0}; /* D_L18_002144F8 */

s32 opera_ticket_score_at_continue[1] = {0}; /* D_L18_002144FC */

/* Point texts that wait to be shown. */
u32 opera_points_queue_count[1] = {0}; /* D_L18_00214500 */

/* Place of the next point text in the ring of waiting texts. */
u32 opera_points_queue_first[1] = {0}; /* D_L18_00214504 */

/* Time since a waiting point text was last shown. */
f32 opera_points_queue_timer[1] = {0}; /* D_L18_00214508 */

/* Delay of the next floating text at the player, so that texts do not overlap. */
f32 opera_player_text_delay[1] = {0}; /* D_L18_0021450C */

char opera_ticket_manager_class_name[24] = {
#include "data_inc/D_L18_0024B378.inc"
};

char opera_points_format[8] = {
#include "data_inc/D_L18_0024B3F8.inc"
};

char opera_ticket_label_format[8] = {
#include "data_inc/D_L18_0024B400.inc"
};

char opera_ticket_number_format[8] = {
#include "data_inc/D_L18_0024B408.inc"
};

char opera_ticket_manager_pvars_name[24] = {
#include "data_inc/D_L18_0024C8E8.inc"
};

char opera_bonus_format[8] = {
#include "data_inc/D_L18_0024D190.inc"
};

char opera_combo_format[16] = {
#include "data_inc/D_L18_0024D198.inc"
};

/* Bonus for the number of enemies that one use of the laser eyes killed. */
s32 opera_laser_eyes_bonus_points[6] = {
#include "data_inc/D_L18_0024D1A8.inc"
};

/* Share of the points that is left after each repeat of the same trick. */
f32 opera_repeat_point_factors[6] = {
#include "data_inc/D_L18_0024D1C0.inc"
};

/* Enemy type and its points, in pairs. */
OperaEnemyPoints opera_enemy_points[8] = {
#include "data_inc/D_L18_0024D1D8.inc"
};

MobyTypeInfo OperaTicketManager_typeInfo[1] = {
#include "data_inc/OperaTicketManager_typeInfo.inc"
};
