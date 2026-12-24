/* func_00111158 -- 136 bytes.
 *
 * A function of the boot executable at 0x00111158; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies each of the first three rows of a packed matrix of twelve floats
 * by its own factor and copies the translation row unchanged. All inputs are
 * read before the first write, so input and output may be the same matrix. The
 * second argument is not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_128EC8.c.
 */

typedef struct {
    float f[12];
} Vec;

void func_00111158(Vec *a0, void *unused, Vec *a2, float f12, float f13, float f14)
{
    float v0 = a2->f[0];
    float v1 = a2->f[1];
    float v2 = a2->f[2];
    float v3 = a2->f[3];
    float v4 = a2->f[4];
    float v5 = a2->f[5];
    float v6 = a2->f[6];
    float v7 = a2->f[7];
    float v8 = a2->f[8];
    float v9 = a2->f[9];
    float v10 = a2->f[10];
    float v11 = a2->f[11];

    a0->f[0] = f12 * v0;
    a0->f[1] = f12 * v1;
    a0->f[2] = f12 * v2;
    a0->f[3] = f13 * v3;
    a0->f[4] = f13 * v4;
    a0->f[5] = f13 * v5;
    a0->f[6] = f14 * v6;
    a0->f[7] = f14 * v7;
    a0->f[8] = f14 * v8;
    a0->f[9] = v9;
    a0->f[10] = v10;
    a0->f[11] = v11;
}
