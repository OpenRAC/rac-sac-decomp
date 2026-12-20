/* IntersectDownRayWithSphere__FPfPC4VEC3fT1f -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ray-versus-sphere test for a ray cast straight down from p against the
 * sphere centred at c; stores the entry distance and returns 1 on a hit.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_04_126280.c.
 */

extern float sqrtf(float x);

int IntersectDownRayWithSphere__FPfPC4VEC3fT1f(float *out, float *p, float maxT, float *c, float r2)
{
    float dx = p[0] - c[0];
    float dy = p[1] - c[1];
    float dz = p[2] - c[2];
    float b = -dy;
    float cc = dx * dx + dy * dy + dz * dz;
    float disc = b * b + r2 - cc;
    float s, t;
    if (disc < 0.0f)
        return 0;
    s = sqrtf(disc);
    t = -s - b;
    if (maxT < t)
        return 0;
    if (t >= 0.0f) {
        *out = t;
        return 1;
    }
    if (!(b <= s))
        return 0;
    *out = 0.0f;
    return 1;
}
