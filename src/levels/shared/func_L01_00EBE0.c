/* func_L01_00EBE0 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds how far a camera can go along a direction before its collision volume,
 * whose radius grows with the distance, meets the world. The first part of the
 * way is taken as free, and a margin is kept in front of a hit.
 */

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

extern float MOBYCOLL_CompressSnowmanByWorld__FPC4VEC3T0fffiii(const VEC3 *start, const VEC3 *direction, float length,
                                                               float startRadius, float endRadius, int flags,
                                                               int ignore, int mask);

float func_L01_00EBE0(const VEC3 *origin, const VEC3 *direction, float length, float minLength, float startRadius,
                      float endRadius, float margin, float tolerance)
{
    VEC3 start;
    float ratio;
    float distance;

    if (length <= minLength)
        return minLength;
    ratio = minLength / length;
    start.x = origin->x + direction->x * minLength;
    start.y = origin->y + direction->y * minLength;
    start.z = origin->z + direction->z * minLength;
    distance = minLength + MOBYCOLL_CompressSnowmanByWorld__FPC4VEC3T0fffiii(&start, direction, length - minLength,
                                                                             (endRadius - startRadius) * ratio + startRadius,
                                                                             endRadius, 0x1020, 0, 0x10);
    if (distance < length - tolerance)
        return distance - margin;
    return length;
}
