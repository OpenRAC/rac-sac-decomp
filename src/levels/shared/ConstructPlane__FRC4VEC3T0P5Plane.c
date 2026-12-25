/* ConstructPlane__FRC4VEC3T0P5Plane -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the plane that goes through the point and has the given normal.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Plane {
    VEC3 normal;                    /* 0x00 */
    float distance;                 /* 0x0C */
} Plane;

void ConstructPlane__FRC4VEC3T0P5Plane(const VEC3 *point, const VEC3 *normal, Plane *plane)
{
    plane->normal = *normal;
    plane->distance = -(normal->x * point->x + normal->y * point->y + normal->z * point->z);
}
