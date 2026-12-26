/* EmitParticles__FiPC18InkBlobConeEmitteriff -- 2260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits ink blobs from a cone over the time step: random size, tilt, spin, direction,
 * speed and colour inside the ranges of the emitter, each blob moved forward by its age.
 */

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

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

typedef struct InkBlobConeEmitter {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axis;                              /* 0x18 */
    VEC3 pos;                               /* 0x24 */
    float minSpeed;                         /* 0x30 */
    float maxSpeed;                         /* 0x34 */
    float minCone;                          /* 0x38 */
    float maxCone;                          /* 0x3C */
    const InkBlobConfig *config;            /* 0x40 */
} InkBlobConeEmitter;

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

/* Blobs emitted so far. */
extern InkBlobCounter D_L01_0026D0CC;

/* Goes up to 2^31. */
extern int rand(void);

extern float cosf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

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

static __inline__ void VEC_Scale(VEC3 *dst, const VEC3 *v, float scale)
{
    dst->x = scale * v->x;
    dst->y = scale * v->y;
    dst->z = scale * v->z;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void EmitParticles__FiPC18InkBlobConeEmitteriff(int system, const InkBlobConeEmitter *emitter, int wanted, float time, float timeStep)
{
    const InkBlobConfig *config = emitter->config;
    float minSize = config->minSize;
    float sizeRange = (config->maxSize - minSize) * 4.656613e-10f;
    float min10 = config->field_10;
    float range10 = (config->field_14 - min10) * 4.656613e-10f;
    float minSpeed = emitter->minSpeed;
    float speedRange = (emitter->maxSpeed - minSpeed) * 4.656613e-10f;
    float minCone = emitter->minCone;
    float coneRange = (emitter->maxCone - minCone) * 4.656613e-10f;
    float minTilt = config->minTilt;
    float tiltRange = (config->maxTilt - minTilt) * 4.656613e-10f;
    float minAngle = -3.1415927f;
    float angleRange = (3.1415927f - minAngle) * 4.656613e-10f;
    float red = config->color0 & 0xFF;
    float green = (config->color0 >> 8) & 0xFF;
    float blue = (config->color0 >> 16) & 0xFF;
    float alpha = (config->color0 >> 24) & 0xFF;
    float red1 = config->color1 & 0xFF;
    float green1 = (config->color1 >> 8) & 0xFF;
    float blue1 = (config->color1 >> 16) & 0xFF;
    float alpha1 = (config->color1 >> 24) & 0xFF;
    float redRange = (red1 - red) * 4.656613e-10f;
    float greenRange = (green1 - green) * 4.656613e-10f;
    float blueRange = (blue1 - blue) * 4.656613e-10f;
    float alphaRange = (alpha1 - alpha) * 4.656613e-10f;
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
            float coneRandom = rand();
            float tiltRandom = rand();
            float spinRandom = rand();
            float aroundRandom = rand();
            float speedRandom = rand();
            float colorRandom = rand();
            float signRandom = rand();
            float size = minSize + sizeRange * sizeRandom;
            float value10 = min10 + range10 * random10;
            float cone = minCone + coneRange * coneRandom;
            float tilt = minTilt + tiltRange * tiltRandom;
            float spin = spinRandom * angleRange + minAngle;
            float around = aroundRandom * angleRange + minAngle;
            float speed = minSpeed + speedRange * speedRandom;
            float spinCosine, spinSine, tiltCosine, tiltSine;
            float aroundCosine, aroundSine, coneCosine, coneSine;
            VEC3 side;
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
            aroundCosine = cosf(around);
            aroundSine = SinFromCos(around, aroundCosine);
            VEC_Scale(&side, &emitter->axisX, aroundCosine);
            VEC_AddScaled(&side, &side, &emitter->axisY, aroundSine);
            coneCosine = cosf(cone);
            coneSine = SinFromCos(cone, coneCosine);
            VEC_Scale(&p->vel, &emitter->axis, coneCosine * speed);
            VEC_AddScaled(&p->vel, &p->vel, &side, coneSine * speed);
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
