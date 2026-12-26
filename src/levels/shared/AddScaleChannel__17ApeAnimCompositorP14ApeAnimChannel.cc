/* AddScaleChannel__17ApeAnimCompositorP14ApeAnimChannel -- 1140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the scale channel that goes with the given channel, adds it to the compositor with a
 * scale of one, and connects it to the place that holds its result. With a skeleton that is the
 * scale of the bone with the name of the channel; without one it is the scale of the animation
 * matrix of the compositor at the index of the given channel, if the compositor has channels of
 * its own. As in the retail code, that second case tells the instance twice that it has a scale,
 * and when the free list of the scale channels is created, the method table of its base class is
 * stored first and then replaced without being read.
 */

typedef struct ApeAnimChannel ApeAnimChannel;

/* One virtual method: the adjustment of the object pointer, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)(...);
} VMethod;

typedef struct ChannelArray {
    ApeAnimChannel **items;         /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} ChannelArray;

struct ApeAnimChannel {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    int field_08;                   /* 0x08 */
    int field_0C;                   /* 0x0C */
    ChannelArray siblings;          /* 0x10 */
    int hash;                       /* 0x24 */
    int type;                       /* 0x28 */
    const VMethod *vtable;          /* 0x2C */
};

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct AMtx {
    u128 row[4];
} AMtx;

typedef struct Method {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void *(*func)(...);             /* 0x04 */
} Method;

typedef struct ApeSkeleton {
    char pad_00[0x34];
    AMtx *parentMatrices;           /* 0x34 */
    AMtx *matrices;                 /* 0x38 */
    AVec3 *scales;                  /* 0x3C */
} ApeSkeleton;

typedef struct ApeInstance {
    char pad_00[0x0C];
    const Method *vtable;           /* 0x0C */
    char pad_10[0x40];
    AMtx matrix;                    /* 0x50 */
} ApeInstance;

/* An animated matrix and its scale. */
typedef struct ApeAnimMtx {
    AMtx matrix;                    /* 0x00 */
    AVec3 scale;                    /* 0x40 */
} ApeAnimMtx;

typedef struct ScaleCompositor {
    char pad_00[0x24];
    const VMethod *vtable;          /* 0x24 */
    int field_28;                   /* 0x28 */
    ApeAnimMtx *matrices;           /* 0x2C */
    char pad_30[0x40];
    ApeInstance *instance;          /* 0x70 */
    char pad_74[0x20];
    ChannelArray ownChannels;       /* 0x94 */
} ScaleCompositor;

typedef struct ApeAnimChannelScale {
    char pad_00[0x0C];
    unsigned char dirty;            /* 0x0C */
    unsigned char locked;           /* 0x0D */
    char pad_0E[0x16];
    unsigned int hash;              /* 0x24 */
    unsigned int type;              /* 0x28 */
    const VMethod *vtable;          /* 0x2C */
    char pad_30[0x20];
    AVec3 *target;                  /* 0x50 */
} ApeAnimChannelScale;

/* A name, as its hash. The class has a copy constructor of its own: SetAnimHash__11ApeIDefBaseG10ApeHashStr,
   which takes a name by value, gets the address of a copy. */
struct ApeHashStr {
    unsigned int hash;              /* 0x00 */

    ApeHashStr(unsigned int value) : hash(value) {}
    ApeHashStr(const ApeHashStr &other) : hash(other.hash) {}
};

typedef struct ApeLList {
    int field_00;
    int field_04;
    int field_08;
} ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];              /* 0x00 */
    int field_24;                   /* 0x24 */
    char pad_28[0x0C];
    const char *name;               /* 0x34 */
    const void *vtable;             /* 0x38 */
} ApeFreeList;

extern "C" ApeFreeList *_19ApeAnimChannelScale$s_pAllocator;
extern "C" short D_FE_002253DC;
extern "C" const char D_FE_0012DF30[];
extern "C" const char _vt$11ApeFreeList[];
extern "C" const char _vt$t12ApeTFreeList1Z19ApeAnimChannelScale[];
extern "C" const AVec3 _10AVec3Const$ONE;
extern "C" void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern "C" void Reset__8ApeLList(ApeLList *self);
extern "C" void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int size, unsigned int count, void *allocator, int flag);
extern "C" ApeAnimChannelScale *New__t12ApeTFreeList1Z19ApeAnimChannelScale(ApeFreeList *self);
extern "C" int FindBone__C11ApeSkeletonRC10ApeHashStr(const ApeSkeleton *self, const ApeHashStr &name);
extern "C" void Sync__11ApeSkeleton(ApeSkeleton *self);
extern "C" void SetHasAnimScale__6ApeObjb(ApeInstance *self, int value);

static __inline__ ApeFreeList *Construct(ApeFreeList *self, const char *name, int count)
{
    self->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&self->lists[0]);
    Reset__8ApeLList(&self->lists[1]);
    Reset__8ApeLList(&self->lists[2]);
    self->field_24 = 0;
    self->name = name;
    self->vtable = _vt$t12ApeTFreeList1Z19ApeAnimChannelScale;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(self, 0x60, count, 0, 0);
    return self;
}

static __inline__ ApeAnimChannelScale *NewScale(void)
{
    if (_19ApeAnimChannelScale$s_pAllocator == 0) {
        int count = D_FE_002253DC != 0 ? (D_FE_002253DC < 1 ? 0 : D_FE_002253DC) : 400;

        _19ApeAnimChannelScale$s_pAllocator = Construct((ApeFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16), D_FE_0012DF30, count);
    }
    return New__t12ApeTFreeList1Z19ApeAnimChannelScale(_19ApeAnimChannelScale$s_pAllocator);
}

static __inline__ ApeSkeleton *GetSkeleton(ApeInstance *self)
{
    return (ApeSkeleton *)self->vtable[7].func((char *)self + self->vtable[7].delta);
}

static __inline__ ApeSkeleton *GetSyncedSkeleton(ApeInstance *self)
{
    ApeSkeleton *skeleton = GetSkeleton(self);

    Sync__11ApeSkeleton(skeleton);
    return skeleton;
}

static __inline__ void SetVec(AVec3 *vec, float x, float y, float z, float w)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
    vec->w = w;
}

static __inline__ int FindBone(const ApeSkeleton *skeleton, unsigned int hash)
{
    return FindBone__C11ApeSkeletonRC10ApeHashStr(skeleton, ApeHashStr(hash));
}

static __inline__ void AddChannel(ScaleCompositor *self, unsigned int hash, ApeAnimChannelScale *scale, int flag)
{
    self->vtable[11].func((char *)self + self->vtable[11].delta, hash, scale, flag);
}

static __inline__ void SetRest(ApeAnimChannelScale *scale)
{
    AVec3 one;

    SetVec(&one, 1.0f, 1.0f, 1.0f, 0.0f);
    scale->vtable[17].func((char *)scale + scale->vtable[17].delta, &one);
}

static __inline__ void SetScale(ApeAnimChannelScale *scale, const AVec3 *value)
{
    if (!scale->locked) {
        scale->vtable[20].func((char *)scale + scale->vtable[20].delta, value);
        scale->dirty = 1;
    }
}

static __inline__ int ChannelCount(const ScaleCompositor *self)
{
    return self->ownChannels.count;
}

static __inline__ ApeAnimChannel *ChannelAt(const ScaleCompositor *self, int i)
{
    return self->ownChannels.items[i];
}

static __inline__ int ChannelIndex(const ScaleCompositor *self, const ApeAnimChannel *channel)
{
    int i;

    for (i = 0; i < ChannelCount(self) && ChannelAt(self, i)->hash != channel->hash; i++) {
    }
    return i;
}

extern "C" void AddScaleChannel__17ApeAnimCompositorP14ApeAnimChannel(ScaleCompositor *self, ApeAnimChannel *channel)
{
    if (GetSkeleton(self->instance) == 0) {
        ApeAnimChannelScale *scale = NewScale();

        scale->hash = channel->hash;
        scale->type = 0x4B1112A;
        AddChannel(self, scale->hash, scale, 0);
        scale->vtable[8].func((char *)scale + scale->vtable[8].delta, &self->instance->matrix);
        SetRest(scale);
        SetScale(scale, &_10AVec3Const$ONE);
        if (ChannelCount(self) != 0) {
            scale->target = &self->matrices[ChannelIndex(self, channel)].scale;
            SetHasAnimScale__6ApeObjb(self->instance, 1);
            SetHasAnimScale__6ApeObjb(self->instance, 1);
        }
    } else {
        unsigned int hash = channel->hash;
        int bone;
        ApeAnimChannelScale *scale;

        bone = FindBone(GetSkeleton(self->instance), hash);
        scale = NewScale();
        scale->hash = hash;
        scale->type = 0x4B1112A;
        AddChannel(self, hash, scale, 0);
        {
            AMtx *matrix = &GetSyncedSkeleton(self->instance)->matrices[bone];

            scale->vtable[8].func((char *)scale + scale->vtable[8].delta, matrix);
        }
        SetRest(scale);
        {
            const VMethod *method = &scale->vtable[7];

            method->func((char *)scale + method->delta, &GetSyncedSkeleton(self->instance)->parentMatrices[bone]);
        }
        SetScale(scale, &_10AVec3Const$ONE);
        scale->target = &GetSkeleton(self->instance)->scales[bone];
        SetHasAnimScale__6ApeObjb(self->instance, 1);
    }
}
