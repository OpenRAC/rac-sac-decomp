/* New__t12ApeTFreeList1Z18ApeAnimChannelFade -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a fade channel from its free list and constructs it: the base channel with its empty sibling
 * array, then a zero value, no target object, and the key 1 unless writing is disabled. Returns null
 * when the list is empty.
 */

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

typedef struct ApeAnimChannelFade {
    ApeAnimChannel base;            /* 0x00 */
    float value;                    /* 0x30 */
    void *object;                   /* 0x34 */
} ApeAnimChannelFade;

extern const ApeVirtual _vt$18ApeAnimChannelFade[];

/* Sets the key of the channel, unless writing is disabled. */
static __inline__ void SetKey(ApeAnimChannelFade *self, const float *key)
{
    if (!self->base.writeDisabled) {
        const ApeVirtual *setKeyLocal = &self->base.vtable[2];

        ((void (*)(void *, const float *))setKeyLocal->function)((char *)self + setKeyLocal->delta, key);
        self->base.dirty = 1;
    }
}

/* A key holds up to four numbers; this channel has one. */
static __inline__ void SetFade(ApeAnimChannelFade *self, float fade)
{
    float key[4];

    key[0] = fade;
    SetKey(self, key);
}

ApeAnimChannelFade *New__t12ApeTFreeList1Z18ApeAnimChannelFade(ApeFreeList *self)
{
    ApeAnimChannelFade *channel = Alloc__11ApeFreeList(self);

    if (channel) {
        ConstructChannel(&channel->base);
        channel->base.vtable = _vt$18ApeAnimChannelFade;
        channel->value = 0;
        channel->object = 0;
        SetFade(channel, 1.0f);
        channel->base.dirty = 0;
    }
    return channel;
}
