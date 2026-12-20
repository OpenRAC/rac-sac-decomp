/* TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_11DD10.c (commit 3470a58cb).
 */

extern float fabsf(float x);

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

static __inline__ float Dot(Vec3 *d, float *a)
{
    return d->x * a[0] + d->y * a[1] + d->z * a[2];
}

static __inline__ float Out(float v)
{
    return (v + fabsf(v)) * 0.5f;
}
int TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(float *p, float *c, float *e, float *ax, float *ay, float *az, float r, float s)
{
    Vec3 d;
    float a, b, k;

    d.x = p[0] - c[0];
    d.y = p[1] - c[1];
    d.z = p[2] - c[2];
    a = fabsf(Dot(&d, ax));
    b = fabsf(Dot(&d, ay));
    k = fabsf(Dot(&d, az));
    a -= e[0] * s;
    b -= e[1] * s;
    k -= e[2] * s;
    a = Out(a);
    b = Out(b);
    k = Out(k);
    r = r * s;
    if (a * a + b * b + k * k < r) {
        return 1;
    }
    return 0;
}
