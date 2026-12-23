/* CLANK_CollisionSphere__FP6PLAYERffii -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes Clank out of the world with a sphere held at the given height above his
 * feet, then puts him back at the right height along his up direction.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct EasedValue {
    float value;                    /* 0x00 */
    float target;                   /* 0x04 */
    float velocity;                 /* 0x08 */
} EasedValue;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC4 pos;                       /* 0x030 */
    char pad_040[0x194];
    EasedValue easedHeight;         /* 0x1D4 */
    char pad_1E0[0xC];
    VEC4 up;                        /* 0x1EC */
} PLAYER;

extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC4 *out, VEC4 *normal, VEC4 *push, VEC4 *contact, float *depth, CollSurfaceInfo *info,
    const VEC4 *center, float radius, int mask, int ignore, int maxHits, unsigned int flags, int slide);
extern int CLANK_IsOnGround__FP6PLAYER(PLAYER *self);

static __inline__ void VecCopy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VecScale(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void VecAdd(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VecSub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float VecDot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void CLANK_CollisionSphere__FP6PLAYERffii(PLAYER *self, float height, float radius, int mask, int ignore)
{
    VEC4 center;
    VEC4 offset;
    VEC4 along;
    VEC4 push;
    VEC4 contact;
    CollSurfaceInfo info;
    float depth;
    float oldHeight;
    float newHeight;

    VecCopy(&center, &self->pos);
    VecScale(&offset, &self->up, height);
    VecAdd(&center, &center, &offset);
    center.w = radius;
    MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(
        &center, &along, &push, &contact, &depth, &info, &center, radius, mask, ignore, 8, 0, 1);

    oldHeight = VecDot(&self->pos, &self->up);
    VecScale(&along, &self->up, oldHeight);
    newHeight = VecDot(&center, &self->up);
    VecScale(&push, &self->up, newHeight);
    VecSub(&self->pos, &center, &push);

    if (!CLANK_IsOnGround__FP6PLAYER(self)) {
        VecScale(&push, &self->up, newHeight - height);
        VecAdd(&self->pos, &self->pos, &push);
    } else if (oldHeight < newHeight - height) {
        VecScale(&push, &self->up, newHeight - height);
        VecAdd(&self->pos, &self->pos, &push);
        self->easedHeight.velocity = 0.0f;
        self->easedHeight.target = self->easedHeight.value = self->pos.y;
    } else {
        VecAdd(&self->pos, &self->pos, &along);
    }
}
