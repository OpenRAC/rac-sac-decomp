/* CanActivate__19WeaponPullOutIfAmmo -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Base-class activation check first; if it passes, reports whether the
 * current weapon of the owning player has any ammunition.
 */

extern int CanActivate__13WeaponPullOut(char *self);
extern unsigned int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(void *player);

int CanActivate__19WeaponPullOutIfAmmo(char *self)
{
    if (CanActivate__13WeaponPullOut(self) == 0)
        return 0;
    return WEAPON_GetCurrWeapAmmo__FPC6PLAYER(*(void **)(*(char **)(self + 4) + 0x10)) != 0;
}
