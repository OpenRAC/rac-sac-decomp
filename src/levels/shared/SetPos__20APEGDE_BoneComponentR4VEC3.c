/* SetPos__20APEGDE_BoneComponentR4VEC3 -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a position into the position channel and marks the instance as changed.
 * The key is first set to zero, a value that is overwritten or left unread on every path;
 * the retail code performs that store too.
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
    struct AMtx *local;                     /* 0x34 */
    struct AMtx *world;                     /* 0x38 */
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

extern const u128 _10AVec3Const$ZERO;

extern void Dirty__6ApeObj(ApeObj *self);

/* Calls virtual method N of an object. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtbl[n].delta)
#define VCALL0(obj, n) ((obj)->vtbl[n].func(VTHIS(obj, n)))
#define VCALL1(obj, n, a) ((obj)->vtbl[n].func(VTHIS(obj, n), a))

#define GetSkeleton(inst) (((ApeSkeleton *(*)())(inst)->vtbl[7].func)(VTHIS(inst, 7)))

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

/* The aligned form of a vector, returned through `out`. */
static __inline__ void ToAVec3(AVec3 *out, const VEC3 *v)
{
    AVec3 value;

    value.v.x = v->x;
    value.v.y = v->y;
    value.v.z = v->z;
    out->q = value.q;
}

static __inline__ void AssignVec3(AVec3 *self, const VEC3 *v)
{
    AVec3 value;

    ToAVec3(&value, v);
    self->q = value.q;
}

void SetPos__20APEGDE_BoneComponentR4VEC3(APEGDE_BoneComponent *self, const VEC3 *pos)
{
    AVec3 key;

    key.q = _10AVec3Const$ZERO;
    if (self->posChannel != 0) {
        AssignVec3(&key, pos);
        SetKey(self->posChannel, &key);
        MarkChanged(self);
        VCALL0(self->posChannel, 9);
    }
}
