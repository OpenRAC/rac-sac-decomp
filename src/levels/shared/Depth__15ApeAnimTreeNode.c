/* Count the links from this node to the root. */

struct ApeAnimTreeNode {
    unsigned char prefix[4];
    struct ApeAnimTreeNode *parent;
};

int Depth__15ApeAnimTreeNode(const struct ApeAnimTreeNode *node)
{
    const struct ApeAnimTreeNode *parent;
    int depth = 0;

    for (parent = node->parent; parent; parent = parent->parent)
        ++depth;
    return depth;
}
