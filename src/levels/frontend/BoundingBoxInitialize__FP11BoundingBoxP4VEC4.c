/* BoundingBoxInitialize__FP11BoundingBoxP4VEC4 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a bounding box at a single point.
 */

typedef struct { float x, y, z, w; } VEC4;

typedef struct BoundingBox {
    VEC4 min; /* 0x00 */
    VEC4 max; /* 0x10 */
} BoundingBox;

BoundingBox *BoundingBoxInitialize__FP11BoundingBoxP4VEC4(BoundingBox *self, VEC4 *point)
{
    self->min = *point;
    self->max = *point;
    return self;
}
