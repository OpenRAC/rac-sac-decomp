/* NextCharSkinIndex__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps to the next of the three character skins and returns its index.
 */

extern int D_L01_00264FD4;

int NextCharSkinIndex__Fv(void)
{
    D_L01_00264FD4++;
    if (D_L01_00264FD4 >= 3) {
        D_L01_00264FD4 = 0;
    }
    return D_L01_00264FD4;
}
