/* RemoveNodeFromMap__17ApeAnimCompositorP15ApeAnimTreeNode -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches the label map of the compositor for a node and removes its entry.
 */

typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct MapEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimTreeNode *value;       /* 0x04 */
} MapEntry;

/* Sorted map with a cursor that serves as its iterator. */
typedef struct BinMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    char pad_04[0xC];
    MapEntry *items;                /* 0x10 */
    int flags;                      /* 0x14 */
    int field_18;                   /* 0x18 */
    int current;                    /* 0x1C */
} BinMap;

typedef struct ApeAnimCompositor {
    char pad_00[0x50];
    BinMap labels;                  /* 0x50 */
} ApeAnimCompositor;

extern void Sort__t10ApeTBinMap2ZUiZP15ApeAnimTreeNode(BinMap *self);
extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(BinMap *map, const unsigned int *key, int *index);
extern void Remove__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUi(BinMap *map, const unsigned int *key);

static __inline__ void First(BinMap *map)
{
    map->current = 0;
    Sort__t10ApeTBinMap2ZUiZP15ApeAnimTreeNode(map);
}

static __inline__ int AtEnd(BinMap *map)
{
    return map->current >= map->count;
}

static __inline__ void Next(BinMap *map)
{
    if (map->current < map->count) {
        map->current++;
    }
}

static __inline__ ApeAnimTreeNode *GetValue(BinMap *map)
{
    if (map->current >= map->count) {
        return 0;
    }
    Sort__t10ApeTBinMap2ZUiZP15ApeAnimTreeNode(map);
    return map->items[map->current].value;
}

static __inline__ unsigned int GetKey(BinMap *map)
{
    return map->items[map->current].key;
}

static __inline__ unsigned char Find(BinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static __inline__ void RemoveLabel(ApeAnimCompositor *self, unsigned int key)
{
    if (Find(&self->labels, &key)) {
        Remove__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUi(&self->labels, &key);
    }
}

void RemoveNodeFromMap__17ApeAnimCompositorP15ApeAnimTreeNode(ApeAnimCompositor *self, ApeAnimTreeNode *node)
{
    for (First(&self->labels); !AtEnd(&self->labels); Next(&self->labels)) {
        if (GetValue(&self->labels) == node) {
            RemoveLabel(self, GetKey(&self->labels));
            return;
        }
    }
}
