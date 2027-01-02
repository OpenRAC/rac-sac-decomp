/* HUDKILLCOUNTER_Update__Fv -- 120 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Steps the HUD kill counter: counts down a timer, advances a counter,
 * moves the displayed value by +/-6 and clamps it to 0..255.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B2220.c.
 */

extern int D_L01_0025CC10;
extern int D_L01_0025CC14;
extern int D_L01_0025CC24;

/* Limits a value to the range lo to hi. */
static __inline__ void Clamp(int *value, int lo, int hi)
{
    if (*value > hi) {
        *value = hi;
    }
    if (*value < lo) {
        *value = lo;
    }
}

void HUDKILLCOUNTER_Update__Fv(void)
{
    if (D_L01_0025CC10 != 0) {
        D_L01_0025CC10--;
    }
    D_L01_0025CC14++;
    D_L01_0025CC24 = (D_L01_0025CC10 == 0) ? D_L01_0025CC24 - 6 : D_L01_0025CC24 + 6;
    Clamp(&D_L01_0025CC24, 0, 0xFF);
}
