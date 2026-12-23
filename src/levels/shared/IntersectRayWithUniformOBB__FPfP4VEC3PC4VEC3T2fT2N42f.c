/* IntersectRayWithUniformOBB__FPfP4VEC3PC4VEC3T2fT2N42f -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns a ray into the space of a scaled box and runs the box test. On a hit
 * it divides the normal by the length of the axes, stores it and returns 1;
 * otherwise it returns 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_11C130.c.
 */

extern float sqrtf(float x);
extern int IntersectRayWithOBBInternal__FPfP4VEC3PC4VEC3T2fT2N42(int a0, float *out, int a2, float *v, int t0, float *w, float *b, float *c, float *d, float f12, float f13);

static __inline__ void MulRows(float *r, float *a, float *b, float *c, float *d)
{
    r[0] = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    r[1] = a[0] * c[0] + a[1] * c[1] + a[2] * c[2];
    r[2] = a[0] * d[0] + a[1] * d[1] + a[2] * d[2];
}

static __inline__ void Scale(float *r, float s, float *a)
{
    r[0] = s * a[0];
    r[1] = s * a[1];
    r[2] = s * a[2];
}

int IntersectRayWithUniformOBB__FPfP4VEC3PC4VEC3T2fT2N42f(int a0, float *out, int a2, float *a, int t0, float *f, float *b, float *c, float *d, float f12, float s)
{
    float v[3];
    float w[3];
    float tmp[3];
    float inv;

    MulRows(v, a, b, c, d);
    Scale(w, s, f);
    if (IntersectRayWithOBBInternal__FPfP4VEC3PC4VEC3T2fT2N42(a0, tmp, a2, v, t0, w, b, c, d, f12, s) == 0) {
        return 0;
    }
    inv = 1.0f / sqrtf(s);
    Scale(out, inv, tmp);
    return 1;
}
