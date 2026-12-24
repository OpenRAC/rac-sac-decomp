/* Create__14AglVtxDeclBasePQ33IFF7SubMesh7VtxDeclUib -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the vertex declaration for this IFF element list: the live one with
 * the same hash, or a new one filled from the list.
 * The stride comparison checks for more than one element and its loop checks it
 * again on entry; the retail code makes both tests. Only the hash of the lookup key
 * is used; the key's size comes from the space the retail code reserves for it.
 */

typedef unsigned int u32;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                  /* 0x00 */
    ApeLList free;                  /* 0x0C */
    ApeLList blocks;                /* 0x18 */
    int field_24;                   /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const VMethod *vtbl;            /* 0x38 */
} ApeFreeList;

/* The live objects of one class: a free list created on first use. */
typedef struct ObjAllocator {
    ApeFreeList *list;              /* 0x00 */
    u32 count;                      /* 0x04 */
} ObjAllocator;

extern const VMethod _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z10AglVtxDecl[];
extern const char D_FE_00129240[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);

/* The type that ends the element list. */
#define AGX_TYPE_END 0x12

/* One element of the declaration in the file. */
typedef struct IFFVtxDecl {
    unsigned char usage;            /* 0x00 */
    unsigned char usageIndex;       /* 0x01 */
    unsigned char type;             /* 0x02 */
    unsigned char typeCount;        /* 0x03 */
    unsigned char field_04;         /* 0x04 */
    unsigned char stride;           /* 0x05 */
    char pad_06[2];
    u32 offset;                     /* 0x08 */
} IFFVtxDecl;

typedef struct AgxVertexElement {
    int usage;                      /* 0x00 */
    int type;                       /* 0x04 */
    unsigned char offset;           /* 0x08 */
    unsigned char usageIndex;       /* 0x09 */
} AgxVertexElement;

typedef struct AgxVertexDecl {
    AgxVertexElement *elements;     /* 0x00 */
    u32 stride : 15;                /* 0x04 */
    u32 sameStride : 1;
    u32 count : 8;                  /* 0x06 */
    u32 field_07 : 8;
} AgxVertexDecl;

typedef struct AglVtxDecl {
    AgxVertexElement *elements;     /* 0x00 */
    u32 hash;                       /* 0x04 */
    AgxVertexDecl decl;             /* 0x08 */
} AglVtxDecl;

/* The search key of the lookup, kept on the stack. */
typedef struct DeclKey {
    u32 hash;                       /* 0x00 */
    char pad_04[0xC];
} DeclKey;

extern ObjAllocator _14AglVtxDeclBase$s_Allocator;
extern const AgxVertexElement D_FE_00108DC8;

extern u32 GenerateHash32__7ApeHashPCUcUi(const unsigned char *data, u32 size);
extern AglVtxDecl *GetFirstObject__t12ApeTFreeList1Z10AglVtxDecl(ApeFreeList *list);
extern AglVtxDecl *GetNextObject__t12ApeTFreeList1Z10AglVtxDeclP10AglVtxDecl(ApeFreeList *list, AglVtxDecl *decl);
extern AglVtxDecl *__14AglVtxDeclBaseUiUi(AglVtxDecl *self, u32 count, u32 hash);
extern int Serialize__10AglVtxDeclP16AgxVertexElementPQ33IFF7SubMesh7VtxDeclb(AglVtxDecl *self, AgxVertexElement *out, const IFFVtxDecl *src, int flag);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z10AglVtxDecl;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglVtxDecl), count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetList(ObjAllocator *allocator)
{
    if (allocator->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, allocator->count, D_FE_00129240);
        allocator->list = list;
    }
    return allocator->list;
}

static __inline__ AglVtxDecl *FindDecl(ObjAllocator *allocator, const DeclKey *key)
{
    AglVtxDecl *decl;

    for (decl = GetFirstObject__t12ApeTFreeList1Z10AglVtxDecl(GetList(allocator)); decl != 0;
         decl = GetNextObject__t12ApeTFreeList1Z10AglVtxDeclP10AglVtxDecl(allocator->list, decl)) {
        if (decl->hash == key->hash) {
            return decl;
        }
    }
    return 0;
}

static __inline__ AglVtxDecl *FindDeclByHash(u32 hash)
{
    DeclKey key;

    key.hash = hash;
    return FindDecl(&_14AglVtxDeclBase$s_Allocator, &key);
}

/* Whether every element comes from a stream of the same stride. */
static __inline__ int HasSameStride(const IFFVtxDecl *src, u32 count)
{
    int same = 1;
    u32 i;

    if (count > 1) {
        unsigned char stride = src[0].stride;

        for (i = 1; i < count; i++) {
            if (src[i].stride != stride) {
                same = 0;
                break;
            }
        }
    }
    return same;
}

/* Allocates a declaration from its free list. */
static __inline__ AglVtxDecl *NewDecl(u32 count, u32 hash)
{
    ApeFreeList *list = GetList(&_14AglVtxDeclBase$s_Allocator);
    AglVtxDecl *self = ((AglVtxDecl *(*)(void *))list->vtbl[3].func)((char *)list + list->vtbl[3].delta);

    if (self != 0) __14AglVtxDeclBaseUiUi(self, count, hash);
    return self;
}

static __inline__ void SetElements(AgxVertexDecl *self, AgxVertexElement *elements, u32 stride, u32 sameStride)
{
    AgxVertexElement *element;

    self->stride = stride;
    self->sameStride = sameStride;
    self->elements = elements;
    self->count = 0;
    for (element = elements; element->type != AGX_TYPE_END; element++) {
        self->count++;
    }
}

AglVtxDecl *Create__14AglVtxDeclBasePQ33IFF7SubMesh7VtxDeclUib(const IFFVtxDecl *src, u32 count, int flag)
{
    u32 hash = GenerateHash32__7ApeHashPCUcUi((const unsigned char *)src, count * sizeof(IFFVtxDecl));
    AglVtxDecl *found = FindDeclByHash(hash);
    AglVtxDecl *self;
    AgxVertexElement *out;
    u32 i;
    int sameStride;

    if (found != 0) {
        return found;
    }
    self = NewDecl(count, hash);
    out = self->elements;
    for (i = 0; i < count; i++) {
        if (Serialize__10AglVtxDeclP16AgxVertexElementPQ33IFF7SubMesh7VtxDeclb(self, out, &src[i], flag)) {
            out++;
        }
    }
    *out = D_FE_00108DC8;
    sameStride = HasSameStride(src, count);
    SetElements(&self->decl, self->elements, sameStride ? src[0].stride : 0, sameStride);
    return self;
}
