/* New__t12ApeTFreeList1Z19ApeAnimChannelScale -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a scale channel from its free list and constructs it: the base channel with its empty sibling
 * array, then two vectors that the scale class resets to one. Returns null when the list is empty.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct AVec3 { u128 q; } AVec3;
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

extern AVec3 _10AVec3Const$ZERO;
extern AVec3 _10AVec3Const$ONE;
extern const ApeVirtual _vt$20ApeAnimChannelVector[];

typedef struct ApeAnimChannelScale {
    ApeAnimChannel base;            /* 0x00 */
    AVec3 value;                    /* 0x30 */
    AVec3 accumulated;              /* 0x40 */
} ApeAnimChannelScale;

extern const ApeVirtual _vt$19ApeAnimChannelScale[];

ApeAnimChannelScale *New__t12ApeTFreeList1Z19ApeAnimChannelScale(ApeFreeList *self)
{
    ApeAnimChannelScale *channel = Alloc__11ApeFreeList(self);

    if (channel) {
        ConstructChannel(&channel->base);
        channel->base.vtable = _vt$20ApeAnimChannelVector;
        channel->value.q = _10AVec3Const$ZERO.q;
        channel->accumulated.q = _10AVec3Const$ZERO.q;
        channel->base.vtable = _vt$19ApeAnimChannelScale;
        channel->value.q = _10AVec3Const$ONE.q;
        channel->accumulated.q = _10AVec3Const$ONE.q;
    }
    return channel;
}
