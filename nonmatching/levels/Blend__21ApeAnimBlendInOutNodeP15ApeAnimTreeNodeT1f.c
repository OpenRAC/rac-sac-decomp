/* Blend__21ApeAnimBlendInOutNodeP15ApeAnimTreeNodeT1f -- 100 bytes. FE.REL 0x096FB8 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement, but only through a
 * construct the rules do not accept.
 * This attempt links exactly, but only through two redundant conditional
 * stores of zero to the state word that are guarded by tests on the input
 * nodes. Retail has three stores to that word with a branch on the first
 * node between them, so the real source probably has some inlined code
 * doing those writes; the conditional clears here are codegen steering, not
 * a recovered construct.
 *
 * Initialises a blend in/out node: stores the blend weight, clears the
 * state word, and adds the two input nodes to the embedded merge operator
 * with weights 1.0 and 0.0.
 *
 * Reopen when the sibling blend or merge-operator sources are available,
 * since the extra stores likely come from an inlined helper (a node-add or
 * reset routine) that clears the state when a node is null; the layout of
 * the merge operator type is the missing evidence.
 */
struct ApeAnimTreeNode;

struct ApeAnimBlendInOutNode {
    char pad_00[0x4];
    char mergeOperator[0x44];       /* 0x04: embedded ApeAnimMergeOperatorNode */
    void *state;                    /* 0x48 */
    float weight;                   /* 0x4C */
};

extern void AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(void *self, struct ApeAnimTreeNode *node, float weight);

void Blend__21ApeAnimBlendInOutNodeP15ApeAnimTreeNodeT1f(struct ApeAnimBlendInOutNode *self,
                                                         struct ApeAnimTreeNode *first,
                                                         struct ApeAnimTreeNode *second,
                                                         float weight)
{
    self->weight = weight;
    self->state = 0;
    if (first == 0) {
        self->state = 0;
    }
    if (second == 0) {
        self->state = 0;
    }
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(self->mergeOperator, first, 1.0f);
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(self->mergeOperator, second, 0.0f);
}
