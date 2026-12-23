/* OperaSandbag_Explode__FP4Moby -- 1064 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts a sandbag: hurts the mobys and the player around it, throws smoke and twenty
 * bits of sand in random directions, plays its sound and removes it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                   /* 0x030 */
    char pad_03C[0x268];
    unsigned int target;        /* 0x2A4 */
} PLAYER;

typedef struct FIRESMOKE_SphereEmitter {
    VEC3 center;                /* 0x00 */
    float radiusMin;            /* 0x0C */
    float radiusMax;            /* 0x10 */
    const void *config;         /* 0x14 */
    const void *motion;         /* 0x18 */
} FIRESMOKE_SphereEmitter;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                /* 0x00 */
    float minRadius;            /* 0x0C */
    float maxRadius;            /* 0x10 */
    float radiusStep;           /* 0x14 */
} GENPAR_SphereVolume;

typedef struct SandEmitter {
    const void *config;         /* 0x00 */
    const GENPAR_SphereVolume *volume; /* 0x04 */
    const VEC3 *velocity;       /* 0x08 */
} SandEmitter;

typedef struct SoundHandle {
    unsigned int value;
} SoundHandle;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_DownVector;
extern const VEC3 D_L18_0024B270;
extern const float D_L18_0024D0B0[2];
extern const char D_L18_0024D0C0[];
extern const char D_L18_0024D0F8[];
extern const char D_L18_00214478[];
extern int D_L18_0034D580;
extern int D_L18_0034D584;
extern SoundHandle D_L18_0034B000;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float radius, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void OperaTicketManager_NotifySandbagExploded__FPP4MobyUi(Moby **mobys, unsigned int count);
extern void ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *moby, unsigned int enemy, unsigned int attack, const VEC3 *dir, const VEC3 *pos, Moby *source);
extern void ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(unsigned int target, unsigned int enemy, unsigned int attack, const VEC3 *dir, const VEC3 *pos, Moby *source);
extern void FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(int system, const FIRESMOKE_SphereEmitter *emitter, int count, float time, float timeStep);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system, const void *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int count, float time, float timeStep);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int positional, float distance, unsigned char flags, int loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float s)
{
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static __inline__ float DistanceSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float RandScaled(float scale)
{
    return rand() * scale;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

/* Sine of an angle in [-pi, pi] from its cosine. */
static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    out->z = RandScaled(2.0f / 2147483648.0f) - 1.0f;
    angle = RandScaled(6.28318548f / 2147483648.0f) - 3.14159274f;
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void EmitSand(int system, const SandEmitter *emitter, int count, float time, float timeStep)
{
    GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(system, emitter->config, emitter->volume, emitter->velocity, count, time, timeStep);
}

void OperaSandbag_Explode__FP4Moby(Moby *self)
{
    Moby *mobys[16];
    VEC3 direction;
    VEC3 pos;
    FIRESMOKE_SphereEmitter smoke;
    VEC3 velocity;
    GENPAR_SphereVolume volume;
    SandEmitter sand;
    unsigned int count;
    unsigned int i;
    int n;

    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(mobys, 16, &self->pos, 7.0f, 0x29, 1, 2, 1);
    OperaTicketManager_NotifySandbagExploded__FPP4MobyUi(mobys, count);
    direction = D_L18_0024B270;
    for (i = 0; i < count; i++) {
        if (mobys[i] != 0) {
            ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(mobys[i], 0xD7D4A4D5, 0xD7D4A4D5, &direction, &self->pos, self);
        }
    }

    if (DistanceSqXZ(&g_pActivePlayer->pos, &self->pos) <= 36.0f) {
        ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(g_pActivePlayer->target, 0xD7D4A4D5, 0x8D506644, &G_DownVector, &self->pos, self);
    }

    Copy(&pos, &self->pos);
    pos.y += 3.0f;
    Copy(&smoke.center, &pos);
    smoke.radiusMin = 0.0f;
    smoke.radiusMax = 0.0f;
    smoke.motion = D_L18_0024D0F8;
    smoke.config = D_L18_0024D0C0;
    FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(D_L18_0034D580, &smoke, 7, 0.0f, 0.0f);

    Copy(&volume.center, &pos);
    volume.minRadius = 0.0f;
    volume.maxRadius = 1.0f;
    volume.radiusStep = 1.0f / 2147483648.0f;
    sand.config = D_L18_00214478;
    sand.volume = &volume;
    sand.velocity = &velocity;
    for (n = 0; n < 20; n++) {
        RandomDirection(&velocity);
        Scale(&velocity, &velocity, RandRange(D_L18_0024D0B0[0], D_L18_0024D0B0[1]));
        EmitSand(D_L18_0034D584, &sand, 1, 0.0f, 0.0f);
    }

    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L18_0034B000, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
