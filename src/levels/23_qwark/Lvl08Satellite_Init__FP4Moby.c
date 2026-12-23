/* Lvl08Satellite_Init__FP4Moby -- 1080 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the satellite: adds it to the collision grid, resets its state,
 * takes a copy of its named geometry instance when it has no children of its
 * own, and keeps the first of the child nodes visible.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeLList {
    void *head;                             /* 0x00 */
    void *tail;                             /* 0x04 */
    int count;                              /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                          /* 0x00 */
    ApeLList free;                          /* 0x0C */
    ApeLList blocks;                        /* 0x18 */
    void *field_24;                         /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const void *vtable;                     /* 0x38 */
} ApeFreeList;

/* The registry of every live object of one class. */
typedef struct WorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} WorldMgr;

typedef struct WorldMgrRef {
    WorldMgr *instance;                     /* 0x00 */
} WorldMgrRef;

typedef struct ApeGeomInstance {
    char pad_00[0xC];
    const VMethod *vtable;                  /* 0x0C */
    char pad_10[0xC8 - 0x10];
    unsigned int hash;                      /* 0xC8 */
    char pad_CC[0xF0 - 0xCC];
    void *field_F0;                         /* 0xF0 */
    char pad_F4[4];
    struct ApeGeomInstance *next;           /* 0xF8 */
    struct ApeGeomInstance *child;          /* 0xFC */
    char pad_100[0x50];
} ApeGeomInstance;

/* The hash a geometry instance is looked up by. */
typedef struct GeomKey {
    unsigned int hash;                      /* 0x00 */
    char pad_04[4];
} GeomKey;

typedef struct {
    int field_00;                           /* 0x00 */
    int mesh;                               /* 0x04 */
    int anim;                               /* 0x08 */
    int field_0C;                           /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct {
    int field_00;                           /* 0x00 */
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char field_4B;                 /* 0x4B */
} MobyType;

typedef struct {
    unsigned int value;                     /* 0x00 */
} PackedColor;

typedef struct Moby Moby;

typedef struct {
    unsigned short handle;                  /* 0x00 */
    unsigned char kind;                     /* 0x02 */
    unsigned char grid;                     /* 0x03 */
    Moby *owner;                            /* 0x04 */
} GridLink;

typedef struct {
    GridLink link;                          /* 0x00 */
    float field_08;                         /* 0x08 */
    unsigned char shaken;                   /* 0x0C */
    unsigned char field_0D;                 /* 0x0D */
} SatelliteState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[5];
    ApeGeomInstance *object;                /* 0x4C */
    char pad_50[4];
    struct MobyLink *params;                /* 0x54 */
    SatelliteState *state;                  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[4];
    unsigned int color;                     /* 0x6C */
};

extern WorldGrid G_dynaGrid[];
extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern const VMethod _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern const char D_L23_00242948[];
extern PackedColor D_L23_00340D14;
extern ApeGeomInstance *D_L23_0020C740;
extern Moby *D_L23_0020C744;
extern int MOBY_InitMobyLink__FP8MobyLinkb(struct MobyLink *link, int allow_missing);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(WorldGrid *grid, GridLink *link,
                                                                             const VEC4 *min, const VEC4 *max,
                                                                             unsigned int attributes);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count,
                                                      void *allocator, int clear);
extern ApeGeomInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern ApeGeomInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(ApeFreeList *self,
                                                                                            ApeGeomInstance *inst);
extern void SetVisible__6ApeObjbT1(void *self, int visible, int recurse);

static __inline__ int IsLarge(VEC4 *min, VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(GridLink *link, VEC4 *min, VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP24WorldGridIntersectResultPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ void AddCollision(GridLink *link, const Moby *moby)
{
    VEC4 min;
    VEC4 max;
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int attributes = base | 1;

    if (form->field_0C != 0) {
        attributes = base | 0x81;
    }
    if (form->field_10 != 0) {
        attributes |= 0x100;
    }
    if (form->field_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->field_4B == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, moby)) {
        AddToGrid(link, &min, &max, attributes, IsLarge(&min, &max));
    }
}

static __inline__ void InitFreeList(ApeFreeList *list, const char *name)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->field_24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z15ApeGeomInstance;
    list->name = name;
}

/* The free list of the class, created on first use. */
static __inline__ WorldMgr *GetWorldMgr(void)
{
    WorldMgr *mgr = _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;

        InitFreeList(list, D_L23_00242948);
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(ApeGeomInstance), count, 0, 0);
        mgr->list = list;
    }
    return mgr;
}

/* Finds the first live instance with the key. */
static __inline__ ApeGeomInstance *FindFirst(WorldMgr *mgr, const unsigned int *key)
{
    ApeGeomInstance *inst;

    for (inst = GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(mgr->list); inst != 0;
         inst = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, inst)) {
        unsigned int hash = inst->hash;

        if (hash == *key) {
            return inst;
        }
    }
    return 0;
}

static __inline__ ApeGeomInstance *FindFirstByKey(const unsigned int *key)
{
    return FindFirst(GetWorldMgr(), key);
}

/* Finds the next live instance with the key, or the first one. */
static __inline__ ApeGeomInstance *FindNextByKey(ApeGeomInstance *previous, const unsigned int *key)
{
    WorldMgr *mgr = _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance;
    ApeGeomInstance *inst;

    if (previous != 0) {
        inst = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, previous);
    } else {
        inst = GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(GetWorldMgr()->list);
    }
    while (inst != 0) {
        unsigned int hash = inst->hash;

        if (hash == *key) {
            return inst;
        }
        inst = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, inst);
    }
    return 0;
}

static __inline__ ApeGeomInstance *FindFirstByHash(unsigned int hash)
{
    GeomKey key;

    key.hash = hash;
    return FindFirstByKey(&key.hash);
}

static __inline__ ApeGeomInstance *FindNextByHash(ApeGeomInstance *previous, unsigned int hash)
{
    GeomKey key;

    key.hash = hash;
    return FindNextByKey(previous, &key.hash);
}

int Lvl08Satellite_Init__FP4Moby(Moby *self)
{
    SatelliteState *state = self->state;
    ApeGeomInstance *inst;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(self->params, 0)) {
        return 0;
    }
    state->link.kind = 2;
    state->link.handle = 0xFFFF;
    state->link.owner = self;
    AddCollision(&state->link, self);
    state->field_08 = 30.0f;
    state->shaken = 0;
    state->field_0D = 0;
    self->phase = 0;
    D_L23_00340D14.value = 0xFF000000;
    inst = self->object;
    if (inst != 0 && inst->field_F0 == 0 && inst->child == 0) {
        inst->vtable[2].func((char *)inst + inst->vtable[2].delta);
        inst = FindFirstByHash(0x19843ED1);
        while (inst != 0 && inst->child == 0) {
            inst = FindNextByHash(inst, 0x19843ED1);
        }
        if (inst != 0) {
            ApeGeomInstance *child;

            inst = ((ApeGeomInstance *(*)(void *, int))inst->vtable[10].func)((char *)inst + inst->vtable[10].delta, 5);
            self->object = inst;
            for (child = inst->child; child != 0; child = child->next) {
                if (child->next == 0) {
                    D_L23_0020C740 = child;
                    SetVisible__6ApeObjbT1(child, 1, 0);
                } else {
                    SetVisible__6ApeObjbT1(child, 0, 0);
                }
            }
        }
    }
    self->color = 0xFFFFFFFF;
    D_L23_0020C744 = self;
    return 1;
}
