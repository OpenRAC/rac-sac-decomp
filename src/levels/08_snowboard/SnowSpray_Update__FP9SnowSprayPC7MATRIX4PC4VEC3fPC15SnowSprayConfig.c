/* SnowSpray_Update__FP9SnowSprayPC7MATRIX4PC4VEC3fPC15SnowSprayConfig -- 1048 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the spray and the clumps of snow behind a board: the cone they start in
 * opens and grows with the speed, and each kind keeps the fraction of a particle
 * left over from the last frame.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct MATRIX43 { VEC3 left, up, at, pos; } MATRIX43;

typedef struct GENPAR_ConeVolume {
    MATRIX43 matrix;            /* 0x00 */
    float opening;              /* 0x30 */
    float minRadius;            /* 0x34 */
    float maxRadius;            /* 0x38 */
    float minAngle;             /* 0x3C */
    float maxAngle;             /* 0x40 */
    float radiusStep;           /* 0x44 */
    float openingStep;          /* 0x48 */
    float angleStep;            /* 0x4C */
} GENPAR_ConeVolume;

typedef struct SnowSpray {
    float sprayCount;           /* 0x00 */
    float clumpCount;           /* 0x04 */
} SnowSpray;

typedef struct SnowSprayConfig {
    VEC3 offset;                /* 0x00 */
    float fullSpeed;            /* 0x0C */
    float minSpeed;             /* 0x10 */
    float sprayRate;            /* 0x14 */
    float clumpRate;            /* 0x18 */
    float minOpening;           /* 0x1C */
    float maxOpening;           /* 0x20 */
    float minRadius;            /* 0x24 */
    float maxRadius;            /* 0x28 */
    float velocityScale;        /* 0x2C */
    const void *spray;          /* 0x30 */
    const void *clump;          /* 0x34 */
} SnowSprayConfig;

typedef struct SnowEmitter {
    const void *config;                 /* 0x00 */
    const GENPAR_ConeVolume *volume;    /* 0x04 */
    const VEC3 *velocity;               /* 0x08 */
} SnowEmitter;

extern int D_L08_001F08C8;
extern int D_L08_001F08CC;
extern float floorf(float x);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *m);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void GENPAR_SnowboardSprayEmit__FiPC27GENPAR_SnowboardSprayConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const void *config,
    const GENPAR_ConeVolume *volume, const VEC3 *velocity, int count, float start, float step);
extern void GENPAR_SnowboardClumpEmit__FiPC27GENPAR_SnowboardClumpConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system, const void *config,
    const GENPAR_ConeVolume *volume, const VEC3 *velocity, int count, float start, float step);

static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) return lo;
    if (*hi < *v) return hi;
    return v;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v) { out->x = -v->x; out->y = -v->y; out->z = -v->z; }
static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b) { out->x = a->x - b->x; out->y = a->y - b->y; out->z = a->z - b->z; }
static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s) { out->x = s * v->x; out->y = s * v->y; out->z = s * v->z; }

static __inline__ void ScaleAxes(MATRIX43 *m, float s)
{
    m->left.x *= s;
    m->left.y *= s;
    m->left.z *= s;
    m->up.x *= s;
    m->up.y *= s;
    m->up.z *= s;
    m->at.x *= s;
    m->at.y *= s;
    m->at.z *= s;
}

/* The steps turn a random number below 2^31 into a value of the range. */
static __inline__ void SetRanges(GENPAR_ConeVolume *volume, float opening, float minRadius, float maxRadius, float minAngle, float maxAngle)
{
    volume->opening = opening;
    volume->minRadius = minRadius;
    volume->maxRadius = maxRadius;
    volume->minAngle = minAngle;
    volume->maxAngle = maxAngle;
    volume->radiusStep = (maxRadius - minRadius) * (1.0f / 2147483648.0f);
    volume->openingStep = opening * (1.0f / 2147483648.0f);
    volume->angleStep = (maxAngle - minAngle) * (1.0f / 2147483648.0f);
}

static __inline__ void EmitSpray(int system, const SnowEmitter *emitter, float *count, float rate)
{
    float step, old, total, whole;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    old = *count;
    total = old + rate;
    whole = floorf(total);
    if (whole > 0.0f) {
        GENPAR_SnowboardSprayEmit__FiPC27GENPAR_SnowboardSprayConfigPC17GENPAR_ConeVolumePC4VEC3iff(system, emitter->config,
            emitter->volume, emitter->velocity, (int)whole, (1.0f - old) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

static __inline__ void EmitClumps(int system, const SnowEmitter *emitter, float *count, float rate)
{
    float step, old, total, whole;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    old = *count;
    total = old + rate;
    whole = floorf(total);
    if (whole > 0.0f) {
        GENPAR_SnowboardClumpEmit__FiPC27GENPAR_SnowboardClumpConfigPC17GENPAR_ConeVolumePC4VEC3iff(system, emitter->config,
            emitter->volume, emitter->velocity, (int)whole, (1.0f - old) * step, step);
        *count = total - whole;
    } else {
        *count = total;
    }
}

void SnowSpray_Update__FP9SnowSprayPC7MATRIX4PC4VEC3fPC15SnowSprayConfig(SnowSpray *self, const MATRIX4 *matrix, const VEC3 *velocity, float speed, const SnowSprayConfig *config)
{
    GENPAR_ConeVolume volume;
    SnowEmitter spray;
    VEC3 start;
    SnowEmitter clump;
    float scale, inverse, blend;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&volume.matrix, matrix);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&volume.matrix.pos, matrix, &config->offset);
    Subtract(&volume.matrix.pos, &volume.matrix.pos, velocity);
    Negate(&volume.matrix.at, &volume.matrix.at);
    {
        float ratio = speed / config->fullSpeed;
        float lo = 0.001f, hi = 1.0f;

        scale = *ClampRef(&ratio, &lo, &hi);
    }
    inverse = 1.0f / scale;
    ScaleAxes(&volume.matrix, scale);
    blend = (speed - config->minSpeed) / (config->fullSpeed - config->minSpeed);
    {
        float lo = 0.0f, hi = 1.0f;

        blend = *ClampRef(&blend, &lo, &hi);
    }
    SetRanges(&volume, (config->maxOpening - config->minOpening) * blend + config->minOpening,
        config->minRadius * inverse, config->maxRadius * inverse, 0.0f, 3.14159265f);
    spray.config = config->spray;
    Scale(&start, velocity, config->velocityScale);
    spray.volume = &volume;
    spray.velocity = &start;
    EmitSpray(D_L08_001F08C8, &spray, &self->sprayCount, config->sprayRate);
    clump.config = config->clump;
    clump.volume = &volume;
    clump.velocity = &start;
    EmitClumps(D_L08_001F08CC, &clump, &self->clumpCount, config->clumpRate);
}
