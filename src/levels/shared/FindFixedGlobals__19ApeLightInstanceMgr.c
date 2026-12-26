/* FindFixedGlobals__19ApeLightInstanceMgr -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the ambient and the directional light that no object owns, and keeps their colors and
 * the direction for the whole world. The retail code also keeps each scaled color in a stack
 * temporary that it never reads, and tests a value that is always zero to leave the loop.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

/* Every component of a times a float: one register holds the float, then the result. */
static __inline__ vfreg EeVuMulFloat(vfreg a, float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(r));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecScaled(AVec3 *out, const AVec3 *a, float scale)
{
    EeVuStore(out, EeVuMulFloat(EeVuLoad(a), scale));
}

typedef struct ApeLList {
    int unk_00[3];
} ApeLList;

typedef struct ApeLightDef {
    int unk_00[32];             /* 0x00 */
    AVec3 color;                /* 0x80 */
    float intensity;            /* 0x90 */
} ApeLightDef;

typedef struct ApeLightInstance {
    int unk_00[28];             /* 0x000 */
    AVec3 direction;            /* 0x070 */
    int unk_80[8];              /* 0x080 */
    unsigned long flags;        /* 0x0A0 */
    int unk_A8[9];              /* 0x0A8 */
    const ApeLightDef *def;     /* 0x0CC */
    int unk_D0[17];             /* 0x0D0 */
    unsigned int channels;      /* 0x114 */
    int unk_118[9];             /* 0x118 */
    void *owner;                /* 0x13C */
    int unk_140[4];             /* 0x140 */
    unsigned char type;         /* 0x150: 0 for an ambient, 1 for a directional light */
    int unk_154[3];             /* 0x154 */
} ApeLightInstance;

typedef struct LightList {
    ApeLList list0;             /* 0x00 */
    ApeLList list1;             /* 0x0C */
    ApeLList list2;             /* 0x18 */
    int unk_24;                 /* 0x24 */
    int unk_28[3];              /* 0x28 */
    const char *name;           /* 0x34 */
    const void *vtbl;           /* 0x38 */
} LightList;

typedef struct ApeLightInstanceMgr {
    LightList *list;            /* 0x00 */
    int count;                  /* 0x04 */
} ApeLightInstanceMgr;

typedef struct DirectionalLight {
    AVec3 color;                /* 0x00 */
    AVec3 direction;            /* 0x10 */
} DirectionalLight;

typedef struct FixedLights {
    AVec3 ambient;              /* 0x00 */
    DirectionalLight directional; /* 0x10 */
} FixedLights;

extern FixedLights D_FE_00225410;
extern const char D_FE_00133EE8[];
extern const int _vt$11ApeFreeList[];
extern const int _vt$t12ApeTFreeList1Z16ApeLightInstance[];
extern ApeLightInstanceMgr *_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(LightList *self, unsigned int elementSize, unsigned int count, void *allocator, int fixed);
extern ApeLightInstance *GetFirstObject__t12ApeTFreeList1Z16ApeLightInstance(LightList *self);
extern ApeLightInstance *GetNextObject__t12ApeTFreeList1Z16ApeLightInstanceP16ApeLightInstance(LightList *self, ApeLightInstance *light);

static __inline__ void VecSet(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void ConstructLightList(LightList *list, unsigned int count, const char *name)
{
    list->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->list0);
    Reset__8ApeLList(&list->list1);
    Reset__8ApeLList(&list->list2);
    list->name = name;
    list->unk_24 = 0;
    list->vtbl = _vt$t12ApeTFreeList1Z16ApeLightInstance;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(ApeLightInstance), count, 0, 0);
}

static __inline__ LightList *GetLightList(ApeLightInstanceMgr *self)
{
    if (self->list == 0) {
        LightList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(LightList), 0, 16);

        ConstructLightList(list, self->count, D_FE_00133EE8);
        self->list = list;
    }
    return self->list;
}

static __inline__ int IsInChannels(const ApeLightInstance *light, unsigned int channels)
{
    return (channels & light->channels) != 0;
}

static __inline__ void GetColor(AVec3 *out, const ApeLightInstance *light)
{
    AVec3 result;

    VecScaled(&result, &light->def->color, light->def->intensity * light->def->intensity);
    VecCopy(out, &result);
}

/* The result is always 0: the search never stops early. */
static __inline__ unsigned char KeepLight(const ApeLightInstance *light)
{
    unsigned char stop = 0;

    switch (light->type) {
    case 0:
        GetColor(&D_FE_00225410.ambient, light);
        break;
    case 1:
        GetColor(&D_FE_00225410.directional.color, light);
        VecCopy(&D_FE_00225410.directional.direction, &light->direction);
        break;
    }
    return stop;
}

void FindFixedGlobals__19ApeLightInstanceMgr(void)
{
    unsigned int channels = 0xFFFFFFFF;
    ApeLightInstance *light;
    unsigned char stop;

    VecSet(&D_FE_00225410.ambient, 0.0f, 0.0f, 0.0f);
    VecSet(&D_FE_00225410.directional.color, 1.0f, 0.0f, 0.0f);
    VecSet(&D_FE_00225410.directional.direction, 1.0f, 0.0f, 0.0f);
    light = GetFirstObject__t12ApeTFreeList1Z16ApeLightInstance(GetLightList(_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst));
    if (light != 0) {
        stop = 0;
        for (;;) {
            if (light->owner == 0 && IsInChannels(light, channels) && (light->flags & (1UL << 32))) {
                stop = KeepLight(light);
            }
            if (stop) {
                break;
            }
            light = GetNextObject__t12ApeTFreeList1Z16ApeLightInstanceP16ApeLightInstance(_t12ApeTWorldMgr1Z16ApeLightInstance$s_pInst->list, light);
            if (light == 0) {
                break;
            }
        }
    }
}
