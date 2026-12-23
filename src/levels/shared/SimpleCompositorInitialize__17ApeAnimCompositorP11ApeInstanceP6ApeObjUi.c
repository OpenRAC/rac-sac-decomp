/* SimpleCompositorInitialize__17ApeAnimCompositorP11ApeInstanceP6ApeObjUi -- 5020 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the animation channels of an instance. An instance without a
 * skeleton gets rotation, position, scale, light, camera and fade channels
 * for every object of its tree; a skinned one gets channels for every bone.
 */

typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                            /* 0x00 */
} AMtx;

typedef struct AVec4 {
    float x, y, z, w;
} AVec4 __attribute__((aligned(16)));

typedef union AVec3 {
    u128 q;
    struct {
        float x, y, z, w;
    } f;
} AVec3;

typedef struct AQuat {
    float x, y, z, w;
} AQuat __attribute__((aligned(16)));

typedef struct ApeAnimMtx {
    AMtx mtx;                               /* 0x00 */
    u128 scale;                             /* 0x40 */
} ApeAnimMtx;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeArray {
    void **items;                           /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
} ApeArray;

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

/* What an object is made from; its name identifies the channels. */
typedef struct ApeObjDef {
    char pad_00[0x64];
    u32 name;                               /* 0x64 */
} ApeObjDef;

typedef struct ApeObj ApeObj;

struct ApeObj {
    unsigned short field_00;                /* 0x00 */
    unsigned short type;                    /* 0x02: low six bits */
    char pad_04[8];
    const VMethod *vtbl;                    /* 0x0C */
    AMtx local;                             /* 0x10 */
    AMtx world;                             /* 0x50 */
    char pad_90[0x10];
    ApeAnimMtx *animMtx;                    /* 0xA0 */
    char pad_A4[0x28];
    ApeObjDef *def;                         /* 0xCC */
    char pad_D0[0x20];
    ApeObj *parent;                         /* 0xF0 */
    char pad_F4[4];
    ApeObj *next;                           /* 0xF8 */
    ApeObj *child;                          /* 0xFC */
};

typedef struct ApeBoneDef {
    AMtx bind;                              /* 0x00 */
    u32 name;                               /* 0x40 */
} ApeBoneDef;

typedef struct ApeBone {
    const ApeBoneDef *def;                  /* 0x00 */
    AMtx *local;                            /* 0x04 */
    AMtx *world;                            /* 0x08 */
    u128 *scale;                            /* 0x0C */
} ApeBone;

typedef struct ApeSkeleton {
    char pad_00[0x2C];
    unsigned short numBones;                /* 0x2C */
    char pad_2E[2];
    ApeBone *bones;                         /* 0x30 */
    AMtx *local;                            /* 0x34 */
    AMtx *world;                            /* 0x38 */
    u128 *scale;                            /* 0x3C */
} ApeSkeleton;

typedef struct ApeAnimChannel {
    char pad_00[0xC];
    unsigned char keyed;                    /* 0x0C */
    unsigned char disableWrite;             /* 0x0D */
    char pad_0E[2];
    ApeArray siblings;                      /* 0x10 */
    char pad_18[0xC];
    u32 id;                                 /* 0x24 */
    u32 type;                               /* 0x28 */
    const VMethod *vtbl;                    /* 0x2C */
    char pad_30[4];
    void *target;                           /* 0x34 */
    char pad_38[0x18];
    void *output;                           /* 0x50 */
} ApeAnimChannel;

typedef struct ApeAnimCompositor {
    char pad_00[0x20];
    ApeArray *inputs;                       /* 0x20 */
    const VMethod *vtbl;                    /* 0x24 */
    char pad_28[4];
    ApeAnimMtx *matrices;                   /* 0x2C */
    char matrixMap[0x40];                   /* 0x30 */
    ApeObj *instance;                       /* 0x70 */
    char channelMap[0x20];                  /* 0x74 */
    ApeArray channels;                      /* 0x94 */
    char pad_9C[0x24];
    u32 matricesSize;                       /* 0xC0 */
} ApeAnimCompositor;

typedef struct AglGlobals {
    char pad_00[0x8C];
    short numScaleChannels;                 /* 0x8C */
    short numVectorChannels;                /* 0x8E */
    short numQuaternionChannels;            /* 0x90 */
} AglGlobals;

extern AglGlobals gaglGlobals;
extern const AMtx _9AMtxConst$IDENTITY;
extern const u128 _10AVec3Const$ONE;
extern void *_15ApeAnimTreeNode$s_profileBar;

extern void *_24ApeAnimChannelQuaternion$s_pAllocator;
extern void *_20ApeAnimChannelVector$s_pAllocator;
extern void *_20ApeAnimChannelMatrix$s_pAllocator;
extern void *_19ApeAnimChannelScale$s_pAllocator;
extern void *_23ApeAnimChannelIntensity$s_pAllocator;
extern void *_24ApeAnimChannelLightColor$s_pAllocator;
extern void *_17ApeAnimChannelFov$s_pAllocator;
extern void *_18ApeAnimChannelFade$s_pAllocator;

extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z24ApeAnimChannelQuaternion[];
extern unsigned char _vt$t12ApeTFreeList1Z20ApeAnimChannelVector[];
extern unsigned char _vt$t12ApeTFreeList1Z20ApeAnimChannelMatrix[];
extern unsigned char _vt$t12ApeTFreeList1Z19ApeAnimChannelScale[];
extern unsigned char _vt$t12ApeTFreeList1Z23ApeAnimChannelIntensity[];
extern unsigned char _vt$t12ApeTFreeList1Z24ApeAnimChannelLightColor[];
extern unsigned char _vt$t12ApeTFreeList1Z17ApeAnimChannelFov[];
extern unsigned char _vt$t12ApeTFreeList1Z18ApeAnimChannelFade[];

extern const char D_FE_0012E098[];
extern const char D_FE_0012DED8[];
extern const char D_FE_0012DF88[];
extern const char D_FE_0012DF30[];
extern const char D_FE_0012DDC8[];
extern const char D_FE_0012E038[];
extern const char D_FE_0012DE28[];
extern const char D_FE_0012DE80[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int align);
extern void *BucketAlloc__6ApeMemUi(u32 size);
extern void BucketFree__6ApeMemPvUi(void *block, u32 size);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, u32 size, u32 count, void *allocator, int clear);
extern void Grow__12ApeArrayBaseUi(ApeArray *self, u32 capacity);
extern int Append__t9ApeTArray1ZP14ApeAnimChannelRCP14ApeAnimChannel(ApeArray *self, ApeAnimChannel *const *value);
extern void Add__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiP14ApeAnimChannel(void *self, const u32 *key, ApeAnimChannel *value);
extern void Add__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtxRCP6ApeObjP10ApeAnimMtx(void *self, ApeObj *const *key, ApeAnimMtx *value);

extern ApeAnimChannel *New__t12ApeTFreeList1Z24ApeAnimChannelQuaternion(void *self);
extern ApeAnimChannel *New__t12ApeTFreeList1Z20ApeAnimChannelVector(void *self);
extern ApeAnimChannel *New__t12ApeTFreeList1Z20ApeAnimChannelMatrix(void *self);
extern ApeAnimChannel *New__t12ApeTFreeList1Z19ApeAnimChannelScale(void *self);
extern ApeAnimChannel *New__t12ApeTFreeList1Z23ApeAnimChannelIntensity(void *self);
extern ApeAnimChannel *New__t12ApeTFreeList1Z24ApeAnimChannelLightColor(void *self);
extern ApeAnimChannel *New__t12ApeTFreeList1Z17ApeAnimChannelFov(void *self);
extern ApeAnimChannel *New__t12ApeTFreeList1Z18ApeAnimChannelFade(void *self);

extern AMtx *Inv__4AMtx(AMtx *self);
extern AMtx *Mul__4AMtxRC4AMtx(AMtx *self, const AMtx *other);
extern AQuat *__5AQuatRC4AMtx(AQuat *self, const AMtx *matrix);
extern void Dirty__6ApeObj(ApeObj *self);
extern void Sync__6ApeObjbT1(ApeObj *self, int a, int b);
extern void SetHasAnimScale__6ApeObjb(ApeObj *self, int hasScale);
extern void Sync__11ApeSkeleton(ApeSkeleton *self);
extern int CalcNumChannels__17ApeAnimCompositorP6ApeObji(ApeAnimCompositor *self, ApeObj *obj, int count);

/* The object types handled here. */
#define OBJ_LIGHT 7
#define OBJ_CAMERA 9

/* Calls virtual method N of an object. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtbl[n].delta)
#define VCALL0(obj, n) ((obj)->vtbl[n].func(VTHIS(obj, n)))
#define VCALL1(obj, n, a) ((obj)->vtbl[n].func(VTHIS(obj, n), a))
#define VCALL3(obj, n, a, b, c) ((obj)->vtbl[n].func(VTHIS(obj, n), a, b, c))

#define GetSkeleton(inst) (((ApeSkeleton *(*)())(inst)->vtbl[7].func)(VTHIS(inst, 7)))
/* The virtual methods of the compositor and of a channel used here. */
static __inline__ void FinishChannels(ApeAnimCompositor *self)
{
    VCALL0(self, 1);
}

static __inline__ void AddChannel(ApeAnimCompositor *self, u32 id, ApeAnimChannel *chan)
{
    VCALL3(self, 11, id, chan, 0);
}

static __inline__ void AddSibling(ApeAnimChannel *chan, ApeAnimChannel *other)
{
    VCALL1(chan, 5, other);
}

static __inline__ void SetMatrix(ApeAnimChannel *chan, AMtx *m)
{
    VCALL1(chan, 7, m);
}

static __inline__ void SetWorldMatrix(ApeAnimChannel *chan, AMtx *m)
{
    VCALL1(chan, 8, m);
}

static __inline__ void SetDefaultValuesFromMatrix(ApeAnimChannel *chan, AMtx *m)
{
    VCALL1(chan, 16, m);
}

static __inline__ void SetDefaultValuesFromVector(ApeAnimChannel *chan, AVec4 *v)
{
    VCALL1(chan, 17, v);
}

static __inline__ void SetKeyLocal(ApeAnimChannel *chan, const void *key)
{
    VCALL1(chan, 20, key);
}

static __inline__ int GetObjType(const ApeObj *obj)
{
    return obj->type & 0x3F;
}

static __inline__ ApeObjDef *GetDef(const ApeObj *obj)
{
    return obj->def;
}

static __inline__ u32 GetObjName(const ApeObj *obj)
{
    return GetDef(obj)->name;
}

static __inline__ u128 *GetRow(AMtx *m, int i)
{
    return &m->row[i];
}

static __inline__ void CopyMtx(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0];
    u128 r1 = src->row[1];
    u128 r2 = src->row[2];
    u128 r3 = src->row[3];

    dst->row[0] = r0;
    dst->row[1] = r1;
    dst->row[2] = r2;
    dst->row[3] = r3;
}

static __inline__ void InitMtx(AMtx *dst, const AMtx *src)
{
    dst->row[0] = src->row[0];
    dst->row[1] = src->row[1];
    dst->row[2] = src->row[2];
    dst->row[3] = src->row[3];
}

/* Placement new of the matrix pair: the constructor runs only for a non-null address. */
static __inline__ ApeAnimMtx *Construct(ApeAnimMtx *m)
{
    if (m != 0) {
        InitMtx(&m->mtx, &_9AMtxConst$IDENTITY);
        m->scale = _10AVec3Const$ONE;
    }
    return m;
}

static __inline__ void Reserve(ApeArray *array, u32 count)
{
    if (count != 0)
        Grow__12ApeArrayBaseUi(array, count);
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

/* The free list of one channel class, created on first use. */
#define DEFINE_NEW(Class, pool, label, vtbl, make, size, count) \
static __inline__ ApeFreeList *Class##FreeList_ctor(ApeFreeList *self, u32 capacity) \
{ \
    ApeFreeList_ctor(self, label); \
    self->vtable = vtbl; \
    Create__11ApeFreeListUiUiP12ApeAllocatorb(self, size, capacity, 0, 0); \
    return self; \
} \
static __inline__ void *Get##Class##Allocator(void) \
{ \
    if (pool == 0) { \
        int capacity = count; \
        pool = Class##FreeList_ctor(PoolAlloc(sizeof(ApeFreeList)), capacity); \
    } \
    return pool; \
} \
static __inline__ ApeAnimChannel *New##Class(void) \
{ \
    return make(Get##Class##Allocator()); \
}

DEFINE_NEW(Quaternion, _24ApeAnimChannelQuaternion$s_pAllocator, D_FE_0012E098,
    _vt$t12ApeTFreeList1Z24ApeAnimChannelQuaternion, New__t12ApeTFreeList1Z24ApeAnimChannelQuaternion,
    0x50, Capacity(gaglGlobals.numQuaternionChannels, 400))
DEFINE_NEW(Vector, _20ApeAnimChannelVector$s_pAllocator, D_FE_0012DED8,
    _vt$t12ApeTFreeList1Z20ApeAnimChannelVector, New__t12ApeTFreeList1Z20ApeAnimChannelVector,
    0x50, Capacity(gaglGlobals.numVectorChannels, 400))
DEFINE_NEW(Matrix, _20ApeAnimChannelMatrix$s_pAllocator, D_FE_0012DF88,
    _vt$t12ApeTFreeList1Z20ApeAnimChannelMatrix, New__t12ApeTFreeList1Z20ApeAnimChannelMatrix,
    0xB0, 10)
DEFINE_NEW(Scale, _19ApeAnimChannelScale$s_pAllocator, D_FE_0012DF30,
    _vt$t12ApeTFreeList1Z19ApeAnimChannelScale, New__t12ApeTFreeList1Z19ApeAnimChannelScale,
    0x60, Capacity(gaglGlobals.numScaleChannels, 400))
DEFINE_NEW(Intensity, _23ApeAnimChannelIntensity$s_pAllocator, D_FE_0012DDC8,
    _vt$t12ApeTFreeList1Z23ApeAnimChannelIntensity, New__t12ApeTFreeList1Z23ApeAnimChannelIntensity,
    0x38, 100)
DEFINE_NEW(LightColor, _24ApeAnimChannelLightColor$s_pAllocator, D_FE_0012E038,
    _vt$t12ApeTFreeList1Z24ApeAnimChannelLightColor, New__t12ApeTFreeList1Z24ApeAnimChannelLightColor,
    0x54, 100)
DEFINE_NEW(Fov, _17ApeAnimChannelFov$s_pAllocator, D_FE_0012DE28,
    _vt$t12ApeTFreeList1Z17ApeAnimChannelFov, New__t12ApeTFreeList1Z17ApeAnimChannelFov,
    0x38, 100)
DEFINE_NEW(Fade, _18ApeAnimChannelFade$s_pAllocator, D_FE_0012DE80,
    _vt$t12ApeTFreeList1Z18ApeAnimChannelFade, New__t12ApeTFreeList1Z18ApeAnimChannelFade,
    0x38, 100)

/* What a channel drives: the name of its object or bone, and its kind. */
static __inline__ u32 *GetId(ApeAnimChannel *chan)
{
    return &chan->id;
}

static __inline__ u32 *GetType(ApeAnimChannel *chan)
{
    return &chan->type;
}

/* Stores a key unless the channel is write protected. */
static __inline__ void SetKey(ApeAnimChannel *chan, const void *key)
{
    if (!chan->disableWrite) {
        SetKeyLocal(chan, key);
        chan->keyed = 1;
    }
}

static __inline__ AMtx *GetMtx(ApeAnimMtx *pair)
{
    return &pair->mtx;
}

static __inline__ void SetAnimMtx(ApeObj *obj, ApeAnimMtx *pair)
{
    obj->animMtx = pair;
}

static __inline__ const ApeBone *GetBone(const ApeSkeleton *skeleton, u32 i)
{
    return &skeleton->bones[i];
}

static __inline__ AMtx *GetLocal(ApeSkeleton *skeleton, u32 i)
{
    Sync__11ApeSkeleton(skeleton);
    return &skeleton->local[i];
}

static __inline__ AMtx *GetWorld(ApeSkeleton *skeleton, u32 i)
{
    Sync__11ApeSkeleton(skeleton);
    return &skeleton->world[i];
}

/* The default pose of a channel: the identity, or a scale of one. */
static __inline__ void SetDefaultIdentity(ApeAnimChannel *chan)
{
    AMtx identity;

    CopyMtx(&identity, &_9AMtxConst$IDENTITY);
    SetDefaultValuesFromMatrix(chan, &identity);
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
    SetDefaultValuesFromVector(chan, &one);
}

/* Starts a channel at a uniform scale and binds it to its matrix. */
static __inline__ void SetUniformMatrix(ApeAnimChannel *chan, float scale, AMtx *m)
{
    SetDefaultUniform(chan, scale);
    SetMatrix(chan, m);
}

static __inline__ void GetWorldMatrix(AMtx *dst, const ApeObj *obj)
{
    dst->row[0] = obj->world.row[0];
    dst->row[1] = obj->world.row[1];
    dst->row[2] = obj->world.row[2];
    dst->row[3] = obj->world.row[3];
}

/* The matrix of an object relative to its parent. */
static __inline__ void SetRelative(AMtx *mtx, ApeObj *obj)
{
    AMtx inverse;

    GetWorldMatrix(&inverse, obj->parent);
    Inv__4AMtx(&inverse);
    CopyMtx(mtx, Mul__4AMtxRC4AMtx(&inverse, &obj->world));
}

/* Moves the rotation of a matrix into the key of the channel. */
#define TakeRotation(chan, mtx) \
({ \
    AMtx reset; \
    AQuat quat; \
    CopyMtx(&reset, &_9AMtxConst$IDENTITY); \
    __5AQuatRC4AMtx(&quat, mtx); \
    SetKey(chan, &quat); \
    *GetRow(mtx, 0) = reset.row[0]; \
    *GetRow(mtx, 1) = reset.row[1]; \
    *GetRow(mtx, 2) = reset.row[2]; \
})

/* Moves the position of an object into the key of the channel. */
static __inline__ void TakePosition(ApeAnimChannel *chan, AMtx *mtx)
{
    AVec3 position;

    position.q = *GetRow(mtx, 3);
    SetKey(chan, &position);
    position.f.x = 0.0f;
    position.f.y = 0.0f;
    position.f.z = 0.0f;
    *GetRow(mtx, 3) = position.q;
}

static __inline__ void InitProfileBar(void)
{
    if (_15ApeAnimTreeNode$s_profileBar == 0)
        _15ApeAnimTreeNode$s_profileBar = 0;
}

void SimpleCompositorInitialize__17ApeAnimCompositorP11ApeInstanceP6ApeObjUi(ApeAnimCompositor *self,
    ApeObj *root, ApeObj *obj, u32 flags)
{
    int useMatrix;
    int useScale;
    int mode;

    if (root == obj) {
        u32 count;
        u32 i;

        InitProfileBar();
        count = CalcNumChannels__17ApeAnimCompositorP6ApeObji(self, root, 0);
        self->matricesSize = count * sizeof(ApeAnimMtx);
        self->matrices = BucketAlloc__6ApeMemUi(self->matricesSize);
        for (i = 0; i < count; i++)
            Construct(&self->matrices[i]);
        Reserve(self->inputs, count);
        Dirty__6ApeObj(root);
        Sync__6ApeObjbT1(root, 0, 0);
    }

    useMatrix = 0;
    useScale = 0;
    mode = flags & 3;
    if (mode != 1) {
        int full = 0;

        if (mode == 3)
            full = 1;
        useMatrix = full;
        useScale = full;
    }

    if (GetSkeleton(root) == 0) {
        ApeAnimChannel *chan;
        ApeAnimChannel *fade;
        ApeAnimMtx *pair;
        ApeObj *child;
        AMtx *mtx;
        u32 name;
        u32 index;

        if (GetObjType(obj) == OBJ_CAMERA)
            name = 0x760CB725;
        else
            name = GetObjName(obj);

        chan = NewQuaternion();
        *GetId(chan) = name;
        *GetType(chan) = 0x13DB7;
        index = self->channels.count;
        AddChannel(self, name, chan);
        Reserve(&chan->siblings, 4);
        mtx = GetMtx(&self->matrices[index]);
        if (obj != root)
            SetRelative(mtx, obj);
        SetAnimMtx(obj, &self->matrices[index]);
        pair = &self->matrices[index];
        Add__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtxRCP6ApeObjP10ApeAnimMtx(self->matrixMap, &obj, pair);
        SetMatrix(chan, mtx);
        SetWorldMatrix(chan, &obj->world);
        mtx = &obj->local;
        if (obj != root) {
            SetDefaultValuesFromMatrix(chan, mtx);
            TakeRotation(chan, mtx);
        } else {
            SetDefaultIdentity(chan);
        }

        chan = NewVector();
        *GetId(chan) = name;
        *GetType(chan) = 0x13634;
        AddChannel(self, name, chan);
        SetMatrix(chan, GetMtx(&self->matrices[index]));
        SetWorldMatrix(chan, &obj->world);
        mtx = &obj->local;
        if (obj != root) {
            SetDefaultValuesFromMatrix(chan, mtx);
            TakePosition(chan, mtx);
        } else {
            SetDefaultIdentity(chan);
        }

        if (useMatrix) {
            chan = NewMatrix();
            *GetId(chan) = name;
            *GetType(chan) = 0x26DD0A;
            AddChannel(self, name, chan);
            SetMatrix(chan, GetMtx(&self->matrices[index]));
            SetWorldMatrix(chan, &obj->world);
            SetDefaultIdentity(chan);
        }

        if (useScale) {
            ApeAnimChannel *scale = NewScale();

            *GetId(scale) = name;
            *GetType(scale) = 0x4B1112A;
            AddChannel(self, name, scale);
            SetWorldMatrix(scale, &obj->world);
            SetDefaultUniform(scale, 1.0f);
            SetKey(scale, &_10AVec3Const$ONE);
            scale->output = &pair->scale;
            SetHasAnimScale__6ApeObjb(obj, 1);
        }

        if (GetObjType(obj) == OBJ_LIGHT) {
            ApeObjDef *light = GetDef(obj);

            if (light != 0) {
                ApeAnimChannel *intensity;
                ApeAnimChannel *color;

                intensity = NewIntensity();
                *GetId(intensity) = GetObjName(obj);
                *GetType(intensity) = 0xC3DB2813;
                intensity->target = light;
                AddChannel(self, intensity->id, intensity);

                color = NewLightColor();
                *GetId(color) = GetObjName(obj);
                *GetType(color) = 0x3D53743;
                color->output = light;
                AddChannel(self, color->id, color);
            }
        }

        if (GetObjType(obj) == OBJ_CAMERA) {
            ApeAnimChannel *fov = NewFov();

            *GetId(fov) = name;
            *GetType(fov) = 0x110AD;
            fov->target = obj;
            AddChannel(self, name, fov);
        }

        fade = NewFade();
        *GetId(fade) = name;
        *GetType(fade) = 0x20CE7C;
        fade->target = obj;
        AddChannel(self, name, fade);

        for (child = obj->child; child != 0; child = child->next)
            SimpleCompositorInitialize__17ApeAnimCompositorP11ApeInstanceP6ApeObjUi(self, root, child, flags);

        if (obj == root) {
            FinishChannels(self);
            self->instance = root;
        }
    } else {
        ApeSkeleton *skeleton = GetSkeleton(root);
        u32 numBones = skeleton->numBones;
        u32 i;

        Reserve(&self->channels, numBones * 3);
        for (i = 0; i < numBones; i++) {
            ApeAnimChannel *bone;
            ApeAnimChannel *chan;
            AMtx *local;
            AMtx *world;

            bone = NewQuaternion();
            Reserve(&bone->siblings, 2);
            *GetId(bone) = GetBone(skeleton, i)->def->name;
            *GetType(bone) = 0x13DB7;
            Reserve(&bone->siblings, 2);
            Add__t10ApeTBinMap2ZUiZP14ApeAnimChannelRCUiP14ApeAnimChannel(self->channelMap, GetId(bone), bone);
            Append__t9ApeTArray1ZP14ApeAnimChannelRCP14ApeAnimChannel(&self->channels, &bone);
            local = GetLocal(skeleton, i);
            SetDefaultValuesFromMatrix(bone, local);
            SetMatrix(bone, local);
            world = GetWorld(skeleton, i);
            SetWorldMatrix(bone, world);

            chan = NewVector();
            *GetId(chan) = GetBone(skeleton, i)->def->name;
            *GetType(chan) = 0x13634;
            AddSibling(bone, chan);
            local = GetLocal(skeleton, i);
            if (i != 0)
                SetDefaultValuesFromMatrix(chan, local);
            SetMatrix(chan, local);
            world = GetWorld(skeleton, i);
            SetWorldMatrix(chan, world);

            if (useScale) {
                chan = NewScale();
                *GetId(chan) = GetBone(skeleton, i)->def->name;
                *GetType(chan) = 0x4B1112A;
                AddSibling(bone, chan);
                local = GetLocal(skeleton, i);
                SetUniformMatrix(chan, 1.0f, local);
                world = GetWorld(skeleton, i);
                SetWorldMatrix(chan, world);
                SetKey(chan, &_10AVec3Const$ONE);
                chan->output = &skeleton->scale[i];
                SetHasAnimScale__6ApeObjb(root, 1);
            }

            if (useMatrix) {
                chan = NewMatrix();
                *GetId(chan) = GetBone(skeleton, i)->def->name;
                *GetType(chan) = 0x26DD0A;
                AddSibling(bone, chan);
                local = GetLocal(skeleton, i);
                SetMatrix(chan, local);
                world = GetWorld(skeleton, i);
                SetWorldMatrix(chan, world);
                SetDefaultIdentity(chan);
            }
        }

        self->instance = root;
        if (self->matrices != 0)
            BucketFree__6ApeMemPvUi(self->matrices, self->matricesSize);
        self->matricesSize = sizeof(ApeAnimMtx);
        self->matrices = BucketAlloc__6ApeMemUi(sizeof(ApeAnimMtx));
        Construct(self->matrices);
        Add__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtxRCP6ApeObjP10ApeAnimMtx(self->matrixMap, &obj, self->matrices);
        self->instance->animMtx = self->matrices;
        FinishChannels(self);
    }

    if (root == obj)
        InitProfileBar();
}
