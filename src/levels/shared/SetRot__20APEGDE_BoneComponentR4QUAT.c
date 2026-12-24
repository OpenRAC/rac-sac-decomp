/* SetRot__20APEGDE_BoneComponentR4QUAT -- 316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a rotation into the rotation channel and marks the instance as changed.
 * The key is first set to the identity, a value that is overwritten or left unread on every
 * path; the retail code performs those stores too.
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

typedef struct AQuat {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} AQuat;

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

extern const AQuat _10AQuatConst$IDENT;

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

static __inline__ void CopyQuat(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* The aligned form of a quaternion, returned through `out`. */
static __inline__ void ToAQuat(AQuat *out, const QUAT *q)
{
    AQuat value;

    value.x = q->x;
    value.y = q->y;
    value.z = q->z;
    value.w = q->w;
    CopyQuat(out, &value);
}

void SetRot__20APEGDE_BoneComponentR4QUAT(APEGDE_BoneComponent *self, const QUAT *rot)
{
    AQuat key;

    CopyQuat(&key, &_10AQuatConst$IDENT);
    if (self->rotChannel != 0) {
        AQuat value;

        ToAQuat(&value, rot);
        CopyQuat(&key, &value);
        SetKey(self->rotChannel, &key);
        MarkChanged(self);
        VCALL0(self->rotChannel, 9);
    }
}
