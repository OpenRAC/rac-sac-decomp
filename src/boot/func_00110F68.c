/* func_00110F68 -- 112 bytes.
 *
 * A function of the boot executable at 0x00110F68; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Multiplies each of the three rows of a 3x3 matrix by its own factor and
 * writes the result to another matrix. All inputs are read before the first
 * write, so input and output may be the same matrix. The second argument is
 * not read.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_128DB8.c.
 */

typedef struct {
    float v[9];
} M3;

void func_00110F68(M3 *a0, void *unused, M3 *a2, float s, float t, float u)
{
    float x0 = a2->v[0];
    float x1 = a2->v[1];
    float x2 = a2->v[2];
    float x3 = a2->v[3];
    float x4 = a2->v[4];
    float x5 = a2->v[5];
    float x6 = a2->v[6];
    float x7 = a2->v[7];
    float x8 = a2->v[8];

    a0->v[0] = s * x0;
    a0->v[1] = s * x1;
    a0->v[2] = s * x2;
    a0->v[3] = t * x3;
    a0->v[4] = t * x4;
    a0->v[5] = t * x5;
    a0->v[6] = u * x6;
    a0->v[7] = u * x7;
    a0->v[8] = u * x8;
}
