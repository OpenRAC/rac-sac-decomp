/* Wrench_PostAnimCallback__FP4Moby -- 3516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the powers and the hits of the wrench once the owner's pose is final.
 * Each power acts once per swing, at a set moment of each of the three swings:
 * crystal shards out of the ground around the owner, flung acid with a sound
 * at the start of the swing, or one, two or three fire balls. Then it moves
 * the spheres along the wrench, keeps the direction their first one moved in,
 * and tests them against the nearby mobys during the swings that hit and
 * after the jump attack. The box breaker wave grows while its frames run.
 * The spheres are placed even when no swing is active. The results of the
 * spawns and of the sound are not used.
 *
 * The hit test of the first swing and the one of the other two are written
 * apart. The retail code tests for each of them but holds the call once; the
 * choice of its registers counts two calls.
 *
 * Without effect: a direction that is too short to normalize is copied onto
 * itself, which leaves no instruction and only shows in the registers around
 * the length test. The offset of a shard has the height zero, which the retail
 * code adds all the same; its depth is stored and not read back. The heights
 * of the direction and of the end of the line are stored once before they are
 * raised and once after.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x850];
    short state;                    /* 0xAB4 */
    char pad_AB6[4];
    unsigned short previousState;   /* 0xABA */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

typedef struct WrenchShared {
    char pad_00[0xA8];
    VEC3 tip;                       /* 0xA8 */
    char pad_B4[0x18];
    VEC3 tipDirection;              /* 0xCC */
} WrenchShared;

typedef struct EffectCallbackManager {
    int head;                       /* 0x00 */
} EffectCallbackManager;

typedef struct WrenchState {
    PLAYER *owner;                  /* 0x000 */
    WrenchShared shared;            /* 0x004 */
    char pad_0DC[0x21];
    unsigned char powerUsed;        /* 0x0FD */
    unsigned char posed;            /* 0x0FE */
    char pad_0FF[3];
    unsigned char boxBreakerFrames; /* 0x102 */
    char pad_103;
    float jumpAttackFrames;         /* 0x104 */
    char pad_108[4];
    EffectCallbackManager effects;  /* 0x10C */
} WrenchState;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[6];
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    WrenchState *state;             /* 0x58 */
};

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct LineSegment {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    VEC3 delta;                     /* 0x18 */
} LineSegment;

typedef struct SOUND_ASSET_HANDLE { int bank, sound; } SOUND_ASSET_HANDLE;
typedef struct Spitfire_EmitterConfig { char pad_00[0x20]; } Spitfire_EmitterConfig;
typedef struct WrenchSharedParams { char pad_00[0x20]; } WrenchSharedParams;
extern ActivePlayer g_pActivePlayer;
extern int g_wrench_wrenchPower;
extern const VEC3 G_ZeroVector;
extern const VEC3 D_L03_002D8988[8];
extern const SOUND_ASSET_HANDLE D_L03_003DAE08;
extern const Spitfire_EmitterConfig g_Wrench_spitFireConfig;
extern const WrenchSharedParams D_L03_002D8A58;
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine, float cosine);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *origin, float length, int flags, int excluded);
extern int COL_FindFirstIntersectingTri__FRC11LineSegmentPf(const LineSegment *segment, float *t);
extern int CrystalGroundShard_Spawn__FP6PLAYERPC4VEC3T1P4MobyUiff(PLAYER *player, const VEC3 *position, const VEC3 *direction, Moby *ground, unsigned int delay, float a, float b);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void SludgeArmor_SpawnFlung__FPC4VEC3b(const VEC3 *position, int acid);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float range, unsigned char channel, int flag);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int Spitfire_Spawn__FP4MobyP4VEC4T1ff17WEAPSTAT_DamageIDPC22Spitfire_EmitterConfig(Moby *source, VEC4 *pos, VEC4 *dir, float speed, float damage, int damageId, const Spitfire_EmitterConfig *config);
extern float WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby(WrenchShared *self, VEC3 *spheres, Moby *moby);
extern void WrenchShared_CheckMobyCollision__FP12WrenchSharedP4MobyT1PC4VEC3UifPC18WrenchSharedParams(WrenchShared *self, Moby *owner, Moby *ignore, const VEC3 *points, unsigned int count, float radius, const WrenchSharedParams *params);
extern void Wrench_CheckJumpAttackPowers__FP4MobyP7RATCHET(Moby *self, PLAYER *player);
extern void Wrench_ApplyBoxBreakerDamage__FP4MobyPC4VEC3f(Moby *source, const VEC3 *center, float scale);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

/* out = v with the length 1, or a fallback if it is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-07f) {
        Copy(out, fallback);
    } else {
        float length = sqrtf(square);
        float inv = 1.0f / length;

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float SineFrom(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    return angle < 0.0f ? -sine : sine;
}

static __inline__ void RotateAround(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle)
{
    float cosine = cosf(angle);

    RotateVec3__FP4VEC3PC4VEC3T1ff(out, v, axis, SineFrom(angle, cosine), cosine);
}

/* Tells if a moby was hit, not the world. */
static __inline__ int IsMoby(const CollSurfaceInfo *info)
{
    return info->kind == 2;
}

/* The moby that was hit, if it was one. */
static __inline__ Moby *GetHitMoby(const CollSurfaceInfo *info)
{
    return IsMoby(info) ? info->moby : 0;
}

/* The line between two points, both raised by the same height. */
static __inline__ void SetSegment(LineSegment *segment, const VEC3 *start, const VEC3 *end, float lift)
{
    Copy(&segment->start, start);
    segment->start.y += lift;
    Copy(&segment->end, end);
    segment->end.y += lift;
    segment->delta.x = segment->end.x - segment->start.x;
    segment->delta.y = segment->end.y - segment->start.y;
    segment->delta.z = segment->end.z - segment->start.z;
}

/* The x, y and z of a vector of four. */
static __inline__ VEC3 *Xyz(const VEC4 *v)
{
    return (VEC3 *)v;
}

/* Makes the vector a direction. */
static __inline__ VEC4 *AsDirection(VEC4 *v)
{
    v->w = 0.0f;
    return v;
}

/* Spawns one fire ball at the head of the wrench, in the direction the owner
 * aims in. */
static __inline__ void SpawnFireball(Moby *self, PLAYER *owner)
{
    VEC4 direction = PLAYER_GetAimMatrix__FP6PLAYER(owner)->forward;
    VEC4 position;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, Xyz(&position), 2, 1, 0);
    position.w = 1.0f;
    Spitfire_Spawn__FP4MobyP4VEC4T1ff17WEAPSTAT_DamageIDPC22Spitfire_EmitterConfig(self, &position, &direction, 0.4f, 30.0f, 0x122, &g_Wrench_spitFireConfig);
}

/* Spawns fire balls at the head of the wrench, 30 degrees apart around the
 * owner's up axis, over the given arc centered on the direction it aims in. */
static __inline__ void SpawnFireballFan(Moby *self, PLAYER *owner, unsigned int count, float arc)
{
    VEC4 position;
    float side = arc * 0.5f;
    unsigned int i;

    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, Xyz(&position), 2, 1, 0);
    position.w = 1.0f;
    for (i = 0; i < count; i++) {
        VEC4 direction;

        RotateAround((VEC3 *)&direction, (VEC3 *)&PLAYER_GetAimMatrix__FP6PLAYER(owner)->forward, (VEC3 *)&PLAYER_GetAimMatrix__FP6PLAYER(owner)->up, -side + i * 0.5235988f);
        Spitfire_Spawn__FP4MobyP4VEC4T1ff17WEAPSTAT_DamageIDPC22Spitfire_EmitterConfig(self, &position, AsDirection(&direction), 0.4f, 30.0f, 0x122, &g_Wrench_spitFireConfig);
    }
}

void Wrench_PostAnimCallback__FP4Moby(Moby *self)
{
    WrenchState *state = self->state;
    PLAYER *owner;

    if (self->phase != 0 || !FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer.player))
        PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);

    owner = state->owner;
    if (state->posed)
        return;
    state->posed = 1;

    switch (g_wrench_wrenchPower) {
    case 3:
        if (!state->powerUsed) {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(owner->moby);

            if ((owner->state == 9 && time > 0.56666666f)
                || (owner->state == 10 && time > 0.3f)
                || (owner->state == 11 && time > 0.4f)) {
                CollSurfaceInfo info;
                float distance;
                unsigned int i;

                info.kind = 0;
                info.moby = 0;
                distance = 0.0f;
                for (i = 0; i < 8; i++) {
                    VEC3 position;
                    VEC3 offset;
                    VEC3 away;
                    float angle;
                    unsigned int index = owner->state == 9 ? i : 7 - i;

                    Copy(&position, &D_L03_002D8988[index]);
                    angle = RandomUnit() * 2.0f * 3.1415927f;
                    offset.x = cosf(angle);
                    offset.z = sinf(angle);
                    offset.y = 0.0f;
                    position.x += offset.x * 0.2f;
                    position.y += offset.y;
                    position.z += offset.z * 0.2f;
                    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&position, &owner->matrix, &position);
                    position.y += 0.3f;
                    Sub(&away, (VEC3 *)&owner->matrix.pos, &position);
                    away.y += 4.2f;
                    NormalizeOr(&away, &away, &away);
                    Negate(&away, &away);
                    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&distance, &info, &position, 0.6f, 0x828, 0)) {
                        LineSegment segment;
                        float t;

                        position.y -= distance + 0.1f;
                        SetSegment(&segment, &position, (VEC3 *)&owner->matrix.pos, 0.5f);
                        if (COL_FindFirstIntersectingTri__FRC11LineSegmentPf(&segment, &t) == -1)
                            CrystalGroundShard_Spawn__FP6PLAYERPC4VEC3T1P4MobyUiff(owner, &position, &away, GetHitMoby(&info), i * 2, 30.0f, 0.3f);
                    }
                }
                state->powerUsed = 1;
            }
        }
        break;

    case 4: {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(owner->moby);

        if ((owner->state == 9 && time > 0.56666666f && time < 0.73333335f)
            || (owner->state == 10 && time > 0.3f && time < 0.46666667f)
            || (owner->state == 11 && time > 0.4f && time < 0.53333336f)) {
            VEC3 position;

            MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &position, 8, 1, 0);
            SludgeArmor_SpawnFlung__FPC4VEC3b(&position, 1);
        } else if ((owner->state == 9 && time <= 0.56666666f)
                   || (owner->state == 10 && time <= 0.3f)
                   || (owner->state == 11 && time <= 0.4f)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DAE08, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        break;
    }

    case 1:
        if (!state->powerUsed) {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(owner->moby);

            if (owner->state == 9 && time >= 0.56666666f) {
                state->powerUsed = 1;
                SpawnFireball(self, owner);
            } else if (owner->state == 10 && time >= 0.3f) {
                state->powerUsed = 1;
                SpawnFireballFan(self, owner, 2, 0.5235988f);
            } else if (owner->state == 11 && time >= 0.4f) {
                state->powerUsed = 1;
                SpawnFireballFan(self, owner, 3, 1.0471976f);
            }
        }
        break;
    }

    {
        VEC3 tip;
        VEC3 spheres[6];
        float radius;

        Copy(&tip, &state->shared.tip);
        radius = WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby(&state->shared, spheres, self);
        Sub(&state->shared.tipDirection, &spheres[0], &tip);
        NormalizeOr(&state->shared.tipDirection, &state->shared.tipDirection, &G_ZeroVector);

        switch (owner->state) {
        case 29:
            if (owner->previousState != 5)
                break;
            /* fall through */
        case 9: {
            float time = MOBY_GetMobyAnimTime__FPC4Moby(owner->moby);

            if (time > 0.56666666f && time < 0.73333335f)
                WrenchShared_CheckMobyCollision__FP12WrenchSharedP4MobyT1PC4VEC3UifPC18WrenchSharedParams(&state->shared, self, owner->moby, spheres, 6, radius, &D_L03_002D8A58);
            break;
        }
        case 10:
        case 11:
            WrenchShared_CheckMobyCollision__FP12WrenchSharedP4MobyT1PC4VEC3UifPC18WrenchSharedParams(&state->shared, self, owner->moby, spheres, 6, radius, &D_L03_002D8A58);
            break;
        case 16:
            state->jumpAttackFrames = 11.0f;
            break;
        case 17:
            if (state->jumpAttackFrames != 0.0f) {
                state->jumpAttackFrames -= 1.0f;
                if (state->jumpAttackFrames < 0.0f)
                    state->jumpAttackFrames = 0.0f;
                WrenchShared_CheckMobyCollision__FP12WrenchSharedP4MobyT1PC4VEC3UifPC18WrenchSharedParams(&state->shared, self, owner->moby, spheres, 6, radius, &D_L03_002D8A58);
            }
            if (MOBY_GetMobyAnimTime__FPC4Moby(owner->moby) >= 0.13333334f)
                Wrench_CheckJumpAttackPowers__FP4MobyP7RATCHET(self, owner);
            break;
        }
    }

    if (state->boxBreakerFrames) {
        state->boxBreakerFrames--;
        Wrench_ApplyBoxBreakerDamage__FP4MobyPC4VEC3f(self, (VEC3 *)&self->matrix.pos, 1.0f - state->boxBreakerFrames * 0.125f);
    }
}
