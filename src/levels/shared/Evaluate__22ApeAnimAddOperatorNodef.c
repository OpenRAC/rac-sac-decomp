/* Evaluate__22ApeAnimAddOperatorNodef -- 1440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates every weighted child of the node and adds its channels into a temporary buffer, one vector per
 * channel and per sibling channel, then writes the accumulated values back into the channels of the node.
 *
 * The counter of the loop that adds the channels is set to zero where it is declared and again in the
 * loop. The compiler removes the first one; the retail code shows it only in the choice of the registers.
 */

typedef struct AVec3 {
    float x, y, z, w;
} AVec3;

typedef struct ApeAnimChannel ApeAnimChannel;
typedef struct ApeAnimTreeNode ApeAnimTreeNode;

/* The virtual methods: the adjustment of `this`, then the function. */
typedef struct ChannelVtbl {
    char pad_00[0x10];
    short setValueDelta;                    /* 0x10 */
    short setValueIndex;
    void (*setValue)(void *self, AVec3 *value);
    char pad_18[8];
    short getValueDelta;                    /* 0x20 */
    short getValueIndex;
    AVec3 *(*getValue)(void *self);
    char pad_28[8];
    short findTypeDelta;                    /* 0x30 */
    short findTypeIndex;
    ApeAnimChannel *(*findType)(void *self, unsigned int type);
    char pad_38[0x30];
    short finalizeDelta;                    /* 0x68 */
    short finalizeIndex;
    void (*finalize)(void *self, AVec3 *sum);
    short initializeDelta;                  /* 0x70 */
    short initializeIndex;
    void (*initialize)(void *self, AVec3 *sum);
    short accumulateDelta;                  /* 0x78 */
    short accumulateIndex;
    void (*accumulate)(void *self, AVec3 *sum, float weight);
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
};

extern int GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(int stack, unsigned int size);
extern void Free__11ApeMemStackPv(int stack, void *block);

static __inline__ unsigned int NumSiblings(const ChannelArray *array)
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

void Evaluate__22ApeAnimAddOperatorNodef(ApeAnimTreeNode *self, float time)
{
    int total = 0;
    int slot;
    AVec3 *sums;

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

    sums = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), total * sizeof(AVec3));

    slot = 0;
    {
        int i;

        for (i = 0; i < NumChannels(self); i++) {
            ApeAnimChannel *channel = GetChannel(self, i);
            unsigned int j;

            channel->vtbl->initialize((char *)channel + channel->vtbl->initializeDelta, &sums[slot]);
            slot++;
            for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                ApeAnimChannel *sibling = *Sibling(&channel->siblings, j);

                sibling->vtbl->initialize((char *)sibling + sibling->vtbl->initializeDelta, &sums[slot]);
                slot++;
            }
        }
    }

    {
        unsigned int c;

        for (c = 0; c < NumNodes(&self->children); c++) {
            if ((c == 0 || *Weight(&self->weights, c) != 0.0f) && *Node(&self->children, c)) {
                {
                    unsigned int i;

                    for (i = 0; i < (unsigned int)NumChannels(self); i++) {
                        ApeAnimChannel *channel = GetChannel(self, i);
                        unsigned int k;

                        channel->active = 0;
                        for (k = 0; k < NumSiblings(&channel->siblings); k++)
                            (*Sibling(&channel->siblings, k))->active = 0;
                    }
                }

                {
                    int i = 0;

                    Eval(*Node(&self->children, c), time);
                    slot = 0;
                    for (i = 0; i < NumChannels(self); i++) {
                        ApeAnimChannel *channel = GetChannel(self, i);
                        unsigned int j;
                        ApeAnimChannel *source;
                        ApeAnimChannel *first;

                        first = (*Node(&self->children, c))->vtbl->findChannel(
                            (char *)*Node(&self->children, c) + (*Node(&self->children, c))->vtbl->findChannelDelta, channel->id);
                        source = 0;
                        if (first)
                            source = first->vtbl->findType((char *)first + first->vtbl->findTypeDelta, channel->type);
                        if (source && source->active)
                            source->vtbl->accumulate((char *)source + source->vtbl->accumulateDelta,
                            &sums[slot], *Weight(&self->weights, c));
                        slot++;

                        for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                            ApeAnimChannel *sibling = *Sibling(&channel->siblings, j);
                            ApeAnimChannel *source;
                            ApeAnimChannel *first;

                            first = (*Node(&self->children, c))->vtbl->findChannel(
                                (char *)*Node(&self->children, c) + (*Node(&self->children, c))->vtbl->findChannelDelta, sibling->id);
                            source = 0;
                            if (first)
                                source = first->vtbl->findType((char *)first + first->vtbl->findTypeDelta, sibling->type);
                            if (source && source->active)
                                source->vtbl->accumulate((char *)source + source->vtbl->accumulateDelta,
                                &sums[slot], *Weight(&self->weights, c));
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

            channel->vtbl->finalize((char *)channel + channel->vtbl->finalizeDelta, &sums[slot]);
            slot++;
            for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                ApeAnimChannel *sibling = *Sibling(&channel->siblings, j);

                sibling->vtbl->finalize((char *)sibling + sibling->vtbl->finalizeDelta, &sums[slot]);
                slot++;
            }
        }
    }

    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), sums);
}
