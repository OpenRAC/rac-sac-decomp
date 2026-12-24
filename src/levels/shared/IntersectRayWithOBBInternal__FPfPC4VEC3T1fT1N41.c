/* IntersectRayWithOBBInternal__FPfPC4VEC3T1fT1N41 -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clips a ray against the three slabs of an oriented box, given the ray's direction in
 * the axes of the box, and returns whether it hits and the distance at which it enters.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int IntersectRayWithOBBInternal__FPfPC4VEC3T1fT1N41(float *out, const VEC3 *origin, const VEC3 *direction, float limit,
    const VEC3 *center, const VEC3 *extent, const VEC3 *axisX, const VEC3 *axisY, const VEC3 *axisZ)
{
    float enter = 0.0f;
    float leave = limit;
    float low, high, inner, outer;
    VEC3 delta;

    Subtract(&delta, center, origin);
    {
        float speed = direction->x;
        float distance = Dot(&delta, axisX);
        low = distance - extent->x;
        high = distance + extent->x;

        if (speed > 0.0f) {
            outer = speed * leave;
            if (outer < low)
                return 0;
            inner = speed * enter;
            if (inner < low) {
                enter = low / speed;
                inner = speed * enter;
            }
            if (high < inner)
                return 0;
            if (high < outer)
                leave = high / speed;
        } else {
            outer = speed * enter;
            if (outer < low)
                return 0;
            inner = speed * leave;
            if (inner < low) {
                leave = low / speed;
                inner = speed * leave;
            }
            if (high < inner)
                return 0;
            if (high < outer)
                enter = high / speed;
        }
    }
    {
        float speed = direction->y;
        float distance = Dot(&delta, axisY);
        low = distance - extent->y;
        high = distance + extent->y;

        if (speed > 0.0f) {
            outer = speed * leave;
            if (outer < low)
                return 0;
            inner = speed * enter;
            if (inner < low) {
                enter = low / speed;
                inner = speed * enter;
            }
            if (high < inner)
                return 0;
            if (high < outer)
                leave = high / speed;
        } else {
            outer = speed * enter;
            if (outer < low)
                return 0;
            inner = speed * leave;
            if (inner < low) {
                leave = low / speed;
                inner = speed * leave;
            }
            if (high < inner)
                return 0;
            if (high < outer)
                enter = high / speed;
        }
    }
    {
        float speed = direction->z;
        float distance = Dot(&delta, axisZ);
        low = distance - extent->z;
        high = distance + extent->z;

        if (speed > 0.0f) {
            if (speed * leave < low)
                return 0;
            inner = speed * enter;
            if (inner < low) {
                enter = low / speed;
                inner = speed * enter;
            }
            if (high < inner)
                return 0;
        } else {
            outer = speed * enter;
            if (outer < low)
                return 0;
            inner = speed * leave;
            if (inner < low) {
                leave = low / speed;
                inner = speed * leave;
            }
            if (high < inner)
                return 0;
            if (high < outer)
                enter = high / speed;
        }
    }
    *out = enter;
    return 1;
}
