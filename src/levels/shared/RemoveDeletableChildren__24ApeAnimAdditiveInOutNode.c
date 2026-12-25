/* RemoveDeletableChildren__24ApeAnimAdditiveInOutNode -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets every child remove its own finished children, then deletes the child
 * itself when it is finished and clears its place in the list.
 * As in the original code, the child is tested for null a second time before it
 * is deleted.
 */

typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct ApeAnimTreeNodeVTable {
    char pad_00[0x10];
    short destroyThis;                              /* 0x10 */
    short destroyIndex;
    void (*destroy)(void *self, int flags);         /* 0x14 */
    char pad_18[0x60];
    short isDeleteableThis;                         /* 0x78 */
    short isDeleteableIndex;
    int (*isDeleteable)(void *self);                /* 0x7C */
    short removeChildrenThis;                       /* 0x80 */
    short removeChildrenIndex;
    void (*removeChildren)(void *self);             /* 0x84 */
} ApeAnimTreeNodeVTable;

typedef struct NodeArray {
    ApeAnimTreeNode **items;                        /* 0x00 */
    unsigned short count;                           /* 0x04 */
} NodeArray;

struct ApeAnimTreeNode {
    char pad_00[0xC];
    NodeArray children;                             /* 0x0C */
    char pad_14[0x10];
    const ApeAnimTreeNodeVTable *vtable;            /* 0x24 */
};

static __inline__ unsigned int Count(const NodeArray *array)
{
    return array->count;
}

static __inline__ ApeAnimTreeNode **At(NodeArray *array, unsigned int index)
{
    return array->items + index;
}

static __inline__ void DeleteNode(ApeAnimTreeNode *node)
{
    if (node != 0)
        node->vtable->destroy((char *)node + node->vtable->destroyThis, 3);
}

void RemoveDeletableChildren__24ApeAnimAdditiveInOutNode(ApeAnimTreeNode *self)
{
    unsigned int i;

    for (i = 0; i < Count(&self->children); i++) {
        ApeAnimTreeNode *node = *At(&self->children, i);

        if (node != 0) {
            node->vtable->removeChildren((char *)node + node->vtable->removeChildrenThis);
            node = *At(&self->children, i);
            if (node->vtable->isDeleteable((char *)node + node->vtable->isDeleteableThis)) {
                DeleteNode(*At(&self->children, i));
                *At(&self->children, i) = 0;
            }
        }
    }
}
