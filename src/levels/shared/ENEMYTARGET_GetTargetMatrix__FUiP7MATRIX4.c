/* ENEMYTARGET_GetTargetMatrix__FUiP7MATRIX4 -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the 4x4 matrix of the enemy-target record at the given index (records
 * are 100 bytes apart) into the caller's matrix. The sixteen floats are copied
 * in the retail order: words 8..11, then 0..7, then 12..15.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1CA8D0.c.
 */
typedef struct ENEMYTARGET_Matrix4 {
    float f[16];
} ENEMYTARGET_Matrix4;

extern char D_L01_0031AB40[];

void ENEMYTARGET_GetTargetMatrix__FUiP7MATRIX4(int index, ENEMYTARGET_Matrix4 *dst)
{
    ENEMYTARGET_Matrix4 *d = (ENEMYTARGET_Matrix4 *)(D_L01_0031AB40 + index * 100);

    dst->f[8] = d->f[8];
    dst->f[9] = d->f[9];
    dst->f[10] = d->f[10];
    dst->f[11] = d->f[11];
    dst->f[0] = d->f[0];
    dst->f[1] = d->f[1];
    dst->f[2] = d->f[2];
    dst->f[3] = d->f[3];
    dst->f[4] = d->f[4];
    dst->f[5] = d->f[5];
    dst->f[6] = d->f[6];
    dst->f[7] = d->f[7];
    dst->f[12] = d->f[12];
    dst->f[13] = d->f[13];
    dst->f[14] = d->f[14];
    dst->f[15] = d->f[15];
}
