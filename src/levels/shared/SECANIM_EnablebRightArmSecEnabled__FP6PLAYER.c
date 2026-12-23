/* SECANIM_EnablebRightArmSecEnabled__FP6PLAYER -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns on the player's secondary right arm animation and enables the
 * animation tree node labelled for it, when there is one.
 */

struct ApeAnimTreeNode {
    char pad_00[0xC7];
    unsigned char enabled;          /* 0xC7 */
};

struct ApeLabelEntry {
    unsigned int key;               /* 0x00 */
    struct ApeAnimTreeNode *node;   /* 0x04 */
};

struct ApeLabelMap {
    char pad_00[0x10];
    struct ApeLabelEntry *items;    /* 0x10 */
    char pad_14[0x8];
    int lastIndex;                  /* 0x1C */
};

struct ApeAnimCompositor {
    char pad_00[0x50];
    struct ApeLabelMap labels;      /* 0x50 */
    char pad_70[0x4];
};

struct AnimHolder {
    struct ApeAnimCompositor *compositor;   /* 0x00 */
};

struct Moby {
    char pad_00[0x48];
    struct AnimHolder *anim;        /* 0x48 */
};

struct PLAYER {
    char pad_000[0x260];
    struct Moby *moby;              /* 0x260 */
    char pad_264[0x191];
    unsigned char rightArmSecEnabled;   /* 0x3F5 */
};

extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(struct ApeLabelMap *map, unsigned int *key, int *index);

static __inline__ struct ApeAnimTreeNode *Find(struct ApeLabelMap *map, unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->lastIndex);

    if (index == -1)
        return 0;
    map->lastIndex = index;
    return map->items[index].node;
}

static __inline__ struct ApeAnimTreeNode *FindLabel(struct ApeAnimCompositor *self, unsigned int id)
{
    unsigned int key = id;

    return Find(&self->labels, &key);
}

void SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(struct PLAYER *self)
{
    struct ApeAnimTreeNode *node;

    self->rightArmSecEnabled = 1;
    node = FindLabel(self->moby->anim->compositor, 2);
    if (node != 0)
        node->enabled = 1;
}
