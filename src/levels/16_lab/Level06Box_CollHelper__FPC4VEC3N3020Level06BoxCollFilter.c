/* Level06Box_CollHelper__FPC4VEC3N3020Level06BoxCollFilter -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a contact counts for the box: its normal must suit the filter and
 * the contact point must lie inside the box given by its centre and half sizes.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef enum Level06BoxCollFilter {
    BOXCOLL_SIDES,
    BOXCOLL_ROOF,
    BOXCOLL_FLOOR
} Level06BoxCollFilter;

typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

static __inline__ Bool8 NearlyEqual(float a, float b, float eps)
{
    Bool8 equal;

    equal.value = __builtin_fabsf(a - b) <= eps;
    return equal;
}

int Level06Box_CollHelper__FPC4VEC3N3020Level06BoxCollFilter(const VEC3 *point, const VEC3 *normal,
                                                            const VEC3 *center, const VEC3 *extents,
                                                            Level06BoxCollFilter filter)
{
    VEC3 min;
    VEC3 max;

    min.x = center->x - extents->x;
    min.y = center->y - extents->y;
    min.z = center->z - extents->z;
    max.x = center->x + extents->x;
    max.y = center->y + extents->y;
    max.z = center->z + extents->z;
    if (filter == BOXCOLL_SIDES
        && (NearlyEqual(normal->y, 1.0f, 0.00001f).value
            || NearlyEqual(normal->y, -1.0f, 0.00001f).value))
        return 0;
    if (filter == BOXCOLL_ROOF && !NearlyEqual(normal->y, -1.0f, 0.00001f).value)
        return 0;
    if (filter == BOXCOLL_FLOOR && !NearlyEqual(normal->y, 1.0f, 0.00001f).value)
        return 0;
    if (point->x < min.x || point->x > max.x || point->y < min.y || point->y > max.y
        || point->z < min.z || point->z > max.z)
        return 0;
    return 1;
}
