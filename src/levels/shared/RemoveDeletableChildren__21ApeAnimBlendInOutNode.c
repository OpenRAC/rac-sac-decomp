/* RemoveDeletableChildren__21ApeAnimBlendInOutNode -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the first child remove its own deletable children, then deletes it when it can be deleted. As in the
 * original code, the child is tested for null a second time before it is deleted.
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

typedef struct ApeAnimBlendInOutNode {
    int field_00;                                   /* 0x00 */
    ApeAnimTreeNode node;                           /* 0x04 */
} ApeAnimBlendInOutNode;

static __inline__ ApeAnimTreeNode **At(NodeArray *array, unsigned int index)
{
    return array->items + index;
}

static __inline__ void RemoveChildren(ApeAnimTreeNode *node)
{
    node->vtable->removeChildren((char *)node + node->vtable->removeChildrenThis);
}

static __inline__ int IsDeleteable(ApeAnimTreeNode *node)
{
    return node->vtable->isDeleteable((char *)node + node->vtable->isDeleteableThis);
}

static __inline__ void Destroy(ApeAnimTreeNode *node)
{
    node->vtable->destroy((char *)node + node->vtable->destroyThis, 3);
}

static __inline__ void DeleteNode(ApeAnimTreeNode *node)
{
    if (node != 0)
        Destroy(node);
}

static __inline__ ApeAnimTreeNode *GetChild(ApeAnimTreeNode *self, unsigned int index)
{
    return *At(&self->children, index);
}

static __inline__ void SetChild(ApeAnimTreeNode *self, unsigned int index, ApeAnimTreeNode *node)
{
    *At(&self->children, index) = node;
}

void RemoveDeletableChildren__21ApeAnimBlendInOutNode(ApeAnimBlendInOutNode *self)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (GetChild(&self->node, i) != 0) {
            RemoveChildren(GetChild(&self->node, i));
            if (IsDeleteable(GetChild(&self->node, i))) {
                DeleteNode(GetChild(&self->node, i));
                SetChild(&self->node, i, 0);
            }
        }
    }
}
