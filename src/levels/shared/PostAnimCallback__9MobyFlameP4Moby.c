/* PostAnimCallback__9MobyFlameP4Moby -- 864 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws an object that burns: emits both fires of the effect along random bones, fewer
 * as the fire burns down, and now and then drops that drip off.
 *
 * The retail code also places the drops at the last bone that burned when no fire
 * was emitted this time, where that position was never set.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct Moby Moby;
typedef struct GENPAR_MobyFlameFireConfig GENPAR_MobyFlameFireConfig;
typedef struct DRIPPYFIRE_Config DRIPPYFIRE_Config;

typedef struct MobyFlameConfig {
    unsigned int duration;                  /* 0x00 */
    float unk_04;                           /* 0x04 */
    unsigned int spreadInterval;            /* 0x08 */
    float spreadRange;                      /* 0x0C */
} MobyFlameConfig;

/* One of the two fires of an effect; -1 for no particle system. */
typedef struct MobyFlameFire {
    int system;                             /* 0x00 */
    const GENPAR_MobyFlameFireConfig *config; /* 0x04 */
    float maxRate;                          /* 0x08 */
    float minRate;                          /* 0x0C */
} MobyFlameFire;

typedef struct MobyFlameEffect {
    MobyFlameFire fires[2];                 /* 0x00 */
    int firecracker;                        /* 0x20 */
} MobyFlameEffect;

typedef struct MobyFlame {
    char pad_00[0x8];
    const void *vtable;                     /* 0x08 */
    float fireCount[2];                     /* 0x0C */
    float dripCount;                        /* 0x14 */
    float inverseDuration;                  /* 0x18 */
    unsigned int sound;                     /* 0x1C */
    int unk_20;                             /* 0x20 */
    unsigned int timeLeft;                  /* 0x24 */
    unsigned int spreadCount;               /* 0x28 */
    Moby *moby;                             /* 0x2C */
    MobyFlameConfig config;                 /* 0x30 */
    unsigned int maxSpread;                 /* 0x40 */
    const MobyFlameEffect *effect;          /* 0x44 */
} MobyFlame;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                             /* 0x00 */
    VEC3 sideB;                             /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    VEC3 center;                            /* 0x24 */
} GENPAR_RectangleVolume;

/* What the fire is made from: its settings, the area it starts in and its speed. */
typedef struct FireEmitter {
    const GENPAR_MobyFlameFireConfig *config; /* 0x00 */
    const GENPAR_RectangleVolume *volume;   /* 0x04 */
    const VEC3 *velocity;                   /* 0x08 */
} FireEmitter;

typedef struct DRIPPYFIRE_ID {
    unsigned int fire;
    unsigned int smoke;
} DRIPPYFIRE_ID;

typedef struct DRIPPYFIRE_ConeEmitter {
    MATRIX3 basis;                          /* 0x00 */
    VEC3 center;                            /* 0x24 */
    float cosMin;                           /* 0x30 */
    float radius0;                          /* 0x34 */
    float radius1;                          /* 0x38 */
    const DRIPPYFIRE_Config *config;        /* 0x3C */
    VEC3 drift;                             /* 0x40 */
    const void *parent;                     /* 0x4C */
} DRIPPYFIRE_ConeEmitter;

extern const VEC3 G_UpVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_LeftVector;
extern const VEC3 g_zeroVec3;
extern DRIPPYFIRE_ConeEmitter D_L01_0026CE10;
extern DRIPPYFIRE_ID D_L01_003B30A0;
extern int rand(void);
extern unsigned int ANIM_GetBoneCount__FPC4Moby(const Moby *moby);
extern int ANIM_GetParentBoneIndex__FPC4MobyUib(const Moby *moby, unsigned int bone, int raw);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);

extern void GENPAR_MobyFlameFireEmit__FiPC26GENPAR_MobyFlameFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(int system,
    const GENPAR_MobyFlameFireConfig *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep);

extern void EmitParticles__FG13DRIPPYFIRE_IDPC22DRIPPYFIRE_ConeEmitterPfff(unsigned long id, const DRIPPYFIRE_ConeEmitter *emitter, float *pending, float age, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void EmitFire(int system, const FireEmitter *emitter, int count, float time, float timeStep)
{
    GENPAR_MobyFlameFireEmit__FiPC26GENPAR_MobyFlameFireConfigPC22GENPAR_RectangleVolumePC4VEC3iff(
        system, emitter->config, emitter->volume, emitter->velocity, count, time, timeStep);
}

static __inline__ int RandomInt(int count)
{
    return count != 0 ? rand() % count : 0;
}

/* The identifier as the single 64-bit argument the callee receives. */
static __inline__ unsigned long PackId(DRIPPYFIRE_ID id)
{
    return ((unsigned long)id.smoke << 32) | id.fire;
}

void PostAnimCallback__9MobyFlameP4Moby(MobyFlame *self, Moby *moby)
{
    GENPAR_RectangleVolume volume;
    FireEmitter emitter;
    float left = self->timeLeft * self->inverseDuration;
    int i;

    emitter.volume = &volume;
    emitter.velocity = &g_zeroVec3;
    volume.sideA.x = 0;
    volume.sideA.y = 0;
    volume.sideA.z = 0;
    Copy(&volume.normal, &G_UpVector);
    for (i = 0; i < 2; i++) {
        const MobyFlameFire *fire = &self->effect->fires[i];

        if (fire->system != -1) {
            emitter.config = fire->config;
            self->fireCount[i] += (fire->maxRate - fire->minRate) * left + fire->minRate;
            while (self->fireCount[i] >= 1.0f) {
                VEC3 parent;
                unsigned int bone = RandomInt(ANIM_GetBoneCount__FPC4Moby(moby) - 2) + 2;

                MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &volume.center, bone, 1, 0);
                MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &parent, ANIM_GetParentBoneIndex__FPC4MobyUib(moby, bone, 0), 1, 0);
                Subtract(&volume.sideB, &parent, &volume.center);
                EmitFire(fire->system, &emitter, 1, 0.0f, 0.0f);
                self->fireCount[i] -= 1.0f;
            }
        }
    }
    if (self->config.spreadInterval != 0xFFFFFFFF) {
        Copy(&D_L01_0026CE10.basis.row[1], &G_LeftVector);
        Copy(&D_L01_0026CE10.basis.row[2], &G_UpVector);
        Copy(&D_L01_0026CE10.basis.row[0], &G_AtVector);
        Copy(&D_L01_0026CE10.center, &volume.center);
        self->dripCount += 0.25f;
        if (self->dripCount > 1.0f)
            EmitParticles__FG13DRIPPYFIRE_IDPC22DRIPPYFIRE_ConeEmitterPfff(PackId(D_L01_003B30A0), &D_L01_0026CE10, &self->dripCount, 0.5f, 0.2f);
    }
}
