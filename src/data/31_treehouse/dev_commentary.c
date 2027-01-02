/* Sine of the angle that the bobbing advances at each update. */
f32 commentary_bob_sine[1] = {0}; /* D_L31_00248384 */

/* Cosine of the angle that the bobbing advances at each update. */
f32 commentary_bob_cosine[1] = {0}; /* D_L31_00248388 */

/* Sine of the angle that the marker turns at each update. */
f32 commentary_spin_sine[1] = {0}; /* D_L31_0024838C */

/* Cosine of the angle that the marker turns at each update. */
f32 commentary_spin_cosine[1] = {0}; /* D_L31_00248390 */

char dev_commentary_class_name[16] = {
#include "data_inc/D_L31_002818E8.inc"
};

char dev_commentary_pvars_name[24] = {
#include "data_inc/D_L31_00284ED8.inc"
};

/* Text of the prompt by marker. */
s32 commentary_text_ids[20] = {
#include "data_inc/D_L31_00284EF0.inc"
};

char intro_commentary_name[16] = {
#include "data_inc/D_L31_00284F40.inc"
};

char alex_first_commentary_name[16] = {
#include "data_inc/D_L31_00284F50.inc"
};

char alex_second_commentary_name[16] = {
#include "data_inc/D_L31_00284F60.inc"
};

char matt_commentary_name[16] = {
#include "data_inc/D_L31_00284F70.inc"
};

char tjs_first_commentary_name[16] = {
#include "data_inc/D_L31_00284F80.inc"
};

char tjs_second_commentary_name[16] = {
#include "data_inc/D_L31_00284F90.inc"
};

char gerard_commentary_name[16] = {
#include "data_inc/D_L31_00284FA0.inc"
};

char alex_opera_name[24] = {
#include "data_inc/D_L31_00284FB0.inc"
};

char avery_opera_name[32] = {
#include "data_inc/D_L31_00284FC8.inc"
};

char gerard_opera_name[32] = {
#include "data_inc/D_L31_00284FE8.inc"
};

char jhairo_opera_name[32] = {
#include "data_inc/D_L31_00285008.inc"
};

char ken_opera_name[24] = {
#include "data_inc/D_L31_00285028.inc"
};

char matt_opera_name[24] = {
#include "data_inc/D_L31_00285040.inc"
};

char ronn_opera_name[24] = {
#include "data_inc/D_L31_00285058.inc"
};

char travis_opera_name[32] = {
#include "data_inc/D_L31_00285070.inc"
};

char group_opera_name[32] = {
#include "data_inc/D_L31_00285090.inc"
};

char opera_sixth_verse_name[16] = {
#include "data_inc/D_L31_002850B0.inc"
};

char opera_finale_name[24] = {
#include "data_inc/D_L31_002850C0.inc"
};

/* Commentary by marker. */
HelpMessage dev_commentaries[20] = {
#include "data_inc/D_L31_002850D8.inc"
};

MobyTypeInfo DevCommentary_typeInfo[1] = {
#include "data_inc/DevCommentary_typeInfo.inc"
};
