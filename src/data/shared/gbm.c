/* Turn of a gadget bot midge towards its target or its idle direction. */
SpringParamsSlot gbm_turn_spring[1] = {
#include "data_inc/D_L20_0023E208.inc"
};

NavigateParams gbm_go_to_target_navigation[1] = {
#include "data_inc/D_L20_0023E218.inc"
};

/* Particles that gather while the attack charges up. */
EnergyEffectParticleEmitter gbm_attack_charge_effect[1] = {
#include "data_inc/D_L20_0023E280.inc"
};

VirtualEntry _vt$10GBM_Attack[16] = {
#include "data_inc/_vt$10GBM_Attack.inc"
};

VirtualEntry _vt$12GBM_GoToIdle[16] = {
#include "data_inc/_vt$12GBM_GoToIdle.inc"
};

VirtualEntry _vt$12GBM_HackIdle[16] = {
#include "data_inc/_vt$12GBM_HackIdle.inc"
};

VirtualEntry _vt$12GBM_Teleport[16] = {
#include "data_inc/_vt$12GBM_Teleport.inc"
};

VirtualEntry _vt$14GBM_GoToTarget[16] = {
#include "data_inc/_vt$14GBM_GoToTarget.inc"
};

VirtualEntry _vt$8GBM_Idle[16] = {
#include "data_inc/_vt$8GBM_Idle.inc"
};
