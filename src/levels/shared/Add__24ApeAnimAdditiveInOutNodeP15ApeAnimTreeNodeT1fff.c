/* Add__24ApeAnimAdditiveInOutNodeP15ApeAnimTreeNodeT1fff -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds two tree nodes to the additive in/out node. The three floats are
 * stored in the node, the mode word is cleared, and the first node is added
 * with a unit weight while the second is added with the second float.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_16B7B0.c.
 */

struct ApeAnimTreeNode;

struct ApeAnimAdditiveInOutNode {
    char pad_00[0x3C];          /* 0x00 */
    unsigned int mode;          /* 0x3C */
    float weight_a;             /* 0x40 */
    float weight_b;             /* 0x44 */
    float weight_c;             /* 0x48 */
};

extern void AddNode__22ApeAnimAddOperatorNodeP15ApeAnimTreeNodef(void *self, struct ApeAnimTreeNode *node, float value);

void Add__24ApeAnimAdditiveInOutNodeP15ApeAnimTreeNodeT1fff(struct ApeAnimAdditiveInOutNode *self,
                                                           struct ApeAnimTreeNode *first,
                                                           struct ApeAnimTreeNode *second,
                                                           float a, float b, float c)
{
    self->weight_a = a;
    self->weight_b = b;
    self->mode = 0;
    self->weight_c = c;
    AddNode__22ApeAnimAddOperatorNodeP15ApeAnimTreeNodef(self, first, 1.0f);
    AddNode__22ApeAnimAddOperatorNodeP15ApeAnimTreeNodef(self, second, b);
}
