/* BoundingBoxAddPoint__FP11BoundingBoxP4VEC4 -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Grows the bounding box so that it contains the point.
 */

typedef struct VEC4 {
    float x;                                  /* 0x00 */
    float y;                                  /* 0x04 */
    float z;                                  /* 0x08 */
    float w;                                  /* 0x0C */
} VEC4;

typedef struct BoundingBox {
    float min[4];                             /* 0x00 */
    float max[4];                             /* 0x10 */
} BoundingBox;

BoundingBox * BoundingBoxAddPoint__FP11BoundingBoxP4VEC4(BoundingBox *box, VEC4 *point)
{
    if (box->min[0] > point->x)
        box->min[0] = point->x;
    if (box->min[1] > point->y)
        box->min[1] = point->y;
    if (box->min[2] > point->z)
        box->min[2] = point->z;
    if (box->max[0] < point->x)
        box->max[0] = point->x;
    if (box->max[1] < point->y)
        box->max[1] = point->y;
    if (box->max[2] < point->z)
        box->max[2] = point->z;
    return box;
}
