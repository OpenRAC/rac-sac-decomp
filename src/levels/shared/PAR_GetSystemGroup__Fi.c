/* PAR_GetSystemGroup__Fi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the address of the group inside one particle system record.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/08_dayni_moon/ENGINE/par/LEVEL_08_09F7B8.c.
 */

extern char D_L01_0032240C[];

int *PAR_GetSystemGroup__Fi(int index)
{
    char *record = D_L01_0032240C + index * 0x2C;
    return (int *)(record + 0x14);
}
