/* TestOBBWithRayInternal__FPC4VEC3N70fff -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Separating axis test of a segment, given by start, direction and length,
 * against an oriented box given by its low and high corners, three axes and
 * an origin, with a scale on the box and a margin on its extents. It tests
 * the three box axes first and then the three cross products of the segment
 * with those axes, and returns 0 at the first separating axis or 1 when none
 * separates them.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_11DEC8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

#define ABS(v) __builtin_fabsf(v)

int TestOBBWithRayInternal__FPC4VEC3N70fff(Vec3 *low, Vec3 *high, Vec3 *axis0, Vec3 *axis1, Vec3 *axis2, Vec3 *origin, Vec3 *start, Vec3 *direction,
                float length, float scale, float margin)
{
    float dx, dy, dz;
    float wx, wy, wz;
    float ux, uy, uz;
    float vx, vy, vz;
    float nx, ny, nz;
    float lx, ly, lz;
    float hx, hy, hz;
    float r0, r1, r2;
    float s0, s1, s2;
    float e0, e1, e2;
    float a0, a1, a2;
    float cx, cy, cz;

    length *= 0.5f;
    scale *= 0.5f;
    dx = direction->x * length;
    dy = direction->y * length;
    dz = direction->z * length;
    wx = start->x + dx - origin->x;
    wy = start->y + dy - origin->y;
    wz = start->z + dz - origin->z;
    ux = axis0->x;
    uy = axis0->y;
    uz = axis0->z;
    vx = axis1->x;
    vy = axis1->y;
    vz = axis1->z;
    nx = axis2->x;
    ny = axis2->y;
    nz = axis2->z;
    lx = low->x;
    ly = low->y;
    lz = low->z;
    hx = high->x;
    hy = high->y;
    hz = high->z;

    r0 = dx * ux + dy * uy + dz * uz;
    s0 = (wx * ux + wy * uy + wz * uz) - (lx + hx) * scale;
    e0 = (hx - lx) * scale + margin;
    a0 = ABS(r0);
    if (ABS(s0) - a0 > e0)
        return 0;

    r1 = dx * vx + dy * vy + dz * vz;
    s1 = (wx * vx + wy * vy + wz * vz) - (ly + hy) * scale;
    e1 = (hy - ly) * scale + margin;
    a1 = ABS(r1);
    if (ABS(s1) - a1 > e1)
        return 0;

    r2 = dx * nx + dy * ny + dz * nz;
    s2 = (wx * nx + wy * ny + wz * nz) - (lz + hz) * scale;
    e2 = (hz - lz) * scale + margin;
    a2 = ABS(r2);
    if (ABS(s2) - a2 > e2)
        return 0;

    cx = r1 * s2 - r2 * s1;
    cy = r2 * s0 - r0 * s2;
    cz = r0 * s1 - r1 * s0;
    if (ABS(cx) > e1 * a2 + e2 * a1)
        return 0;
    if (ABS(cy) > e0 * a2 + e2 * a0)
        return 0;
    if (ABS(cz) > e0 * a1 + e1 * a0)
        return 0;
    return 1;
}
