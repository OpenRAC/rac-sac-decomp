u8 gadget_bot_hud_enabled[4] = {
#include "data_inc/D_L04_00289A10.inc"
};

/* The bot under the control of the player. */
DataAddress gadget_bot_controlled_bot[1] = {0}; /* D_L04_00289A14 */

/* Seconds since the last change of the controlled bot. */
f32 gadget_bot_switch_timer[1] = {0}; /* D_L04_00289A18 */

u8 gadget_bot_switch_requested[1] = {0}; /* D_L04_00289A1C */

u8 gadget_bot_has_navigation_areas[3] = {0}; /* D_L04_00289A1D */

MobyTypeAddress gadget_bot_moby_type[1] = {0}; /* D_L04_00289A20 */

s32 gadget_bot_circle_system[1] = {
#include "data_inc/D_L04_00289A24.inc"
};

s32 gadget_bot_distort_pulse_system[1] = {
#include "data_inc/D_L04_00289A28.inc"
};

s32 gadget_bot_distort_wave_system[1] = {
#include "data_inc/D_L04_00289A2C.inc"
};

s32 gadget_bot_foot_splash_system[1] = {
#include "data_inc/D_L04_00289A30.inc"
};

/* The largest data of a state of the bot itself. */
s32 gadget_bot_state_data_size[1] = {0}; /* D_L04_00289A34 */

/* The largest data of a state under the control of the player. */
s32 gadget_bot_player_state_data_size[2] = {0}; /* D_L04_00289A38 */

/* The distortion of a bot that gets on a stack. */
DistortPulseConfig gadget_bot_stack_pulse[1] = {
#include "data_inc/D_L04_00289A40.inc"
};

/* The ring around the bots of a stack. */
DistortWaveConfig gadget_bot_stack_wave[1] = {
#include "data_inc/D_L04_00289A88.inc"
};

/* The arcs of a bot that repairs another. */
Electric_ConfigSlot gadget_bot_repair_arcs[1] = {
#include "data_inc/D_L04_00289AD0.inc"
};

Electric_ConfigSlot D_L04_00289B18[1] = {
#include "data_inc/D_L04_00289B18.inc"
};

/* The lightning around a bot that is charged. */
LightningTreeConfig gadget_bot_lightning_tree[1] = {
#include "data_inc/D_L04_00289B80.inc"
};

/* Near this point the bot leaves prints. */
Vec3 gadget_bot_first_pad_position[1] = {
#include "data_inc/D_L04_00289BF8.inc"
};

f32 gadget_bot_first_pad_radius_squared[1] = {
#include "data_inc/D_L04_00289C04.inc"
};

char gadget_bot_class_name[16] = {
#include "data_inc/D_L04_002C7BD0.inc"
};

char gadget_bot_pvars_name[16] = {
#include "data_inc/D_L04_002CCBB8.inc"
};

/* The bones of its lights; the first is also the place of a repair. */
u32 gadget_bot_light_bones[4] = {
#include "data_inc/D_L04_002CCC10.inc"
};

/* By the color index of a bot. */
u32 gadget_bot_colors[4] = {
#include "data_inc/D_L04_002CCC20.inc"
};

SpringParamsSlot gadget_bot_player_movement_spring[1] = {
#include "data_inc/D_L04_002CCC30.inc"
};

/* How a bot falls to the floor. */
SpringParamsSlot gadget_bot_fall_speeds[1] = {
#include "data_inc/D_L04_002CCC50.inc"
};

/* Name hashes of the sounds. */
u32 gadget_bot_sounds[6] = {
#include "data_inc/D_L04_002CCC70.inc"
};

/* How a bot follows the player. */
NavigateParams gadget_bot_follow_navigation[1] = {
#include "data_inc/D_L04_002CCC88.inc"
};

/* The ring that is drawn while a bot gets on a stack. */
CircleConfig gadget_bot_stack_circle[1] = {
#include "data_inc/D_L04_002CCD48.inc"
};

SpriteFlatEmitParams gadget_bot_foot_splash_sprites[1] = {
#include "data_inc/D_L04_002CCD80.inc"
};

SplashParams gadget_bot_foot_splash[1] = {
#include "data_inc/D_L04_002CCDC8.inc"
};

/* The sound of each command. */
s32 gadget_bot_command_sounds[4] = {
#include "data_inc/D_L04_002CCE00.inc"
};

MobyTypeInfo GadgetBot_typeInfo[1] = {
#include "data_inc/GadgetBot_typeInfo.inc"
};

s32 g_gadgetBot_shocked_bones[8] = {
#include "data_inc/g_gadgetBot_shocked_bones.inc"
};
