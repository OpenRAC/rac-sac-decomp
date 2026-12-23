/* IntersectParabolaWithAABB__FPfPC4VEC3N21fT1T1 -- 888 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first time at which a point on a parabola enters an axis-aligned box,
 * by clipping the time span against the box one axis at a time.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct TimeSpan {
    float start;                    /* 0x00 */
    float end;                      /* 0x04 */
} TimeSpan;

/* Clips a span to the times inside [min, max]: 0 none left, 1 one, 2 two spans. */
extern int func_FE_04E2C8(TimeSpan *span, float velocity, float acceleration, float min, float max);

/* Clips all spans on one axis and returns how many are left. */
static __inline__ int ClipSpans(TimeSpan *spans, int count, float velocity, float acceleration, float min, float max)
{
    int i = 0;

    while (i != count) {
        int result = func_FE_04E2C8(&spans[i], velocity, acceleration, min, max);

        if (result == 0) {
            if (count == 1)
                return 0;
            spans[i] = spans[count - 1];
            count--;
        } else if (result == 2) {
            return 2;
        } else {
            i++;
        }
    }
    return count;
}

int IntersectParabolaWithAABB__FPfPC4VEC3N21fT1T1(float *out, const VEC3 *start, const VEC3 *velocity, const VEC3 *acceleration, float maxTime, const VEC3 *center, const VEC3 *extent)
{
    TimeSpan spans[4];
    float dx = center->x - start->x;
    float dy = center->y - start->y;
    float dz = center->z - start->z;
    float minX = dx - extent->x;
    float minY = dy - extent->y;
    float minZ = dz - extent->z;
    float maxX = dx + extent->x;
    float maxY = dy + extent->y;
    float maxZ = dz + extent->z;
    float vx = velocity->x;
    float vy = velocity->y;
    float vz = velocity->z;
    float ax = acceleration->x;
    float ay = acceleration->y;
    float az = acceleration->z;
    int count;
    int second;

    spans[0].start = 0.0f;
    spans[0].end = maxTime;
    count = ClipSpans(spans, 1, vx, ax, minX, maxX);
    if (count == 0)
        return 0;
    count = ClipSpans(spans, count, vz, az, minZ, maxZ);
    if (count == 0)
        return 0;
    count = ClipSpans(spans, count, vy, ay, minY, maxY);
    if (count == 0)
        return 0;

    second = 0;
    if (count == 2 && spans[1].start < spans[1].end && spans[1].start > 0.0f)
        second = 1;
    if (spans[0].start < spans[0].end && spans[0].start > 0.0f) {
        if (second && spans[1].start < spans[0].start)
            *out = spans[1].start;
        else
            *out = spans[0].start;
        return 1;
    }
    if (second) {
        *out = spans[1].start;
        return 1;
    }
    return 0;
}
