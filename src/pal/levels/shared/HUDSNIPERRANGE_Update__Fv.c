/* HUDSNIPERRANGE_Update__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts the sniper range display down, fading it in while time is left and out
 * afterwards, with the opacity kept between 0 and 196.
 */

extern int D_L01_0025CC4C;
extern int D_L01_0025CC50;

static __inline__ void LimitTo(int *value, int max)
{
    if (max < *value) {
        *value = max;
    }
}

void HUDSNIPERRANGE_Update__Fv(void)
{
    if (D_L01_0025CC4C != 0) {
        D_L01_0025CC4C--;
    }
    if (D_L01_0025CC4C != 0) {
        D_L01_0025CC50 += 6;
    } else {
        D_L01_0025CC50 -= 6;
    }
    LimitTo(&D_L01_0025CC50, 196);
    if (D_L01_0025CC50 < 0) {
        D_L01_0025CC50 = 0;
    }
}
