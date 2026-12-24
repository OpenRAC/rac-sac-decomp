/* GetRot__20APEGDE_BoneComponent -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the rotation that the rotation channel holds, or no rotation without one.
 * The retail code first sets the converted quaternion to no rotation and then
 * overwrites all four fields.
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

typedef struct ApeAnimCompositor ApeAnimCompositor;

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

/* Calls virtual method N of an object. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtbl[n].delta)
#define VCALL1(obj, n, a) ((obj)->vtbl[n].func(VTHIS(obj, n), a))

static __inline__ void CopyQuat(AQuat *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ QUAT *InitQuat(QUAT *self)
{
    self->x = 0.0f;
    self->y = 0.0f;
    self->z = 0.0f;
    self->w = 1.0f;
    return self;
}

static __inline__ void StoreQuat(QUAT *out, const AQuat *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ QUAT ToQuat(const AQuat *in)
{
    QUAT out;

    StoreQuat(InitQuat(&out), in);
    return out;
}

QUAT GetRot__20APEGDE_BoneComponent(APEGDE_BoneComponent *self)
{
    AQuat rot;
    QUAT result;

    CopyQuat(&rot, &_10AQuatConst$IDENT);
    if (self->rotChannel != 0)
        VCALL1(self->rotChannel, 21, &rot);
    result = ToQuat(&rot);
    return result;
}
