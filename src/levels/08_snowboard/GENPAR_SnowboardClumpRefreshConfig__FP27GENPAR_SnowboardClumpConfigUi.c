/* GENPAR_SnowboardClumpRefreshConfig__FP27GENPAR_SnowboardClumpConfigUi -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Recomputes the derived fields of the snowboard clump configuration: the decay rate and the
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

typedef struct GENPAR_SnowboardClumpConfig {
    float life;                 /* 0x00 */
    float minSize;              /* 0x04 */
    float maxSize;              /* 0x08 */
    char pad_0C[8];
    float minSpeed;             /* 0x14 */
    float maxSpeed;             /* 0x18 */
    char pad_1C[0xC];
    float decay;                /* 0x28 */
    float sizeScale;            /* 0x2C */
    float speedScale;           /* 0x30 */
} GENPAR_SnowboardClumpConfig;

#define RANDOM_SCALE 4.6566128730773926e-10f

void GENPAR_SnowboardClumpRefreshConfig__FP27GENPAR_SnowboardClumpConfigUi(GENPAR_SnowboardClumpConfig *cfg, unsigned int unused)
{
    cfg->decay = 1.0f / cfg->life;
    cfg->sizeScale = (cfg->maxSize - cfg->minSize) * RANDOM_SCALE;
    cfg->speedScale = (cfg->maxSpeed - cfg->minSpeed) * RANDOM_SCALE;
}

static __inline__ void AddVector(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void func_L08_0E57D8(ParticleBlock *list, const VEC3 *offset)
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
