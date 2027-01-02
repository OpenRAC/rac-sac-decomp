MobyTypeAddress tank_shot_moby_type[1] = {0}; /* D_L01_0026C4D4 */

/* Start of the tank's line of sight in its own space. */
VectorSlot tank_sight_offset[1] = {
#include "data_inc/D_L01_002A89A8.inc"
};

MuzzleFlashParams lvl01_tank_muzzle_flash[1] = {
#include "data_inc/D_L01_002AC898.inc"
};

DustyLaserConfig lvl01_tank_aiming_laser[1] = {
#include "data_inc/D_L01_002AC8C8.inc"
};

/* Springs and speed of the alarmed tank. */
NavigateParams lvl01_tank_chase_navigation[1] = {
#include "data_inc/D_L01_002AC9C0.inc"
};

NavigateParams lvl01_tank_melee_navigation[1] = {
#include "data_inc/D_L01_002AC9F0.inc"
};

EnergyChargeConfig lvl01_tank_charge[1] = {
#include "data_inc/D_L01_002ACB88.inc"
};

EnergyEmitterConfig lvl01_tank_charge_growth[1] = {
#include "data_inc/D_L01_002ACBB8.inc"
};

MobyTypeInfo Lvl01TankShot_typeInfo[1] = {
#include "data_inc/Lvl01TankShot_typeInfo.inc"
};

VirtualEntry _vt$14Lvl01TankDeath[20] = {
#include "data_inc/_vt$14Lvl01TankDeath.inc"
};

VirtualEntry _vt$14Lvl01TankMelee[17] = {
#include "data_inc/_vt$14Lvl01TankMelee.inc"
};

VirtualEntry _vt$14Lvl01TankSnipe[17] = {
#include "data_inc/_vt$14Lvl01TankSnipe.inc"
};

VirtualEntry _vt$15Lvl01TankAttack[17] = {
#include "data_inc/_vt$15Lvl01TankAttack.inc"
};

VirtualEntry _vt$15Lvl01TankGetHit[16] = {
#include "data_inc/_vt$15Lvl01TankGetHit.inc"
};

VirtualEntry _vt$16Lvl01TankContent[7] = {
#include "data_inc/_vt$16Lvl01TankContent.inc"
};

VirtualEntry _vt$17Lvl01TankLOSCheck[16] = {
#include "data_inc/_vt$17Lvl01TankLOSCheck.inc"
};

VirtualEntry _vt$17Lvl01TankTakeDown[17] = {
#include "data_inc/_vt$17Lvl01TankTakeDown.inc"
};

VirtualEntry _vt$18Lvl01TankAttackNew[17] = {
#include "data_inc/_vt$18Lvl01TankAttackNew.inc"
};

VirtualEntry _vt$26Lvl01TankKnucklesKnockback[17] = {
#include "data_inc/_vt$26Lvl01TankKnucklesKnockback.inc"
};
