/* AddNode__27ApeAnimLocalAddOperatorNodeP15ApeAnimTreeNodef -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a child node and its weight to the operator, makes the operator the
 * parent of the child and returns the index of the new entry.
 */

typedef struct ApeAnimTreeNode ApeAnimTreeNode;

typedef struct ApeTArray {
    void *items;
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    char pad_08[0x10];
} ApeTArray;

struct ApeAnimTreeNode {
    void *vtable;
    ApeAnimTreeNode *parent;        /* 0x04 */
    void *unk_08;
    ApeTArray children;             /* 0x0C */
    int unk_24;
};

typedef struct ApeAnimLocalAddOperatorNode {
    ApeAnimTreeNode base;
    ApeTArray weights;              /* 0x28 */
} ApeAnimLocalAddOperatorNode;

extern int Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(ApeTArray *list, ApeAnimTreeNode *const *elem);
extern int Append__t9ApeTArray1ZfRCf(ApeTArray *list, const float *elem);

static __inline__ unsigned int Count(const ApeTArray *list)
{
    return list->count;
}

static __inline__ void AddChild(ApeAnimTreeNode *self, ApeAnimTreeNode *node)
{
    Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(&self->children, &node);
    if (node != 0)
        node->parent = self;
}

unsigned int AddNode__27ApeAnimLocalAddOperatorNodeP15ApeAnimTreeNodef(ApeAnimLocalAddOperatorNode *self, ApeAnimTreeNode *node, float weight)
{
    unsigned int index = Count(&self->base.children);

    AddChild(&self->base, node);
    Append__t9ApeTArray1ZfRCf(&self->weights, &weight);
    return index;
}
