/* WEAPON_GetCurrWeapState__FP6PLAYER -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the state byte of the held weapon, or 0xFE without a weapon.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_023B70.c.
 */

unsigned char WEAPON_GetCurrWeapState__FP6PLAYER(char *object)
{
    unsigned char *part = *(unsigned char **)(object + 0x3B4);
    if (part == 0)
        return 0xFE;
    return part[0x45];
}
