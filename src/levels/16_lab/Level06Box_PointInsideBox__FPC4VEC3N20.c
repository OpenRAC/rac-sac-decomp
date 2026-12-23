/* Level06Box_PointInsideBox__FPC4VEC3N20 -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a point lies inside the axis-aligned box given by its centre
 * and half extents.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

int Level06Box_PointInsideBox__FPC4VEC3N20(const VEC3 *center, const VEC3 *extent, const VEC3 *point)
{
    VEC3 min;
    VEC3 max;

    min.x = center->x - extent->x;
    min.y = center->y - extent->y;
    min.z = center->z - extent->z;
    max.x = center->x + extent->x;
    max.y = center->y + extent->y;
    max.z = center->z + extent->z;
    return point->x >= min.x && point->x <= max.x
        && point->y >= min.y && point->y <= max.y
        && point->z >= min.z && point->z <= max.z;
}
