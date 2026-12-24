/* LWMODEL_FileCreateFromPart__FP12LWMODEL_FilePC10ApeGeomDefi -- 744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the model the part with the given index of a loaded instance of the
 * definition. The last instance found is remembered; when there is none, the
 * model gets an instance of the dummy geometry.
 * The retail code tests the index again after the search and clears the model's
 * instance a second time when the part is not found; both are kept.
 * Adapted from rac-sac-decomp src/levels/shared/HEROSKIN_SwapGeomDef__Fv_L01.c.
 */

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                      /* 0x60 */
} ApeGeomDef;

typedef struct InstanceVtbl {
    char pad_00[0x50];
    short castDelta;                        /* 0x50 */
    short castIndex;
    struct ApeGeomInstance *(*cast)(void *self, int type); /* 0x54 */
} InstanceVtbl;

typedef struct ApeGeomInstance {
    char pad_00[0xC];
    InstanceVtbl *vtbl;                     /* 0x0C */
    char pad_10[0xB8];
    unsigned int hash;                      /* 0xC8 */
    char pad_CC[0x24];
    void *parent;                           /* 0xF0 */
    char pad_F4[4];
    struct ApeGeomInstance *next;           /* 0xF8 */
    struct ApeGeomInstance *firstChild;     /* 0xFC */
} ApeGeomInstance;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    ApeGeomInstance *instance;              /* 0x10 */
} LWMODEL_File;

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const void *vtable;                     /* 0x38 */
} ApeFreeList;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} ApeTWorldMgr;

typedef struct WorldMgrRef {
    ApeTWorldMgr *instance;
} WorldMgrRef;

extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern WorldMgrRef _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern const unsigned char _vt$11ApeFreeList[];
extern const unsigned char _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern const unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern const char D_L01_002A2EA8[];
extern const char D_L01_002A2F08[];
extern const char D_L01_002A2F58[];             /* "DEF_DummyMoby" */
extern const ApeGeomDef *D_L01_0026A668;        /* definition searched last */
extern ApeGeomInstance *D_L01_0026A664;         /* instance found for it */
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern ApeGeomInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern ApeGeomInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(ApeFreeList *self, ApeGeomInstance *inst);
extern ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(ApeFreeList *self, ApeGeomDef *def);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern ApeGeomInstance *Create__18ApeGeomInstanceMgrP10ApeGeomDef(ApeGeomDef *def);

static __inline__ void ConstructInstanceList(ApeFreeList *list, unsigned int count)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->name = D_L01_002A2EA8;
    list->field24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z15ApeGeomInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x150, count, 0, 0);
}

/* The free list of the instances, created on first use. */
static __inline__ ApeFreeList *GetInstanceList(ApeTWorldMgr *mgr)
{
    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);

        ConstructInstanceList(list, mgr->count);
        mgr->list = list;
    }
    return mgr->list;
}

/* Finds the next instance of a definition by the hash of its name. */
static __inline__ ApeGeomInstance *FindInstance(ApeTWorldMgr *mgr, const unsigned int *key, ApeGeomInstance *previous)
{
    ApeGeomInstance *inst;

    if (previous == 0) {
        inst = GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(GetInstanceList(mgr));
    } else {
        inst = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, previous);
    }
    while (inst != 0) {
        if (inst->hash == *key) {
            return inst;
        }
        inst = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, inst);
    }
    return 0;
}

static __inline__ ApeGeomInstance *FindNextInstance(const unsigned int *key, ApeGeomInstance *previous)
{
    return FindInstance(_t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance, key, previous);
}

static __inline__ ApeGeomDef *FindInWorldMgr(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        unsigned int hash = *key;

        if (def->hash == hash) {
            return def;
        }
    }
    return 0;
}

static __inline__ ApeGeomDef *FindGeomDefByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst.instance;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        const char *name = D_L01_002A2F08;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->name = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z10ApeGeomDef;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
        mgr->list = list;
    }
    return FindInWorldMgr(mgr, key);
}

static __inline__ ApeGeomDef *FindGeomDef(unsigned int hash)
{
    return FindGeomDefByKey(&hash);
}

static __inline__ ApeGeomInstance *CastInstance(ApeGeomInstance *inst, int type)
{
    return inst->vtbl->cast((char *)inst + inst->vtbl->castDelta, type);
}

void LWMODEL_FileCreateFromPart__FP12LWMODEL_FilePC10ApeGeomDefi(LWMODEL_File *file, const ApeGeomDef *def, int index)
{
    file->instance = 0;
    if (def != 0) {
        const unsigned int *key = &def->hash;
        ApeGeomInstance *inst = 0;

        if (def == D_L01_0026A668) {
            inst = D_L01_0026A664;
        } else {
            do {
                inst = FindNextInstance(key, inst);
                if (inst == 0) {
                    break;
                }
            } while (inst->parent != 0 || inst->firstChild == 0);
        }
        D_L01_0026A668 = def;
        D_L01_0026A664 = inst;
        if (inst != 0) {
            if (inst->firstChild != 0) {
                ApeGeomInstance *part = inst->firstChild;
                int i = 0;

                while (part != 0 && i != index) {
                    part = part->next;
                    i++;
                }
                if (part != 0 && i == index) {
                    ApeGeomInstance *geom = CastInstance(part, 5);

                    if (geom != 0) {
                        file->instance = geom;
                    }
                } else {
                    file->instance = 0;
                }
            }
        } else {
            ApeGeomDef *dummy = FindGeomDef(GenerateHash32__7ApeHashPCc(D_L01_002A2F58));

            if (dummy != 0) {
                file->instance = Create__18ApeGeomInstanceMgrP10ApeGeomDef(dummy);
            }
        }
    }
}
