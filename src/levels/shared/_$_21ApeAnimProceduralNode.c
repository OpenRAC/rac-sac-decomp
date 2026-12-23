/* _$_21ApeAnimProceduralNode -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor: deletes every procedural and light entry, destroys both arrays
 * and the tree node base, and returns the object to its bucket on request.
 */

struct ApeAnimProceduralData;
struct ApeAnimProceduralLightData;

typedef struct DeleteVtbl {
    char pad_00[8];                             /* 0x00 */
    short destroy_delta;                        /* 0x08 */
    short destroy_index;                        /* 0x0A */
    void (*destroy)(void *self, int flags);     /* 0x0C */
} DeleteVtbl;

typedef struct ApeAnimProceduralData {
    char pad_00[0x38];          /* 0x00 */
    DeleteVtbl *vtable;         /* 0x38 */
} ApeAnimProceduralData;

typedef struct ApeAnimProceduralLightData {
    char pad_00[0x20];          /* 0x00 */
    DeleteVtbl *vtable;         /* 0x20 */
} ApeAnimProceduralLightData;

typedef struct DataArray {
    ApeAnimProceduralData **items;      /* 0x00 */
    unsigned short count;               /* 0x04 */
    unsigned short capacity;            /* 0x06 */
    char pad_08[0xC];                   /* 0x08 */
} DataArray;

typedef struct LightDataArray {
    ApeAnimProceduralLightData **items; /* 0x00 */
    unsigned short count;               /* 0x04 */
    unsigned short capacity;            /* 0x06 */
    char pad_08[0xC];                   /* 0x08 */
} LightDataArray;

typedef struct ApeAnimTreeNode {
    char pad_00[0x24];          /* 0x00 */
    const void *vtable;         /* 0x24 */
} ApeAnimTreeNode;

typedef struct ApeAnimProceduralNode {
    int unk_00;                 /* 0x00 */
    ApeAnimTreeNode node;       /* 0x04 */
    char pad_2C[8];             /* 0x2C */
    DataArray data;             /* 0x34 */
    LightDataArray lightData;   /* 0x48 */
} ApeAnimProceduralNode;

extern const unsigned char _vt$21ApeAnimProceduralNode[];
extern void Delete__t9ApeTArray1ZP21ApeAnimProceduralDatai(DataArray *self, int index);
extern void Delete__t9ApeTArray1ZP26ApeAnimProceduralLightDatai(LightDataArray *self, int index);
extern void Destroy__12ApeArrayBase(void *self);
extern void _$_15ApeAnimTreeNode(ApeAnimTreeNode *self, int flags);
extern void BucketFree__6ApeMemPvUi(void *block, unsigned int size);

static __inline__ int DataCount(const DataArray *self)
{
    return self->count;
}

static __inline__ int LightDataCount(const LightDataArray *self)
{
    return self->count;
}

static __inline__ ApeAnimProceduralData **DataAt(const DataArray *self, int index)
{
    return &self->items[index];
}

static __inline__ ApeAnimProceduralLightData **LightDataAt(const LightDataArray *self, int index)
{
    return &self->items[index];
}

void _$_21ApeAnimProceduralNode(ApeAnimProceduralNode *self, int flags)
{
    self->node.vtable = _vt$21ApeAnimProceduralNode;
    while (DataCount(&self->data) != 0) {
        ApeAnimProceduralData *data = *DataAt(&self->data, DataCount(&self->data) - 1);

        if (data != 0) {
            data->vtable->destroy((char *)data + data->vtable->destroy_delta, 3);
        }
        Delete__t9ApeTArray1ZP21ApeAnimProceduralDatai(&self->data, DataCount(&self->data) - 1);
    }
    while (LightDataCount(&self->lightData) != 0) {
        ApeAnimProceduralLightData *light = *LightDataAt(&self->lightData, LightDataCount(&self->lightData) - 1);

        if (light != 0) {
            light->vtable->destroy((char *)light + light->vtable->destroy_delta, 3);
        }
        Delete__t9ApeTArray1ZP26ApeAnimProceduralLightDatai(&self->lightData, LightDataCount(&self->lightData) - 1);
    }
    Destroy__12ApeArrayBase(&self->lightData);
    Destroy__12ApeArrayBase(&self->data);
    _$_15ApeAnimTreeNode(&self->node, 0);
    if (flags & 1) {
        BucketFree__6ApeMemPvUi(self, sizeof(ApeAnimProceduralNode));
    }
}
