/* PirateGunShot_Update__FP4Mobyf -- 1420 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a shot of the pirate gun, damages what it hits and leaves two trails that turn around its path. A charged shot is faster, lives shorter and passes through everything.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int id;
} SOUND_ASSET_HANDLE;

typedef struct MobyCollPrims {
    unsigned char count;                    /* 0x00 */
    void *prims;                            /* 0x04 */
} MobyCollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    MobyCollPrims *collPrims;               /* 0x10 */
    void *collMesh;                         /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    int unk_00;                             /* 0x00 */
    MobyForm *forms;                        /* 0x04 */
} MobyType;

struct Moby;

typedef struct PirateGunShotState {
    struct Moby *owner;                     /* 0x00 */
    int unk_04;                             /* 0x04 */
    float trailCos;                         /* 0x08 */
    float trailSin;                         /* 0x0C */
    unsigned char charged;                  /* 0x10 */
} PirateGunShotState;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    float unk_3C;                           /* 0x3C */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[0x13];
    PirateGunShotState *state;              /* 0x58 */
    char pad_5C[0x14];
    float age;                              /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
    int kind;                               /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct GENPAR_ForceGateTrailConfig {
    char pad_00[0x20];
} GENPAR_ForceGateTrailConfig;

typedef struct GENPAR_UVColorRotConfig {
    char pad_00[0x2C];
} GENPAR_UVColorRotConfig;

typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

typedef struct ParticleSystemHandle {
    int system;                             /* 0x00 */
} ParticleSystemHandle;

extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L23_00340798;
extern ParticleSystemHandle D_L23_0020C764;
extern ParticleSystemHandle D_L23_0020C768;
extern GENPAR_ForceGateTrailConfig D_L23_0020C770[2];
extern GENPAR_UVColorRotConfig D_L23_0020C7B0[2];

extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *hit, CollSurfaceInfo *info, const VEC3 *center, float radius, int a, int b, int c, unsigned int d, int e);
extern int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *target, unsigned int source, unsigned int attack, VEC3 *direction, VEC3 *position, Moby *attacker);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *pos, float radius, const void *prims, int count, const Moby *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC3 *pos, float radius, const void *mesh, const Moby *matrix);
extern void GENPAR_ForceGateTrailEmit__FiPC27GENPAR_ForceGateTrailConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_ForceGateTrailConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep);
extern void GENPAR_UVColorRotEmit__FiPC23GENPAR_UVColorRotConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_UVColorRotConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep);
extern float fabsf(float x);

static __inline__ void CopyVec3(VEC3 *v, const VEC3 *other)
{
    v->x = other->x;
    v->y = other->y;
    v->z = other->z;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

static __inline__ void SetScaled(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x = scale * direction->x;
    v->y = scale * direction->y;
    v->z = scale * direction->z;
}

/* result = base + direction * scale */
static __inline__ void SetPointAlong(VEC3 *result, const VEC3 *base, const VEC3 *direction, float scale)
{
    float x = base->x + direction->x * scale;
    float y = base->y + direction->y * scale;
    float z = base->z + direction->z * scale;

    result->x = x;
    result->y = y;
    result->z = z;
}

static __inline__ int IsNearlyEqual(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

static __inline__ unsigned char SphereTouchesMoby(const VEC3 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];

    if (form->collPrims != 0) {
        return MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, radius, form->collPrims->prims, form->collPrims->count, moby);
    }
    return COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, radius, form->collMesh, moby);
}

void PirateGunShot_Update__FP4Mobyf(Moby *moby, float deltaTime)
{
    PirateGunShotState *state = moby->state;
    float step = 40.0f * (1.0f / 50.0f);
    float lifetime;
    VEC3 oldPos;
    VEC3 hit;
    CollSurfaceInfo info;
    unsigned int i;

    if (state->charged) {
        step = 44.0f * (1.0f / 50.0f);
    }
    CopyVec3(&oldPos, &moby->pos);
    AddScaled(&moby->pos, (VEC3 *)&moby->up, step * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv());

    lifetime = 5.0f;
    if (state->charged) {
        lifetime = 1.0f;
    }
    moby->age += 1.0f / 25.0f;
    if (moby->age >= lifetime) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }

    if (!state->charged && !(unsigned char)IsNearlyEqual(MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(&hit, &info, &moby->pos, 0.5f, 0x28, 0, 0, 0, 1), 0.5f)) {
        if (info.kind == 2) {
            if (info.moby == state->owner) {
                return;
            }
            if (ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(info.moby, 0x90E3328E, 0x71BA22D5, (VEC3 *)&moby->up, &moby->pos, moby) == 5) {
                return;
            }
        }
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L23_00340798, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    if (!state->charged && SphereTouchesMoby(&moby->pos, 0.5f, g_pActivePlayer->moby)) {
        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(g_pActivePlayer->moby, 0x90E3328E, 0x71BA22D5, (VEC3 *)&moby->up, &moby->pos, moby);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L23_00340798, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }

    for (i = 0; i < 5; i++) {
        GENPAR_PointVolume volume;
        VEC3 center;
        VEC3 offset;
        float t, c, s;
        int kind;

        t = (float)i * 0.2f;
        center.x = (moby->pos.x - oldPos.x) * t + oldPos.x;
        center.y = (moby->pos.y - oldPos.y) * t + oldPos.y;
        center.z = (moby->pos.z - oldPos.z) * t + oldPos.z;
        /* turn the trails by 0.2 radians */
        s = state->trailSin;
        c = state->trailCos;
        state->trailSin = s * 0.980066597f - c * 0.198669329f;
        state->trailCos = c * 0.980066597f + s * 0.198669329f;
        SetScaled(&offset, (VEC3 *)&moby->forward, state->trailCos);
        AddScaled(&offset, (VEC3 *)&moby->right, state->trailSin);

        kind = state->charged != 0;
        SetPointAlong(&volume.center, &center, &offset, 0.2f);
        GENPAR_ForceGateTrailEmit__FiPC27GENPAR_ForceGateTrailConfigPC18GENPAR_PointVolumeiff(D_L23_0020C764.system, &D_L23_0020C770[kind], &volume, 1, 0.0f, 0.0f);
        SetPointAlong(&volume.center, &center, &offset, -0.2f);
        GENPAR_ForceGateTrailEmit__FiPC27GENPAR_ForceGateTrailConfigPC18GENPAR_PointVolumeiff(D_L23_0020C764.system, &D_L23_0020C770[kind], &volume, 1, 0.0f, 0.0f);
        CopyVec3(&volume.center, &center);
        GENPAR_UVColorRotEmit__FiPC23GENPAR_UVColorRotConfigPC18GENPAR_PointVolumeiff(D_L23_0020C768.system, &D_L23_0020C7B0[kind], &volume, 1, 0.0f, 0.0f);
    }
}
