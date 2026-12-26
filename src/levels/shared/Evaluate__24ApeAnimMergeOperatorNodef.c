/* Evaluate__24ApeAnimMergeOperatorNodef -- 1832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates every weighted child of the node and blends its channels into a temporary buffer,
 * one vector and one sum of weights per channel and per sibling channel, then writes the
 * blended values back into the channels of the node.
 * The counter of the loop over the channels of a child is cleared twice: the retail code loads it
 * from the place of the slot number, which was cleared just before, instead of clearing it.
 */

typedef struct AVec3 {
    float x, y, z, w;
} AVec3;

typedef struct ApeAnimChannel ApeAnimChannel;
typedef struct ApeAnimTreeNode ApeAnimTreeNode;

/* The virtual methods: the adjustment of `this`, then the function. */
typedef struct ChannelVtbl {
    char pad_00[0x30];
    short findTypeDelta;                    /* 0x30 */
    short findTypeIndex;
    ApeAnimChannel *(*findType)(void *self, unsigned int type);
    char pad_38[0x18];
    short blendDelta;                       /* 0x50 */
    short blendIndex;
    void (*blend)(void *self, AVec3 *sum, float weight);
    short finishDelta;                      /* 0x58 */
    short finishIndex;
    void (*finish)(void *self, AVec3 *sum, float weight);
    short beginDelta;                       /* 0x60 */
    short beginIndex;
    void (*begin)(void *self, AVec3 *sum);
    char pad_68[0x30];
    short resetDelta;                       /* 0x98 */
    short resetIndex;
    void (*reset)(void *self);
} ChannelVtbl;

typedef struct NodeVtbl {
    char pad_00[0x38];
    short evaluateDelta;                    /* 0x38 */
    short evaluateIndex;
    void (*evaluate)(void *self, float time);
    short numChannelsDelta;                 /* 0x40 */
    short numChannelsIndex;
    int (*numChannels)(void *self);
    short getChannelDelta;                  /* 0x48 */
    short getChannelIndex;
    ApeAnimChannel *(*getChannel)(void *self, int index);
    short findChannelDelta;                 /* 0x50 */
    short findChannelIndex;
    ApeAnimChannel *(*findChannel)(void *self, unsigned int id);
} NodeVtbl;

typedef struct ChannelArray {
    ApeAnimChannel **data;                  /* 0x00 */
    unsigned short count;                   /* 0x04 */
} ChannelArray;

typedef struct NodeArray {
    ApeAnimTreeNode **data;                 /* 0x00 */
    unsigned short count;                   /* 0x04 */
} NodeArray;

typedef struct WeightArray {
    float *data;                            /* 0x00 */
    unsigned short count;                   /* 0x04 */
} WeightArray;

struct ApeAnimChannel {
    char pad_00[0xC];
    unsigned char active;                   /* 0x0C */
    ChannelArray siblings;                  /* 0x10 */
    char pad_18[0xC];
    unsigned int id;                        /* 0x24 */
    unsigned int type;                      /* 0x28 */
    const ChannelVtbl *vtbl;                /* 0x2C */
};

struct ApeAnimTreeNode {
    int unk_00;                             /* 0x00 */
    ApeAnimTreeNode *parent;                /* 0x04 */
    int unk_08;                             /* 0x08 */
    NodeArray children;                     /* 0x0C */
    char pad_14[0x10];
    const NodeVtbl *vtbl;                   /* 0x24 */
    WeightArray weights;                    /* 0x28 */
    char pad_30[0xC];
    unsigned char resetChannels;            /* 0x3C */
};

extern int GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(int stack, unsigned int size);
extern void Free__11ApeMemStackPv(int stack, void *block);

static __inline__ unsigned short NumSiblings(const ChannelArray *array)
{
    return array->count;
}

static __inline__ ApeAnimChannel **Sibling(const ChannelArray *array, unsigned int index)
{
    return &array->data[index];
}

static __inline__ ApeAnimTreeNode **Node(const NodeArray *array, unsigned int index)
{
    return &array->data[index];
}

static __inline__ float *Weight(const WeightArray *array, unsigned int index)
{
    return &array->data[index];
}

static __inline__ unsigned int NumNodes(const NodeArray *array)
{
    return array->count;
}

static __inline__ int NumChannels(ApeAnimTreeNode *node)
{
    return node->vtbl->numChannels((char *)node + node->vtbl->numChannelsDelta);
}

static __inline__ ApeAnimChannel *GetChannel(ApeAnimTreeNode *node, int index)
{
    return node->vtbl->getChannel((char *)node + node->vtbl->getChannelDelta, index);
}

static __inline__ void Eval(ApeAnimTreeNode *node, float time)
{
    node->vtbl->evaluate((char *)node + node->vtbl->evaluateDelta, time);
}

static __inline__ void Finish(ApeAnimChannel *channel, AVec3 *sum, float weight)
{
    channel->vtbl->finish((char *)channel + channel->vtbl->finishDelta, sum, weight);
}

void Evaluate__24ApeAnimMergeOperatorNodef(ApeAnimTreeNode *self, float time)
{
    int total = 0;
    float *weights;
    AVec3 *sums;
    int slot;
    ApeAnimChannel *channel;
    {
        int i;
        for (i = 0; i < NumChannels(self); i++) {
            ApeAnimChannel *channel = GetChannel(self, i);
            unsigned int j;
            total++;
            for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                total++;
            }
        }
    }
    weights = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), total * sizeof(float));
    sums = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), total * sizeof(AVec3));
    total = 0;
    {
        int i;
        for (i = 0; i < NumChannels(self); i++) {
            ApeAnimChannel *channel = GetChannel(self, i);
            unsigned int j;
            weights[total] = 0.0f;
            total++;
            for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                weights[total] = 0.0f;
                total++;
            }
        }
    }
    slot = 0;
    {
        int i;
        for (i = 0; i < NumChannels(self); i++) {
            ApeAnimChannel *channel = GetChannel(self, i);
            unsigned int j;
            channel->vtbl->begin((char *)channel + channel->vtbl->beginDelta, &sums[slot]);
            slot++;
            for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                ApeAnimChannel *sibling = *Sibling(&channel->siblings, j);
                sibling->vtbl->begin((char *)sibling + sibling->vtbl->beginDelta, &sums[slot]);
                slot++;
            }
        }
    }
    {
        unsigned int c;
        for (c = 0; c < NumNodes(&self->children); c++) {
            if (self->resetChannels) {
                int i;
                for (i = 0; i < NumChannels(self); i++) {
                    ApeAnimChannel *channel = GetChannel(self, i);
                    unsigned int j;
                    channel->vtbl->reset((char *)channel + channel->vtbl->resetDelta);
                    for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                        ApeAnimChannel *sibling = *Sibling(&channel->siblings, j);
                        sibling->vtbl->reset((char *)sibling + sibling->vtbl->resetDelta);
                    }
                }
            }
            if ((c == 0 || *Weight(&self->weights, c) != 0.0f || self->resetChannels) && *Node(&self->children, c)) {
                Eval(*Node(&self->children, c), time);
                {
                    int i = 0;
                    slot = 0;
                    for (i = 0; i < NumChannels(self); i++) {
                        unsigned int j;
                        ApeAnimChannel *source;
                        ApeAnimChannel *first;

                        channel = GetChannel(self, i);
                        first = (*Node(&self->children, c))->vtbl->findChannel(
                            (char *)*Node(&self->children, c) + (*Node(&self->children, c))->vtbl->findChannelDelta, channel->id);
                        source = 0;
                        if (first)
                            source = first->vtbl->findType((char *)first + first->vtbl->findTypeDelta, channel->type);
                        if (source && source->active) {
                            source->vtbl->blend((char *)source + source->vtbl->blendDelta,
                                &sums[slot], *Weight(&self->weights, c));
                            weights[slot] += *Weight(&self->weights, c);
                        }
                        slot++;
                        for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                            ApeAnimChannel *sibling = *Sibling(&channel->siblings, j);
                            ApeAnimChannel *source;
                            source = 0;
                            if (first)
                                source = first->vtbl->findType((char *)first + first->vtbl->findTypeDelta, sibling->type);
                            if (source && source->active) {
                                source->vtbl->blend((char *)source + source->vtbl->blendDelta,
                                    &sums[slot], *Weight(&self->weights, c));
                                weights[slot] += *Weight(&self->weights, c);
                            }
                            slot++;
                        }
                    }
                }
            }
        }
    }
    slot = 0;
    {
        int i;
        for (i = 0; i < NumChannels(self); i++) {
            ApeAnimChannel *channel = GetChannel(self, i);
            unsigned int j;
            Finish(channel, &sums[slot], weights[slot]);
            slot++;
            for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                ApeAnimChannel *sibling = *Sibling(&channel->siblings, j);
                sibling->vtbl->finish((char *)sibling + sibling->vtbl->finishDelta, &sums[slot], weights[slot]);
                slot++;
            }
        }
    }
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), sums);
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), weights);
}
