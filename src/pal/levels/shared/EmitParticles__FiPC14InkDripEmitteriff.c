/* EmitParticles__FiPC14InkDripEmitteriff -- 2164 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws drops of ink inside a cone around the direction of the emitter. The
 * place where each drop lands is worked out at once from its parabola.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    char pad_0C[4];
    void *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

typedef struct InkDripConfig {
    float minTilt;                          /* 0x00 */
    float maxTilt;                          /* 0x04 */
    float minSize;                          /* 0x08 */
    float maxSize;                          /* 0x0C */
    float gravity;                          /* 0x10 */
    float minSpread;                        /* 0x14 */
    float maxSpread;                        /* 0x18 */
    float minSpeed;                         /* 0x1C */
    float maxSpeed;                         /* 0x20 */
    unsigned int color0;                    /* 0x24 */
    unsigned int color1;                    /* 0x28 */
} InkDripConfig;

typedef struct InkDripEmitter {
    VEC3 pos;                               /* 0x00 */
    VEC3 dir;                               /* 0x0C */
    int unk_18;                             /* 0x18: passed to the collision test */
    int unk_1C;                             /* 0x1C: passed to the collision test */
    const InkDripConfig *config;            /* 0x20 */
} InkDripEmitter;

typedef struct InkDripParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float spinCosine, spinSine;             /* 0x20 */
    float tiltCosine, tiltSine;             /* 0x28 */
    float landTime;                         /* 0x30 */
    float time;                             /* 0x34 */
    VEC3 normal;                            /* 0x38: x is 2 when nothing is hit */
    const InkDripConfig *config;            /* 0x44 */
} InkDripParticle;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern InkDripParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(float *time, VEC3 *hit,
    CollSurfaceInfo *surface, const VEC3 *pos, const VEC3 *vel, const VEC3 *accel, float radius, float maxTime,
    int unk_18, int unk_1C);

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

static __inline__ void VEC_ScaleTo(VEC3 *dst, const VEC3 *src, float scale)
{
    dst->x = scale * src->x;
    dst->y = scale * src->y;
    dst->z = scale * src->z;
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

void EmitParticles__FiPC14InkDripEmitteriff(int system, const InkDripEmitter *emitter, int wanted, float time, float timeStep)
{
    const InkDripConfig *config = emitter->config;
    float minSize = config->minSize;
    float sizeRange = (config->maxSize - minSize) * RANDOM_SCALE;
    float minSpeed = config->minSpeed;
    float speedRange = (config->maxSpeed - minSpeed) * RANDOM_SCALE;
    float minSpread = config->minSpread;
    float spreadRange = (config->maxSpread - minSpread) * RANDOM_SCALE;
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
    VEC3 accel;
    VEC3 fall = { 0.0f, gravity, 0.0f };
    float startX = emitter->pos.x;
    float startY = emitter->pos.y;
    float startZ = emitter->pos.z;
    VEC3 up, left;
    int count;

    accel = fall;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&up, &left, &emitter->dir);
    rand();
    while (wanted > 0) {
        InkDripParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        InkDripParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float sizeRandom = rand();
            float speedRandom = rand();
            float spreadRandom = rand();
            float tiltRandom = rand();
            float spinRandom = rand();
            float turnRandom = rand();
            float colorRandom = rand();
            float signRandom = rand();
            float size = minSize + sizeRange * sizeRandom;
            float speed = minSpeed + speedRange * speedRandom;
            float spread = minSpread + spreadRange * spreadRandom;
            float tilt = minTilt + tiltRange * tiltRandom;
            float spin = spinRandom * (6.2831855f * RANDOM_SCALE) + -3.1415927f;
            float turn = turnRandom * (6.2831855f * RANDOM_SCALE) + -3.1415927f;
            float spinCosine, spinSine, tiltCosine, tiltSine;
            float turnCosine, turnSine, spreadCosine, spreadSine;
            float sideX, sideY, sideZ;
            float maxTime, landTime;
            unsigned int color;
            VEC3 side, hit;
            CollSurfaceInfo surface;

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
            p->tiltCosine = tiltCosine;
            p->tiltSine = tiltSine;
            turnCosine = cosf(turn);
            turnSine = SinFromCos(turn, turnCosine);
            sideX = turnCosine * left.x;
            sideY = turnCosine * left.y;
            sideZ = turnCosine * left.z;
            SetVec3(&side, sideX + up.x * turnSine, sideY + up.y * turnSine, sideZ + up.z * turnSine);
            spreadCosine = cosf(spread);
            spreadSine = SinFromCos(spread, spreadCosine);
            VEC_ScaleTo(&p->vel, &emitter->dir, spreadCosine * speed);
            VEC_AddScaled(&p->vel, &p->vel, &side, spreadSine * speed);
            p->size = size;
            SetVec3(&p->pos, startX, startY, startZ);
            p->config = config;
            p->time = 0.0f;
            if (p->vel.y > 0.0f) {
                float riseTime = p->vel.y / -gravity;

                maxTime = riseTime * 3.0f;
            } else {
                maxTime = 25.0f;
            }
            if (MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(&landTime, &hit, &surface,
                    &p->pos, &p->vel, &accel, size, maxTime, emitter->unk_18, emitter->unk_1C)) {
                p->landTime = landTime;
                p->normal.x = surface.normal.x;
                p->normal.y = surface.normal.y;
                p->normal.z = surface.normal.z;
            } else {
                p->landTime = maxTime;
                p->normal.x = 2.0f;
            }
        }
        wanted -= count;
    }
}
