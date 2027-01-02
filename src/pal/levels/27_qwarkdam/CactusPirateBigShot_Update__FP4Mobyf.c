/* CactusPirateBigShot_Update__FP4Mobyf -- 984 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the pirate's big shot forward, damages what it hits and destroys it,
 * and leaves a trail of particles along the distance covered this frame.
 *
 * Adapted from rac-sac-decomp src/levels/23_qwark/PirateCannonShot_Update__FP4Mobyf.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 MATRIX4;

typedef struct CollPrims {
    unsigned char count;            /* 0x00 */
    char pad_01[3];
    void *prims;                    /* 0x04 */
} CollPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    CollPrims *prims;               /* 0x10 */
    void *mesh;                     /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct BigShotState {
    char pad_00[8];
    Moby *owner;                    /* 0x08 */
    char pad_0C[8];
    unsigned int enemy;             /* 0x14 */
} BigShotState;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct SOUND_ASSET_HANDLE {
    int id;                         /* 0x00 */
    int bank;                       /* 0x04 */
    int unk_08;                     /* 0x08 */
} SOUND_ASSET_HANDLE;

extern PLAYER *g_pActivePlayer;
extern const SOUND_ASSET_HANDLE D_L27_00340F80;
extern int D_L27_0020B670;
extern int D_L27_0020B674;
extern char D_L27_0020B678[];
extern char D_L27_0020B6A8[];

extern float MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *out, CollSurfaceInfo *info, const VEC3 *pos, float radius, int a, int b, int c,
    unsigned int d, int e);
extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
    const VEC3 *pos, float radius, const void *prims, int count, const MATRIX4 *matrix);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
    const VEC3 *pos, float radius, const void *mesh, const MATRIX4 *matrix);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b,
    float c, float d);
extern void ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *target, unsigned int enemy,
                                                          unsigned int attack, VEC3 *direction,
                                                          VEC3 *position, Moby *source);
extern void GENPAR_UVColorRotEmit__FiPC23GENPAR_UVColorRotConfigPC18GENPAR_PointVolumeiff(
    int system, const void *config, const VEC3 *volume, int count, float a, float b);

static __inline__ void SetVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *a, const VEC3 *b, float scale)
{
    a->x += b->x * scale;
    a->y += b->y * scale;
    a->z += b->z * scale;
}

static __inline__ void MakeVec(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ int IsNear(float a, float b, float epsilon)
{
    int near = __builtin_fabsf(a - b) <= epsilon;

    return (unsigned char)near;
}

/* Tests a sphere against the collision primitives of a moby, or its mesh when it has none. */
static __inline__ int TestSphereWithMoby(const VEC3 *pos, float radius, const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned char hit;

    if (form->prims != 0)
        hit = MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
            pos, radius, form->prims->prims, form->prims->count, (const MATRIX4 *)moby);
    else
        hit = COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(
            pos, radius, form->mesh, (const MATRIX4 *)moby);
    return hit;
}

void CactusPirateBigShot_Update__FP4Mobyf(Moby *self, float dt)
{
    BigShotState *state = self->state;
    float speed = 13.0f * (1.0f / 25.0f);
    VEC3 start;
    VEC3 hit;
    CollSurfaceInfo info;
    VEC3 point;
    unsigned int i;

    SetVec(&start, &self->pos);
    AddScaled(&self->pos, &self->forward, speed * MobyUtil_GetEnemyProjectileSpeedCoefficient__Fv());
    self->timer += 1.0f / 25.0f;
    if (self->timer >= 5.0f)
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);

    if (!IsNear(MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
                    &hit, &info, &self->pos, 0.5f, 0x28, 0, 0, 0, 1),
                0.5f, 0.00001f)) {
        if (info.kind == 2) {
            if (info.moby == state->owner)
                return;
            if (info.moby->type->id == 0x3717E735)
                return;
            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L27_00340F80, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(info.moby, state->enemy, 0x83A60425,
                                                          &self->forward, &self->pos, self);
        }
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }

    if (TestSphereWithMoby(&self->pos, 0.5f, g_pActivePlayer->moby)) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L27_00340F80, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(g_pActivePlayer->moby, state->enemy, 0x83A60425,
                                                      &self->forward, &self->pos, self);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }

    for (i = 0; i < 3; i++) {
        float t = i * 0.333333343f;

        MakeVec(&point, (self->pos.x - start.x) * t + start.x, (self->pos.y - start.y) * t + start.y,
                (self->pos.z - start.z) * t + start.z);
        GENPAR_UVColorRotEmit__FiPC23GENPAR_UVColorRotConfigPC18GENPAR_PointVolumeiff(
            D_L27_0020B670, D_L27_0020B678, &point, 1, 0.0f, 0.0f);
        GENPAR_UVColorRotEmit__FiPC23GENPAR_UVColorRotConfigPC18GENPAR_PointVolumeiff(
            D_L27_0020B674, D_L27_0020B6A8, &point, 1, 0.0f, 0.0f);
    }
}
