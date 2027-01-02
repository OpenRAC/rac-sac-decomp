/* HUDELEMEXAMPLE_Update__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/02_rykan_v/LEVEL_02_0B8B30.c.
 */

extern int D_L01_0025CB6C;
extern int D_L01_0025CB70;

void HUDELEMEXAMPLE_Update__Fv(void)
{
    int *v;
    int value;

    if (D_L01_0025CB6C != 0) {
        D_L01_0025CB6C--;
    }
    v = &D_L01_0025CB70;
    if (D_L01_0025CB6C == 0) {
        value = D_L01_0025CB70 - 6;
    } else {
        value = D_L01_0025CB70 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_L01_0025CB70 > hi) {
            D_L01_0025CB70 = hi;
        }
    }
    if (D_L01_0025CB70 < 0) {
        D_L01_0025CB70 = 0;
    }
}
