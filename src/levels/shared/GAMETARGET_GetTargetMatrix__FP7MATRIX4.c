/* GAMETARGET_GetTargetMatrix__FP7MATRIX4 -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the sixteen floats of the shared target matrix into the caller's
 * matrix, middle row first.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1CA8D0.c.
 */

typedef struct {
    float f[16];
} Vec;

extern char D_L01_0031AAD8[];

void GAMETARGET_GetTargetMatrix__FP7MATRIX4(Vec *a1)
{
    Vec *d = (Vec *)D_L01_0031AAD8;

    a1->f[8] = d->f[8];
    a1->f[9] = d->f[9];
    a1->f[10] = d->f[10];
    a1->f[11] = d->f[11];
    a1->f[0] = d->f[0];
    a1->f[1] = d->f[1];
    a1->f[2] = d->f[2];
    a1->f[3] = d->f[3];
    a1->f[4] = d->f[4];
    a1->f[5] = d->f[5];
    a1->f[6] = d->f[6];
    a1->f[7] = d->f[7];
    a1->f[12] = d->f[12];
    a1->f[13] = d->f[13];
    a1->f[14] = d->f[14];
    a1->f[15] = d->f[15];
}
