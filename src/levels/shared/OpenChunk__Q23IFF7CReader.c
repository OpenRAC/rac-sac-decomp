/* OpenChunk__Q23IFF7CReader -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header of the next chunk, looks for a description registered for it and
 * pushes the chunk on the reader's stack. Returns the entry on top of the stack.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b.c.
 */

typedef struct ChunkHdr {
    unsigned int id;                /* 0x00 */
    unsigned int size;              /* 0x04 */
} ChunkHdr;

typedef struct Chunk {
    unsigned int id;                /* 0x00 */
    unsigned int start;             /* 0x04 */
    unsigned int size;              /* 0x08 */
} Chunk;

typedef struct ChunkStack {
    int last;                       /* 0x00 */
    int top;                        /* 0x04 */
    Chunk items[1];                 /* 0x08 */
} ChunkStack;

typedef struct ApeFile {
    char pad_000[0x100];
    unsigned int position;          /* 0x100 */
} ApeFile;

typedef struct CReader {
    ChunkStack *stack;              /* 0x00 */
    ApeFile *file;                  /* 0x04 */
} CReader;

typedef struct ChunkDesc {
    unsigned int id;                /* 0x00 */
    void *callback;                 /* 0x04 */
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
extern const ApeFreeListVtbl _vt$11ApeFreeList;
extern const ApeFreeListVtbl _vt$t12ApeTFreeList1ZQ23IFF9ChunkDesc;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize,
                                                      unsigned int count, void *allocator, int clear);
extern ChunkDesc *GetFirstObject__t12ApeTFreeList1ZQ23IFF9ChunkDesc(const ApeFreeList *self);
extern ChunkDesc *GetNextObject__t12ApeTFreeList1ZQ23IFF9ChunkDescPQ23IFF9ChunkDesc(
    const ApeFreeList *self, ChunkDesc *object);
extern unsigned int Read__Q23IFF7CReaderRQ23IFF8ChunkHdrPCc(CReader *self, ChunkHdr *value,
                                                            const char *label);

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

static __inline__ ChunkDesc *FindChunkById(unsigned int id)
{
    ChunkDesc key;

    key.id = id;
    return FindChunk(&_Q23IFF9ChunkDesc$s_Allocator, &key);
}

static __inline__ void Push(ChunkStack *stack, Chunk chunk)
{
    if (stack->top < stack->last)
        stack->items[++stack->top] = chunk;
}

static __inline__ Chunk *Top(ChunkStack *stack)
{
    if (stack->top >= 0)
        return &stack->items[stack->top];
    return 0;
}

static __inline__ void SetChunk(Chunk *chunk, unsigned int id, unsigned int start, unsigned int size)
{
    chunk->id = id;
    chunk->start = start;
    chunk->size = size;
}

Chunk *OpenChunk__Q23IFF7CReader(CReader *self)
{
    ChunkHdr header;
    Chunk chunk;

    Read__Q23IFF7CReaderRQ23IFF8ChunkHdrPCc(self, &header, 0);
    SetChunk(&chunk, header.id, self->file->position, header.size - 4);
    FindChunkById(header.id);
    Push(self->stack, chunk);
    return Top(self->stack);
}
