/* SetScale__20APEGDE_BoneComponentR4VEC3 -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a scale into the scale channel of a bone and marks the instance as changed. A bone that has no
 * scale channel yet but is animated gets a new one, which starts at a uniform scale of one.
 * As in the retail code, when the free list of the scale channels is created, the method table of its
 * base class is stored first and then replaced without being read.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct QUAT {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} QUAT;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                            /* 0x00 */
} AMtx;

typedef struct AVec4 {
    float x, y, z, w;
} AVec4 __attribute__((aligned(16)));

typedef union AVec3 {
    struct {
        float x;                            /* 0x00 */
        float y;                            /* 0x04 */
        float z;                            /* 0x08 */
    } v;
    u128 q;                                 /* 0x00 */
} AVec3;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeAnimChannel {
    char pad_00[8];
    void *world;                            /* 0x08 */
    unsigned char keyed;                    /* 0x0C */
    unsigned char disableWrite;             /* 0x0D */
    char pad_0E[0x16];
    unsigned int id;                        /* 0x24 */
    unsigned int type;                      /* 0x28 */
    const VMethod *vtbl;                    /* 0x2C */
    char pad_30[0x20];
    void *output;                           /* 0x50 */
} ApeAnimChannel;

typedef struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtbl;                    /* 0x0C */
} ApeObj;

typedef struct ApeSkeleton {
    char pad_00[0x28];
    unsigned long long flags;               /* 0x28 */
    char pad_30[4];
    AMtx *local;                            /* 0x34 */
    AMtx *world;                      /* 0x38 */
    AVec3 *scale;                           /* 0x3C */
} ApeSkeleton;

typedef struct ApeAnimCompositor {
    char pad_00[0x24];
    const VMethod *vtbl;                    /* 0x24 */
    char pad_28[0x48];
    ApeObj *instance;                       /* 0x70 */
} ApeAnimCompositor;

typedef struct APEGDE_BoneComponent {
    ApeAnimChannel *rotChannel;             /* 0x00 */
    ApeAnimChannel *posChannel;             /* 0x04 */
    ApeAnimChannel *scaleChannel;           /* 0x08 */
    ApeAnimCompositor *compositor;          /* 0x0C */
    struct ApeBone *bone;                   /* 0x10 */
    VEC3 pos;                               /* 0x14 */
    QUAT rot;                               /* 0x20 */
    VEC3 scale;                             /* 0x30 */
} APEGDE_BoneComponent;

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

typedef struct AglGlobals {
    char pad_00[0x8C];
    short numScaleChannels;                 /* 0x8C */
    short numVectorChannels;                /* 0x8E */
    short numQuaternionChannels;            /* 0x90 */
} AglGlobals;

/* A name, as its hash. */
typedef struct ApeHashStr {
    unsigned int hash;
    char text[0];
} ApeHashStr;

typedef unsigned int u32;
extern AglGlobals gaglGlobals;
extern void *_19ApeAnimChannelScale$s_pAllocator;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z19ApeAnimChannelScale[];
extern const char D_L01_002979A0[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, u32 size, u32 count, void *allocator, int clear);
extern ApeAnimChannel *New__t12ApeTFreeList1Z19ApeAnimChannelScale(void *self);
extern void Dirty__6ApeObj(ApeObj *self);
extern void SetHasAnimScale__6ApeObjb(ApeObj *self, int hasScale);
extern void Sync__11ApeSkeleton(ApeSkeleton *self);
extern int FindBone__C11ApeSkeletonRC10ApeHashStr(const ApeSkeleton *self, const ApeHashStr *name);

/* Calls virtual method N of an object. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtbl[n].delta)
#define VCALL0(obj, n) ((obj)->vtbl[n].func(VTHIS(obj, n)))
#define VCALL1(obj, n, a) ((obj)->vtbl[n].func(VTHIS(obj, n), a))

#define VCALL3(obj, n, a, b, c) ((obj)->vtbl[n].func(VTHIS(obj, n), a, b, c))

typedef ApeSkeleton *(*GetSkeletonFunc)();

#define GetSkeleton(inst) (((GetSkeletonFunc)(inst)->vtbl[7].func)(VTHIS(inst, 7)))

/* Stores a key unless the channel is write protected. */
static __inline__ void SetKey(ApeAnimChannel *chan, const void *key)
{
    if (!chan->disableWrite) {
        VCALL1(chan, 20, key);
        chan->keyed = 1;
    }
}

/* Marks an instance, and the skeleton it may have, as changed. */
static __inline__ void MarkChanged(APEGDE_BoneComponent *self)
{
    Dirty__6ApeObj(self->compositor->instance);
    if (GetSkeleton(self->compositor->instance) != 0)
        GetSkeleton(self->compositor->instance)->flags |= 1LL << 56;
}

/* The aligned form of a vector, returned through `out`. The fourth component is copied without being
   set, as in the retail code. */
static __inline__ void ToAVec3(AVec3 *out, const VEC3 *v)
{
    AVec3 value;

    value.v.x = v->x;
    value.v.y = v->y;
    value.v.z = v->z;
    out->q = value.q;
}

/* The retail code also stores the returned vector on the stack, though it does not read it again. */
static __inline__ void AssignVec3(AVec3 *self, const VEC3 *v)
{
    AVec3 value;

    ToAVec3(&value, v);
    self->q = value.q;
}

static __inline__ int Capacity(short count, int fallback)
{
    if (count != 0) return count > 0 ? count : 0;
    return fallback;
}

/* Permanent objects come from the default pool, aligned to 16 bytes. */
static __inline__ void *PoolAlloc(u32 size)
{
    return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
}

static __inline__ ApeLList *ApeLList_ctor(ApeLList *self)
{
    Reset__8ApeLList(self);
    return self;
}

static __inline__ ApeFreeList *ApeFreeList_ctor(ApeFreeList *self, const char *name)
{
    self->vtable = _vt$11ApeFreeList;
    ApeLList_ctor(&self->used);
    ApeLList_ctor(&self->free);
    ApeLList_ctor(&self->blocks);
    self->field_24 = 0;
    self->name = name;
    return self;
}

/* Builds the free list of the scale channels. */
static __inline__ ApeFreeList *ScaleFreeList_ctor(ApeFreeList *self, u32 capacity)
{
    ApeFreeList_ctor(self, D_L01_002979A0);
    self->vtable = _vt$t12ApeTFreeList1Z19ApeAnimChannelScale;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(self, 0x60, capacity, 0, 0);
    return self;
}

/* The free list of the scale channels, created on first use. */
static __inline__ void *GetScaleAllocator(void)
{
    if (_19ApeAnimChannelScale$s_pAllocator == 0) {
        int capacity = Capacity(gaglGlobals.numScaleChannels, 400);
        _19ApeAnimChannelScale$s_pAllocator = ScaleFreeList_ctor(PoolAlloc(sizeof(ApeFreeList)), capacity);
    }
    return _19ApeAnimChannelScale$s_pAllocator;
}

static __inline__ ApeAnimChannel *NewScale(void)
{
    return New__t12ApeTFreeList1Z19ApeAnimChannelScale(GetScaleAllocator());
}

static __inline__ AMtx *GetLocal(ApeSkeleton *skeleton, u32 i)
{
    Sync__11ApeSkeleton(skeleton);
    return &skeleton->local[i];
}

static __inline__ void SetVec4(AVec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void SetDefaultUniform(ApeAnimChannel *chan, float scale)
{
    AVec4 one;

    SetVec4(&one, scale, scale, scale, 0.0f);
    VCALL1(chan, 17, &one);
}

static __inline__ ApeHashStr *MakeName(ApeHashStr *self, u32 hash) { self->hash = hash; return self; }

/* The index of the bone with the given name hash. */
static __inline__ int FindBone(const ApeSkeleton *skeleton, u32 id) { ApeHashStr name; return FindBone__C11ApeSkeletonRC10ApeHashStr(skeleton, MakeName(&name, id)); }

void SetScale__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, const VEC3 *scale)
{
    AVec3 key;

    AssignVec3(&key, scale);
    if (self->scaleChannel != 0) {
        SetKey(self->scaleChannel, &key);
        MarkChanged(self);
        VCALL0(self->scaleChannel, 9);
    } else if (self->rotChannel != 0) {
        u32 id = self->rotChannel->id;
        ApeSkeleton *skeleton = GetSkeleton(self->compositor->instance);
        int bone;
        ApeAnimChannel *chan;

        bone = FindBone(skeleton, id);
        chan = NewScale();

        chan->id = id;
        chan->type = 0x4B1112A;
        VCALL3(self->compositor, 11, id, chan, 0);
        VCALL1(chan, 8, self->rotChannel->world);
        SetDefaultUniform(chan, 1.0f);
        {
            const VMethod *setMatrix = &chan->vtbl[7];

            setMatrix->func((char *)chan + setMatrix->delta, GetLocal(GetSkeleton(self->compositor->instance), bone));
        }
        SetKey(chan, &key);
        chan->output = &GetSkeleton(self->compositor->instance)->scale[bone];
        SetHasAnimScale__6ApeObjb(self->compositor->instance, 1);
        self->scaleChannel = chan;
        VCALL0(chan, 9);
    }
}
