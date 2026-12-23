/* GetLightData__21ApeAnimProceduralNodeUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the light entry whose channel answers to the given channel type.
 * Returns null when there is none.
 */

typedef struct ApeAnimChannel ApeAnimChannel;

typedef struct ApeAnimChannelVtable {
    char pad_00[0x30];
    short findDelta;            /* 0x30 */
    short findIndex;
    ApeAnimChannel *(*findChannel)(void *self, unsigned int type);  /* 0x34 */
} ApeAnimChannelVtable;

struct ApeAnimChannel {
    char pad_00[0x2C];
    ApeAnimChannelVtable *vtable;   /* 0x2C */
};

typedef struct ApeAnimProceduralLightData {
    ApeAnimChannel *channel;    /* 0x00 */
} ApeAnimProceduralLightData;

typedef struct LightDataArray {
    ApeAnimProceduralLightData **items; /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short itemSize;             /* 0x0C */
    int flags;                  /* 0x10 */
} LightDataArray;

typedef struct ApeAnimProceduralNode {
    char pad_00[0x48];
    LightDataArray lights;      /* 0x48 */
} ApeAnimProceduralNode;

static __inline__ int Count(LightDataArray *array)
{
    return array->count;
}

static __inline__ ApeAnimProceduralLightData **At(LightDataArray *array, int index)
{
    return &array->items[index];
}

ApeAnimProceduralLightData *GetLightData__21ApeAnimProceduralNodeUi(
    ApeAnimProceduralNode *self, unsigned int type)
{
    int i;

    for (i = 0; i < Count(&self->lights); i++) {
        ApeAnimChannel *channel = (*At(&self->lights, i))->channel;

        if (channel == channel->vtable->findChannel(
                (char *)channel + channel->vtable->findDelta, type))
            return *At(&self->lights, i);
    }
    return 0;
}
