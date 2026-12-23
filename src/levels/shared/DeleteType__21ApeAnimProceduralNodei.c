/* DeleteType__21ApeAnimProceduralNodei -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every procedural data entry of the given type and removes it from
 * the node's list.
 */

typedef struct ApeAnimProceduralDataVtable {
    char pad_00[8];
    short destroyDelta;         /* 0x08 */
    short destroyIndex;
    void (*destroy)(void *self, int flags);     /* 0x0C */
    short getTypeDelta;         /* 0x10 */
    short getTypeIndex;
    int (*getType)(void *self); /* 0x14 */
} ApeAnimProceduralDataVtable;

typedef struct ApeAnimProceduralData {
    char pad_00[0x38];
    ApeAnimProceduralDataVtable *vtable;    /* 0x38 */
} ApeAnimProceduralData;

typedef struct ProceduralDataArray {
    ApeAnimProceduralData **items;  /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short itemSize;             /* 0x0C */
    int flags;                  /* 0x10 */
} ProceduralDataArray;

typedef struct ApeAnimProceduralNode {
    char pad_00[0x34];
    ProceduralDataArray data;   /* 0x34 */
} ApeAnimProceduralNode;

extern void Delete__t9ApeTArray1ZP21ApeAnimProceduralDatai(ProceduralDataArray *self, int index);

static __inline__ int Count(ProceduralDataArray *array)
{
    return array->count;
}

static __inline__ ApeAnimProceduralData **At(ProceduralDataArray *array, int index)
{
    return &array->items[index];
}

static __inline__ int GetType(ApeAnimProceduralData *data)
{
    return data->vtable->getType((char *)data + data->vtable->getTypeDelta);
}

static __inline__ void DeleteData(ApeAnimProceduralData *data)
{
    if (data != 0)
        data->vtable->destroy((char *)data + data->vtable->destroyDelta, 3);
}

void DeleteType__21ApeAnimProceduralNodei(ApeAnimProceduralNode *self, int type)
{
    int i;

    for (i = Count(&self->data) - 1; i >= 0; i--) {
        if (GetType(*At(&self->data, i)) == type) {
            DeleteData(*At(&self->data, i));
            Delete__t9ApeTArray1ZP21ApeAnimProceduralDatai(&self->data, i);
        }
    }
}
