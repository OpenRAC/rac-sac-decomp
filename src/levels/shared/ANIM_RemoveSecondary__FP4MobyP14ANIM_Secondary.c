/* ANIM_RemoveSecondary__FP4MobyP14ANIM_Secondary -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the node labelled 2 in the moby's animation compositor and, when it
 * exists, has the compositor remove it. The secondary animation is not used.
 */

struct ApeAnimTreeNode;

struct MapEntry {
    unsigned int key;           /* 0x00 */
    struct ApeAnimTreeNode *value; /* 0x04 */
};

struct ApeLabelMap {
    char pad_00[0x10];
    struct MapEntry *items;     /* 0x10 */
    char pad_14[0x8];
    int lastIndex;              /* 0x1C */
};

struct ApeAnimCompositor;

struct VtEntry {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    void (*fn)(void *self, struct ApeAnimTreeNode *node); /* 0x04 */
};

struct ApeAnimCompositor {
    char pad_00[0x24];
    struct VtEntry *vtable;     /* 0x24 */
    char pad_28[0x28];
    struct ApeLabelMap labels;  /* 0x50 */
};

typedef struct Sub {
    struct ApeAnimCompositor *compositor; /* 0x00 */
} Sub;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                   /* 0x48 */
} Moby;

extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(struct ApeLabelMap *map,
    const unsigned int *key, int *result);

static __inline__ struct ApeAnimTreeNode *Find(struct ApeLabelMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->lastIndex);

    if (index == -1)
        return 0;
    map->lastIndex = index;
    return map->items[index].value;
}

static __inline__ struct ApeAnimTreeNode *GetNode(struct ApeAnimCompositor *self, unsigned int label)
{
    return Find(&self->labels, &label);
}

void ANIM_RemoveSecondary__FP4MobyP14ANIM_Secondary(Moby *moby, struct ANIM_Secondary *secondary)
{
    struct ApeAnimTreeNode *node = GetNode(moby->sub->compositor, 2);

    if (node != 0) {
        struct ApeAnimCompositor *compositor = moby->sub->compositor;

        compositor->vtable[17].fn((char *)compositor + compositor->vtable[17].delta, node);
    }
}
