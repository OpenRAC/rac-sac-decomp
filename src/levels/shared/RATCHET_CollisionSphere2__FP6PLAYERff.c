/* RATCHET_CollisionSphere2__FP6PLAYERff -- 712 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts the reach of the held gadget from the player at the given height along the
 * facing direction. On a steep surface it stores the hit point and the normal, and
 * while the player may be pushed it first moves the player out along the flat normal,
 * by at most 0.1 units.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_049790.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    unsigned short flags;           /* 0x0C */
    char pad_0E[2];
    struct Moby *moby;              /* 0x10 */
    int type;                       /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct GADGET_Data {
    char pad_00[8];
    float reach;                    /* 0x08 */
    float transformedReach;         /* 0x0C */
} GADGET_Data;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward;                   /* 0x020 */
    char pad_02C[4];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x228];
    int abilities;                  /* 0x264 */
    char pad_268[0xDC];
    int gadget;                     /* 0x344 */
    char pad_348[0x44];
    char hasHit;                    /* 0x38C */
    char pad_38D[3];
    VEC3 hitPos;                    /* 0x390 */
    VEC3 hitNormal;                 /* 0x39C */
} PLAYER;

extern float sqrtf(float x);
extern GADGET_Data *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_IsTransformed__FUi(unsigned int gadget);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8,
    unsigned int arg9);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void ScaleBy(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length = sqrtf(Dot(v, v));

    Scale(v, v, 1.0f / length);
}

static __inline__ void Probe(PLAYER *self, float reach, float height)
{
    VEC3 origin;
    VEC3 direction;
    CollSurfaceInfo info;
    VEC3 offset;
    float distance;
    float push;
    int pushes;

    Copy(&origin, &self->pos);
    origin.y += height;
    Copy(&direction, &self->forward);
    if (!MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &origin, &direction, reach,
            0x68, 0, 0, 0))
        return;
    if (!(distance > 0.0f))
        return;
    pushes = (self->abilities >> 29) & 1;
    if (info.type == 1 && (info.flags & 4))
        pushes = 0;
    if (!(__builtin_fabsf(info.normal.y) < 0.707099974155426f))
        return;
    if (pushes) {
        offset.x = info.normal.x;
        offset.z = info.normal.z;
        offset.y = 0.0f;
        Normalize(&offset);
        push = __builtin_fabsf(Dot(&offset, &direction) * (reach - distance));
        if (push > 0.1f)
            push = 0.1f;
        ScaleBy(&offset, push);
        Add(&self->pos, &self->pos, &offset);
    }
    Scale(&offset, &direction, distance);
    Add(&self->hitPos, &origin, &offset);
    Copy(&self->hitNormal, &info.normal);
    self->hasHit = 1;
}

void RATCHET_CollisionSphere2__FP6PLAYERff(PLAYER *self, float height, float radius)
{
    GADGET_Data *gadget = GADGET_GetData__FUi(self->gadget);
    float reach;

    if (GADGET_IsTransformed__FUi(self->gadget)) {
        if (gadget->transformedReach == 0.0f)
            return;
        reach = gadget->transformedReach;
    } else {
        if (gadget->reach == 0.0f)
            return;
        reach = gadget->reach;
    }
    Probe(self, reach, height);
}
