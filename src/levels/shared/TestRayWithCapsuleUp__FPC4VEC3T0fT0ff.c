/* TestRayWithCapsuleUp__FPC4VEC3T0fT0ff -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a ray hits an upright capsule within a maximum distance. The ray is
 * tested against the endless cylinder first, then against the ball at the end that it passes.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

extern float sqrtf(float x);

/* Ray against sphere: along is the offset projected on the ray, dist2 the squared distance to the centre. */
static __inline__ int TestSphere(float along, float dist2, float maxDist, float radius2)
{
    float disc = along * along + radius2 - dist2;
    float root, enter;

    if (disc < 0.0f) {
        return 0;
    }
    root = sqrtf(disc);
    enter = -along - root;
    if (maxDist < enter) {
        return 0;
    }
    if (!(enter < 0.0f)) {
        return 1;
    }
    if (0.0f <= -along + root) {
        return 1;
    }
    return 0;
}

int TestRayWithCapsuleUp__FPC4VEC3T0fT0ff(const VEC3 *origin, const VEC3 *dir, float maxDist, const VEC3 *base,
    float radius, float height)
{
    float dirX = dir->x;
    float dirY = dir->y;
    float dirZ = dir->z;
    float baseX = base->x;
    float baseY = base->y;
    float baseZ = base->z;
    float dx = origin->x - baseX;
    float dy = origin->y - baseY;
    float dz = origin->z - baseZ;
    float radius2 = radius * radius;
    float a = dirX * dirX + dirZ * dirZ;
    float b = dirX * dx + dirZ * dz;
    float c = dx * dx + dz * dz;
    float t, y;

    if (a < 0.001f) {
        if (radius2 < c) {
            return 0;
        }
        t = 0.0f;
    } else {
        float disc = b * b - a * (c - radius2);
        float inv, root, enter, leave;

        if (disc < 0.0f) {
            return 0;
        }
        inv = 1.0f / a;
        root = sqrtf(disc);
        enter = (-b - root) * inv;
        if (maxDist < enter) {
            return 0;
        }
        leave = (-b + root) * inv;
        if (enter < 0.0f) {
            if (leave < 0.0f) {
                return 0;
            }
            t = 0.0f;
        } else {
            t = enter;
        }
    }
    y = dirY * t + dy;
    if (y < 0.0f) {
        return TestSphere(b + dirY * dy, c + dy * dy, maxDist, radius2);
    } else if (height < y) {
        float top = dy - height;

        return TestSphere(b + dirY * top, c + top * top, maxDist, radius2);
    }
    return 1;
}
