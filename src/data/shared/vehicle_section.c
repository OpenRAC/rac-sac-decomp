/* Section behind the current one. */
MobyAddress vehicle_section_previous[1] = {0}; /* D_L08_001F07F4 */

/* Section to start from after a reset. */
MobyAddress vehicle_section_start[1] = {0}; /* D_L08_001F07F8 */

/* Section behind the one to start from. */
MobyAddress vehicle_section_start_previous[1] = {0}; /* D_L08_001F07FC */

/* Whether the section behind is still drawn. */
u8 vehicle_section_previous_drawn[4] = {0}; /* D_L08_001F0800 */

/* Number of sections drawn ahead. */
s32 vehicle_section_draw_ahead[1] = {
#include "data_inc/D_L08_001F0804.inc"
};

s32 vehicle_section_dynamic_moby_count[1] = {0}; /* D_L08_001F0808 */

char vehicle_section_class_name[16] = {
#include "data_inc/D_L08_00223D18.inc"
};

char vehicle_section_pvars_name[24] = {
#include "data_inc/D_L08_002242F8.inc"
};

/* Continue point from the entry of a section, by a flag of the section. */
VectorSlot vehicle_section_continue_offsets[2] = {
#include "data_inc/D_L08_00225CE0.inc"
};

MobyTypeInfo VehicleSection_typeInfo[1] = {
#include "data_inc/VehicleSection_typeInfo.inc"
};
