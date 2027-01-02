/* HUDTIMER_Update__Fv -- 104 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/02_rykan_v/LEVEL_02_0B8B30.c.
 */

extern int D_L01_0025CC54;
extern int D_L01_0025CC60;

void HUDTIMER_Update__Fv(void)
{
    int *v;
    int value;

    if (D_L01_0025CC54 != 0) {
        D_L01_0025CC54--;
    }
    v = &D_L01_0025CC60;
    if (D_L01_0025CC54 == 0) {
        value = D_L01_0025CC60 - 6;
    } else {
        value = D_L01_0025CC60 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_L01_0025CC60 > hi) {
            D_L01_0025CC60 = hi;
        }
    }
    if (D_L01_0025CC60 < 0) {
        D_L01_0025CC60 = 0;
    }
}
