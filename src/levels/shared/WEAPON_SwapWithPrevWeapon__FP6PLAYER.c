/* WEAPON_SwapWithPrevWeapon__FP6PLAYER -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the weapon to switch to from the player's weapon slots: when the
 * current weapon differs from the first slot, that slot is requested; otherwise
 * the second slot is requested.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_023C68.c.
 */

extern void WEAPON_SetNextWeapon__FP6PLAYERUi(void *self, unsigned int weapon);

void WEAPON_SwapWithPrevWeapon__FP6PLAYER(void *self)
{
    unsigned int first = *(unsigned int *)((char *)self + 0x34C);

    if (*(unsigned int *)((char *)self + 0x344) != first) {
        WEAPON_SetNextWeapon__FP6PLAYERUi(self, first);
        return;
    }
    WEAPON_SetNextWeapon__FP6PLAYERUi(self, *(unsigned int *)((char *)self + 0x350));
}
