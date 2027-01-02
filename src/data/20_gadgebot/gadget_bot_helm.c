MobyTypeAddress gadget_bot_helm_moby_type[1] = {0}; /* D_L20_002069F4 */

/* Particle system of the sparks of a helm. */
s32 gadget_bot_helm_spark_system[1] = {
#include "data_inc/D_L20_002069F8.inc"
};

/* Set once the player has sent a helm to a head. */
u8 gadget_bot_helm_sent_to_head[4] = {0}; /* D_L20_002069FC */

/* Seconds since the last reminder to pick a helm up. */
f32 gadget_bot_helm_help_timer[1] = {0}; /* D_L20_00206A00 */

/* Helms in place in this frame. */
u32 gadget_bot_helm_placed_count[1] = {0}; /* D_L20_00206A04 */

/* Fall and bounce of a helm. */
BALLPHYSICS_Config gadget_bot_helm_physics[1] = {
#include "data_inc/D_L20_00206A08.inc"
};

char gadget_bot_helm_class_name[16] = {
#include "data_inc/D_L20_0023C668.inc"
};

/* Name of the help text about a bot without a head. */
char gadget_bot_helm_head_help[32] = {
#include "data_inc/D_L20_0023C6E0.inc"
};

/* Sparks of a helm on the ground. */
SPARK_Config gadget_bot_helm_sparks[1] = {
#include "data_inc/D_L20_0023E0C8.inc"
};

MobyTypeInfo GadgetBotHelm_typeInfo[1] = {
#include "data_inc/GadgetBotHelm_typeInfo.inc"
};
