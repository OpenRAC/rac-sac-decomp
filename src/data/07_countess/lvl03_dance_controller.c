MobyAddress dance_controller_instance[2] = {0}; /* D_L07_0025BFC0 */

/* Particle systems of the music notes. */
s32 dance_controller_note_systems[6] = {
#include "data_inc/D_L07_0025BFC8.inc"
};

/* Whether the walk to the first dance has ended. */
u8 dance_controller_first_walk_done[8] = {0}; /* D_L07_0025BFE0 */

MusicNoteConfig dance_controller_note_config[1] = {
#include "data_inc/D_L07_0025BFE8.inc"
};

char lvl03_dance_controller_class_name[24] = {
#include "data_inc/D_L07_00296918.inc"
};

char lvl03_dance_controller_pvars_name[32] = {
#include "data_inc/D_L07_00298C98.inc"
};

SpringParamsSlot dance_controller_turn_spring[1] = {
#include "data_inc/D_L07_00299CD0.inc"
};

/* Steps of the first walk and the time at which each begins. */
DanceStep dance_controller_steps[8] = {
#include "data_inc/D_L07_00299CE0.inc"
};

MobyTypeInfo Lvl03DanceController_typeInfo[1] = {
#include "data_inc/Lvl03DanceController_typeInfo.inc"
};
