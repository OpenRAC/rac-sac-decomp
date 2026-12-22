/* BlendDepth__21ApeAnimBlendInOutNode -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the nodes of the merge chain that have the same depth as the first one.
 */

typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct ApeAnimTreeNodeVTable {
    char pad_00[0x18];
    short depthThis;                /* 0x18 */
    char pad_1A[2];
    int (*depth)(void *self);       /* 0x1C */
} ApeAnimTreeNodeVTable;

struct ApeAnimTreeNode {
    char pad_00[4];
    ApeAnimTreeNode *next;          /* 0x04 */
    char pad_08[0x1C];
    const ApeAnimTreeNodeVTable *vtable;    /* 0x24 */
};

typedef struct ApeAnimBlendInOutNode {
    char pad_00[4];
    ApeAnimTreeNode merge;          /* 0x04 */
} ApeAnimBlendInOutNode;

static __inline__ int GetDepth(ApeAnimTreeNode *node)
{
    return node->vtable->depth((char *)node + node->vtable->depthThis);
}

static __inline__ int GetMergeDepth(ApeAnimBlendInOutNode *self)
{
    const ApeAnimTreeNodeVTable *vtable = self->merge.vtable;
    ApeAnimTreeNode *merge = &self->merge;

    return vtable->depth((char *)merge + vtable->depthThis);
}

int BlendDepth__21ApeAnimBlendInOutNode(ApeAnimBlendInOutNode *self)
{
    int count = 0;
    ApeAnimTreeNode *node;

    for (node = &self->merge; node != 0; node = node->next) {
        if (GetDepth(node) == GetMergeDepth(self))
            count++;
    }
    return count;
}
