/* func_L01_028A10 -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the condition held at offset 0x14 of the record is true.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01B9B0.c.
 */

extern int func_L01_0287C0(void *, int, int, int);

int func_L01_028A10(void *output, char *record)
{
    return func_L01_0287C0(output, *(int *)(record + 0x14), *(int *)(record + 0x18), *(int *)(record + 0x1c));
}
