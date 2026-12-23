/* BackgroundPerson_ScalePrims__FP13MobyCollPrimsf -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the collision primitives of a background person.
 */

typedef struct CollShape {
    float x, y, z;          /* 0x00 */
    float unk_0C;
    float size[3];          /* 0x10 */
    char pad_1C[0x08];
} CollShape;

typedef struct MobyCollPrim {
    int type;               /* 0x00 */
    CollShape shape;        /* 0x04 */
} MobyCollPrim;

typedef struct MobyCollPrims {
    unsigned char count;    /* 0x00 */
    char pad_01[0x03];
    MobyCollPrim *prims;    /* 0x04 */
} MobyCollPrims;

static __inline__ void ScaleShape1(CollShape *shape, float scale)
{
    shape->x *= scale;
    shape->y *= scale;
    shape->z *= scale;
    shape->size[0] *= scale;
}

static __inline__ void ScaleShape2(CollShape *shape, float scale)
{
    shape->x *= scale;
    shape->y *= scale;
    shape->z *= scale;
    shape->size[0] *= scale;
    shape->size[1] *= scale;
}

static __inline__ void ScaleShape3(CollShape *shape, float scale)
{
    shape->x *= scale;
    shape->y *= scale;
    shape->z *= scale;
    shape->size[0] *= scale;
    shape->size[1] *= scale;
    shape->size[2] *= scale;
}

void BackgroundPerson_ScalePrims__FP13MobyCollPrimsf(MobyCollPrims *self, float scale)
{
    MobyCollPrim *prim;
    MobyCollPrim *end = self->prims + self->count;

    for (prim = self->prims; prim != end; prim++) {
        switch (prim->type) {
        case 0:
            ScaleShape1(&prim->shape, scale);
            break;
        case 4:
            ScaleShape2(&prim->shape, scale);
            break;
        case 5:
            ScaleShape3(&prim->shape, scale);
            break;
        }
    }
}
