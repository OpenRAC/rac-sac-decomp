char level06_box_class_name[16] = {
#include "data_inc/D_L16_002B49F0.inc"
};

/* Help about the hover boxes. */
char lab_box_text[16] = {
#include "data_inc/D_L16_002B4A68.inc"
};

char level06_box_pvars_name[16] = {
#include "data_inc/D_L16_002B6F40.inc"
};

/* Half the width of a box, indexed by its size. */
f32 level06_box_half_widths[4] = {
#include "data_inc/D_L16_002B95D0.inc"
};

/* Half the height of a box, indexed by its size. */
f32 level06_box_half_heights[4] = {
#include "data_inc/D_L16_002B95E0.inc"
};

/* Radius around a box, indexed by its size. */
f32 level06_box_radii[4] = {
#include "data_inc/D_L16_002B95F0.inc"
};

/* Height to which a box rises, indexed by its size. */
f32 level06_box_hover_heights[4] = {
#include "data_inc/D_L16_002B9600.inc"
};

/* Attack of a falling box, indexed by its size. */
u32 level06_box_damage_ids[4] = {
#include "data_inc/D_L16_002B9610.inc"
};

/* How far a falling box pushes the player aside, indexed by its size. */
f32 level06_box_push_distances[4] = {
#include "data_inc/D_L16_002B9620.inc"
};

/* Speed of a rising box, indexed by its size. */
f32 level06_box_rise_speeds[4] = {
#include "data_inc/D_L16_002B9630.inc"
};

/* First speed of a hovering box, indexed by its size. */
f32 level06_box_hover_speeds[4] = {
#include "data_inc/D_L16_002B9640.inc"
};

/* Acceleration of a hovering box, indexed by its size. */
f32 level06_box_hover_accelerations[4] = {
#include "data_inc/D_L16_002B9650.inc"
};

/* Places of the four jets under a box for each size. */
Vec3 level06_box_jet_offsets[12] = {
#include "data_inc/D_L16_002B9660.inc"
};

MobyTypeInfo Level06Box_typeInfo[1] = {
#include "data_inc/Level06Box_typeInfo.inc"
};
