/* InitChannelVector__15ApeAnimTreeNode -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the channels of the sorted channel map, in order, into the channel array.
 * The range test of the map cursor is repeated when the entry is read and when the
 * cursor moves on, although the loop condition has just made it.
 */

typedef struct ApeAnimChannel ApeAnimChannel;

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

typedef struct {
    ApeAnimChannel **items;         /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
} ChannelArray;

typedef struct {
    char pad_00[0x08];
    BinMap *channelMap;             /* 0x08 */
    char pad_0C[0x14];
    ChannelArray *channels;         /* 0x20 */
} ApeAnimTreeNode;

extern void Sort__t10ApeTBinMap2ZUiZP14ApeAnimChannel(BinMap *self);

static __inline__ ApeAnimChannel **At(ChannelArray *self, int index)
{
    return &self->items[index];
}

static __inline__ void First(BinMap *map)
{
    map->cursor = 0;
    Sort__t10ApeTBinMap2ZUiZP14ApeAnimChannel(map);
}

static __inline__ int AtEnd(BinMap *map)
{
    return map->cursor >= map->count;
}

static __inline__ void Next(BinMap *map)
{
    if (map->cursor < map->count)
        map->cursor++;
}

static __inline__ ApeAnimChannel *Current(BinMap *map)
{
    if (map->cursor < map->count) {
        Sort__t10ApeTBinMap2ZUiZP14ApeAnimChannel(map);
        return map->items[map->cursor].value;
    }
    return 0;
}

void InitChannelVector__15ApeAnimTreeNode(ApeAnimTreeNode *self)
{
    int i;

    for (First(self->channelMap), i = 0; !AtEnd(self->channelMap); Next(self->channelMap), i++) {
        ApeAnimChannel *channel = Current(self->channelMap);

        *At(self->channels, i) = channel;
    }
}
