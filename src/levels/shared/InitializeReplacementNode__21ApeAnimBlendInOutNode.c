/* InitializeReplacementNode__21ApeAnimBlendInOutNode -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the second child of the node the replacement for the node and returns it. Returns nothing when the
 * node has fewer than two children.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

struct ApeAnimTreeNode;

typedef struct ApeAnimParent {
    char pad_00[0xC];
    struct ApeAnimTreeNode **children;  /* 0x0C */
    unsigned short childCount;          /* 0x10 */
    char pad_12[0x12];
    const VMethod *vtable;              /* 0x24 */
} ApeAnimParent;

typedef struct ApeAnimBlendInOutNode {
    char pad_00[4];
    ApeAnimParent parent;               /* 0x04 */
} ApeAnimBlendInOutNode;

static __inline__ void Replace(ApeAnimParent *self, const VMethod *vtable, struct ApeAnimTreeNode *node, int flag)
{
    ((void (*)(void *, struct ApeAnimTreeNode *, int))vtable[5].func)((char *)self + vtable[5].delta, node, flag);
}

struct ApeAnimTreeNode *InitializeReplacementNode__21ApeAnimBlendInOutNode(ApeAnimBlendInOutNode *self)
{
    struct ApeAnimTreeNode *node;

    if (self->parent.childCount < 2) {
        return 0;
    }
    node = self->parent.children[1];
    Replace(&self->parent, self->parent.vtable, node, 0);
    return node;
}
