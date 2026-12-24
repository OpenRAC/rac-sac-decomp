/* ThrowTie_SetIdealReleaseDir__FP4Mobyb -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the direction in which the tie should leave the hand: at its target if it has one,
 * else straight along the aim or at the ground near the point aimed at.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float unk_0C;
    VEC3 up;                        /* 0x10 */
    float unk_1C;
    VEC3 forward;                   /* 0x20 */
    float unk_2C;
    VEC3 pos;                       /* 0x30 */
    float unk_3C;
} MATRIX4;

typedef struct PLAYER PLAYER;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    struct ThrowTieContent *content; /* 0x58 */
} Moby;

typedef struct ThrowTieContent {
    PLAYER *owner;                  /* 0x000 */
    char pad_004[0x118];
    VEC3 idealDir;                  /* 0x11C */
    char pad_128[0x30];
    Moby *target;                   /* 0x158 */
    char pad_15C[0x7C];
    unsigned char hasTarget;        /* 0x1D8 */
} ThrowTieContent;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

extern const float D_L01_002D7CC4;
extern const VEC3 G_DownVector;

extern float sqrtf(float x);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict,
                                                     int useBone);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, float bottom, int flags,
    int arg6);

static __inline__ void CopyVector(VEC3 *to, const VEC3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = LengthSquared(v);

    if (!(lengthSq < 9.53674316e-07f)) {
        float scale = 1.0f / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void ThrowTie_SetIdealReleaseDir__FP4Mobyb(Moby *self, int useAim)
{
    ThrowTieContent *content = self->content;
    const MATRIX4 *aim = PLAYER_GetAimMatrix__FP6PLAYER(content->owner);
    VEC3 pos;

    if (content->target != 0) {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(content->target, &pos, 0, 1);
        content->hasTarget = 1;
    } else if (useAim) {
        CopyVector(&content->idealDir, &aim->forward);
        return;
    } else {
        CollSurfaceInfo info;
        float distance;

        content->hasTarget = 0;
        AddScaled(&pos, &self->matrix.pos, &aim->forward, 15.0f);
        if ((unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                &distance, &info, &pos, pos.y - D_L01_002D7CC4, 0x868, 0) &&
            distance <= 5.0f) {
            AddScaled(&pos, &pos, &G_DownVector, distance);
        }
    }
    Subtract(&content->idealDir, &pos, &self->matrix.pos);
    Normalize(&content->idealDir);
}
