/* RemoveLabel__17ApeAnimCompositorUi -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a label id in the compositor's label map; when it is found,
 * stores the found index into the map and removes the entry.
 */

struct ApeLabelMap {
    char pad_00[0x1C];
    int lastIndex;                  /* 0x1C */
};

struct ApeAnimCompositor {
    char pad_00[0x50];
    struct ApeLabelMap labels;      /* 0x50 */
    char pad_70[0x4];
};

extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(struct ApeLabelMap *map, unsigned int *key, void *table);
extern void Remove__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUi(struct ApeLabelMap *map, unsigned int *key);

static __inline__ unsigned char Find(struct ApeLabelMap *map, unsigned int *key, void *table)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, table);

    if (index < 0)
        return 0;
    map->lastIndex = index;
    return 1;
}

void RemoveLabel__17ApeAnimCompositorUi(struct ApeAnimCompositor *self, unsigned int id)
{
    unsigned int key = id;

    if (Find(&self->labels, &key, (char *)self + 0x6C))
        Remove__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUi(&self->labels, &key);
}
