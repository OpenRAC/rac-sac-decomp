/* GENPAR_SnowRefreshConfig__FP17GENPAR_SnowConfigUi -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the derived fields of the snow configuration: the decay rate and the
 * scales that map a random integer to each range. The second routine moves every
 * particle of a list of blocks by an offset.
 *
 * Adapted from rac-sac-decomp src/levels/27_qwarkdam/GENPAR_DamSprayRefreshConfig__FP21GENPAR_DamSprayConfigUi.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Particle {
    float life;                 /* 0x00 */
    VEC3 pos;                   /* 0x04 */
    char pad_10[0x20];
} Particle;

typedef struct ParticleBlock {
    struct ParticleBlock *prev; /* 0x00 */
    struct ParticleBlock *next; /* 0x04 */
    Particle *particles;        /* 0x08 */
    unsigned short first;       /* 0x0C */
    unsigned short count;       /* 0x0E */
} ParticleBlock;

typedef struct GENPAR_SnowConfig {
    float life;                 /* 0x00 */
    float minSize;              /* 0x04 */
    float maxSize;              /* 0x08 */
    char pad_0C[8];
    float minSpeed;             /* 0x14 */
    float maxSpeed;             /* 0x18 */
    float minPitch;             /* 0x1C */
    float maxPitch;             /* 0x20 */
    float lift;                 /* 0x24 */
    float decay;                /* 0x28 */
    float sizeScale;            /* 0x2C */
    float speedScale;           /* 0x30 */
    float pitchScale;           /* 0x34 */
} GENPAR_SnowConfig;

#define RANDOM_SCALE 4.6566128730773926e-10f

void GENPAR_SnowRefreshConfig__FP17GENPAR_SnowConfigUi(GENPAR_SnowConfig *cfg, unsigned int unused)
{
    cfg->decay = 1.0f / cfg->life;
    cfg->sizeScale = (cfg->maxSize - cfg->minSize) * RANDOM_SCALE;
    cfg->speedScale = (cfg->maxSpeed - cfg->minSpeed) * RANDOM_SCALE;
    cfg->pitchScale = (cfg->maxPitch - cfg->minPitch) * RANDOM_SCALE;
}

static __inline__ void AddVector(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void func_L08_0E4B98(ParticleBlock *list, const VEC3 *offset)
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
