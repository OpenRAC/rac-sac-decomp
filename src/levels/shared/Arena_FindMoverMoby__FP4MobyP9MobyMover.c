/* Arena_FindMoverMoby__FP4MobyP9MobyMover -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Casts a ray down from just in front of a moby and, when it lands on a
 * moby that can carry others and is not scaled, attaches the mover to it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CollisionInfo {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} CollisionInfo;

typedef struct MobyType {
    char pad_00[0x10];
    CollisionInfo *collision;       /* 0x10 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct MobyMover {
    Moby *moby;                     /* 0x00 */
    float matrix[12];               /* 0x04 */
} MobyMover;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

extern float D_L03_00302A44;
extern float fabsf(float x);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *info, const VEC3 *pos, float bottom, int flags, int ignore);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(void *dst, const void *src);
extern void Arena_UpdateMobyMover__FP4MobyP9MobyMoverT0(Moby *self, MobyMover *mover, Moby *target);

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ float LengthSq(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ int IsUnit(const VEC4 *v)
{
    return fabsf(LengthSq(v) - 1.0f) <= 0.00001f;
}

void Arena_FindMoverMoby__FP4MobyP9MobyMover(Moby *self, MobyMover *mover)
{
    CollSurfaceInfo info;
    VEC3 pos;
    float height;

    AddScaled(&pos, &self->pos, &self->forward, 0.25f);
    if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&height, &info, &pos, pos.y - D_L03_00302A44, 0x838, 0)
        && info.kind == 2
        && (info.moby->type->collision->flags & 8)
        && (unsigned char)IsUnit(&info.moby->right)
        && (unsigned char)IsUnit(&info.moby->forward)
        && (unsigned char)IsUnit(&info.moby->up)) {
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(mover->matrix, info.moby);
        Arena_UpdateMobyMover__FP4MobyP9MobyMoverT0(self, mover, info.moby);
    } else {
        mover->moby = 0;
    }
}
