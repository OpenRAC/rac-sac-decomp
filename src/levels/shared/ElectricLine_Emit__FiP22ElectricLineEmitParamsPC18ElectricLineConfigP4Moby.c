/* ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one electric arc between two points, with a random lifetime and random
 * limits taken from its configuration.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct ElectricLineConfig {
    float width;                            /* 0x00 */
    float minLife;                          /* 0x04 */
    float maxLife;                          /* 0x08 */
    float minUnk_1C;                        /* 0x0C */
    float maxUnk_1C;                        /* 0x10 */
    float minUnk_20;                        /* 0x14 */
    float maxUnk_20;                        /* 0x18 */
} ElectricLineConfig;

/* One arc. */
typedef struct ElectricLineEmitParams {
    VEC3 end;                               /* 0x00 */
    VEC3 start;                             /* 0x0C */
    float scale;                            /* 0x18 */
} ElectricLineEmitParams;

typedef struct ElectricLineParticle {
    VEC3 end;                               /* 0x00 */
    VEC3 start;                             /* 0x0C */
    float life;                             /* 0x18 */
    float unk_1C;                           /* 0x1C */
    float unk_20;                           /* 0x20 */
    float unk_24;                           /* 0x24 */
    float width;                            /* 0x28 */
    Moby *moby;                             /* 0x2C */
    unsigned int color;                     /* 0x30 */
    const ElectricLineConfig *config;       /* 0x34 */
    unsigned char unk_38;                   /* 0x38 */
} ElectricLineParticle;

extern int rand(void);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(int system, ElectricLineEmitParams *params, const ElectricLineConfig *config, Moby *moby)
{
    int count = 0;
    ElectricLineParticle *particle = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        particle->end.x = params->end.x;
        particle->end.y = params->end.y;
        particle->end.z = params->end.z;
        particle->start.x = params->start.x;
        particle->start.y = params->start.y;
        particle->start.z = params->start.z;
        particle->unk_24 = 0.0f;
        particle->unk_1C = RandomRange(config->minUnk_1C, config->maxUnk_1C);
        particle->unk_20 = -RandomRange(config->minUnk_20, config->maxUnk_20);
        particle->width = config->width * params->scale;
        particle->life = RandomRange(config->minLife, config->maxLife);
        particle->moby = moby;
        particle->color = 0xFFFFFFFF;
        particle->config = config;
        particle->unk_38 = 0;
    }
}
