/* ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4 -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a 4x4 matrix into the enemy-target record at the given index; the
 * records are 100 bytes apart. The sixteen floats are copied in the retail
 * order: words 8..11, then 0..7, then 12..15.
 *
 * Adapted from rac5-sm-decomp src/levels/05_medical_outpost/LEVEL_05_13F108.c.
 */
typedef struct ENEMYTARGET_Matrix4 {
    float f[16];
} ENEMYTARGET_Matrix4;

extern char D_L01_0031AB40[];

void ENEMYTARGET_SetTargetMatrix__FUiPC7MATRIX4(int index, const ENEMYTARGET_Matrix4 *src)
{
    ENEMYTARGET_Matrix4 *d = (ENEMYTARGET_Matrix4 *)(D_L01_0031AB40 + index * 100);

    d->f[8] = src->f[8];
    d->f[9] = src->f[9];
    d->f[10] = src->f[10];
    d->f[11] = src->f[11];
    d->f[0] = src->f[0];
    d->f[1] = src->f[1];
    d->f[2] = src->f[2];
    d->f[3] = src->f[3];
    d->f[4] = src->f[4];
    d->f[5] = src->f[5];
    d->f[6] = src->f[6];
    d->f[7] = src->f[7];
    d->f[12] = src->f[12];
    d->f[13] = src->f[13];
    d->f[14] = src->f[14];
    d->f[15] = src->f[15];
}
