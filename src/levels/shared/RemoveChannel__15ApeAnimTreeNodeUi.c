/* RemoveChannel__15ApeAnimTreeNodeUi -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a channel by key in the node's channel map, calls a virtual
 * method on it, and removes the key from the map.
 */

struct ApeAnimChannelVtable {
    char pad_00[0x90];
    short adj;                       /* +0x90 */
    short index;
    void (*fn)(void *self);           /* +0x94 */
};

struct ApeAnimChannel {
    char pad_00[0x2C];
    struct ApeAnimChannelVtable *vtable; /* +0x2C */
};

struct ApeAnimChannelEntry {
    unsigned int key;                /* +0x00 */
    struct ApeAnimChannel *channel;  /* +0x04 */
};

struct ApeAnimChannelMap {
    char pad_00[0x10];
    struct ApeAnimChannelEntry *entries; /* +0x10 */
    char pad_14[8];
    int cur;                         /* +0x1C */
};

struct ApeAnimTreeNode {
    char pad_00[8];
    struct ApeAnimChannelMap *map;   /* +0x08 */
};

extern int FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(struct ApeAnimChannelMap *map, const unsigned int *key, int *index);
extern void Remove__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUi(struct ApeAnimChannelMap *map, const unsigned int *key);

static __inline__ unsigned char Contains(struct ApeAnimChannelMap *map, const unsigned int *key)
{
    int idx = FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(map, key, &map->cur);

    if (idx < 0) {
        return 0;
    }
    map->cur = idx;
    return 1;
}

static __inline__ struct ApeAnimChannel *Find(struct ApeAnimChannelMap *map, const unsigned int *key)
{
    int idx = FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(map, key, &map->cur);

    if (idx == -1) {
        return 0;
    }
    map->cur = idx;
    return map->entries[idx].channel;
}

void RemoveChannel__15ApeAnimTreeNodeUi(struct ApeAnimTreeNode *self, unsigned int id)
{
    struct ApeAnimChannel *channel;
    struct ApeAnimChannelVtable *vtable;

    if (Contains(self->map, &id)) {
        channel = Find(self->map, &id);
        vtable = channel->vtable;
        vtable->fn((char *)channel + vtable->adj);
        Remove__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUi(self->map, &id);
    }
}
