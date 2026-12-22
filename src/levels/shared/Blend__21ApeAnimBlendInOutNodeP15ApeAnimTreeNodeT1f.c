/* Blend__21ApeAnimBlendInOutNodeP15ApeAnimTreeNodeT1f -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a blend from one animation node to another: the first has all the weight.
 */

struct ApeAnimTreeNode;

typedef struct ApeAnimMergeOperatorNode {
    char pad_00[0x44];
} ApeAnimMergeOperatorNode;

typedef struct ApeAnimBlendInOutNode {
    char pad_00[4];
    ApeAnimMergeOperatorNode merge; /* 0x04 */
    float time;                     /* 0x48 */
    float duration;                 /* 0x4C */
} ApeAnimBlendInOutNode;

extern void AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(
    ApeAnimMergeOperatorNode *merge, struct ApeAnimTreeNode *node, float weight);

void Blend__21ApeAnimBlendInOutNodeP15ApeAnimTreeNodeT1f(ApeAnimBlendInOutNode *self,
                                                         struct ApeAnimTreeNode *from,
                                                         struct ApeAnimTreeNode *to, float duration)
{
    self->duration = duration;
    self->time = 0.0f;
    if (from == 0)
        self->time = 0.0f;
    if (to == 0)
        self->time = 0.0f;
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(&self->merge, from, 1.0f);
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(&self->merge, to, 0.0f);
}
