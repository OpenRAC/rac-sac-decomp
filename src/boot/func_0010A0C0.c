/* func_0010A0C0 -- 176 bytes.
 *
 * A function of the boot executable at 0x0010A0C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Transforms an array of points by a matrix packed in 12 floats: three axis
 * rows and an origin row. Nothing is written when the count is not positive.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0EAD10.c.
 */

typedef struct { float x, y, z; } Vec3;

void func_0010A0C0(Vec3 *out, float *m, Vec3 *v, int n)
{
    float m0 = m[0], m1 = m[1], m2 = m[2], m3 = m[3];
    float m4 = m[4], m5 = m[5], m6 = m[6], m7 = m[7];
    float m8 = m[8], m9 = m[9], m10 = m[10], m11 = m[11];

    if (n <= 0)
        return;
    do
    {
        float x = v->x;
        float y = v->y;
        float z = v->z;

        out->x = x * m0 + y * m3 + z * m6 + m9;
        out->y = x * m1 + y * m4 + z * m7 + m10;
        out->z = x * m2 + y * m5 + z * m8 + m11;
        out++;
        v++;
    } while (--n);
}
