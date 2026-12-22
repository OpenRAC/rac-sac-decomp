/* Initialize__14AglMaterialMgr -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the registry of the class, sized by the configuration or by a
 * default, and registers the readers of its chunks.
 */

typedef unsigned int u32;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList ApeFreeList;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int f24;                                /* 0x24 */
    int f28, f2C, f30;
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
};

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
    void (*notify)();                       /* 0x08 */
    void *notifyArg;                        /* 0x0C */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
typedef struct CReader CReader;
typedef int (*ChunkReader)(CReader *reader, void *parent);
extern WorldMgrRef _t15AglTDeferredMgr1Z11AglMaterial$s_pInst;

/* The configured number of objects; zero selects the default. */
extern short D_FE_002253B8;

extern void RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(u32 tag, ChunkReader read, const char *name, const char *alias, int replace);
extern int ContainerIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadHdrIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern int LoadAnimChannelIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv(CReader *reader, void *parent);
extern void Initialize__12AglShaderMgr(void);

static __inline__ int Capacity(short count, int fallback)
{
    if (count != 0) return count > 0 ? count : 0;
    return fallback;
}

static __inline__ void CreateWorldMgr(WorldMgrRef *ref, int count)
{
    WorldMgr *mgr = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(WorldMgr), 0, 16);

    mgr->count = count;
    mgr->allocator = 0;
    mgr->notify = 0;
    ref->instance = mgr;
}

void Initialize__14AglMaterialMgr(void)
{
    CreateWorldMgr(&_t15AglTDeferredMgr1Z11AglMaterial$s_pInst, Capacity(D_FE_002253B8, 0x100));
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x4C54414D, ContainerIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x484C544D, LoadHdrIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv, 0, 0, 1);
    RegisterChunk__3IFFUiPFRQ23IFF7CReaderPv_bPCcT3b(0x434C544D, LoadAnimChannelIFFCB__14AglMaterialMgrRQ23IFF7CReaderPv, 0, 0, 1);
    Initialize__12AglShaderMgr();
}
