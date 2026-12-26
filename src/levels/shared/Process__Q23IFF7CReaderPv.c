/* Process__Q23IFF7CReaderPv -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the chunks at the current level of an IFF file and calls the
 * registered handler of each, until a handler fails or no data is left.
 */

typedef struct ApeLList {
    void *head;
    void *tail;
    int count;
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;    /* 0x00 */
    ApeLList free;    /* 0x0C */
    ApeLList blocks;  /* 0x18 */
    void *field_24;   /* 0x24 */
    char pad_28[0xC];
    const char *name; /* 0x34 */
    void *vtable;     /* 0x38 */
} ApeFreeList;

typedef struct CReader CReader;

typedef struct ChunkId {
    unsigned int value;
} ChunkId;

typedef struct ChunkHeader {
    unsigned int id; /* 0x00 */
} ChunkHeader;

typedef struct ChunkDesc {
    unsigned int id;                                /* 0x00 */
    int (*process)(CReader *reader, void *context); /* 0x04 */
    char pad_08[8];
} ChunkDesc;

typedef struct ChunkRegistry {
    ApeFreeList *list;  /* 0x00 */
    unsigned int count; /* 0x04 */
} ChunkRegistry;

extern ChunkRegistry _Q23IFF9ChunkDesc$s_Allocator;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1ZQ23IFF9ChunkDesc[];
extern const char D_FE_00130380[];
extern const char D_FE_00130440[]; /* "Chunk function not found: %c%c%c%c \n" */

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize,
                                                      unsigned int count, void *allocator, int clear);
extern ChunkDesc *GetFirstObject__t12ApeTFreeList1ZQ23IFF9ChunkDesc(ApeFreeList *self);
extern ChunkDesc *GetNextObject__t12ApeTFreeList1ZQ23IFF9ChunkDescPQ23IFF9ChunkDesc(ApeFreeList *self,
                                                                                ChunkDesc *desc);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern ChunkHeader *OpenChunk__Q23IFF7CReader(CReader *self);
extern int CloseChunk__Q23IFF7CReader(CReader *self);
extern int GetBytesLeftInChunk__CQ23IFF7CReader(const CReader *self);

static __inline__ ApeFreeList *ConstructFreeList(ApeFreeList *self)
{
    self->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&self->used);
    Reset__8ApeLList(&self->free);
    Reset__8ApeLList(&self->blocks);
    self->field_24 = 0;
    return self;
}

static __inline__ ApeFreeList *ConstructChunkList(ApeFreeList *self, unsigned int count, const char *name)
{
    ConstructFreeList(self);
    self->vtable = _vt$t12ApeTFreeList1ZQ23IFF9ChunkDesc;
    self->name = name;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(self, sizeof(ChunkDesc), count, 0, 0);
    return self;
}

static __inline__ void CreateRegistry(ChunkRegistry *registry)
{
    if (registry->list == 0) {
        registry->list = ConstructChunkList(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16),
                                            registry->count, D_FE_00130380);
    }
}

static __inline__ ChunkDesc *FindChunk(ChunkRegistry *registry, const ChunkId *id)
{
    ChunkDesc *desc;

    CreateRegistry(registry);
    for (desc = GetFirstObject__t12ApeTFreeList1ZQ23IFF9ChunkDesc(registry->list); desc != 0;
         desc = GetNextObject__t12ApeTFreeList1ZQ23IFF9ChunkDescPQ23IFF9ChunkDesc(registry->list, desc)) {
        if (desc->id == id->value) {
            return desc;
        }
    }
    return 0;
}

int Process__Q23IFF7CReaderPv(CReader *self, void *context)
{
    int ok = 1;
    ChunkHeader *chunk;

    while (ok && (chunk = OpenChunk__Q23IFF7CReader(self)) != 0) {
        ChunkId id;
        ChunkDesc *desc;

        id.value = chunk->id;
        desc = FindChunk(&_Q23IFF9ChunkDesc$s_Allocator, &id);
        if (desc != 0) {
            ok = desc->process(self, context);
        } else {
            Warn__6ApeLogPCce(D_FE_00130440, chunk->id & 0xFF, (chunk->id >> 8) & 0xFF,
                              (chunk->id >> 16) & 0xFF,
                              chunk->id >> 24);
        }
        CloseChunk__Q23IFF7CReader(self);
        if (GetBytesLeftInChunk__CQ23IFF7CReader(self) == 0) {
            break;
        }
    }
    return ok;
}
