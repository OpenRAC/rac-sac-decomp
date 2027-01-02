/* Frames left before the cheat gives another weapon. */
s32 weapon_switch_countdown[1] = {0}; /* D_L01_00253FC8 */

char weapon_ammo_format[8] = {
#include "data_inc/D_L01_00292DD8.inc"
};

VirtualEntry _vt$10WeaponFire[13] = {
#include "data_inc/_vt$10WeaponFire.inc"
};

VirtualEntry _vt$10WeaponIdle[13] = {
#include "data_inc/_vt$10WeaponIdle.inc"
};

VirtualEntry _vt$11WeaponCatch[13] = {
#include "data_inc/_vt$11WeaponCatch.inc"
};

VirtualEntry _vt$11WeaponPunch[13] = {
#include "data_inc/_vt$11WeaponPunch.inc"
};

VirtualEntry _vt$12WeaponCreate[13] = {
#include "data_inc/_vt$12WeaponCreate.inc"
};

VirtualEntry _vt$12WeaponNoAnim[13] = {
#include "data_inc/_vt$12WeaponNoAnim.inc"
};

VirtualEntry _vt$13WeaponPullOut[13] = {
#include "data_inc/_vt$13WeaponPullOut.inc"
};

VirtualEntry _vt$16WeaponAkimboIdle[13] = {
#include "data_inc/_vt$16WeaponAkimboIdle.inc"
};

VirtualEntry _vt$16WeaponFireNoAnim[13] = {
#include "data_inc/_vt$16WeaponFireNoAnim.inc"
};

VirtualEntry _vt$16WeaponFireSynced[13] = {
#include "data_inc/_vt$16WeaponFireSynced.inc"
};

VirtualEntry _vt$16WeaponIdleIfAmmo[13] = {
#include "data_inc/_vt$16WeaponIdleIfAmmo.inc"
};

VirtualEntry _vt$16WeaponVacuumSuck[13] = {
#include "data_inc/_vt$16WeaponVacuumSuck.inc"
};

VirtualEntry _vt$18WeaponFireMatching[13] = {
#include "data_inc/_vt$18WeaponFireMatching.inc"
};

VirtualEntry _vt$18WeaponIdleMatching[13] = {
#include "data_inc/_vt$18WeaponIdleMatching.inc"
};

VirtualEntry _vt$19WeaponAkimboPullOut[13] = {
#include "data_inc/_vt$19WeaponAkimboPullOut.inc"
};

VirtualEntry _vt$19WeaponFireStreaming[13] = {
#include "data_inc/_vt$19WeaponFireStreaming.inc"
};

VirtualEntry _vt$19WeaponPullOutIfAmmo[13] = {
#include "data_inc/_vt$19WeaponPullOutIfAmmo.inc"
};

VirtualEntry _vt$19WeaponPullOutSynced[13] = {
#include "data_inc/_vt$19WeaponPullOutSynced.inc"
};

VirtualEntry _vt$20WeaponNoAnimIfNoAmmo[13] = {
#include "data_inc/_vt$20WeaponNoAnimIfNoAmmo.inc"
};

VirtualEntry _vt$24WeaponFireStreaming3Part[13] = {
#include "data_inc/_vt$24WeaponFireStreaming3Part.inc"
};

/* Gadget put in the quick select when it is owned, by player. */
u32 g_weaponDefaultGadget[5] = {
#include "data_inc/g_weaponDefaultGadget.inc"
};

/* Gadget in hand at the start, by player. */
u32 g_weaponStartGadget[6] = {
#include "data_inc/g_weaponStartGadget.inc"
};
