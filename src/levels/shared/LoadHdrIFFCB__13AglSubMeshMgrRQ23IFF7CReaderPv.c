/* LoadHdrIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv -- 1100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the header of a sub-mesh: its counts, scale, display list and vertex
 * declaration, then finds its material, or takes the default one.
 * The hash of the vertex definition is read from the file and not used, nor are
 * the results of the reads and of the assignment of the material.
 * As in the retail code, a new material list gets the table of its base class before
 * its own, and fields missing in old versions are set to zero again after the clear.
 */

typedef struct CReader CReader;
struct ApeAllocator;

typedef struct AglMaterial {
    short refCount;                 /* 0x00 */
    char pad_02[0x22];
    unsigned int hash;              /* 0x24 */
    char pad_28[0x78];
} AglMaterial;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];              /* 0x00 */
    void *field_24;                 /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const void *vtable;             /* 0x38 */
} ApeFreeList;

/* Pool of materials, made when it is first used. */
typedef struct MaterialMgr {
    ApeFreeList *list;              /* 0x00 */
    unsigned int count;             /* 0x04 */
} MaterialMgr;

/* The search key of the material lookup. Only its first word is known; it takes 16 bytes on the stack. */
typedef struct MaterialKey {
    unsigned int hash;              /* 0x00 */
    char pad_04[0xC];
} MaterialKey;

typedef struct VtxElement {
    unsigned char usage;            /* 0x00 */
    unsigned char usageIndex;       /* 0x01 */
    unsigned char type;             /* 0x02 */
    unsigned char size;             /* 0x03 */
    unsigned char fract;            /* 0x04 */
    unsigned char stride;           /* 0x05 */
    unsigned int offset;            /* 0x08 */
} VtxElement;

typedef struct SubMeshHdr {
    unsigned short numVerts;        /* 0x00 */
    unsigned short numIndices;      /* 0x02 */
    unsigned char primitiveType;    /* 0x04 */
    unsigned int materialHash;      /* 0x08 */
    unsigned int vtxDefHash;        /* 0x0C */
    float vtxScale;                 /* 0x10 */
    unsigned char visGroup;         /* 0x14 */
    unsigned int displayListOfst;   /* 0x18 */
    unsigned int displayListSize;   /* 0x1C */
    unsigned int numElements;       /* 0x20 */
    VtxElement elements[16];        /* 0x24 */
} SubMeshHdr;

typedef struct AglVtxDecl {
    char pad_00[4];
} AglVtxDecl;

typedef struct AglVtxDeclEntry {
    char pad_00[8];
    AglVtxDecl decl;                /* 0x08 */
} AglVtxDeclEntry;

typedef struct AglSubMesh {
    char pad_00[0x10];
    AglMaterial *material;          /* 0x10 */
    char pad_14[0xC];
    unsigned int numVertices;       /* 0x20 */
    char pad_24[8];
    unsigned int numIndices;        /* 0x2C */
    AglVtxDecl *vertexDecl;         /* 0x30 */
    char pad_34[4];
    int primType;                   /* 0x38 */
    char pad_3C[8];
    float scale;                    /* 0x44 */
    unsigned char visGroup;         /* 0x48 */
} AglSubMesh;

extern MaterialMgr *_t15AglTDeferredMgr1Z11AglMaterial$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z11AglMaterial[];
extern const char D_FE_00128298[];
extern const char D_FE_00128C00[];
extern const char D_FE_00128DC0[];
extern const char D_FE_00128DC8[];
extern const char D_FE_00128DD8[];
extern const char D_FE_00128DE0[];
extern const char D_FE_00128DE8[];
extern const char D_FE_00128DF0[];
extern const char D_FE_00128DF8[];
extern const char D_FE_00128E00[];
extern const char D_FE_00128E10[];
extern const char D_FE_00128E20[];
extern const char D_FE_00128E30[];
extern const char D_FE_00128E40[];
extern const char D_FE_00128E50[];
extern const char D_FE_00128E60[];
extern const char D_FE_00128E70[];
extern const char D_FE_00128E80[];
extern const char D_FE_00129100[];

extern AglSubMesh *ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern void *memset(void *dst, int value, unsigned int size);
extern int Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRUsPCc(CReader *reader, unsigned short *value, const char *name);
extern int Read__Q23IFF7CReaderRUiPCc(CReader *reader, unsigned int *value, const char *name);
extern int Read__Q23IFF7CReaderRfPCc(CReader *reader, float *value, const char *name);
extern unsigned int GetBytesLeftInChunk__CQ23IFF7CReader(const CReader *reader);
extern AglVtxDeclEntry *Create__14AglVtxDeclBasePQ33IFF7SubMesh7VtxDeclUib(VtxElement *elements, unsigned int count, int indexed);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, struct ApeAllocator *allocator, int clear);
extern AglMaterial *GetFirstObject__t12ApeTFreeList1Z11AglMaterial(ApeFreeList *self);
extern AglMaterial *GetNextObject__t12ApeTFreeList1Z11AglMaterialP11AglMaterial(ApeFreeList *self, AglMaterial *material);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern AglMaterial *GetDefault__14AglMaterialMgrQ214AglMaterialMgr19DefaultMaterialType(int type);
extern void *__as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(AglMaterial **reference, AglMaterial *value);
extern void SetDisplayList__10AglSubMeshUiUi(AglSubMesh *self, unsigned int offset, unsigned int size);

static __inline__ void CreateList(MaterialMgr *mgr)
{
    ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_FE_00128C00;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field_24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z11AglMaterial;
    list->name = name;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(AglMaterial), count, 0, 0);
    mgr->list = list;
}

static __inline__ AglMaterial *FindInMgr(MaterialMgr *mgr, const unsigned int *key)
{
    AglMaterial *material;

    for (material = GetFirstObject__t12ApeTFreeList1Z11AglMaterial(mgr->list); material != 0;
         material = GetNextObject__t12ApeTFreeList1Z11AglMaterialP11AglMaterial(mgr->list, material)) {
        if (material->hash == *key) {
            return material;
        }
    }
    return 0;
}

/* Number of records of this size left in the chunk. */
static __inline__ unsigned int CountRecords(const CReader *reader, unsigned int size)
{
    return GetBytesLeftInChunk__CQ23IFF7CReader(reader) / size;
}

/* The vertex declaration made of these elements, or null when there are none. */
static __inline__ AglVtxDecl *CreateDecl(VtxElement *elements, unsigned int count, int indexed)
{
    AglVtxDecl *decl = 0;

    if (count != 0)
        decl = &Create__14AglVtxDeclBasePQ33IFF7SubMesh7VtxDeclUib(elements, count, indexed)->decl;
    return decl;
}

static __inline__ void ReadHeader(CReader *reader, SubMeshHdr *hdr)
{
    unsigned char version = 3;

    Read__Q23IFF7CReaderRUcPCc(reader, &version, D_FE_00128DF8);
    Read__Q23IFF7CReaderRUsPCc(reader, &hdr->numVerts, D_FE_00128E00);
    Read__Q23IFF7CReaderRUsPCc(reader, &hdr->numIndices, D_FE_00128E10);
    Read__Q23IFF7CReaderRUcPCc(reader, &hdr->primitiveType, D_FE_00128E20);
    Read__Q23IFF7CReaderRUiPCc(reader, &hdr->materialHash, D_FE_00128E30);
    Read__Q23IFF7CReaderRUiPCc(reader, &hdr->vtxDefHash, D_FE_00128E40);
    if (version >= 1)
        Read__Q23IFF7CReaderRfPCc(reader, &hdr->vtxScale, D_FE_00128E50);
    else
        hdr->vtxScale = 1.0f;
    if (version >= 2)
        Read__Q23IFF7CReaderRUcPCc(reader, &hdr->visGroup, D_FE_00128E60);
    else
        hdr->visGroup = 0;
    if (version >= 3) {
        Read__Q23IFF7CReaderRUiPCc(reader, &hdr->displayListOfst, D_FE_00128E70);
        Read__Q23IFF7CReaderRUiPCc(reader, &hdr->displayListSize, D_FE_00128E80);
    } else {
        hdr->displayListOfst = 0;
        hdr->displayListSize = 0;
    }
}

int LoadHdrIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *object)
{
    AglSubMesh *mesh = ApeBaseObjCast__H1Z10AglSubMesh_Pv15ApeEBaseObjType_PX01(object, 2);
    SubMeshHdr hdr;
    AglVtxDecl *decl;
    AglMaterial *material;
    unsigned int i;

    memset(&hdr, 0, sizeof(hdr));
    ReadHeader(reader, &hdr);
    hdr.numElements = CountRecords(reader, 10);
    for (i = 0; i < hdr.numElements; i++) {
        Read__Q23IFF7CReaderRUcPCc(reader, &hdr.elements[i].usage, D_FE_00128DC0);
        Read__Q23IFF7CReaderRUcPCc(reader, &hdr.elements[i].usageIndex, D_FE_00128DC8);
        Read__Q23IFF7CReaderRUcPCc(reader, &hdr.elements[i].type, D_FE_00128298);
        Read__Q23IFF7CReaderRUcPCc(reader, &hdr.elements[i].size, D_FE_00128DD8);
        Read__Q23IFF7CReaderRUcPCc(reader, &hdr.elements[i].fract, D_FE_00128DE0);
        Read__Q23IFF7CReaderRUcPCc(reader, &hdr.elements[i].stride, D_FE_00128DE8);
        Read__Q23IFF7CReaderRUiPCc(reader, &hdr.elements[i].offset, D_FE_00128DF0);
    }
    decl = CreateDecl(hdr.elements, hdr.numElements, hdr.numIndices != 0);
    {
        MaterialKey key;

        key.hash = hdr.materialHash;
        if (key.hash == 0) {
            material = 0;
        } else {
            MaterialMgr *mgr = _t15AglTDeferredMgr1Z11AglMaterial$s_pInst;
            AglMaterial *found;

            if (mgr->list == 0) {
                CreateList(mgr);
            }
            found = FindInMgr(mgr, &key.hash);
            if (found != 0) {
                found = found->refCount > 0 ? found : 0;
            }
            material = found;
        }
    }
    if (material == 0) {
        Warn__6ApeLogPCce(D_FE_00129100, hdr.materialHash, hdr.numVerts, hdr.numIndices);
        material = GetDefault__14AglMaterialMgrQ214AglMaterialMgr19DefaultMaterialType(0);
    }
    mesh->vertexDecl = decl;
    __as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(&mesh->material, material);
    mesh->numVertices = hdr.numVerts;
    mesh->numIndices = hdr.numIndices;
    mesh->primType = hdr.primitiveType ? 4 : 3;
    mesh->scale = hdr.vtxScale;
    mesh->visGroup = hdr.visGroup;
    SetDisplayList__10AglSubMeshUiUi(mesh, hdr.displayListOfst, hdr.displayListSize);
    return 1;
}
