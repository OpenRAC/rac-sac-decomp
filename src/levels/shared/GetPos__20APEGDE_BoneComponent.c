/* GetPos__20APEGDE_BoneComponent -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the current position of the bone, or no offset when it is not animated.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

typedef struct ApeAnimChannel {
    char pad_00[0x2C];
    const VMethod *vtable;          /* 0x2C */
} ApeAnimChannel;

typedef struct APEGDE_BoneComponent {
    void *bone;                     /* 0x00 */
    ApeAnimChannel *position;       /* 0x04 */
    ApeAnimChannel *scale;          /* 0x08 */
} APEGDE_BoneComponent;

extern u128 _10AVec3Const$ZERO;

static __inline__ void GetKey(ApeAnimChannel *channel, AVec3 *key)
{
    const VMethod *method = &channel->vtable[21];

    ((void (*)(void *, AVec3 *))method->func)((char *)channel + method->delta, key);
}

static __inline__ VEC3 *InitVec3(VEC3 *self)
{
    return self;
}

static __inline__ void StoreVec3(VEC3 *out, const AVec3 *in)
{
    out->x = in->v.x;
    out->y = in->v.y;
    out->z = in->v.z;
}

static __inline__ VEC3 ToVec3(const AVec3 *in)
{
    VEC3 out;

    StoreVec3(InitVec3(&out), in);
    return out;
}

VEC3 GetPos__20APEGDE_BoneComponent(APEGDE_BoneComponent *self)
{
    AVec3 value;
    VEC3 result;

    value.q = _10AVec3Const$ZERO;
    if (self->position != 0) {
        GetKey(self->position, &value);
    }
    result = ToVec3(&value);
    return result;
}
