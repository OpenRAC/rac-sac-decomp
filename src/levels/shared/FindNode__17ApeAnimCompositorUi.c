/* FindNode__17ApeAnimCompositorUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the animation node with the given key; remembers where it was for the next search.
 */

typedef struct MapEntry {
    unsigned int key;               /* 0x00 */
    void *value;                    /* 0x04 */
} MapEntry;

typedef struct ApeTBinMap {
    char pad_00[0x10];
    MapEntry *items;                /* 0x10 */
    char pad_14[8];
    int lastIndex;                  /* 0x1C */
} ApeTBinMap;

typedef struct ApeAnimCompositor {
    char pad_00[0x50];
    ApeTBinMap nodes;               /* 0x50 */
} ApeAnimCompositor;

extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(ApeTBinMap *self, const unsigned int *key, int *hint);

static __inline__ void *GetValue(ApeTBinMap *map, int index)
{
    MapEntry *items = map->items;

    map->lastIndex = index;
    return items[index].value;
}

static __inline__ void *Find(ApeTBinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->lastIndex);

    if (index == -1) {
        return 0;
    }
    return GetValue(map, index);
}

void *FindNode__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int key)
{
    return Find(&self->nodes, &key);
}
