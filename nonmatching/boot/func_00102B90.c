/* SCUS_976.23 0x00102B90, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x00102BFC (240 bytes linked). Recheck accesses
 * and their order before retrying.
 */

void func_00102B90(void *self, float (*m)[4], void *third,
                   float p12, float p13, float p14)
{
    float b;
    float a;
    float d;
    float e;
    float g;

    (void)self;
    if (third != 0) {
        float zero = 0.0f;
        float one = 1.0f;
        float *r0 = &m[0][0];
        float *r1 = &m[1][0];
        float *r2 = &m[2][0];
        float *r3 = &m[3][0];

        r0[0] = zero;
        r0[1] = zero;
        r0[2] = zero;
        r0[3] = zero;
        r1[0] = zero;
        r1[1] = zero;
        r1[2] = zero;
        r1[3] = zero;
        r2[0] = zero;
        r2[1] = zero;
        r2[2] = zero;
        r2[3] = one;
        r3[0] = zero;
        r3[1] = zero;
        r3[2] = zero;
        r3[3] = zero;
        return;
    }
    {
        float *r0 = &m[0][0];
        float *r1 = &m[1][0];
        float *r2 = &m[2][0];
        float *r3 = &m[3][0];

        b = -p12;
        a = -p13;
        d = a - b;
        e = a * b;
        g = a + b;
        r0[0] = p14 * 0.00097703957f;
        r0[1] = 0.0f;
        r0[2] = 0.0f;
        r0[3] = 0.0f;
        r1[0] = 0.0f;
        r1[1] = p14 * 0.00097703957f;
        r1[2] = 0.0f;
        r1[3] = 0.0f;
        r2[0] = 0.0f;
        r2[1] = 0.0f;
        r2[2] = g / d;
        r2[3] = 1.0f;
        r3[0] = 0.0f;
        r3[1] = 0.0f;
        r3[2] = (e * -2.0f) / d;
        r3[3] = 0.0f;
    }
}
