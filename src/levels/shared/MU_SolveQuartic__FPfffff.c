/* MU_SolveQuartic__FPfffff -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the real roots of x^4 + a x^3 + b x^2 + c x + d. It substitutes x -
 * a/4, takes one root of the resolvent cubic, splits the quartic into two
 * quadratics and solves both. Each quadratic with a non-negative discriminant
 * adds two roots to the output array. Returns the number of stored roots: 0,
 * 2 or 4.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_122928.c.
 */

extern float func_FE_0533B8(float a, float b, float c);
extern float sqrtf(float x);

int MU_SolveQuartic__FPfffff(float *roots, float a, float b, float c, float d)
{
    float *out;
    float a2;
    float p;
    float q;
    float r;
    float z;
    float u2;
    float u;
    float v;
    float disc;
    float shift;
    float v2;

    a2 = a * a;
    p = -0.375f * a2 + b;
    q = 0.125f * (a * a2) - 0.5f * a * b + c;
    r = -0.01171875f * (a2 * a2) + 0.0625f * a2 * b - 0.25f * a * c + d;
    z = func_FE_0533B8(-0.5f * p, -r, 0.5f * r * p - 0.125f * q * q);
    u2 = z + z - p;
    if (u2 < 9.5367431640625e-07f) {
        if (u2 < 0.0f) {
            return 0;
        }
        v2 = z * z - r;
        if (v2 < 0.0f) {
            return 0;
        }
        u = 0.0f;
        u2 = 0.0f;
        v = sqrtf(v2);
    } else {
        u = sqrtf(u2);
        v = q * 0.5f / u;
    }
    out = roots;
    shift = -0.25f * a;
    disc = u2 - (z - v) * 4.0f;
    if (disc >= 0.0f) {
        float root = sqrtf(disc);

        roots[0] = (u - root) * -0.5f + shift;
        roots[1] = (u + root) * -0.5f + shift;
        out = roots + 2;
    }
    disc = u2 - (z + v) * 4.0f;
    if (disc >= 0.0f) {
        float root = sqrtf(disc);

        *out++ = (u - root) * 0.5f + shift;
        *out++ = (u + root) * 0.5f + shift;
    }
    return out - roots;
}
