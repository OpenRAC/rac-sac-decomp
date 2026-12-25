/* Evaluate__21ApeAnimBlendInOutNodef -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the blend, faster when several blends are stacked, sets the two
 * weights from the time played and evaluates the merge operator. A blend that
 * is stacked too deep is marked as finished instead.
 */

typedef struct ApeAnimMergeOperatorNode {
    char pad_00[0x28];
    float *weights;             /* 0x28 */
    char pad_2C[0x18];
} ApeAnimMergeOperatorNode;

typedef struct ApeAnimBlendInOutNode {
    char pad_00[4];
    ApeAnimMergeOperatorNode merge; /* 0x04 */
    float time;                 /* 0x48 */
    float duration;             /* 0x4C */
    unsigned char finished;     /* 0x50 */
} ApeAnimBlendInOutNode;

typedef struct BlendDepth {
    int value;
} BlendDepth;

extern BlendDepth _12ApeAnimation$s_blendDepth;
extern int BlendDepth__21ApeAnimBlendInOutNode(ApeAnimBlendInOutNode *self);
extern void Evaluate__24ApeAnimMergeOperatorNodef(ApeAnimMergeOperatorNode *self, float dt);

void Evaluate__21ApeAnimBlendInOutNodef(ApeAnimBlendInOutNode *self, float dt)
{
    int depth = BlendDepth__21ApeAnimBlendInOutNode(self);
    float extra;
    float weight;

    extra = (float)(unsigned int)(depth - 1) * self->duration / (float)_12ApeAnimation$s_blendDepth.value;
    self->time = self->time + dt + extra;
    if (depth >= _12ApeAnimation$s_blendDepth.value) {
        self->finished = 1;
        return;
    }
    weight = self->time > self->duration ? 0.0f : 1.0f - self->time / self->duration;
    self->merge.weights[0] = weight;
    self->merge.weights[1] = 1.0f - weight;
    Evaluate__24ApeAnimMergeOperatorNodef(&self->merge, dt);
}
