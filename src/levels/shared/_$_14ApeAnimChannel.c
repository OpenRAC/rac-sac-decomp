/* _$_14ApeAnimChannel -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the channel: frees its siblings from the last one, then the array that
 * held them, and the channel itself when asked to.
 */

typedef struct ApeAnimChannel ApeAnimChannel;

/* One virtual method: the adjustment of the object pointer, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ChannelArray {
    ApeAnimChannel **items;         /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} ChannelArray;

struct ApeAnimChannel {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    int field_08;                   /* 0x08 */
    int field_0C;                   /* 0x0C */
    ChannelArray siblings;          /* 0x10 */
    int hash;                       /* 0x24 */
    int type;                       /* 0x28 */
    const VMethod *vtable;          /* 0x2C */
};

extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);
extern void Delete__t9ApeTArray1ZP14ApeAnimChanneli(ChannelArray *self, int index);
extern void Destroy__12ApeArrayBase(void *self);
extern const VMethod _vt$14ApeAnimChannel[];

static __inline__ ApeAnimChannel **At(ChannelArray *self, unsigned int index)
{
    return &self->items[index];
}

static __inline__ unsigned int Count(const ChannelArray *self)
{
    return self->count;
}

void _$_14ApeAnimChannel(ApeAnimChannel *self, int flags)
{
    self->vtable = _vt$14ApeAnimChannel;
    while (Count(&self->siblings) != 0) {
        ApeAnimChannel *sibling = *At(&self->siblings, Count(&self->siblings) - 1);

        sibling->vtable[18].func((char *)sibling + sibling->vtable[18].delta);
        Delete__t9ApeTArray1ZP14ApeAnimChanneli(&self->siblings, Count(&self->siblings) - 1);
    }
    Destroy__12ApeArrayBase(&self->siblings);
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
