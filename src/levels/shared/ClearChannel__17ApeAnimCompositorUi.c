/* ClearChannel__17ApeAnimCompositorUi -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the channel with the given hash from the compositor: empties its entry of
 * the channel array and takes it out of the map. A compositor that still uses a
 * shared channel map gets its own copy first.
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

typedef struct NodeEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimTreeNode *value;         /* 0x04 */
} NodeEntry;

typedef struct NodeMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    short itemSize;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    NodeEntry *items;               /* 0x10 */
    unsigned int flags;             /* 0x14 */
    int field_18;                   /* 0x18 */
    int cursor;                     /* 0x1C */
} NodeMap;

typedef struct ApeAnimCompositor {
    ApeAnimTreeNode node;           /* 0x00 */
    char pad_28[0x28];
    NodeMap labels;                 /* 0x50 */
    void *instance;                 /* 0x70 */
    ChannelMap ownMap;              /* 0x74 */
    ChannelArray ownChannels;       /* 0x94 */
} ApeAnimCompositor;

extern void Sort__t10ApeTBinMap2ZUiZP14ApeAnimChannel(ChannelMap *self);
extern int FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(ChannelMap *self, const unsigned int *key, int *index);
extern void Add__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiP14ApeAnimChannel(ChannelMap *self, const unsigned int *key, ApeAnimChannel *value);
extern void Remove__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUi(ChannelMap *self, const unsigned int *key);
extern int Append__t9ApeTArray1ZP14ApeAnimChannelRCP14ApeAnimChannel(ChannelArray *self, ApeAnimChannel *const *value);

static __inline__ ApeAnimChannel *FindChannel(ChannelMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(map, key, &map->cursor);

    if (index == -1)
        return 0;
    map->cursor = index;
    return map->items[index].value;
}

/* Iteration over the map through its cursor. */
static __inline__ void First(ChannelMap *self)
{
    self->cursor = 0;
    Sort__t10ApeTBinMap2ZUiZP14ApeAnimChannel(self);
}

static __inline__ unsigned char IsDone(const ChannelMap *self)
{
    return self->cursor >= self->count;
}

static __inline__ void Next(ChannelMap *self)
{
    if (self->cursor < self->count) {
        self->cursor++;
    }
}

typedef struct HashKey {
    unsigned int hash;                      /* 0x00 */
} HashKey;

static __inline__ ApeAnimChannel *ValueAt(ChannelMap *map)
{
    if (map->cursor >= map->count) return 0;
    Sort__t10ApeTBinMap2ZUiZP14ApeAnimChannel(map);
    return map->items[map->cursor].value;

}

static __inline__ unsigned int KeyAt(ChannelMap *map)
{
    return map->items[map->cursor].key;
}

static __inline__ void CopyChannels(ApeAnimCompositor *self)
{
    if (self->node.channelMap != &self->ownMap) {
        for (First(self->node.channelMap); !IsDone(self->node.channelMap); Next(self->node.channelMap)) {
            HashKey key;
            ApeAnimChannel *channel;

            key.hash = KeyAt(self->node.channelMap);
            channel = ValueAt(self->node.channelMap);
            Add__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiP14ApeAnimChannel(&self->ownMap, &key.hash, channel);
            Append__t9ApeTArray1ZP14ApeAnimChannelRCP14ApeAnimChannel(&self->ownChannels, &channel);
        }
        self->node.channelMap = &self->ownMap;
        self->node.channels = &self->ownChannels;
    }
}

static __inline__ void Replace(ChannelArray *array, ApeAnimChannel *channel)
{
    unsigned int i;

    for (i = 0; i < array->count; i++) {
        if (array->items[i] == channel) {
            array->items[i] = 0;
            return;
        }
    }
}

void ClearChannel__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int hash)
{
    ApeAnimChannel *channel;
    unsigned int i;

    CopyChannels(self);
    channel = FindChannel(&self->ownMap, &hash);
    if (channel != 0) {
        Replace(&self->ownChannels, channel);
        Remove__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUi(&self->ownMap, &hash);
    }
}
