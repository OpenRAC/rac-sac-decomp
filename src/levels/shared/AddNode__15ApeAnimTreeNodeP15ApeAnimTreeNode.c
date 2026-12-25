/* AddNode__15ApeAnimTreeNodeP15ApeAnimTreeNode -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a child node and makes this node its parent. The index returned by the
 * append is not used.
 */

typedef struct ApeAnimTreeNode ApeAnimTreeNode;

struct ApeAnimTreeNode {
    void *field_00;                 /* 0x00 */
    ApeAnimTreeNode *parent;        /* 0x04 */
    void *channelMap;               /* 0x08 */
    char children[0x14];            /* 0x0C */
};

extern int Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(void *self, ApeAnimTreeNode *const *value);

void AddNode__15ApeAnimTreeNodeP15ApeAnimTreeNode(ApeAnimTreeNode *self, ApeAnimTreeNode *child)
{
    Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(self->children, &child);
    if (child != 0)
        child->parent = self;
}
