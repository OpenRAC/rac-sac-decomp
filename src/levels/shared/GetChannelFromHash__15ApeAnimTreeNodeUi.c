/* GetChannelFromHash__15ApeAnimTreeNodeUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up an animation channel by its hash key in the node's channel map,
 * remembering the found index in the map for the next lookup.
 */

struct ApeTBinMapEntry {
    unsigned int key;  /* 0x00 */
    void *value;       /* 0x04 */
};

struct ApeTBinMap {
    unsigned short count;             /* 0x00 */
    unsigned short capacity;          /* 0x02 */
    unsigned char pad_04[0x0C];       /* 0x04 */
    struct ApeTBinMapEntry *items;    /* 0x10 */
    int flags;                        /* 0x14 */
    unsigned char pad_18[0x04];       /* 0x18 */
    int lastIndex;                    /* 0x1C */
};

/* A hash key, held as a small class of one value. */
typedef struct ApeHashKey {
    unsigned int value;               /* 0x00 */
} ApeHashKey;

struct ApeAnimTreeNode {
    unsigned char pad_00[0x08];
    struct ApeTBinMap *channels;      /* 0x08 */
};

extern int FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(struct ApeTBinMap *self,
                                                              const unsigned int *key,
                                                              int *index);

static __inline__ void *Find(struct ApeTBinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiRi(map, key, &map->lastIndex);

    if (index == -1) {
        return 0;
    }
    map->lastIndex = index;
    return map->items[index].value;
}

void *GetChannelFromHash__15ApeAnimTreeNodeUi(struct ApeAnimTreeNode *self, unsigned int key)
{
    ApeHashKey hash;

    hash.value = key;
    return Find(self->channels, &hash.value);
}
