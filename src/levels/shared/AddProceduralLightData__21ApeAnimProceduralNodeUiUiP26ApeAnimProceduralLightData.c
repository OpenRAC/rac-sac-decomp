/* AddProceduralLightData__21ApeAnimProceduralNodeUiUiP26ApeAnimProceduralLightData -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the target channel and binds the procedural light data to it, replacing any
 * data already bound to the same channel.
 * The replaced entry is tested for null after its channel has already been read.
 * The index that the append returns is not used.
 */

typedef struct ApeAnimChannel ApeAnimChannel;
typedef struct ApeAnimTreeNode ApeAnimTreeNode;
typedef struct ApeAnimProceduralLightData ApeAnimProceduralLightData;

typedef struct {
    short delta;
    short index;
    void (*func)(void *self, int flags);
} DestroyEntry;

typedef struct {
    short delta;
    short index;
    ApeAnimChannel *(*func)(void *self, unsigned int id);
} FindChannelEntry;

typedef struct {
    char pad_00[0x50];
    FindChannelEntry findChannel;   /* 0x50 */
} TreeNodeVtable;

typedef struct {
    char pad_00[0x30];
    FindChannelEntry findSibling;   /* 0x30 */
} ChannelVtable;

typedef struct {
    char pad_00[0x08];
    DestroyEntry destroy;           /* 0x08 */
} DataVtable;

struct ApeAnimTreeNode {
    char pad_00[0x24];
    TreeNodeVtable *vtable;         /* 0x24 */
    char pad_28[0x04];
};

struct ApeAnimChannel {
    char pad_00[0x2C];
    ChannelVtable *vtable;          /* 0x2C */
};

struct ApeAnimProceduralLightData {
    ApeAnimChannel *channel;        /* 0x00 */
    char pad_04[0x1C];
    DataVtable *vtable;             /* 0x20 */
};

typedef struct {
    ApeAnimProceduralLightData **items;  /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} DataArray;

typedef struct {
    void *vtable;                   /* 0x00 */
    ApeAnimTreeNode node;           /* 0x04 */
    char pad_30[0x04];
    DataArray data;                 /* 0x34 */
    DataArray lightData;            /* 0x48 */
} ApeAnimProceduralNode;

extern void Delete__t9ApeTArray1ZP26ApeAnimProceduralLightDatai(DataArray *self, int index);
extern int Append__t9ApeTArray1ZP26ApeAnimProceduralLightDataRCP26ApeAnimProceduralLightData(DataArray *self, ApeAnimProceduralLightData *const *value);

static __inline__ unsigned int Count(DataArray *self)
{
    return self->count;
}

static __inline__ ApeAnimProceduralLightData **At(DataArray *self, unsigned int index)
{
    return &self->items[index];
}

/* Moves an object pointer to the base class that a virtual function expects. */
static __inline__ void *Adjust(void *object, const short *delta)
{
    return (char *)object + *delta;
}

static __inline__ void DestroyData(ApeAnimProceduralLightData *data)
{
    if (data == 0)
        return;
    data->vtable->destroy.func(Adjust(data, &data->vtable->destroy.delta), 3);
}

void AddProceduralLightData__21ApeAnimProceduralNodeUiUiP26ApeAnimProceduralLightData(
    ApeAnimProceduralNode *self, unsigned int channelId, unsigned int siblingId,
    ApeAnimProceduralLightData *data)
{
    ApeAnimChannel *channel;
    unsigned int i;

    channel = self->node.vtable->findChannel.func(
        Adjust(&self->node, &self->node.vtable->findChannel.delta), channelId);
    if (channel == 0)
        return;
    channel = channel->vtable->findSibling.func(
        Adjust(channel, &channel->vtable->findSibling.delta), siblingId);
    if (channel == 0)
        return;
    data->channel = channel;
    for (i = 0; i < Count(&self->lightData); i++) {
        if ((*At(&self->lightData, i))->channel == channel) {
            DestroyData(*At(&self->lightData, i));
            Delete__t9ApeTArray1ZP26ApeAnimProceduralLightDatai(&self->lightData, i);
            break;
        }
    }
    Append__t9ApeTArray1ZP26ApeAnimProceduralLightDataRCP26ApeAnimProceduralLightData(&self->lightData, &data);
}
