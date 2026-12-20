/* AddLabel__17ApeAnimCompositorUiP15ApeAnimTreeNode -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes any existing entry for a label from the compositor, adds the
 * tree node under that label to the compositor's label map, and records
 * the label in the node.
 */

struct ApeAnimCompositor;
struct ApeAnimTreeNode {
    unsigned int label;       /* 0x00 */
};

extern void RemoveLabel__17ApeAnimCompositorUi(struct ApeAnimCompositor *self, unsigned int label);
extern void Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(void *map, const unsigned int *key, struct ApeAnimTreeNode *node);

void AddLabel__17ApeAnimCompositorUiP15ApeAnimTreeNode(struct ApeAnimCompositor *self, unsigned int label, struct ApeAnimTreeNode *node)
{
    RemoveLabel__17ApeAnimCompositorUi(self, label);
    Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode((char *)self + 0x50, &label, node);
    node->label = label;
}
