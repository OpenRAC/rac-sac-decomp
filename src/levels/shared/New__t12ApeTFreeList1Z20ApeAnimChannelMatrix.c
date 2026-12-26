/* New__t12ApeTFreeList1Z20ApeAnimChannelMatrix -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a matrix channel from its free list and constructs it: the base channel with its empty sibling
 * array, then two identity matrices. Returns null when the list is empty.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct AMtx { u128 row[4]; } AMtx;
typedef struct ApeAllocator ApeAllocator;

/* Growing array: its items, how many there are and fit, and how it grows. */
typedef struct ApeArrayBase {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int growSize : 30;     /* 0x08 */
    unsigned int clear : 1;
    unsigned int flag : 1;
    unsigned short itemSize;        /* 0x0C */
    ApeAllocator *allocator;        /* 0x10 */
} ApeArrayBase;

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int count,
                                                     ApeAllocator *allocator, int clear);

static __inline__ void InitArray(ApeArrayBase *array, unsigned int itemSize)
{
    array->items = 0;
    array->count = 0;
    array->capacity = 0;
    array->growSize = 0;
    array->clear = 0;
    array->flag = 0;
    array->allocator = 0;
    array->itemSize = itemSize;
}

typedef struct ApeFreeList ApeFreeList;
extern void *Alloc__11ApeFreeList(ApeFreeList *self);

typedef struct ApeVirtual {
    short delta;
    short index;
    void *function;
} ApeVirtual;

/* Base part of every animation channel. */
typedef struct ApeAnimChannel {
    struct ApeAnimChannel *next;    /* 0x00 */
    void *target;                   /* 0x04 */
    int field_08;
    unsigned char dirty;            /* 0x0C */
    unsigned char writeDisabled;    /* 0x0D */
    char pad_0E[2];
    ApeArrayBase siblings;          /* 0x10 */
    void *owner;                    /* 0x24 */
    unsigned int semantic;          /* 0x28 */
    const ApeVirtual *vtable;       /* 0x2C */
} ApeAnimChannel;

extern const ApeVirtual _vt$14ApeAnimChannel[];

static __inline__ void ConstructChannel(ApeAnimChannel *self)
{
    self->vtable = _vt$14ApeAnimChannel;
    self->next = 0;
    self->target = 0;
    self->dirty = 0;
    self->writeDisabled = 0;
    InitArray(&self->siblings, 4);
    Create__12ApeArrayBaseUiP12ApeAllocatorb(&self->siblings, 0, 0, 0);
    self->owner = 0;
    self->semantic = 0;
}

extern AMtx _9AMtxConst$IDENTITY;

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 row0 = src->row[0];
    u128 row1 = src->row[1];
    u128 row2 = src->row[2];
    u128 row3 = src->row[3];

    dst->row[0] = row0;
    dst->row[1] = row1;
    dst->row[2] = row2;
    dst->row[3] = row3;
}

typedef struct ApeAnimChannelMatrix {
    ApeAnimChannel base;            /* 0x00 */
    AMtx value;                     /* 0x30 */
    AMtx accumulated;               /* 0x70 */
} ApeAnimChannelMatrix;

extern const ApeVirtual _vt$20ApeAnimChannelMatrix[];

ApeAnimChannelMatrix *New__t12ApeTFreeList1Z20ApeAnimChannelMatrix(ApeFreeList *self)
{
    ApeAnimChannelMatrix *channel = Alloc__11ApeFreeList(self);

    if (channel) {
        ConstructChannel(&channel->base);
        channel->base.vtable = _vt$20ApeAnimChannelMatrix;
        CopyMtx(&channel->accumulated, &_9AMtxConst$IDENTITY);
        CopyMtx(&channel->value, &channel->accumulated);
    }
    return channel;
}
