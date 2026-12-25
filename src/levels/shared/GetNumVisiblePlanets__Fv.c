/* GetNumVisiblePlanets__Fv -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many planets are visible: twelve when bit 0 of global flag 0x47 is
 * set, eleven otherwise.
 */

extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);

int GetNumVisiblePlanets__Fv(void)
{
    if (GLOBAL_GetFlag__FUiUc(0x47, 1)) {
        return 12;
    }
    return 11;
}
