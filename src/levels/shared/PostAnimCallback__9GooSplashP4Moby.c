/* PostAnimCallback__9GooSplashP4Moby -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the two layers of dust of a goo splash, at its moby when it has one and
 * otherwise at its own position, which drifts with its velocity.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct DustConfig {
    float minSize;              /* 0x00 */
    float maxSize;              /* 0x04 */
    float minGrowth;            /* 0x08 */
    float maxGrowth;            /* 0x0C */
    int field_10[6];            /* 0x10 */
    unsigned int color;         /* 0x28 */
    int field_2C[3];            /* 0x2C */
} DustConfig;

typedef struct DUST_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
    float field_0C;             /* 0x0C */
    float field_10;             /* 0x10 */
    float field_14;             /* 0x14 */
    float field_18;             /* 0x18 */
    const DustConfig *config;   /* 0x1C */
} DUST_SphereEmitter;

typedef struct GooSplashParams {
    unsigned int color;         /* 0x00 */
    unsigned int highlight;     /* 0x04 */
    int unk_08;
    float scale;                /* 0x0C */
} GooSplashParams;

typedef struct GooSplash {
    char pad_00[0xC];
    const GooSplashParams *params; /* 0x0C */
    float emission;             /* 0x10 */
    float highlightEmission;    /* 0x14 */
    char pad_18[0x20];
    VEC4 velocity;              /* 0x38 */
    VEC4 pos;                   /* 0x48 */
    unsigned char moving;       /* 0x58 */
} GooSplash;

extern int D_L03_00296D88;              /* splash particle system */
extern int D_L03_00296D8C;              /* highlight particle system */
extern const DustConfig D_L03_00296D98;
extern const DustConfig D_L03_00296DD0;

extern float floorf(float x);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *emitter, int count, float first, float step);

/* Emits the whole particles that are due and keeps the fraction. */
static __inline__ void EmitAtRate(int system, const DUST_SphereEmitter *emitter, float *emission, float rate, float minimum)
{
    float before = *emission;
    float step = 1.0f / rate;
    float total = before + rate;
    float count = floorf(total);

    if (count > minimum) {
        EmitParticles__FiPC18DUST_SphereEmitteriff(system, emitter, (int)count, (1.0f - before) * step, step);
        *emission = total - count;
    } else {
        *emission = total;
    }
}

static __inline__ void CopyVec(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void ScaleConfig(DustConfig *config, const GooSplashParams *params)
{
    config->maxSize *= params->scale;
    config->minSize *= params->scale;
    config->maxGrowth *= params->scale;
    config->minGrowth *= params->scale;
}

void PostAnimCallback__9GooSplashP4Moby(GooSplash *self, Moby *moby)
{
    DUST_SphereEmitter emitter;
    DustConfig config;

    if (moby) {
        CopyVec(&emitter.pos, &moby->pos);
    } else {
        if (self->moving)
            AddScaled(&self->pos, &self->velocity, 0.5f);
        CopyVec(&emitter.pos, &self->pos);
    }
    emitter.pos.y += 0.53f;
    emitter.field_0C = 0.3f;
    emitter.field_10 = 0.0f;
    emitter.field_18 = 1.0f;
    emitter.field_14 = 0.5f;

    config = D_L03_00296D98;
    config.color = self->params->color;
    ScaleConfig(&config, self->params);
    emitter.config = &config;
    EmitAtRate(D_L03_00296D88, &emitter, &self->emission, 1.5f, 0.0f);

    emitter.field_14 = 0.8f;
    config = D_L03_00296DD0;
    config.color = self->params->highlight;
    ScaleConfig(&config, self->params);
    emitter.config = &config;
    EmitAtRate(D_L03_00296D8C, &emitter, &self->highlightEmission, 1.5f, 0.0f);
}
