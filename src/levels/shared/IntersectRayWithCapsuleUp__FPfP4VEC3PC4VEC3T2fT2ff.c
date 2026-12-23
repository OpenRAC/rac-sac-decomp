/* IntersectRayWithCapsuleUp__FPfP4VEC3PC4VEC3T2fT2ff -- 888 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Intersects a ray with a vertical cylinder of a given radius and height
 * whose ends are rounded. It solves the horizontal circle equation, returns 0
 * when there is no hit or the hit is beyond the limit, and passes hits below
 * the base or above the top to the sphere test around that end. Otherwise it
 * stores the clamped hit time and a horizontal unit normal and returns 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_11CA30.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern int func_FE_044EA0(float *time, Vec3 *normal, Vec3 *origin, Vec3 *direction, float limit, float radius2, float along, float distance2);

int IntersectRayWithCapsuleUp__FPfP4VEC3PC4VEC3T2fT2ff(float *time, Vec3 *normal, Vec3 *origin, Vec3 *direction, Vec3 *base, float limit, float radius, float height)
{
    Vec3 start;
    float dx = direction->x;
    float dy = direction->y;
    float dz = direction->z;
    float baseX = base->x;
    float baseY = base->y;
    float baseZ = base->z;
    float x = origin->x - baseX;
    float y = origin->y - baseY;
    float z = origin->z - baseZ;
    float speed2 = dx * dx + dz * dz;
    float along = dx * x + dz * z;
    float distance2 = x * x + z * z;
    float radius2 = radius * radius;
    float t;
    float hitY;
    float hitX;
    float hitZ;
    float length2;

    if (speed2 < 0.001f) {
        if (distance2 > radius2)
            return 0;
        t = 0.0f;
    } else {
        float rest = along * along - speed2 * (distance2 - radius2);
        float root;

        if (rest < 0.0f)
            return 0;
        root = sqrtf(rest);
        t = (-along - root) / speed2;
        if (t > limit)
            return 0;
    }
    hitY = dy * t + y;
    if (hitY < 0.0f) {
        float capAlong = along + dy * y;
        float capDistance2 = distance2 + y * y;
        Vec3 v;

        memset(&v, 0, sizeof(v));
        v.x = x;
        v.y = y;
        v.z = z;
        start = v;
        return func_FE_044EA0(time, normal, &start, direction, limit, radius2, capAlong, capDistance2);
    }
    if (hitY > height) {
        float top = y - height;
        float capAlong = along + dy * top;
        float capDistance2 = distance2 + top * top;
        Vec3 v;

        memset(&v, 0, sizeof(v));
        v.x = x;
        v.y = top;
        v.z = z;
        start = v;
        return func_FE_044EA0(time, normal, &start, direction, limit, radius2, capAlong, capDistance2);
    }
    if (t < 0.0f && distance2 > radius2)
        return 0;
    t = (t + fabsf(t)) * 0.5f;
    hitX = dx * t + x;
    hitZ = dz * t + z;
    length2 = hitX * hitX + hitZ * hitZ;
    if (length2 < 0.001f) {
        normal->x = 0.0f;
        normal->y = 0.0f;
        normal->z = 1.0f;
    } else {
        float root = sqrtf(length2);
        float by = 1.0f / root;

        normal->x = hitX * by;
        normal->y = 0.0f;
        normal->z = hitZ * by;
    }
    *time = t;
    return 1;
}
