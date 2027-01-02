MobyTypeInfo BoltController_typeInfo[1] = {
#include "data_inc/BoltController_typeInfo.inc"
};

MobyTypeInfo BoltCrankBolt_typeInfo[1] = {
#include "data_inc/BoltCrankBolt_typeInfo.inc"
};

MobyTypeInfo BoltCrankCam_typeInfo[1] = {
#include "data_inc/BoltCrankCam_typeInfo.inc"
};

MobyTypeInfo BoltThiefBomb_typeInfo[1] = {
#include "data_inc/BoltThiefBomb_typeInfo.inc"
};

MobyTypeInfo Bolt_typeInfo[1] = {
#include "data_inc/Bolt_typeInfo.inc"
};

/* Object that shares out the bolts of the level. */
MobyAddress bolt_controller_moby[1] = {0}; /* D_L01_0026B328 */

char bolt_class_name[8] = {
#include "data_inc/D_L01_002A6950.inc"
};

char bolt_controller_class_name[16] = {
#include "data_inc/D_L01_002A6A00.inc"
};

char bolt_controller_pvars_name[24] = {
#include "data_inc/D_L01_002AABB0.inc"
};

char bolt_crank_bolt_class_name[16] = {
#include "data_inc/D_L09_002CF030.inc"
};

char bolt_crank_cam_class_name[16] = {
#include "data_inc/D_L09_002CF0A8.inc"
};

char bolt_crank_cam_pvars_name[24] = {
#include "data_inc/D_L09_002D4900.inc"
};

char bolt_thief_bomb_class_name[16] = {
#include "data_inc/D_L16_002B30E0.inc"
};

AudioEventParams bolt_thief_bomb_explosion_noise[1] = {
#include "data_inc/D_L16_002B7A70.inc"
};

VirtualEntry _vt$16BoltThiefContent[7] = {
#include "data_inc/_vt$16BoltThiefContent.inc"
};

VirtualEntry _vt$20BoltThiefBombContent[4] = {
#include "data_inc/_vt$20BoltThiefBombContent.inc"
};

GadgetLevel g_BoltGrabber0[1] = {
#include "data_inc/g_BoltGrabber0.inc"
};

GadgetLevel g_BoltTransfer0[1] = {
#include "data_inc/g_BoltTransfer0.inc"
};
