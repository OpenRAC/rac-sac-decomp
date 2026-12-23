/* Initialize__13AglSubMeshMgr -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the registry of the sub-meshes, sized by the configuration or by a
 * default, and registers the readers of their chunks.
 * Adapted from rac-sac-decomp src/levels/shared/Initialize__13ApeGeomDefMgr.c.
 */

typedef struct CReader CReader;
typedef int (*ChunkReader)(CReader *reader, void *parent);

/* The registry of every live object of one class. */
typedef struct DeferredMgr {
    void *allocator;                /* 0x00 */
    int count;                      /* 0x04 */
    void *pending;                  /* 0x08 */
    int field_0C;                   /* 0x0C */
} DeferredMgr;

typedef struct DeferredMgrRef {
    DeferredMgr *instance;
} DeferredMgrRef;

extern DeferredMgrRef _t15AglTDeferredMgr1Z10AglSubMesh$s_pInst;

/* The configured number of objects; zero selects the default. */
extern short D_FE_002253BC;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(unsigned int tag, ChunkReader read, const char *name, const char *alias, int replace);
extern int ContainerIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadVtxIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadIdxIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadDefIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadBonePalIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadInfIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadHdrIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);

static __inline__ int Capacity(short count, int fallback)
{
    if (count != 0)
        return count > 0 ? count : 0;
    return fallback;
}

static __inline__ void CreateDeferredMgr(DeferredMgrRef *ref, int count)
{
    DeferredMgr *mgr = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(DeferredMgr), 0, 16);

    mgr->count = count;
    mgr->allocator = 0;
    mgr->pending = 0;
    ref->instance = mgr;
}

void Initialize__13AglSubMeshMgr(void)
{
    CreateDeferredMgr(&_t15AglTDeferredMgr1Z10AglSubMesh$s_pInst, Capacity(D_FE_002253BC, 0x400));
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x48534D53, ContainerIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x5854564D, LoadVtxIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x5844494D, LoadIdxIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x44585456, LoadDefIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4C41504D, LoadBonePalIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x464E4956, LoadInfIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x5244484D, LoadHdrIFFCB__13AglSubMeshMgrRQ23IFF7CReaderPv, 0, 0, 1);
}
