/* EmitParticles__FiPC14InkBlobEmitteriff -- 1888 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a row of ink blobs that leave the emitter one after the other, each one
 * moved ahead to where it should be at its own age.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct InkBlobConfig {
    float minTilt;                          /* 0x00 */
    float maxTilt;                          /* 0x04 */
    float minSize;                          /* 0x08 */
    float maxSize;                          /* 0x0C */
    float field_10;                         /* 0x10: ends of a second random range */
    float field_14;                         /* 0x14 */
    float spread;                           /* 0x18 */
    float gravity;                          /* 0x1C */
    unsigned int color0;                    /* 0x20 */
    unsigned int color1;                    /* 0x24 */
} InkBlobConfig;

typedef struct InkBlobEmitter {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    VEC3 side;                              /* 0x18 */
    const InkBlobConfig *config;            /* 0x24 */
} InkBlobEmitter;

typedef struct InkBlobParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float field_20;                         /* 0x20 */
    float floorY;                           /* 0x24 */
    float spinCosine, spinSine;             /* 0x28 */
    float tiltCosine, tiltSine;             /* 0x30 */
    float phase;                            /* 0x38: 0 to 3 */
    float field_3C;                         /* 0x3C */
    char pad_40[0x14];
    const InkBlobConfig *config;            /* 0x54 */
} InkBlobParticle;

typedef struct InkBlobCounter {
    int emitted;
} InkBlobCounter;

extern unsigned int g_frameCount;
extern InkBlobCounter D_L01_0026D0CC;       /* blobs emitted so far */
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern InkBlobParticle *PAR_Emit__FPiii(int *count, int system, int wanted);

/* rand() goes up to 2^31. */
#define RANDOM_SCALE 4.656613e-10f

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void VEC_AddScaled(VEC3 *dst, const VEC3 *a, const VEC3 *b, float scale)
{
    dst->x = a->x + b->x * scale;
    dst->y = a->y + b->y * scale;
    dst->z = a->z + b->z * scale;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void EmitParticles__FiPC14InkBlobEmitteriff(int system, const InkBlobEmitter *emitter, int wanted, float time, float timeStep)
{
    const InkBlobConfig *config = emitter->config;
    float minSize = config->minSize;
    float sizeRange = (config->maxSize - minSize) * RANDOM_SCALE;
    float min10 = config->field_10;
    float range10 = (config->field_14 - min10) * RANDOM_SCALE;
    float minSpread = -config->spread;
    float spreadRange = (config->spread + config->spread) * RANDOM_SCALE;
    float minTilt = config->minTilt;
    float tiltRange = (config->maxTilt - minTilt) * RANDOM_SCALE;
    float red = config->color0 & 0xFF;
    float green = (config->color0 >> 8) & 0xFF;
    float blue = (config->color0 >> 16) & 0xFF;
    float alpha = (config->color0 >> 24) & 0xFF;
    float red1 = config->color1 & 0xFF;
    float green1 = (config->color1 >> 8) & 0xFF;
    float blue1 = (config->color1 >> 16) & 0xFF;
    float alpha1 = (config->color1 >> 24) & 0xFF;
    float redRange = (red1 - red) * RANDOM_SCALE;
    float greenRange = (green1 - green) * RANDOM_SCALE;
    float blueRange = (blue1 - blue) * RANDOM_SCALE;
    float alphaRange = (alpha1 - alpha) * RANDOM_SCALE;
    float gravity = emitter->config->gravity;
    float startX = emitter->pos.x;
    float startY = emitter->pos.y;
    float startZ = emitter->pos.z;
    int phase = 4 - (g_frameCount & 3);
    float age = time;
    int count;

    rand();
    while (wanted > 0) {
        InkBlobParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        InkBlobParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float sizeRandom = rand();
            float random10 = rand();
            float spreadRandom = rand();
            float tiltRandom = rand();
            float spinRandom = rand();
            float colorRandom = rand();
            float signRandom = rand();
            float size = minSize + sizeRange * sizeRandom;
            float value10 = min10 + range10 * random10;
            float spread = minSpread + spreadRange * spreadRandom;
            float tilt = minTilt + tiltRange * tiltRandom;
            float spin = spinRandom * (6.2831855f * RANDOM_SCALE) + -3.1415927f;
            float spinCosine, spinSine, tiltCosine, tiltSine;
            unsigned int color;

            if (signRandom < 1073741824.0f) {
                tilt = -tilt;
            }
            color = (int)(alpha + colorRandom * alphaRange) << 24;
            color |= (int)(blue + colorRandom * blueRange) << 16;
            color |= (int)(green + colorRandom * greenRange) << 8;
            color |= (int)(red + colorRandom * redRange);
            p->color = color;
            spinCosine = cosf(spin);
            spinSine = SinFromCos(spin, spinCosine);
            p->spinCosine = spinCosine;
            p->spinSine = spinSine;
            tiltCosine = cosf(tilt);
            tiltSine = SinFromCos(tilt, tiltCosine);
            p->tiltSine = tiltSine;
            p->tiltCosine = tiltCosine;
            SetVec3(&p->pos, startX, startY, startZ);
            VEC_AddScaled(&p->vel, &emitter->vel, &emitter->side, spread);
            VEC_AddScaled(&p->pos, &p->pos, &p->vel, age);
            p->pos.y += gravity * 0.5f * (age * age);
            p->size = size;
            p->field_20 = value10;
            p->field_3C = 2.0f;
            p->phase = (phase + D_L01_0026D0CC.emitted) % 4;
            p->floorY = startY + -20.0f;
            p->config = config;
            D_L01_0026D0CC.emitted++;
            age += timeStep;
        }
        wanted -= count;
    }
}
