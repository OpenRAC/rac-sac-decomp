/* Wrench_CheckJumpAttackPowers__FP4MobyP7RATCHET -- 2428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets off the effect of the current wrench power, once per jump attack, where the
 * wrench hits the ground: a blast, a shock wave, a ring of crystal shards or acid.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct RATCHET {
    char pad_00[0x10];
    VEC3 up;                        /* 0x10 */
    char pad_1C[4];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x224];
    Moby *moby;                     /* 0x260 */
} RATCHET;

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

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

extern unsigned char D_L03_002967E4;
extern int g_wrench_wrenchPower;
extern const SOUND_ASSET_HANDLE D_L03_003DAE18[];
extern const SOUND_ASSET_HANDLE D_L03_003DAE20[];
extern const SOUND_ASSET_HANDLE D_L03_003DAE28[];
extern const SOUND_ASSET_HANDLE D_L03_003DAE30[];

extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine,
                                           float cosine);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *info, const VEC3 *origin, float length, int flags, int excluded);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *distance, CollSurfaceInfo *info, const VEC3 *origin, const VEC3 *direction, float length,
    int flags, int any, int excluded, unsigned int category);
extern int COL_FindFirstIntersectingTri__FRC11LineSegmentPf(const LineSegment *segment, float *t);
extern int CrystalGroundShard_Spawn__FP6PLAYERPC4VEC3T1P4MobyUiff(
    RATCHET *player, const VEC3 *position, const VEC3 *direction, Moby *ground, unsigned int delay,
    float a, float b);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *position);
extern int WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
    const VEC3 *center, float radius, int damage, Moby *source, RATCHET *player, unsigned int hits,
    int required, int any, int excluded, const VEC3 *direction, unsigned char *killed);
extern int TripleWaveBeacon_Spawn__FP6PLAYERP4VEC3P4Moby(RATCHET *player, VEC3 *position, Moby *ground);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone,
                                                     int a, int b);
extern void SludgeArmor_SpawnFlung__FPC4VEC3b(const VEC3 *position, int acid);
extern int NapalmBubble_Spawn__FPC4VEC3T0P4Moby(const VEC3 *position, const VEC3 *normal, Moby *ground);
extern void SludgeArmor_SpawnTrail__FPC4VEC3T0b(const VEC3 *position, const VEC3 *normal, int acid);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float range,
    unsigned char channel, int flag);
extern void WrenchShared_PlayHitSound__FP4Moby(Moby *moby);

/* out = a + b * scale */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

/* out = v with a new length, or v itself if it is almost zero. */
static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (length2 < 9.5367432e-07f) {
        out->x = v->x;
        out->y = v->y;
        out->z = v->z;
    } else {
        float scale = length / sqrtf(length2);

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *sine = s;
    *cosine = c;
}

static __inline__ void RotateAround(VEC3 *out, const VEC3 *v, const VEC3 *axis, float angle)
{
    float sine;
    float cosine;

    SinCos(WrapAngle(angle), &sine, &cosine);
    RotateVec3__FP4VEC3PC4VEC3T1ff(out, v, axis, sine, cosine);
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

/* Prepares the results of a ray cast: nothing hit yet, at the full length. */
static __inline__ void StartRay(CollSurfaceInfo *info, float *distance, float length)
{
    *distance = length;
    info->kind = 0;
}

/* Tells if acid can stick to the surface: the world, or a moby of a solid category. */
static __inline__ int CanHoldAcid(const CollSurfaceInfo *info)
{
    unsigned char result = 0;

    if (!IsMoby(info) || info->moby->type->category == 5 || info->moby->type->category == 4 ||
        info->moby->type->category == 6) {
        result = 1;
    }
    return result;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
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

void Wrench_CheckJumpAttackPowers__FP4MobyP7RATCHET(Moby *self, RATCHET *player)
{
    VEC3 hit;
    CollSurfaceInfo info;
    VEC3 direction;
    VEC3 position;

    if (!D_L03_002967E4) {
        switch (g_wrench_wrenchPower) {
        case 3: {
            float distance;
            float spread = 0.0f;
            unsigned int i;

            D_L03_002967E4 = 1;
            AddScaled(&hit, &player->position, &player->forward, 2.2f);
            info.kind = 0;
            info.moby = 0;
            distance = 0.0f;
            for (i = 0; i < 8; i++) {
                RotateAround(&direction, &player->forward, &player->up, -spread + i * 0.7853982f);
                AddScaled(&position, &hit, &direction, 0.75f);
                position.y += 0.3f;
                if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                        &distance, &info, &position, 0.6f, 0x828, 0)) {
                    LineSegment segment;
                    float t;

                    direction.y += -1.2f;
                    SetLength(&direction, &direction, 1.0f);
                    Negate(&direction, &direction);
                    position.y -= distance + 0.1f;
                    SetSegment(&segment, &position, &hit, 0.5f);
                    if (COL_FindFirstIntersectingTri__FRC11LineSegmentPf(&segment, &t) == -1) {
                        CrystalGroundShard_Spawn__FP6PLAYERPC4VEC3T1P4MobyUiff(
                            player, &position, &direction, GetHitMoby(&info), 0, 0.0f, 0.0f);
                    }
                }
            }
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L03_003DAE20, 1.0f, 1.0f, 1,
                                                                  1.0f, 0, 0);
            break;
        }
        case 1:
            D_L03_002967E4 = 1;
            AddScaled(&hit, &player->position, &player->forward, 2.2f);
            AddScaled(&hit, &hit, &player->up, 0.2f);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(7, &hit);
            WEAPONSTAT_DamageMobysInSphere__FPC4VEC3f17WEAPSTAT_DamageIDP4MobyP6PLAYERUiiiiT0Pb(
                &hit, 0.5f, 0x123, player->moby, player, 1, 0x129, 0x101, 0x36, 0, 0);
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L03_003DAE18, 1.0f, 1.0f, 1,
                                                                  1.0f, 0, 0);
            break;
        case 2: {
            float distance;

            D_L03_002967E4 = 1;
            AddScaled(&hit, &player->position, &player->forward, 2.2f);
            AddScaled(&hit, &hit, &player->up, 0.2f);
            info.kind = 0;
            info.moby = 0;
            distance = 0.0f;
            if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                    &distance, &info, &hit, 0.6f, 0x828, 0)) {
                hit.y -= distance;
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x1F, &hit);
                TripleWaveBeacon_Spawn__FP6PLAYERP4VEC3P4Moby(player, &hit, GetHitMoby(&info));
            }
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L03_003DAE28, 1.0f, 1.0f, 1,
                                                                  1.0f, 0, 0);
            break;
        }
        case 4: {
            float distance;

            D_L03_002967E4 = 1;
            AddScaled(&hit, &player->position, &player->forward, 2.2f);
            AddScaled(&hit, &hit, &player->up, 0.2f);
            StartRay(&info, &distance, 50.0f);
            Negate(&direction, &player->up);
            if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
                    &distance, &info, &hit, &direction, 10.0f, 0x838, 0, 0, 0) &&
                info.kind != 0) {
                unsigned char sticks = CanHoldAcid(&info);

                if (sticks) {
                    unsigned int i;

                    for (i = 0; i < 10; i++) {
                        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &position, 8, 1, 0);
                        SludgeArmor_SpawnFlung__FPC4VEC3b(&position, 1);
                    }
                    AddScaled(&position, &hit, &direction, distance - 0.02f);
                    NapalmBubble_Spawn__FPC4VEC3T0P4Moby(&position, &info.normal, GetHitMoby(&info));
                    SludgeArmor_SpawnTrail__FPC4VEC3T0b(&position, &info.normal, 1);
                }
            }
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L03_003DAE30, 1.0f, 1.0f, 1,
                                                                  1.0f, 0, 0);
            break;
        }
        default:
            D_L03_002967E4 = 1;
            AddScaled(&hit, &player->position, &player->forward, 2.2f);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0xF, &hit);
            WrenchShared_PlayHitSound__FP4Moby(self);
            break;
        }
    }
}
