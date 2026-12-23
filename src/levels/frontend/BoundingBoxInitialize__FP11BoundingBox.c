/* BoundingBoxInitialize__FP11BoundingBox -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties a bounding box: the minimum is far positive and the maximum far negative.
 */

typedef struct { float x, y, z, w; } VEC4;

typedef struct BoundingBox {
    VEC4 min; /* 0x00 */
    VEC4 max; /* 0x10 */
} BoundingBox;

static __inline__ void SetAll(VEC4 *v, float value)
{
    v->x = value;
    v->y = value;
    v->z = value;
    v->w = value;
}

BoundingBox *BoundingBoxInitialize__FP11BoundingBox(BoundingBox *self)
{
    SetAll(&self->min, 1000000.0f);
    SetAll(&self->max, -1000000.0f);
    return self;
}
