/* SmokeBomb_Explode__FP4Moby -- 364 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Makes a smoke bomb go off: plays its sound, shows the flash and a few streaks
 * that fly upwards, and switches the bomb to pouring out smoke.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;
typedef struct STREAK_Config STREAK_Config;
typedef struct FlashConfig FlashConfig;

typedef struct STREAK_ConeEmitter {
    VEC3 center;                    /* 0x00 */
    float radius0;                  /* 0x0C */
    float radius1;                  /* 0x10 */
    VEC3 axis;                      /* 0x14 */
    float minCosine;                /* 0x20 */
    const STREAK_Config *config;    /* 0x24 */
} STREAK_ConeEmitter;

typedef struct FlashParticle {
    float life;                     /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    const FlashConfig *config;      /* 0x10 */
} FlashParticle;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x2A];
    float life;                     /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern int D_L01_0026C9D8;
extern int D_L01_0026C9E0;
extern const FlashConfig D_L01_0026CA38;
extern const STREAK_Config D_L01_002ADCD0;
extern const SOUND_ASSET_HANDLE *CLANK_GetSound__F10ClankSound(int sound);

extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int loop, float a, float b, float c);

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int rand(void);

extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const STREAK_ConeEmitter *emitter, int wanted,
    float age, float step);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void EmitFlash(int system, const VEC3 *pos, const FlashConfig *config, float life)
{
    int count;
    FlashParticle *particle = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        particle->life = life;
        particle->pos = *pos;
        particle->config = config;
    }
}

static __inline__ void PlaySound(int sound, const VEC3 *pos, float volume)
{
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(CLANK_GetSound__F10ClankSound(sound), pos,
        volume, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}

static __inline__ int RandomInt(int range)
{
    return rand() % range;
}

void SmokeBomb_Explode__FP4Moby(Moby *self)
{
    STREAK_ConeEmitter emitter;
    float volume = 1.0f;

    self->life = 6.0f;
    PlaySound(2, &self->pos, volume);
    EmitFlash(D_L01_0026C9D8, &self->pos, &D_L01_0026CA38, 1.0f);
    Copy(&emitter.center, &self->pos);
    emitter.radius0 = 0.0f;
    emitter.radius1 = 0.1f;
    Copy(&emitter.axis, &G_UpVector);
    emitter.minCosine = 0.1f;
    emitter.config = &D_L01_002ADCD0;
    EmitParticles__FiPC18STREAK_ConeEmitteriff(D_L01_0026C9E0, &emitter, RandomInt(2) + 6, 0.0f, 1.0f / 25.0f);
    self->mode = 2;
}
