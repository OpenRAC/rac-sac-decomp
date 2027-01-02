/* Command that the streamer works on. */
StreamerCommandSlot background_streamer_command[1] = {
#include "data_inc/D_L01_0027E010.inc"
};

/* Command of the client that holds the streamer. */
DataAddress background_streamer_client_command[1] = {0}; /* D_L01_0027E018 */

/* Kind of the client that holds the streamer. */
s32 background_streamer_client_lock[1] = {0}; /* D_L01_0027E01C */

/* Stands for the object type of a person in the background. */
MobyTypeRecord background_person_type[1] = {
#include "data_inc/D_L10_0026EC30.inc"
};

/* Ending of the names of the models. */
char background_person_model_suffix[8] = {
#include "data_inc/D_L10_002AC848.inc"
};

LWANIM_StateInfo background_person_animations[6] = {
#include "data_inc/D_L10_002B0470.inc"
};

ACTOR_Type background_person_actor_type[1] = {
#include "data_inc/D_L10_002B04D0.inc"
};

char background_person_class_name[32] = {
#include "data_inc/D_L10_002B04F8.inc"
};

MobyTypeInfo background_person_class[1] = {
#include "data_inc/D_L10_002B0518.inc"
};
