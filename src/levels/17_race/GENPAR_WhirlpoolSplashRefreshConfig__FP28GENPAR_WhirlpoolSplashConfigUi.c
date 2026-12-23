/* GENPAR_WhirlpoolSplashRefreshConfig__FP28GENPAR_WhirlpoolSplashConfigUi -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the derived fields of a particle configuration: the decay rate, the
 * scales that map a random integer to each range, and the colour split into rgb
 * and alpha. The second routine moves every particle of a list of blocks by an
 * offset.
 *
 * Adapted from rac-sac-decomp src/levels/27_qwarkdam/GENPAR_DamSprayRefreshConfig__FP21GENPAR_DamSprayConfigUi.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Particle {
    int field_00;
    VEC3 pos;                   /* 0x04 */
    char pad_10[0x24];
} Particle;

typedef struct ParticleBlock {
    struct ParticleBlock *prev;
    struct ParticleBlock *next; /* 0x04 */
    Particle *particles;        /* 0x08 */
    unsigned short first;       /* 0x0C */
    unsigned short count;       /* 0x0E */
} ParticleBlock;

typedef struct GENPAR_WhirlpoolSplashConfig {
    float life;                 /* 0x00 */
    float minSize;              /* 0x04 */
    float maxSize;              /* 0x08 */
    char pad_0C[4];
    unsigned int color;         /* 0x10 */
    char pad_14[4];
    float minSpeed;             /* 0x18 */
    float maxSpeed;             /* 0x1C */
    float minPitch;             /* 0x20 */
    float maxPitch;             /* 0x24 */
    char pad_28[4];
    float decay;                /* 0x2C */
    float sizeScale;            /* 0x30 */
    unsigned int rgb;           /* 0x34 */
    float alpha;                /* 0x38 */
    float speedScale;           /* 0x3C */
    float pitchScale;           /* 0x40 */
} GENPAR_WhirlpoolSplashConfig;

#define RANDOM_SCALE 4.6566128730773926e-10f

void GENPAR_WhirlpoolSplashRefreshConfig__FP28GENPAR_WhirlpoolSplashConfigUi(GENPAR_WhirlpoolSplashConfig *cfg, unsigned int unused)
{
    unsigned int color;
    unsigned int alpha;

    cfg->decay = 1.0f / cfg->life;
    cfg->sizeScale = (cfg->maxSize - cfg->minSize) * RANDOM_SCALE;
    color = cfg->color;
    cfg->rgb = color & 0x00FFFFFFu;
    alpha = (color >> 24) & 0xFFu;
    cfg->alpha = (float)alpha;
    cfg->speedScale = (cfg->maxSpeed - cfg->minSpeed) * RANDOM_SCALE;
    cfg->pitchScale = (cfg->maxPitch - cfg->minPitch) * RANDOM_SCALE;
}

static __inline__ void AddVector(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void func_L17_0EEC28(ParticleBlock *list, const VEC3 *offset)
{
    ParticleBlock *block;

    for (block = list->next; block != list; block = block->next) {
        Particle *particle = &block->particles[block->first];
        Particle *end = particle + block->count;

        do {
            AddVector(&particle->pos, offset);
            particle++;
        } while (particle != end);
    }
}
