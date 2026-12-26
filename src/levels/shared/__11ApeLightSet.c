/* __11ApeLightSet -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an empty light set: no position, no size, the default name, no lights and no identifier.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct ApeArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    unsigned short elementSize;     /* 0x0C */
    char pad_0E[2];
    int ownsItems;                  /* 0x10 */
} ApeArray;

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArray *self, unsigned int capacity, void *allocator, int fixed);

static __inline__ void InitArray(ApeArray *array, int elementSize)
{
    array->items = 0;
    array->count = 0;
    array->capacity = 0;
    array->allocator = 0;
    array->ownsItems = 0;
    array->elementSize = elementSize;
}

typedef struct ApeLightSet {
    char pad_00[0x10];
    u128 min;                       /* 0x10 */
    u128 max;                       /* 0x20 */
    int flags;                      /* 0x30 */
    const char *name;               /* 0x34 */
    ApeArray lights;                /* 0x38 */
    unsigned char id;               /* 0x4C */
} ApeLightSet;

extern u128 _10AVec3Const$ZERO;
extern const char D_FE_00132800[];

static __inline__ void CopyVec3(u128 *dst, const u128 *src)
{
    *dst = *src;
}

ApeLightSet *__11ApeLightSet(ApeLightSet *self)
{
    CopyVec3(&self->min, &_10AVec3Const$ZERO);
    CopyVec3(&self->max, &_10AVec3Const$ZERO);
    self->flags = 0;
    self->name = D_FE_00132800;
    InitArray(&self->lights, 4);
    Create__12ApeArrayBaseUiP12ApeAllocatorb(&self->lights, 0x20, 0, 0);
    self->id = 0xFF;
    return self;
}
