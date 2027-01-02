/* The particles alive in the small game. */
s32 omni_key_particle_count[1] = {0}; /* D_L04_0028AAC0 */

/* The part of the model that is shown while the field is on. */
DataAddress omni_key_force_field_object[1] = {0}; /* D_L04_0028AAC4 */

char omni_key_controller_class_name[24] = {
#include "data_inc/D_L04_002C9580.inc"
};

char omni_key_controller_pvars_name[24] = {
#include "data_inc/D_L04_002CDF28.inc"
};

/* Name hashes of the sounds. */
u32 omni_key_controller_sounds[12] = {
#include "data_inc/D_L04_002CDF40.inc"
};

char omni_key_force_field_pvars_name[24] = {
#include "data_inc/D_L04_002CDF70.inc"
};

char omni_key_uber_door_unlock_logic_class_name[32] = {
#include "data_inc/D_L13_0029ADF8.inc"
};

char omni_key_uber_door_unlock_logic_pvars_name[32] = {
#include "data_inc/D_L13_0029EB78.inc"
};

MobyTypeInfo OmniKeyController_typeInfo[1] = {
#include "data_inc/OmniKeyController_typeInfo.inc"
};

MobyTypeInfo OmniKeyForceField_typeInfo[1] = {
#include "data_inc/OmniKeyForceField_typeInfo.inc"
};

MobyTypeInfo OmniKeyUberDoorUnlockLogic_typeInfo[1] = {
#include "data_inc/OmniKeyUberDoorUnlockLogic_typeInfo.inc"
};

MobyTypeInfo OmniKey_typeInfo[1] = {
#include "data_inc/OmniKey_typeInfo.inc"
};

VirtualEntry _vt$15OmniKeyLockItem[6] = {
#include "data_inc/_vt$15OmniKeyLockItem.inc"
};

GadgetLevel g_OmniKey0[1] = {
#include "data_inc/g_OmniKey0.inc"
};
