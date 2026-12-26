/* New__t12ApeTFreeList1Z24ApeAnimChannelLightColor -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a light colour channel from its free list and constructs it: the base channel with its empty sibling
 * array, then two zero colours and no target light. Returns null when the list is empty.
 */

typedef struct AVec4 { float x, y, z, w; } AVec4;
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

typedef struct ApeAnimChannelLightColor {
    ApeAnimChannel base;            /* 0x00 */
    AVec4 value;                    /* 0x30 */
    AVec4 accumulated;              /* 0x40 */
    void *light;                    /* 0x50 */
} ApeAnimChannelLightColor;

extern const ApeVirtual _vt$24ApeAnimChannelLightColor[];

ApeAnimChannelLightColor *New__t12ApeTFreeList1Z24ApeAnimChannelLightColor(ApeFreeList *self)
{
    ApeAnimChannelLightColor *channel = Alloc__11ApeFreeList(self);

    if (channel) {
        ConstructChannel(&channel->base);
        channel->base.vtable = _vt$24ApeAnimChannelLightColor;
        channel->value.x = 0;
        channel->value.y = 0;
        channel->value.z = 0;
        channel->value.w = 0;
        channel->accumulated.x = 0;
        channel->accumulated.y = 0;
        channel->accumulated.z = 0;
        channel->accumulated.w = 0;
        channel->light = 0;
    }
    return channel;
}
