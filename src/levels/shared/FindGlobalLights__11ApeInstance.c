/* FindGlobalLights__11ApeInstance -- 976 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the lights that shine on an object everywhere: one ambient light and up to four others, first from the
 * light set of its place, then from all lights that belong to no set. Warns when all places are taken, and clears
 * the places that are left. Does nothing when the lights are still known.
 */

typedef unsigned int u32;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

/* One virtual method: the adjustment of `this`, then the function. */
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

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *allocator;                 /* 0x00 */
    int count;                              /* 0x04 */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;
} WorldMgrRef;

typedef struct ApeLightSet ApeLightSet;
typedef struct ApeLightInstance ApeLightInstance;

typedef struct AglLightMgr {
    unsigned char bits;                     /* 0x00 */
    unsigned char updateDelay;              /* 0x01 */
    unsigned char lightCount;               /* 0x02 */
    unsigned char globalCount;              /* 0x03 */
    u32 frame;                              /* 0x04 */
    ApeLightInstance *ambient;              /* 0x08 */
    ApeLightInstance *lights[4];            /* 0x0C */
} AglLightMgr;

typedef struct ApeInstance {
    char pad_000[0xC];
    const VMethod *vtbl;                    /* 0x00C */
    char pad_010[0x90];
    unsigned long flags;                    /* 0x0A0 */
    char pad_0A8[0x68];
    AglLightMgr *lightMgr;                  /* 0x110 */
    u32 lightMask;                          /* 0x114 */
    char pad_118[0x24];
    ApeLightSet *lightSet;                  /* 0x13C */
} ApeInstance;

struct ApeLightInstance {
    ApeInstance instance;                   /* 0x000 */
    char pad_140[0x10];
    unsigned char kind;                     /* 0x150 */
};

typedef struct ApeLightArray {
    ApeLightInstance **items;               /* 0x0 */
    unsigned short count;                   /* 0x4 */
} ApeLightArray;

struct ApeLightSet {
    char pad_00[0x38];
    ApeLightArray lights;                   /* 0x38 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *list);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *list, u32 size, u32 count, void *parent, int fixed);
extern const VMethod _vt$11ApeFreeList[];
extern WorldMgrRef _t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst;
extern const VMethod _vt$t12ApeTFreeList1Z16ApeLightInstance[];
extern const char D_FE_00133EE8[];
extern const char D_FE_00134DC0[];
extern const char D_FE_00134DF8[];
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern ApeLightInstance *GetFirstObject__t12ApeTFreeList1Z16ApeLightInstance(ApeFreeList *self);
extern ApeLightInstance *GetNextObject__t12ApeTFreeList1Z16ApeLightInstanceP16ApeLightInstance(ApeFreeList *self, ApeLightInstance *object);

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->unk_24 = 0;
}

static __inline__ void ConstructTFreeList(ApeFreeList *list, u32 count, const char *name)
{
    InitFreeList(list, name);
    list->vtbl = _vt$t12ApeTFreeList1Z16ApeLightInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x160, count, 0, 0);
}

/* The free list of the class, created on first use. */
static __inline__ ApeFreeList *GetAllocator(WorldMgr *mgr)
{
    if (mgr->allocator == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructTFreeList(list, mgr->count, D_FE_00133EE8);
        mgr->allocator = list;
    }
    return mgr->allocator;
}

static __inline__ ApeLightInstance *FirstLight(void)
{
    return GetFirstObject__t12ApeTFreeList1Z16ApeLightInstance(GetAllocator(_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst.instance));
}

static __inline__ ApeLightInstance *NextLight(ApeLightInstance *light)
{
    return GetNextObject__t12ApeTFreeList1Z16ApeLightInstanceP16ApeLightInstance(_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst.instance->allocator, light);
}

static __inline__ u32 CountOf(const ApeLightArray *array)
{
    return array->count;
}

static __inline__ ApeLightInstance **ItemAt(const ApeLightArray *array, u32 index)
{
    return &array->items[index];
}

static __inline__ void AddLight(AglLightMgr *mgr, ApeLightInstance *light)
{
    mgr->lights[mgr->lightCount++] = light;
}

static __inline__ int IsFull(const AglLightMgr *mgr)
{
    return mgr->ambient != 0 && mgr->lightCount == 4;
}

/* The flags of the light manager are read and written as one 64-bit word. */
static __inline__ unsigned long GetFlag(const AglLightMgr *mgr, unsigned long flag)
{
    return *(const unsigned long *)mgr & flag;
}

static __inline__ void SetFlag(AglLightMgr *mgr, unsigned long flag)
{
    *(unsigned long *)mgr |= flag;
}

static __inline__ unsigned long GetInstanceFlag(const ApeInstance *self, unsigned long flag)
{
    return self->flags & flag;
}

static __inline__ u32 SharesMask(const ApeInstance *self, const ApeInstance *other)
{
    return self->lightMask & other->lightMask;
}

static __inline__ const char *GetName(const ApeInstance *self)
{
    return ((const char *(*)(const void *))self->vtbl[3].func)((const char *)self + self->vtbl[3].delta);
}

void FindGlobalLights__11ApeInstance(ApeInstance *self)
{
    if (GetFlag(self->lightMgr, 1))
        return;
    SetFlag(self->lightMgr, 1);
    self->lightMgr->lightCount = 0;
    self->lightMgr->ambient = 0;
    if (self->lightSet != 0) {
        int full = 0;
        u32 i = CountOf(&self->lightSet->lights);

        while (i-- != 0 && !full) {
            ApeLightInstance *light = *ItemAt(&self->lightSet->lights, i);

            if (SharesMask(self, &light->instance) && GetInstanceFlag(&light->instance, (1UL << 32))) {
                switch (light->kind) {
                case 0:
                    self->lightMgr->ambient = light;
                    break;
                case 1:
                    AddLight(self->lightMgr, light);
                    break;
                }
                full = IsFull(self->lightMgr);
            }
        }
        if (self->lightMgr->lightCount == 4)
            Warn__6ApeLogPCce(Make__9ApeStringPCce(D_FE_00134DC0, GetName(self)));
    }
    {
        int hasAmbient = self->lightMgr->ambient != 0;
        int hasLights = self->lightMgr->lightCount != 0;

        if (!hasAmbient || !hasLights) {
            ApeLightInstance *light = FirstLight();

            if (light != 0) {
                int full = 0;

                for (;;) {
                    if (light->instance.lightSet == 0 && SharesMask(self, &light->instance)
                        && GetInstanceFlag(&light->instance, (1UL << 32))) {
                        switch (light->kind) {
                        case 0:
                            if (!hasAmbient)
                                self->lightMgr->ambient = light;
                            break;
                        case 1:
                            if (!hasLights)
                                AddLight(self->lightMgr, light);
                            break;
                        }
                        full = IsFull(self->lightMgr);
                    }
                    if (full)
                        break;
                    light = NextLight(light);
                    if (light == 0)
                        break;
                }
                if (self->lightMgr->lightCount == 4)
                    Warn__6ApeLogPCce(Make__9ApeStringPCce(D_FE_00134DF8, GetName(self)));
            }
        }
    }
    self->lightMgr->globalCount = self->lightMgr->lightCount;
    {
        int i;

        for (i = self->lightMgr->lightCount; i < 4; i++)
            self->lightMgr->lights[i] = 0;
    }
}
