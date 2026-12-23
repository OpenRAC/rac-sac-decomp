/* __18ApePointMassSolverP6ApeObj -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a point-mass solver for an object, with its constraint, joint
 * and point arrays empty.
 */

typedef struct ApeObj ApeObj;

typedef struct ApeArray {
    void *items;                /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short growBy;               /* 0x0C */
    int flags;                  /* 0x10 */
} ApeArray;

typedef struct ApePointMassSolver {
    ApeObj *object;             /* 0x00 */
    ApeArray constraints;       /* 0x04 */
    ApeArray joints;            /* 0x18 */
    ApeArray points;            /* 0x2C */
} ApePointMassSolver;

static __inline__ void InitArray(ApeArray *array)
{
    array->items = 0;
    array->count = 0;
    array->capacity = 0;
    array->allocator = 0;
    array->flags = 0;
    array->growBy = 4;
}

ApePointMassSolver *__18ApePointMassSolverP6ApeObj(ApePointMassSolver *self, ApeObj *object)
{
    self->object = object;
    InitArray(&self->constraints);
    InitArray(&self->joints);
    InitArray(&self->points);
    return self;
}
