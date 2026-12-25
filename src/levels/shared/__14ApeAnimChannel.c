/* __14ApeAnimChannel -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the base part of an animation channel: no owner, no target, nothing pending, and an empty
 * array of sibling channels.
 */

typedef struct ApeAllocator ApeAllocator;

/* Growing array: storage, counts, allocator. */
typedef struct ApeArrayBase {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    ApeAllocator *allocator;        /* 0x08 */
    unsigned short elementSize;     /* 0x0C */
    unsigned short pad_0E;
    int ownsItems;                  /* 0x10 */
} ApeArrayBase;

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArrayBase *self, unsigned int count, ApeAllocator *allocator, int flag);

static __inline__ void InitArray(ApeArrayBase *array, int elementSize)
{
    array->items = 0;
    array->count = 0;
    array->capacity = 0;
    array->allocator = 0;
    array->ownsItems = 0;
    array->elementSize = elementSize;
}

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
    unsigned char enabled;          /* 0x0D */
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
    self->enabled = 0;
    InitArray(&self->siblings, 4);
    Create__12ApeArrayBaseUiP12ApeAllocatorb(&self->siblings, 0, 0, 0);
    self->owner = 0;
    self->semantic = 0;
}

ApeAnimChannel *__14ApeAnimChannel(ApeAnimChannel *self)
{
    ConstructChannel(self);
    return self;
}
