/* Dump__C8ApeWorldi -- 1692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints the name of the world to the log and, when more detail is asked for,
 * dumps every geometry, light, emitter and camera object one level down.
 */

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)();                 /* 0x04 */
} VMethod;

typedef struct ApeFreeList {
    ApeLList lists[3];              /* 0x00 */
    void *field24;                  /* 0x24 */
    char pad_28[0xC];
    const char *name;               /* 0x34 */
    const void *vtable;             /* 0x38 */
} ApeFreeList;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;              /* 0x00 */
    unsigned int count;             /* 0x04 */
} ApeTWorldMgr;

typedef struct WorldMgrRef {
    ApeTWorldMgr *ptr;
} WorldMgrRef;

struct ApeAllocator;

typedef struct ApeWorld {
    char name[0x20];                /* 0x00 */
} ApeWorld;

typedef struct ApeInstance {
    char pad_00[0xC];
    const VMethod *vtable;          /* 0x0C */
    char pad_10[0xE0];
    int field_F0;                   /* 0xF0 */
} ApeInstance;

typedef struct ApeDef {
    char pad_00[0xC];
    const VMethod *vtable;          /* 0x0C */
} ApeDef;

extern void Printf__6ApeLogPCce(const char *format, ...);
extern const char D_FE_00134010[];
extern const char D_FE_00134020[];
extern const char D_FE_00134038[];
extern const char D_FE_00134098[];
extern const char D_FE_001340B0[];
extern const char D_FE_00134118[];
extern const char D_FE_00134130[];
extern const char D_FE_00134198[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(
    ApeFreeList *self, unsigned int elementSize, unsigned int count,
    struct ApeAllocator *allocator, int clear);
extern const VMethod _vt$11ApeFreeList[];

extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern const char D_FE_00133F48[];
extern ApeInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern ApeInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(
    ApeFreeList *self, ApeInstance *object);

extern WorldMgrRef _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern const char D_FE_00134048[];
extern ApeDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern ApeDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(
    ApeFreeList *self, ApeDef *object);

extern WorldMgrRef _t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z16ApeLightInstance[];
extern const char D_FE_00133EE8[];
extern ApeInstance *GetFirstObject__t12ApeTFreeList1Z16ApeLightInstance(ApeFreeList *self);
extern ApeInstance *GetNextObject__t12ApeTFreeList1Z16ApeLightInstanceP16ApeLightInstance(
    ApeFreeList *self, ApeInstance *object);

extern WorldMgrRef _t12ApeTWorldMgr1Z11ApeLightDef$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z11ApeLightDef[];
extern const char D_FE_001340C0[];
extern ApeDef *GetFirstObject__t12ApeTFreeList1Z11ApeLightDef(ApeFreeList *self);
extern ApeDef *GetNextObject__t12ApeTFreeList1Z11ApeLightDefP11ApeLightDef(
    ApeFreeList *self, ApeDef *object);

extern WorldMgrRef _t12ApeTWorldMgr1Z18ApeEmitterInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z18ApeEmitterInstance[];
extern const char D_FE_00133FA8[];
extern ApeInstance *GetFirstObject__t12ApeTFreeList1Z18ApeEmitterInstance(ApeFreeList *self);
extern ApeInstance *GetNextObject__t12ApeTFreeList1Z18ApeEmitterInstanceP18ApeEmitterInstance(
    ApeFreeList *self, ApeInstance *object);

extern WorldMgrRef _t12ApeTWorldMgr1Z13ApeEmitterDef$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z13ApeEmitterDef[];
extern const char D_FE_00134140[];
extern ApeDef *GetFirstObject__t12ApeTFreeList1Z13ApeEmitterDef(ApeFreeList *self);
extern ApeDef *GetNextObject__t12ApeTFreeList1Z13ApeEmitterDefP13ApeEmitterDef(
    ApeFreeList *self, ApeDef *object);

extern WorldMgrRef _t12ApeTWorldMgr1Z12ApeCameraDef$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z12ApeCameraDef[];
extern const char D_FE_001341A8[];
extern ApeDef *GetFirstObject__t12ApeTFreeList1Z12ApeCameraDef(ApeFreeList *self);
extern ApeDef *GetNextObject__t12ApeTFreeList1Z12ApeCameraDefP12ApeCameraDef(
    ApeFreeList *self, ApeDef *object);

/* The world manager template: its free list is made on first use. */
#define WORLD_MGR(Class, Object, mangled, elementSize, listName)                              \
    static __inline__ Object *First##Class(void)                                              \
    {                                                                                         \
        ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z##mangled##$s_pInst.ptr;                        \
                                                                                              \
        if (mgr->list == 0) {                                                                 \
            ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);         \
            unsigned int count = mgr->count;                                                  \
            const char *name = listName;                                                      \
                                                                                              \
            list->vtable = _vt$11ApeFreeList;                                                 \
            Reset__8ApeLList(&list->lists[0]);                                                \
            Reset__8ApeLList(&list->lists[1]);                                                \
            Reset__8ApeLList(&list->lists[2]);                                                \
            list->name = name;                                                                \
            list->field24 = 0;                                                                \
            list->vtable = _vt$t12ApeTFreeList1Z##mangled;                                    \
            Create__11ApeFreeListUiUiP12ApeAllocatorb(list, elementSize, count, 0, 0);        \
            mgr->list = list;                                                                 \
        }                                                                                     \
        return GetFirstObject__t12ApeTFreeList1Z##mangled(mgr->list);                         \
    }                                                                                         \
                                                                                              \
    static __inline__ Object *Next##Class(Object *object)                                     \
    {                                                                                         \
        return GetNextObject__t12ApeTFreeList1Z##mangled##P##mangled(                         \
            _t12ApeTWorldMgr1Z##mangled##$s_pInst.ptr->list, object);                         \
    }

WORLD_MGR(GeomInstance, ApeInstance, 15ApeGeomInstance, 0x150, D_FE_00133F48)
WORLD_MGR(GeomDef, ApeDef, 10ApeGeomDef, 0xA0, D_FE_00134048)
WORLD_MGR(LightInstance, ApeInstance, 16ApeLightInstance, 0x160, D_FE_00133EE8)
WORLD_MGR(LightDef, ApeDef, 11ApeLightDef, 0xA0, D_FE_001340C0)
WORLD_MGR(EmitterInstance, ApeInstance, 18ApeEmitterInstance, 0x150, D_FE_00133FA8)
WORLD_MGR(EmitterDef, ApeDef, 13ApeEmitterDef, 0x80, D_FE_00134140)
WORLD_MGR(CameraDef, ApeDef, 12ApeCameraDef, 0xC0, D_FE_001341A8)

/* Virtual call of the Dump method in the given vtable slot. */
#define DUMP(object, slot, detail) \
    ((object)->vtable[slot].func((char *)(object) + (object)->vtable[slot].delta, (detail)))

void Dump__C8ApeWorldi(const ApeWorld *self, int detail)
{
    ApeInstance *inst;
    ApeDef *def;

    Printf__6ApeLogPCce(D_FE_00134010, self->name);
    if (detail > 0) {
        Printf__6ApeLogPCce(D_FE_00134020);
        for (inst = FirstGeomInstance(); inst != 0; inst = NextGeomInstance(inst)) {
            if (inst->field_F0 == 0) {
                DUMP(inst, 11, detail - 1);
            }
        }

        Printf__6ApeLogPCce(D_FE_00134038);
        for (def = FirstGeomDef(); def != 0; def = NextGeomDef(def)) {
            DUMP(def, 6, detail - 1);
        }

        Printf__6ApeLogPCce(D_FE_00134098);
        for (inst = FirstLightInstance(); inst != 0; inst = NextLightInstance(inst)) {
            if (inst->field_F0 == 0) {
                DUMP(inst, 11, detail - 1);
            }
        }

        Printf__6ApeLogPCce(D_FE_001340B0);
        for (def = FirstLightDef(); def != 0; def = NextLightDef(def)) {
            DUMP(def, 6, detail - 1);
        }

        Printf__6ApeLogPCce(D_FE_00134118);
        for (inst = FirstEmitterInstance(); inst != 0; inst = NextEmitterInstance(inst)) {
            if (inst->field_F0 == 0) {
                DUMP(inst, 11, detail - 1);
            }
        }

        Printf__6ApeLogPCce(D_FE_00134130);
        for (def = FirstEmitterDef(); def != 0; def = NextEmitterDef(def)) {
            DUMP(def, 6, detail - 1);
        }

        Printf__6ApeLogPCce(D_FE_00134198);
        for (def = FirstCameraDef(); def != 0; def = NextCameraDef(def)) {
            DUMP(def, 6, detail - 1);
        }
    }
}
