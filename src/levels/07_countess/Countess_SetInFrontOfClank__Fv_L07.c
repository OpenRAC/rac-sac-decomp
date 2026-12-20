/* Countess_SetInFrontOfClank__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the sixteen floats of the active player's matrix into the destination
 * matrix, middle row first.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1CA8D0.c.
 */
typedef struct {
    float f[16];
} Mtx;

extern void *g_pActivePlayer;
extern void *D_L07_0025AF5C;

void Countess_SetInFrontOfClank__Fv(void)
{
    Mtx *src = (Mtx *)g_pActivePlayer;
    Mtx *dst = (Mtx *)D_L07_0025AF5C;

    dst->f[8] = src->f[8];
    dst->f[9] = src->f[9];
    dst->f[10] = src->f[10];
    dst->f[11] = src->f[11];
    dst->f[0] = src->f[0];
    dst->f[1] = src->f[1];
    dst->f[2] = src->f[2];
    dst->f[3] = src->f[3];
    dst->f[4] = src->f[4];
    dst->f[5] = src->f[5];
    dst->f[6] = src->f[6];
    dst->f[7] = src->f[7];
    dst->f[12] = src->f[12];
    dst->f[13] = src->f[13];
    dst->f[14] = src->f[14];
    dst->f[15] = src->f[15];
}
