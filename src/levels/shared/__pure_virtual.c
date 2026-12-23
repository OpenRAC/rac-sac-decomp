/* __pure_virtual -- 8 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the terminate handler.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_1EA470.c.
 */

extern void __terminate(void);

void __pure_virtual(void)
{
    __terminate();
}
