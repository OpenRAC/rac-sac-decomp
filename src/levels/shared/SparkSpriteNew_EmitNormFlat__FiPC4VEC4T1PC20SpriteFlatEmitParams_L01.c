/* SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams -- 1980 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits flat sparks from a point, thrown along a normal, with random speed,
 * size, spin, life and colour taken from the ranges of the parameters.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float atan2f(float y, float x);

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SpriteFlatEmitParams {
    float gravity;                          /* 0x00 */
    float radius;                           /* 0x04 */
    float speedMin, speedMax;               /* 0x08 */
    float sizeStartMin, sizeStartMax;       /* 0x10 */
    float sizeEndMin, sizeEndMax;           /* 0x18 */
    float angleMin, angleMax;               /* 0x20 */
    float spinMin, spinMax;                 /* 0x28 */
    float lifeMin, lifeMax;                 /* 0x30 */
    unsigned int colorMin, colorMax;        /* 0x38 */
    int countMin, countMax;                 /* 0x40 */
} SpriteFlatEmitParams;

typedef struct SparkSpriteNew {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    float size;                             /* 0x18 */
    float life;                             /* 0x1C */
    float lifeStep;                         /* 0x20 */
    float angleCos;                         /* 0x24 */
    float angleSin;                         /* 0x28 */
    float spinSin;                          /* 0x2C */
    float spinCos;                          /* 0x30 */
    float sizeStep;                         /* 0x34 */
    float gravity;                          /* 0x38 */
    unsigned int color;                     /* 0x3C */
} SparkSpriteNew;

extern SparkSpriteNew *PAR_Emit__FPiii(int *count, int index, int wanted);

static __inline__ int RandomBelow(int limit)
{
    if (limit != 0) {
        return rand() % limit;
    }
    return 0;
}

static __inline__ int RandomInt(int min, int max)
{
    if (min == max) {
        return min;
    }
    return min + RandomBelow(max - min);
}

/* A random value of a range; roll is the raw result of rand(). */
static __inline__ float Pick(float min, float scale, float roll)
{
    return min + scale * roll;
}

static __inline__ float Channel(unsigned int color, int shift)
{
    return (color >> shift) & 0xFF;
}

static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* Wraps an angle to the range -3.1415927f .. 3.1415927f. */
static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f) {
        return angle - 6.2831855f;
    }
    if (angle < -3.1415927f) {
        return angle + 6.2831855f;
    }
    return angle;
}

static __inline__ void AlongNormal(VEC3 *out, const VEC4 *origin, const VEC4 *normal, float distance)
{
    out->x = origin->x + normal->x * distance;
    out->y = origin->y + normal->y * distance;
    out->z = origin->z + normal->z * distance;
}

static __inline__ void ScaleNormal(VEC3 *out, const VEC4 *normal, float scale)
{
    out->x = scale * normal->x;
    out->y = scale * normal->y;
    out->z = scale * normal->z;
}

void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(int index, const VEC4 *origin, const VEC4 *normal,
    const SpriteFlatEmitParams *params)
{
    int count;
    int i;
    SparkSpriteNew *p;
    float angleMin, angleRange, radiusRange, speedMin, speedRange, sizeStartMin, sizeStartRange;
    float sizeEndMin, sizeEndRange, lifeMin, lifeRange, spinMin, spinRange;
    float redMin, greenMin, blueMin, alphaMin;
    float redMax, greenMax, blueMax, alphaMax;

    count = RandomInt(params->countMin, params->countMax);
    p = PAR_Emit__FPiii(&count, index, count);
    if (count == 0) {
        return;
    }
    if (params->angleMax - params->angleMin >= 6.2831855f - 0.01f) {
        angleMin = params->angleMin;
        angleRange = (params->angleMax - params->angleMin) * 4.656612873e-10f;
    } else {
        angleMin = params->angleMin + (atan2f(-normal->z, -normal->x) - 3.1415927f / 2);
        angleRange = (params->angleMax - params->angleMin) * 4.656612873e-10f;
    }
    radiusRange = params->radius * 4.656612873e-10f;
    speedMin = params->speedMin;
    speedRange = (params->speedMax - params->speedMin) * 4.656612873e-10f;
    sizeStartMin = params->sizeStartMin;
    sizeStartRange = (params->sizeStartMax - params->sizeStartMin) * 4.656612873e-10f;
    sizeEndMin = params->sizeEndMin;
    sizeEndRange = (params->sizeEndMax - params->sizeEndMin) * 4.656612873e-10f;
    lifeMin = params->lifeMin;
    lifeRange = (params->lifeMax - params->lifeMin) * 4.656612873e-10f;
    spinMin = params->spinMin;
    spinRange = (params->spinMax - params->spinMin) * 4.656612873e-10f;
    redMin = Channel(params->colorMin, 0);
    greenMin = Channel(params->colorMin, 8);
    blueMin = Channel(params->colorMin, 16);
    alphaMin = Channel(params->colorMin, 24);
    redMax = Channel(params->colorMax, 0);
    greenMax = Channel(params->colorMax, 8);
    blueMax = Channel(params->colorMax, 16);
    alphaMax = Channel(params->colorMax, 24);
    {
        float redRange = (redMax - redMin) * 4.656612873e-10f;
        float greenRange = (greenMax - greenMin) * 4.656612873e-10f;
        float blueRange = (blueMax - blueMin) * 4.656612873e-10f;
        float alphaRange = (alphaMax - alphaMin) * 4.656612873e-10f;

        rand();
        for (i = 0; i < count; i++, p++) {
            float shade, rollAngle, rollRadius, rollSpeed, rollStart, rollEnd, rollLife, rollSpin;
            float angle, radius, speed, sizeStart, sizeEnd, life, spin, cosine, sine, rate;
            unsigned int color;

            shade = rand();
            rollAngle = rand();
            rollRadius = rand();
            rollSpeed = rand();
            rollStart = rand();
            rollEnd = rand();
            rollLife = rand();
            rollSpin = rand();
            color = (int)(alphaMin + shade * alphaRange) << 24;
            color |= (int)(blueMin + shade * blueRange) << 16;
            color |= (int)(greenMin + shade * greenRange) << 8;
            color |= (int)(redMin + shade * redRange);
            p->color = color;
            radius = 0.0f + radiusRange * rollRadius;
            speed = Pick(speedMin, speedRange, rollSpeed);
            angle = Pick(angleMin, angleRange, rollAngle);
            sizeStart = Pick(sizeStartMin, sizeStartRange, rollStart);
            sizeEnd = Pick(sizeEndMin, sizeEndRange, rollEnd);
            life = Pick(lifeMin, lifeRange, rollLife);
            spin = Pick(spinMin, spinRange, rollSpin);
            AlongNormal(&p->pos, origin, normal, radius);
            p->pos.y += 0.05f;
            ScaleNormal(&p->vel, normal, speed);
            angle = WrapAngle(angle);
            cosine = cosf(angle);
            sine = SineOf(angle, cosine);
            p->angleCos = cosine;
            p->angleSin = sine;
            cosine = cosf(spin);
            sine = SineOf(spin, cosine);
            p->spinSin = sine;
            p->spinCos = cosine;
            rate = 1.0f / life;
            p->size = sizeStart;
            p->life = 1.0f;
            p->lifeStep = rate;
            p->sizeStep = (sizeEnd - sizeStart) * rate;
            p->gravity = params->gravity;
        }
    }
}
