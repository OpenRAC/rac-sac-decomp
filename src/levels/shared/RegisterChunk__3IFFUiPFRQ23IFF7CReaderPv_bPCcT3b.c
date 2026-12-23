/* RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b -- 724 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the reader callback for a chunk id. A description that is already
 * registered for the id is released first, with a warning on request.
 */

struct CReader;

typedef int (*ChunkCallback)(struct CReader *reader, void *context);

typedef struct ChunkDesc {
    unsigned int id;                /* 0x00 */
    ChunkCallback callback;         /* 0x04 */
    const char *context;            /* 0x08 */
    const char *name;               /* 0x0C */
} ChunkDesc;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct ApeFreeListVtbl {
    char pad_00[0x18];
    short allocDelta;               /* 0x18 */
    short allocIndex;               /* 0x1A */
    void *(*alloc)(void *self);     /* 0x1C */
    short freeDelta;                /* 0x20 */
    short freeIndex;                /* 0x22 */
    void (*free)(void *self, void *object);     /* 0x24 */
} ApeFreeListVtbl;

typedef struct ApeFreeList {
    ApeLList lists[3];              /* 0x00 */
    void *field_24;                 /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const ApeFreeListVtbl *vtable;  /* 0x38 */
} ApeFreeList;

/* The free list of a class and the number of objects in each of its blocks. */
typedef struct ClassAllocator {
    ApeFreeList *list;              /* 0x00 */
    unsigned int blockCount;        /* 0x04 */
} ClassAllocator;

extern ClassAllocator _Q23IFF9ChunkDesc$s_Allocator;
extern const char D_FE_00130380[];
extern const char D_FE_001304E0[];
extern const ApeFreeListVtbl _vt$11ApeFreeList;
extern const ApeFreeListVtbl _vt$t12ApeTFreeList1ZQ23IFF9ChunkDesc;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize,
                                                      unsigned int count, void *allocator, int clear);
extern ChunkDesc *GetFirstObject__t12ApeTFreeList1ZQ23IFF9ChunkDesc(const ApeFreeList *self);
extern ChunkDesc *GetNextObject__t12ApeTFreeList1ZQ23IFF9ChunkDescPQ23IFF9ChunkDesc(
    const ApeFreeList *self, ChunkDesc *object);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Warn__6ApeLogPCce(const char *format, ...);

static __inline__ void ConstructFreeList(ApeFreeList *self, const char *name)
{
    self->vtable = &_vt$11ApeFreeList;
    Reset__8ApeLList(&self->lists[0]);
    Reset__8ApeLList(&self->lists[1]);
    Reset__8ApeLList(&self->lists[2]);
    self->name = name;
    self->field_24 = 0;
}

static __inline__ ApeFreeList *ConstructChunkList(ApeFreeList *self, unsigned int count,
                                                  const char *name)
{
    ConstructFreeList(self, name);
    self->vtable = &_vt$t12ApeTFreeList1ZQ23IFF9ChunkDesc;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(self, sizeof(ChunkDesc), count, 0, 0);
    return self;
}

/* The free list of the chunk descriptions, created on first use. */
static __inline__ ApeFreeList *GetAllocator(ClassAllocator *allocator)
{
    if (allocator->list == 0)
        allocator->list = ConstructChunkList(
            _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 0x10),
            allocator->blockCount, D_FE_00130380);
    return allocator->list;
}

static __inline__ ChunkDesc *GetNext(const ClassAllocator *allocator, ChunkDesc *desc)
{
    return GetNextObject__t12ApeTFreeList1ZQ23IFF9ChunkDescPQ23IFF9ChunkDesc(allocator->list, desc);
}

static __inline__ ChunkDesc *FindChunk(ClassAllocator *allocator, const ChunkDesc *key)
{
    ChunkDesc *desc;

    for (desc = GetFirstObject__t12ApeTFreeList1ZQ23IFF9ChunkDesc(GetAllocator(allocator)); desc != 0;
         desc = GetNext(allocator, desc)) {
        if (desc->id == key->id)
            return desc;
    }
    return 0;
}

static __inline__ void FreeChunk(ChunkDesc *desc)
{
    ApeFreeList *list = GetAllocator(&_Q23IFF9ChunkDesc$s_Allocator);

    list->vtable->free((char *)list + list->vtable->freeDelta, desc);
}

static __inline__ ChunkDesc *AllocChunk(void)
{
    ApeFreeList *list = GetAllocator(&_Q23IFF9ChunkDesc$s_Allocator);

    return list->vtable->alloc((char *)list + list->vtable->allocDelta);
}

void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int id, ChunkCallback callback,
                                                      const char *context, const char *name, int warn)
{
    ChunkDesc key;
    ChunkDesc *desc;
    ChunkDesc *created;

    key.id = id;
    desc = FindChunk(&_Q23IFF9ChunkDesc$s_Allocator, &key);

    if (desc != 0) {
        if (warn)
            Warn__6ApeLogPCce(Make__9ApeStringPCce(D_FE_001304E0, id & 0xFF, (id >> 8) & 0xFF,
                                                  (id >> 16) & 0xFF, id >> 24, desc->name, name));
        FreeChunk(desc);
    }

    created = AllocChunk();
    if (created != 0) {
        created->id = id;
        created->callback = callback;
        created->context = context;
        created->name = name;
    }
}
