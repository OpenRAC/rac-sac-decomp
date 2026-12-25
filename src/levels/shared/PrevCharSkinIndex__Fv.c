/* PrevCharSkinIndex__Fv -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps back to the previous of the three character skins, from the first to the
 * last, and returns its index.
 */

extern int D_L01_00264FD4;

int PrevCharSkinIndex__Fv(void)
{
    D_L01_00264FD4--;
    if (D_L01_00264FD4 < 0) {
        D_L01_00264FD4 = 2;
    }
    return D_L01_00264FD4;
}
