/* HighStakesGB_EntryCamOnce__FP7MATRIX4f -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the entry camera the first time it is called.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_091720.c.
 */
typedef struct MATRIX4 MATRIX4;

extern unsigned char D_L15_00259874;
extern void HighStakesGB_StartEntryCam__FP7MATRIX4f(MATRIX4 *m);

void HighStakesGB_EntryCamOnce__FP7MATRIX4f(MATRIX4 *m)
{
    if (D_L15_00259874 == 0) {
        HighStakesGB_StartEntryCam__FP7MATRIX4f(m);
        D_L15_00259874 = 1;
    }
}
