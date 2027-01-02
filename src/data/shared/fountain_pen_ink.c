/* Marks that the ink leaves on the ground. */
DECAL_CSRampConfig fountain_pen_ink_decal[1] = {
#include "data_inc/D_L01_0026BB18.inc"
};

/* Stain that a drip leaves. */
DECAL_CSRampConfig ink_drip_decal[1] = {
#include "data_inc/D_L01_0026BB38.inc"
};

char fountain_pen_ink_class_name[16] = {
#include "data_inc/D_L01_002A7998.inc"
};

char pen_agent_clank_hint[24] = {
#include "data_inc/D_L01_002A7A10.inc"
};

char pen_lights_out_hint[24] = {
#include "data_inc/D_L01_002A7A28.inc"
};

InkBlobConfig fountain_pen_ink_blob[1] = {
#include "data_inc/D_L01_002AC018.inc"
};

/* How a blob stretches and falls. */
InkFallConfig ink_fall_config[1] = {
#include "data_inc/D_L01_002AF028.inc"
};

InkDripConfig fountain_pen_ink_drip[1] = {
#include "data_inc/D_L01_002AF038.inc"
};

MobyTypeInfo FountainPenInk_typeInfo[1] = {
#include "data_inc/FountainPenInk_typeInfo.inc"
};
