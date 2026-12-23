/* RATCHET_CheckWallKick__FP7RATCHET -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a flat, upright wall in front of Ratchet and, when there is one,
 * stores the contact and starts the wall kick. Returns 1 when it started.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42; /* 0x42 */
} GlobalVars;

typedef struct CollSurfaceInfo {
    VEC3 normal;          /* 0x00 */
    unsigned short flags; /* 0x0C */
    char pad_0E[0x12];
} CollSurfaceInfo;

typedef struct Controls {
    char pad_00[0x18];
    unsigned int pressed; /* 0x18 */
} Controls;

typedef struct RATCHET {
    char pad_000[0x20];
    VEC4 forward;             /* 0x020 */
    VEC4 pos;                 /* 0x030 */
    char pad_040[0x80 - 0x40];
    Controls controls;        /* 0x080 */
    char pad_09C[0xF8 - 0x9C];
    VEC4 facing;              /* 0x0F8 */
    char pad_108[0x260 - 0x108];
    unsigned long long flags; /* 0x260 */
    char pad_268[0xAB6 - 0x268];
    short nextState;          /* 0xAB6 */
    char pad_AB8[0xB14 - 0xAB8];
    VEC4 wallNormal;          /* 0xB14 */
    VEC4 wallPoint;           /* 0xB24 */
    VEC4 wallStart;           /* 0xB34 */
} RATCHET;

extern GlobalVars *pGV;
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir,
    float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ void Vec3_Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Vec3_FlatDot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void Vec3_Scale(VEC4 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Vec3_Add(VEC4 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Vec4_Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

int RATCHET_CheckWallKick__FP7RATCHET(RATCHET *self)
{
    CollSurfaceInfo info;
    VEC3 origin;
    VEC3 dir;
    float distance;
    Controls *controls = &self->controls;

    if (!(self->flags & (1LL << 45))) {
        return 0;
    }
    if (!(controls->pressed & 0x80) && !(pGV->field_42 && (controls->pressed & 0x100))) {
        return 0;
    }
    Vec3_Copy(&origin, (VEC3 *)&self->pos);
    origin.y += 0.75f;
    Vec3_Copy(&dir, (VEC3 *)&self->facing);
    if (!MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &info, &origin, &dir, 0.75f, 0x838, 0, 0, 0)) {
        return 0;
    }
    if (info.flags & 1) {
        return 0;
    }
    if (info.flags & 0x80) {
        return 0;
    }
    if (__builtin_fabsf(info.normal.y) > 0.03f) {
        return 0;
    }
    Vec3_Copy((VEC3 *)&self->wallNormal, &info.normal);
    if (Vec3_FlatDot((VEC3 *)&self->wallNormal, (VEC3 *)&self->forward) > -0.866f) {
        return 0;
    }
    origin.y -= 0.75f;
    if (!MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &info, &origin, &dir, 0.75f, 0x838, 0, 0, 0)) {
        return 0;
    }
    if (__builtin_fabsf(info.normal.x - self->wallNormal.x) > 0.001f) {
        return 0;
    }
    if (__builtin_fabsf(info.normal.y - self->wallNormal.y) > 0.001f) {
        return 0;
    }
    if (__builtin_fabsf(info.normal.z - self->wallNormal.z) > 0.001f) {
        return 0;
    }
    Vec3_Scale(&self->wallPoint, &dir, distance);
    Vec3_Add(&self->wallPoint, &origin);
    Vec4_Copy(&self->wallStart, &self->pos);
    self->nextState = 0x33;
    return 1;
}
