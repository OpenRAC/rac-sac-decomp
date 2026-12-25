/* AddChannel__15ApeAnimTreeNodeUiP14ApeAnimChannelb -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a channel under its identifier. When the identifier is already known the
 * channel is attached as a sibling of the existing one; the last argument asks the
 * node to refresh itself afterwards. A known identifier is looked up a second time
 * to fetch its channel, and the index returned by the array append is not used.
 */

typedef struct ApeAnimChannel ApeAnimChannel;
typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct {
    char pad_00[0x28];
    short delta;                    /* 0x28 */
    short index;
    void (*addSibling)(void *self, ApeAnimChannel *sibling);
} ChannelVtable;

typedef struct {
    char pad_00[0x08];
    short delta;                    /* 0x08 */
    short index;
    void (*refresh)(void *self);
} TreeNodeVtable;

struct ApeAnimChannel {
    char pad_00[0x2C];
    ChannelVtable *vtable;          /* 0x2C */
};

typedef struct {
    unsigned int key;               /* 0x00 */
    ApeAnimChannel *value;          /* 0x04 */
} MapEntry;

typedef struct {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    short itemSize;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    MapEntry *items;                /* 0x10 */
    unsigned int flags;             /* 0x14 */
    int field_18;                   /* 0x18 */
    int cursor;                     /* 0x1C */
} BinMap;

struct ApeAnimTreeNode {
    char pad_00[0x08];
    BinMap *channelMap;             /* 0x08 */
    char pad_0C[0x14];
    void *channels;                 /* 0x20 */
    TreeNodeVtable *vtable;         /* 0x24 */
};

extern void Add__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiP14ApeAnimChannel(BinMap *self, const unsigned int *key, ApeAnimChannel *value);
extern int Append__t9ApeTArray1ZP14ApeAnimChannelRCP14ApeAnimChannel(void *self, ApeAnimChannel *const *value);
extern int FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(BinMap *self, const unsigned int *key, int *index);

static __inline__ unsigned char Contains(BinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(map, key, &map->cursor);

    if (index < 0)
        return 0;
    map->cursor = index;
    return 1;
}

static __inline__ ApeAnimChannel *Get(BinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(map, key, &map->cursor);

    if (index == -1)
        return 0;
    map->cursor = index;
    return map->items[index].value;
}

void AddChannel__15ApeAnimTreeNodeUiP14ApeAnimChannelb(ApeAnimTreeNode *self, unsigned int id,
    ApeAnimChannel *channel, int refresh)
{
    if (Contains(self->channelMap, &id)) {
        ApeAnimChannel *first = Get(self->channelMap, &id);

        first->vtable->addSibling((char *)first + first->vtable->delta, channel);
    } else {
        Add__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiP14ApeAnimChannel(self->channelMap, &id, channel);
        Append__t9ApeTArray1ZP14ApeAnimChannelRCP14ApeAnimChannel(self->channels, &channel);
    }
    if (refresh)
        self->vtable->refresh((char *)self + self->vtable->delta);
}
