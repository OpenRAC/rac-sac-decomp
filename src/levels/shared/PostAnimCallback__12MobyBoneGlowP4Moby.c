/* PostAnimCallback__12MobyBoneGlowP4Moby -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one glow particle at each bone of the animated moby and moves to the
 * next pair of colours at the interval of the configuration.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct GENPAR_MobyBoneGlowConfig {
    char pad_00[0x10];
    float unk_10;                           /* 0x10 */
    unsigned int minColor;                  /* 0x14 */
    unsigned int maxColor;                  /* 0x18 */
    char pad_1C[0x24];
} GENPAR_MobyBoneGlowConfig;

typedef struct MobyBoneGlowConfig {
    unsigned int duration;                  /* 0x00 */
    const unsigned int *minColors;          /* 0x04 */
    const unsigned int *maxColors;          /* 0x08 */
    unsigned int colorCount;                /* 0x0C */
    unsigned int colorInterval;             /* 0x10 */
    float unk_14;                           /* 0x14 */
    int unk_18;                             /* 0x18 */
    unsigned int boneCount;                 /* 0x1C, 0 for every bone */
} MobyBoneGlowConfig;

typedef struct MobyBoneGlow {
    char pad_00[0x8];
    const void *vtable;                     /* 0x08 */
    const MobyBoneGlowConfig *config;       /* 0x0C */
    GENPAR_MobyBoneGlowConfig particles;    /* 0x10 */
    unsigned int colorIndex;                /* 0x50 */
    unsigned int timeLeft;                  /* 0x54 */
    void *moby;                             /* 0x58 */
    struct MobyBoneGlow *next;              /* 0x5C */
} MobyBoneGlow;

typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

typedef struct GlowEmitter {
    const GENPAR_MobyBoneGlowConfig *config; /* 0x00 */
    const GENPAR_PointVolume *volume;       /* 0x04 */
} GlowEmitter;

extern struct { unsigned int id; } g_mbg_glowmat;
extern int D_L03_002972FC;
extern unsigned int MOBY_GetBoneCount__FPC4Moby(const void *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const void *moby, VEC3 *out, unsigned int bone, int a, int b);
extern void GENPAR_MobyBoneGlowRefreshConfig__FP25GENPAR_MobyBoneGlowConfigUi(GENPAR_MobyBoneGlowConfig *config, unsigned int material);
extern void GENPAR_MobyBoneGlowEmit__FiPC25GENPAR_MobyBoneGlowConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_MobyBoneGlowConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep);

static __inline__ void EmitGlow(int system, const GlowEmitter *emitter, int wanted, float time, float timeStep)
{
    GENPAR_MobyBoneGlowEmit__FiPC25GENPAR_MobyBoneGlowConfigPC18GENPAR_PointVolumeiff(system, emitter->config, emitter->volume, wanted, time, timeStep);
}

void PostAnimCallback__12MobyBoneGlowP4Moby(MobyBoneGlow *self, const void *moby)
{
    unsigned int total = MOBY_GetBoneCount__FPC4Moby(moby);
    unsigned int count = self->config->boneCount;
    unsigned int i;

    if (count == 0) {
        count = total;
    }
    for (i = 0; i < count; i++) {
        VEC3 pos;
        GENPAR_PointVolume volume;
        GlowEmitter emitter;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(moby, &pos, i, 1, 0);
        if (self->timeLeft % self->config->colorInterval == 0 || self->timeLeft == self->config->duration - 1) {
            self->colorIndex++;
            self->colorIndex %= self->config->colorCount;
            self->particles.minColor = self->config->minColors[self->colorIndex];
            self->particles.maxColor = self->config->maxColors[self->colorIndex];
            self->particles.unk_10 = self->config->unk_14;
            GENPAR_MobyBoneGlowRefreshConfig__FP25GENPAR_MobyBoneGlowConfigUi(&self->particles, g_mbg_glowmat.id);
        }
        volume.center.x = pos.x;
        volume.center.y = pos.y;
        volume.center.z = pos.z;
        emitter.volume = &volume;
        emitter.config = &self->particles;
        EmitGlow(D_L03_002972FC, &emitter, 1, 0.0f, 0.0f);
    }
}
