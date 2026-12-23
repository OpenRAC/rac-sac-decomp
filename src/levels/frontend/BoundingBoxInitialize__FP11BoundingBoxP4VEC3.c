/* BoundingBoxInitialize__FP11BoundingBoxP4VEC3 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a bounding box at a single point.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct BoundingBox {
    VEC4 min; /* 0x00 */
    VEC4 max; /* 0x10 */
} BoundingBox;

static __inline__ void SetPoint(VEC4 *v, const VEC3 *point)
{
    v->x = point->x;
    v->y = point->y;
    v->z = point->z;
    v->w = 0.0f;
}

BoundingBox *BoundingBoxInitialize__FP11BoundingBoxP4VEC3(BoundingBox *self, VEC3 *point)
{
    SetPoint(&self->min, point);
    SetPoint(&self->max, point);
    return self;
}
