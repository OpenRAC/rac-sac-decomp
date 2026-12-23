/* Reset__18ApePointMassSolver -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the solver's object up to date, then initializes all of its points
 * and constraints again.
 */

typedef struct VirtualMethod {
    short offset;               /* 0x00 */
    short index;                /* 0x02 */
    void (*call)();             /* 0x04 */
} VirtualMethod;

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

typedef struct ApePointMassPoint {
    char pad_00[0x64];
    VirtualMethod *vtable;      /* 0x64 */
} ApePointMassPoint;

typedef struct ApePointMassConstraint {
    char pad_00[8];
    VirtualMethod *vtable;      /* 0x08 */
} ApePointMassConstraint;

extern void Dirty__6ApeObj(ApeObj *object);
extern void Sync__6ApeObjbT1(ApeObj *object, int force, int recurse);

static __inline__ int Count(const ApeArray *array)
{
    return array->count;
}

static __inline__ void **At(const ApeArray *array, int i)
{
    return (void **)array->items + i;
}

void Reset__18ApePointMassSolver(ApePointMassSolver *self)
{
    Dirty__6ApeObj(self->object);
    Sync__6ApeObjbT1(self->object, 0, 0);
    {
        unsigned int i;

        for (i = 0; i < Count(&self->points); i++) {
            ApePointMassPoint *point = *(ApePointMassPoint **)At(&self->points, i);

            point->vtable[2].call((char *)point + point->vtable[2].offset, 1);
        }
    }
    {
        int i;

        for (i = 0; i < Count(&self->constraints); i++) {
            ApePointMassConstraint *constraint = *(ApePointMassConstraint **)At(&self->constraints, i);

            constraint->vtable[3].call((char *)constraint + constraint->vtable[3].offset);
        }
    }
}
