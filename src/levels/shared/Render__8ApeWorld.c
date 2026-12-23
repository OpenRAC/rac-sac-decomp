/* Render__8ApeWorld -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Renders the geometry and emitter instances of the regions the camera can see,
 * then the queued emitters and the splines. Runs once per rendered frame.
 */

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    int unk_24;                             /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const VMethod *vtbl;                    /* 0x38 */
} ApeFreeList;

typedef struct WorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

typedef struct ApeInstance {
    char pad_000[0x135];
    unsigned char renderLayer;              /* 0x135 */
    char pad_136[2];
    unsigned int regionMask;                /* 0x138 */
} ApeInstance;

typedef struct ApePVS {
    char pad_00[0x14];
    unsigned int cameraMask;                /* 0x14 */
} ApePVS;

typedef struct ApeWorldGlobals {
    char pad_00[0x20];
    unsigned char worldCount;               /* 0x20 */
    ApePVS *pvs;                            /* 0x24 */
} ApeWorldGlobals;

typedef struct ApeWorld {
    char pad_00[0x5D];
    unsigned char renderMask;               /* 0x5D: 1 geometry, 2 emitters */
} ApeWorld;

extern ApeWorldGlobals _8ApeWorld$s_Globals;
extern int _12AglRenderMgr$s_renderTimestamp;
extern unsigned char *_12AglRenderMgr$s_pRenderTarget;
extern int D_FE_0010A684;
extern unsigned char D_FE_00225374;
extern int SetCameraPos__6ApePVSRC5AVec3(ApePVS *self, const void *position);
extern void Render__11ApeInstance(ApeInstance *self);
extern void RenderQueue__16ApeEmitterDefMgr(void);
extern void Render__12ApeSplineMgr(void);
extern const VMethod _vt$11ApeFreeList[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->unk_24 = 0;
}

/* The object list of one instance class: created on first use, then walked. */
#define DEFINE_INSTANCE_LIST(T, SIZE, NAME)                                              \
extern WorldMgrRef _t12ApeTWorldMgr1Z##T##$s_pInst;                                      \
extern const VMethod _vt$t12ApeTFreeList1Z##T[];                                         \
extern const char NAME[];                                                                \
extern ApeInstance *GetFirstObject__t12ApeTFreeList1Z##T(ApeFreeList *self);             \
extern ApeInstance *GetNextObject__t12ApeTFreeList1Z##T##P##T(ApeFreeList *self, ApeInstance *object); \
                                                                                         \
static __inline__ void Construct_##T(ApeFreeList *list, unsigned int count, const char *name) \
{                                                                                        \
    InitFreeList(list, name);                                                            \
    list->vtbl = _vt$t12ApeTFreeList1Z##T;                                               \
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, SIZE, count, 0, 0);                  \
}                                                                                        \
                                                                                         \
static __inline__ ApeFreeList *GetList_##T(WorldMgr *mgr)                                \
{                                                                                        \
    if (mgr->list == 0) {                                                                \
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);  \
                                                                                         \
        Construct_##T(list, mgr->count, NAME);                                           \
        mgr->list = list;                                                                \
    }                                                                                    \
    return mgr->list;                                                                    \
}                                                                                        \
                                                                                         \
static __inline__ ApeInstance *First_##T(void)                                           \
{                                                                                        \
    return GetFirstObject__t12ApeTFreeList1Z##T(GetList_##T(_t12ApeTWorldMgr1Z##T##$s_pInst.instance)); \
}                                                                                        \
                                                                                         \
static __inline__ ApeInstance *Next_##T(ApeInstance *object)                             \
{                                                                                        \
    return GetNextObject__t12ApeTFreeList1Z##T##P##T(_t12ApeTWorldMgr1Z##T##$s_pInst.instance->list, object); \
}

DEFINE_INSTANCE_LIST(15ApeGeomInstance, 0x150, D_FE_00133F48)
DEFINE_INSTANCE_LIST(18ApeEmitterInstance, 0x150, D_FE_00133FA8)

/* An instance outside every region is always visible. */
static __inline__ unsigned int IsInCameraRegion(const ApeInstance *object)
{
    unsigned int mask = object->regionMask;
    const ApePVS *pvs = _8ApeWorld$s_Globals.pvs;
    unsigned int visible = 0;

    if (!mask || (mask & pvs->cameraMask)) {
        visible = 1;
    }
    return visible;
}

void Render__8ApeWorld(ApeWorld *self)
{
    ApeInstance *it;
    ApeInstance *object;
    ApeInstance *next;

    if (_8ApeWorld$s_Globals.worldCount == 0) {
        return;
    }
    if (D_FE_0010A684 == _12AglRenderMgr$s_renderTimestamp) {
        return;
    }
    D_FE_0010A684 = _12AglRenderMgr$s_renderTimestamp;
    if (!SetCameraPos__6ApePVSRC5AVec3(_8ApeWorld$s_Globals.pvs, _12AglRenderMgr$s_pRenderTarget + 0x170) && D_FE_00225374) {
        return;
    }
    if (self->renderMask & 1) {
        it = First_15ApeGeomInstance();
        while (it != 0) {
            object = it;
            next = Next_15ApeGeomInstance(object);
            it = next;
            if (IsInCameraRegion(object) && object->renderLayer != 7) {
                Render__11ApeInstance(object);
            }
        }
    }
    if (self->renderMask & 2) {
        it = First_18ApeEmitterInstance();
        while (it != 0) {
            object = it;
            next = Next_18ApeEmitterInstance(object);
            it = next;
            if (IsInCameraRegion(object) && object->renderLayer != 7) {
                Render__11ApeInstance(object);
            }
        }
        RenderQueue__16ApeEmitterDefMgr();
    }
    Render__12ApeSplineMgr();
}
