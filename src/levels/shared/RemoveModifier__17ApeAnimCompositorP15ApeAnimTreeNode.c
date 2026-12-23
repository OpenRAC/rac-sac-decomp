/* RemoveModifier__17ApeAnimCompositorP15ApeAnimTreeNode -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a modifier out of the compositor: drops its label and its place in the
 * modifier list, then destroys it.
 */

struct ApeAnimTreeNode;

struct ApeTBinMapEntry {
    unsigned int key;                       /* 0x00 */
    struct ApeAnimTreeNode *value;          /* 0x04 */
};

struct ApeLabelMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    char pad_04[0xC];
    struct ApeTBinMapEntry *items;          /* 0x10 */
    int flags;                              /* 0x14 */
    int unk_18;                             /* 0x18 */
    int current;                            /* 0x1C */
};

struct ApeTArray {
    struct ApeAnimTreeNode **items;         /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
};

struct ApeAnimCompositor {
    char pad_00[0x50];
    struct ApeLabelMap labels;              /* 0x50 */
    char pad_70[0x3C];
    struct ApeTArray modifiers;             /* 0xAC */
};

struct ApeAnimTreeNodeVtbl {
    char pad_00[0x10];
    short destroyDelta;                     /* 0x10 */
    short destroyIndex;
    void (*destroy)(void *self, int mode);  /* 0x14 */
};

struct ApeAnimTreeNode {
    char pad_00[0x24];
    struct ApeAnimTreeNodeVtbl *vtbl;       /* 0x24 */
};

extern void Sort__t10ApeTBinMap2ZUiZP15ApeAnimTreeNode(struct ApeLabelMap *map);
extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(struct ApeLabelMap *map, unsigned int *key, int *index);
extern void Remove__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUi(struct ApeLabelMap *map, unsigned int *key);
extern void Delete__t9ApeTArray1ZP15ApeAnimTreeNodei(struct ApeTArray *array, int index);

static __inline__ void First(struct ApeLabelMap *map)
{
    map->current = 0;
    Sort__t10ApeTBinMap2ZUiZP15ApeAnimTreeNode(map);
}

static __inline__ unsigned char AtEnd(struct ApeLabelMap *map)
{
    return map->current >= map->count;
}

static __inline__ void Next(struct ApeLabelMap *map)
{
    if (map->current < map->count)
        map->current++;
}

static __inline__ struct ApeAnimTreeNode *CurrentValue(struct ApeLabelMap *map)
{
    if (map->current >= map->count)
        return 0;
    Sort__t10ApeTBinMap2ZUiZP15ApeAnimTreeNode(map);
    return map->items[map->current].value;
}

static __inline__ unsigned int CurrentKey(struct ApeLabelMap *map)
{
    return map->items[map->current].key;
}

static __inline__ unsigned char Find(struct ApeLabelMap *map, unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->current);

    if (index < 0)
        return 0;
    map->current = index;
    return 1;
}

static __inline__ unsigned int Count(const struct ApeTArray *array)
{
    return array->count;
}

static __inline__ struct ApeAnimTreeNode **At(struct ApeTArray *array, unsigned int i)
{
    return &array->items[i];
}

static __inline__ void DeleteNode(struct ApeAnimTreeNode *node)
{
    if (node != 0)
        node->vtbl->destroy((char *)node + node->vtbl->destroyDelta, 3);
}

void RemoveModifier__17ApeAnimCompositorP15ApeAnimTreeNode(struct ApeAnimCompositor *self, struct ApeAnimTreeNode *modifier)
{
    unsigned int i;

    for (First(&self->labels); !AtEnd(&self->labels); Next(&self->labels)) {
        if (CurrentValue(&self->labels) == modifier) {
            unsigned int key = CurrentKey(&self->labels);

            if (Find(&self->labels, &key))
                Remove__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUi(&self->labels, &key);
            break;
        }
    }
    for (i = 0; i < Count(&self->modifiers); i++) {
        if (*At(&self->modifiers, i) == modifier) {
            Delete__t9ApeTArray1ZP15ApeAnimTreeNodei(&self->modifiers, i);
            break;
        }
    }
    DeleteNode(modifier);
}
