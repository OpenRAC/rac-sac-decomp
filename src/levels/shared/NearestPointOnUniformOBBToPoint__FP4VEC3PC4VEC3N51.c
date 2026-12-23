/* NearestPointOnUniformOBBToPoint__FP4VEC3PC4VEC3N51 -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a box given by a center, three half extents and three axes, and a
 * point. It projects the point on each axis, divides by the squared length of
 * the first axis, clamps each coordinate to its half extent and stores the
 * resulting point of the box. It returns the sum of the squared clamping
 * differences times that squared length, which is zero for a point inside the
 * box.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_11D330.c.
 */

extern float fabsf(float);

static __inline__ float Clamp(float v, float limit)
{
    float value = (v - limit) + fabsf(limit + v);
    float twice = limit + limit;
    float over = fabsf(twice - value);

    return ((value + twice) - over) * 0.25f;
}

float NearestPointOnUniformOBBToPoint__FP4VEC3PC4VEC3N51(float *out, float *center, float *extent, float *axis0, float *axis1, float *axis2, float *point)
{
    float len, inv, r;
    float dx, dy, dz;
    float a, b, c;
    float ca, cb, cc;
    float ra, rb, rc;
    float x, y, z;

    len = axis0[0] * axis0[0] + axis0[1] * axis0[1] + axis0[2] * axis0[2];
    inv = 1.0f / len;
    dx = point[0] - center[0];
    dy = point[1] - center[1];
    dz = point[2] - center[2];
    a = (dx * axis0[0] + dy * axis0[1] + dz * axis0[2]) * inv;
    b = (dx * axis1[0] + dy * axis1[1] + dz * axis1[2]) * inv;
    c = (dx * axis2[0] + dy * axis2[1] + dz * axis2[2]) * inv;
    ca = Clamp(a, extent[0]);
    cb = Clamp(b, extent[1]);
    cc = Clamp(c, extent[2]);
    ra = ca - a;
    rb = cb - b;
    rc = cc - c;
    r = (ra * ra + rb * rb + rc * rc) * len;
    x = center[0] + axis0[0] * ca + axis1[0] * cb + axis2[0] * cc;
    y = center[1] + axis0[1] * ca + axis1[1] * cb + axis2[1] * cc;
    z = center[2] + axis0[2] * ca + axis1[2] * cb + axis2[2] * cc;
    out[0] = x;
    out[1] = y;
    out[2] = z;
    return r;
}
