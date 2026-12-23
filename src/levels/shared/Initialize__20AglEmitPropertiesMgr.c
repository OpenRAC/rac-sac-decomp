/* Initialize__20AglEmitPropertiesMgr -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the registry of the class, sized by the configuration or by a
 * default, and registers the readers of its chunks.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Initialize__14AglMaterialMgr.c.
 */

typedef unsigned int u32;

typedef struct ApeFreeList ApeFreeList;

/* The registry of every live object of one class. */
typedef struct ResourceMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
    void (*notify)();                       /* 0x08 */
    void *notifyArg;                        /* 0x0C */
} ResourceMgr;

typedef struct ResourceMgrRef {
    ResourceMgr *instance;
} ResourceMgrRef;

typedef struct CReader CReader;
typedef int (*ChunkReader)(CReader *reader, void *parent);

extern ResourceMgrRef _t15AglTResourceMgr1Z17AglEmitProperties$s_pInst;

/* The configured number of objects; zero selects the default. */
extern short D_FE_002253C0;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(u32 tag, ChunkReader read, const char *name, const char *alias, int replace);
extern int ContainerIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadHdrIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadInitializerPrimitiveIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadMoverNewtonianIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadTableColorsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadTableScalesIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadTableRotationsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadUVAnimIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadConstraintPlanesIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);

static __inline__ int Capacity(short count, int fallback)
{
    if (count != 0) return count > 0 ? count : 0;
    return fallback;
}

static __inline__ void CreateResourceMgr(ResourceMgrRef *ref, int count)
{
    ResourceMgr *mgr = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ResourceMgr), 0, 16);

    mgr->count = count;
    mgr->allocator = 0;
    mgr->notify = 0;
    ref->instance = mgr;
}

void Initialize__20AglEmitPropertiesMgr(void)
{
    CreateResourceMgr(&_t15AglTResourceMgr1Z17AglEmitProperties$s_pInst, Capacity(D_FE_002253C0, 0x400));
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x43504D45, ContainerIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x48504D45, LoadHdrIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x42495045, LoadInitializerPrimitiveIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4E4D5045, LoadMoverNewtonianIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x43545045, LoadTableColorsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x53545045, LoadTableScalesIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x52545045, LoadTableRotationsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x56555045, LoadUVAnimIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x50435045, LoadConstraintPlanesIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv, 0, 0, 1);
}
