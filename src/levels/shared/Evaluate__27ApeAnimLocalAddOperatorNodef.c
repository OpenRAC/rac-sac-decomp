/* Evaluate__27ApeAnimLocalAddOperatorNodef -- 1824 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates every weighted child of the node and adds its channels into a
 * temporary buffer, one vector per channel and per sibling channel, then
 * writes the accumulated values back into the channels of the node.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    struct {
        float x, y, z, w;
    } f;
    u128 q;
} AVec3;

typedef struct AMtx {
    u128 row0;
    u128 row1;
    u128 row2;
    u128 row3;
} AMtx;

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
    char pad_00[0x20];
    short getTypeDelta;                     /* 0x20 */
    short getTypeIndex;
    unsigned int (*getType)(void *self);
    char pad_28[0x10];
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

#define CHANNEL_MATRIX   0x04B1112A
#define CHANNEL_VECTOR   0x00013634
#define NODE_COMPOSITOR  0x652C7E4A

extern const AMtx _9AMtxConst$IDENTITY;
extern int GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(int stack, unsigned int size);
extern void Free__11ApeMemStackPv(int stack, void *block);
extern AVec3 *Mul33__5AVec3RC4AMtx(AVec3 *self, const AMtx *mtx);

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

static __inline__ void SetVec(AVec3 *vec, float x, float y, float z)
{
    vec->f.x = x;
    vec->f.y = y;
    vec->f.z = z;
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    dst->row0 = src->row0;
    dst->row1 = src->row1;
    dst->row2 = src->row2;
    dst->row3 = src->row3;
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

/* Every loop has its own counter. */
void Evaluate__27ApeAnimLocalAddOperatorNodef(ApeAnimTreeNode *self, float time)
{
    int total = 0;
    int slot;
    AVec3 *sums;
    AMtx rotation;

    {
        int i;

        for (i = 0; i < NumChannels(self); i++) {
            ApeAnimChannel *channel = GetChannel(self, i);
            unsigned int j;

            total++;
            for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                if ((*Sibling(&channel->siblings, j))->type != CHANNEL_MATRIX)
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

                if (sibling->type != CHANNEL_MATRIX) {
                    channel->vtbl->initialize((char *)channel + channel->vtbl->initializeDelta, &sums[slot]);
                    slot++;
                }
            }
        }
    }

    CopyMtx(&rotation, &_9AMtxConst$IDENTITY);

    {
        unsigned int c;

        for (c = 0; c < NumNodes(&self->children); c++) {
            if ((c == 0 || *Weight(&self->weights, c) != 0.0f) && *Node(&self->children, c)) {
                {
                    int i;

                    for (i = 0; i < NumChannels(self); i++) {
                        ApeAnimChannel *channel = GetChannel(self, i);
                        int k;

                        channel->active = 0;
                        for (k = 0; k < (int)NumSiblings(&channel->siblings); k++)
                            (*Sibling(&channel->siblings, k))->active = 0;
                    }
                }

                (*Node(&self->children, c))->vtbl->evaluate(
                    (char *)*Node(&self->children, c) + (*Node(&self->children, c))->vtbl->evaluateDelta, time);

                slot = 0;
                /* Looks for the owning compositor; nothing uses the result here. */
                if (c == 0) {
                    ApeAnimTreeNode *node = self->parent;

                    while (node && node->vtbl->getType((char *)node + node->vtbl->getTypeDelta) != NODE_COMPOSITOR)
                        node = node->parent;
                }

                {
                    int i;

                    for (i = 0; i < NumChannels(self); i++) {
                        ApeAnimChannel *channel = GetChannel(self, i);
                        unsigned int j;
                        ApeAnimChannel *source = 0;
                        ApeAnimChannel *first;

                        first = (*Node(&self->children, c))->vtbl->findChannel(
                            (char *)*Node(&self->children, c) + (*Node(&self->children, c))->vtbl->findChannelDelta, channel->id);
                        if (first)
                            source = first->vtbl->findType((char *)first + first->vtbl->findTypeDelta, channel->type);

                        if (channel->type != CHANNEL_MATRIX) {
                            if (source && source->active)
                                source->vtbl->accumulate((char *)source + source->vtbl->accumulateDelta,
                                                         &sums[slot], *Weight(&self->weights, c));
                            slot++;
                        }

                        for (j = 0; j < NumSiblings(&channel->siblings); j++) {
                            ApeAnimChannel *sibling = *Sibling(&channel->siblings, j);
                            ApeAnimChannel *first;

                            source = 0;
                            first = (*Node(&self->children, c))->vtbl->findChannel(
                                (char *)*Node(&self->children, c) + (*Node(&self->children, c))->vtbl->findChannelDelta, sibling->id);
                            if (first)
                                source = first->vtbl->findType((char *)first + first->vtbl->findTypeDelta, sibling->type);

                            if (sibling->type != CHANNEL_MATRIX) {
                                if (source && source->active) {
                                    if (c != 0 && source->type == CHANNEL_VECTOR) {
                                        AVec3 *value = sibling->vtbl->getValue((char *)sibling + sibling->vtbl->getValueDelta);
                                        AVec3 offset;

                                        SetVec(&offset, value->f.x, value->f.y, value->f.z);
                                        offset.q = Mul33__5AVec3RC4AMtx(&offset, &rotation)->q;
                                        sibling->vtbl->setValue((char *)sibling + sibling->vtbl->setValueDelta, &offset);
                                    }
                                    source->vtbl->accumulate((char *)source + source->vtbl->accumulateDelta,
                                                             &sums[slot], *Weight(&self->weights, c));
                                }
                                slot++;
                            }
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

                if (sibling->type != CHANNEL_MATRIX) {
                    sibling->vtbl->finalize((char *)sibling + sibling->vtbl->finalizeDelta, &sums[slot]);
                    slot++;
                }
            }
        }
    }

    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), sums);
}
