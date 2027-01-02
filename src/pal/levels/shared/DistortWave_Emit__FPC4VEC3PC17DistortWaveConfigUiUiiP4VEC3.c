/* DistortWave_Emit__FPC4VEC3PC17DistortWaveConfigUiUiiP4VEC3 -- 432 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits one distortion wave above a point, with a random life, size, width and
 * strength. The wave can follow a point.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct DistortWaveConfig {
    float minLife, maxLife;         /* 0x00 */
    float minSize, maxSize;         /* 0x08 */
    float minWidth, maxWidth;       /* 0x10 */
    char pad_18[0x10];
    float minStrength, maxStrength; /* 0x28 */
    int unk_30;
    float height;                   /* 0x34 */
} DistortWaveConfig;

typedef struct DistortWaveParticle {
    float time;                     /* 0x00 */
    float rate;                     /* 0x04 */
    float size;                     /* 0x08 */
    float width;                    /* 0x0C */
    float strength;                 /* 0x10 */
    unsigned int unk_14;
    unsigned int unk_18;
    VEC3 pos;                       /* 0x1C */
    VEC3 *follow;                   /* 0x28 */
    const DistortWaveConfig *config; /* 0x2C */
} DistortWaveParticle;

extern DistortWaveParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int rand(void);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

void DistortWave_Emit__FPC4VEC3PC17DistortWaveConfigUiUiiP4VEC3(const VEC3 *pos, const DistortWaveConfig *config, unsigned int arg2, unsigned int arg3, int system, VEC3 *follow)
{
    int count = 0;
    DistortWaveParticle *p = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        p->width = RandomRange(config->minWidth, config->maxWidth);
        p->time = 0.0f;
        p->rate = 1.0f / (RandomRange(config->minLife, config->maxLife) * 25.0f);
        p->config = config;
        CopyVec3(&p->pos, pos);
        p->pos.y += config->height;
        p->follow = follow;
        p->size = RandomRange(config->minSize, config->maxSize);
        p->strength = RandomRange(config->minStrength, config->maxStrength);
        p->unk_14 = arg2;
        p->unk_18 = arg3;
    }
}
