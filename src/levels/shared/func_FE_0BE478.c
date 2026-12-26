/* func_FE_0BE478 -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the static objects of the engine's world source file (_All_World): the unit animation
 * matrix (the identity with a scale of one), the array of the local lights and the list of the
 * lights that reach an instance. The retail code also runs two empty loops, over an array of 256
 * elements and over the twelve nodes of that list, whose constructors do nothing.
 */

/* 128-bit integer, moved with lq and sq. */
typedef unsigned int vec128 __attribute__((mode(TI)));

typedef struct ApeAllocator ApeAllocator;

typedef struct AVec3 {
    vec128 v;
} AVec3;

typedef struct AMtx {
    AVec3 x, y, z, pos;
} AMtx;

typedef struct ApeAnimMtx {
    AMtx mtx;                               /* 0x00 */
    AVec3 scale;                            /* 0x40 */
} ApeAnimMtx;

typedef struct ApeArrayBase {
    void *items;                            /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
    unsigned int size : 30;                 /* 0x08 */
    unsigned int clear : 1;
    unsigned int unk_08_31 : 1;
    unsigned short itemSize;                /* 0x0C */
    ApeAllocator *allocator;                /* 0x10 */
} ApeArrayBase;

typedef struct ApeLListNode ApeLListNode;

typedef struct ApeLList {
    ApeLListNode *first;                    /* 0x00 */
    ApeLListNode *last;                     /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

extern const AMtx _9AMtxConst$IDENTITY;
extern const AVec3 _10AVec3Const$ONE;
extern ApeAnimMtx _6ApeObj$s_unitAnimMtx;
extern ApeArrayBase D_FE_00251730;
extern ApeLList D_FE_00251808;

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int capacity,
                                                     ApeAllocator *allocator, int clear);

extern void Reset__8ApeLList(ApeLList *self);

static __inline__ void CopyVector(AVec3 *out, const AVec3 *in)
{
    out->v = in->v;
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    CopyVector(&out->x, &in->x);
    CopyVector(&out->y, &in->y);
    CopyVector(&out->z, &in->z);
    CopyVector(&out->pos, &in->pos);
}

static __inline__ void InitAnimMatrix(ApeAnimMtx *self, const AMtx *mtx, const AVec3 *scale)
{
    CopyMatrix(&self->mtx, mtx);
    CopyVector(&self->scale, scale);
}

static __inline__ void InitArray(ApeArrayBase *self, unsigned int itemSize, unsigned int capacity)
{
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->size = 0;
    self->clear = 0;
    self->unk_08_31 = 0;
    self->allocator = 0;
    self->itemSize = itemSize;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(self, capacity, 0, 0);
}

/* The loop over the elements of an array whose constructor does nothing. */
static __inline__ void InitElements(int count)
{
    int left;

    for (left = count - 1; left != -1; left--) {
    }
}

void func_FE_0BE478(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        InitElements(256);
        InitAnimMatrix(&_6ApeObj$s_unitAnimMtx, &_9AMtxConst$IDENTITY, &_10AVec3Const$ONE);
        InitArray(&D_FE_00251730, sizeof(void *), 0x40);
        InitElements(12);
        Reset__8ApeLList(&D_FE_00251808);
    }
}
