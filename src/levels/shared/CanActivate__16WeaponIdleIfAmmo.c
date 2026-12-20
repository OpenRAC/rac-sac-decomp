/* CanActivate__16WeaponIdleIfAmmo -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the base weapon-idle check passes and the current weapon has ammo.
 */

extern int CanActivate__10WeaponIdle(void *self);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(void *player);

int CanActivate__16WeaponIdleIfAmmo(void *self)
{
    if (CanActivate__10WeaponIdle(self) == 0) {
        return 0;
    }
    return WEAPON_GetCurrWeapAmmo__FPC6PLAYER(*(void **)((char *)*(void **)((char *)self + 4) + 0x10)) != 0;
}
