/* _$_19ApeAnimPlayAnimNode -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the node: frees its animation streams from the last one, then the array
 * that held them and the tree node base, and the node itself when asked to.
 */

typedef struct ApeAnimChannel ApeAnimChannel;
typedef struct ApeAnimTreeNode ApeAnimTreeNode;

/* One virtual method: the adjustment of the object pointer, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct MapEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimChannel *value;          /* 0x04 */
} MapEntry;

typedef struct ChannelMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    short itemSize;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    MapEntry *items;                /* 0x10 */
    unsigned int flags;             /* 0x14 */
    int field_18;                   /* 0x18 */
    int cursor;                     /* 0x1C */
} ChannelMap;

typedef struct ChannelArray {
    ApeAnimChannel **items;         /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} ChannelArray;

typedef struct NodeArray {
    ApeAnimTreeNode **items;        /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} NodeArray;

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

struct ApeAnimTreeNode {
    unsigned int label;             /* 0x00 */
    ApeAnimTreeNode *parent;        /* 0x04 */
    ChannelMap *channelMap;         /* 0x08 */
    NodeArray children;             /* 0x0C */
    ChannelArray *channels;         /* 0x20 */
    const VMethod *vtable;          /* 0x24 */
};

extern void Destroy__12ApeArrayBase(void *self);

typedef struct ApeAnimStreamInstance {
    char pad_00[0xC];
    const VMethod *vtable;          /* 0x0C */
} ApeAnimStreamInstance;

typedef struct StreamArray {
    ApeAnimStreamInstance **items;  /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} StreamArray;

typedef struct ApeAnimPlayAnimNode {
    void *allocator;                /* 0x00 */
    ApeAnimTreeNode node;           /* 0x04 */
    char pad_2C[0x18];
    StreamArray streams;            /* 0x44 */
} ApeAnimPlayAnimNode;

extern const VMethod _vt$19ApeAnimPlayAnimNode[];
extern void Delete__t9ApeTArray1ZP21ApeAnimStreamInstancei(StreamArray *self, int index);
extern void _$_15ApeAnimTreeNode(ApeAnimTreeNode *self, int flags);
extern void BucketFree__6ApeMemPvUi(void *block, unsigned int size);

static __inline__ ApeAnimStreamInstance **At(StreamArray *self, unsigned int index)
{
    return &self->items[index];
}

static __inline__ unsigned int Count(const StreamArray *self)
{
    return self->count;
}

void _$_19ApeAnimPlayAnimNode(ApeAnimPlayAnimNode *self, int flags)
{
    self->node.vtable = _vt$19ApeAnimPlayAnimNode;
    while (Count(&self->streams) != 0) {
        ApeAnimStreamInstance *stream = *At(&self->streams, Count(&self->streams) - 1);

        stream->vtable[3].func((char *)stream + stream->vtable[3].delta, stream);
        Delete__t9ApeTArray1ZP21ApeAnimStreamInstancei(&self->streams, Count(&self->streams) - 1);
    }
    Destroy__12ApeArrayBase(&self->streams);
    _$_15ApeAnimTreeNode(&self->node, 0);
    if (flags & 1) {
        BucketFree__6ApeMemPvUi(self, 0x5C);
    }
}
