/* SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams -- 4816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits flat sparks from a point, thrown along a normal, with random speed,
 * size, spin, life and colour taken from the ranges of the parameters.
 */

typedef struct { float x, y, z; } VEC3;

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
} ParBlock;

extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float atan2f(float y, float x);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The camera of the frame being drawn. */
typedef struct Camera {
    float m[4][4];                          /* 0x00 */
    VEC3 axisX;                             /* 0x40 */
    int pad_4C;
    VEC3 axisY;                             /* 0x50 */
    int pad_5C;
    char pad_60[0x10];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    int pad_C8;
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} Camera;

typedef struct RenderContext {
    const Camera *camera;                   /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} RenderContext;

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

/* A beam between two points, drawn as a flat ribbon with a bright core. */
typedef struct BeamConfig {
    float segmentsPerUnit;                  /* 0x00 */
    unsigned int edgeColor;                 /* 0x04 */
    unsigned int coreColor;                 /* 0x08 */
    float width;                            /* 0x0C */
    float coreRatio;                        /* 0x10 */
    float textureHeight;                    /* 0x14 */
    float textureShift;                     /* 0x18 */
    float textureRepeat;                    /* 0x1C */
    float textureSpeed;                     /* 0x20 */
} BeamConfig;

typedef struct BeamGroup {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
    const BeamConfig *config;               /* 0x14 */
    unsigned char hidden;                   /* 0x18 */
    unsigned char scaledByLength;           /* 0x19 */
} BeamGroup;

typedef struct Beam {
    int pad_00;
    const VEC3 *start;                      /* 0x04 */
    const VEC3 *end;                        /* 0x08 */
    float phase;                            /* 0x0C */
    int pad_10[3];
} Beam;

typedef struct BeamVertex {
    float u, v;                             /* 0x00 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
} BeamVertex;

extern unsigned int fptoui(float x);

extern void DISPLAY_ClipRayByFrustum__FPfT0PC4VEC3T2ff(float *tmin, float *tmax, const VEC3 *origin,
    const VEC3 *dir, float length, float radius);

/* Number of segments a beam of this length is cut into, 0 for a very short one. */
static __inline__ unsigned int CountSegments(const BeamConfig *config, float length)
{
    return fptoui(config->segmentsPerUnit * length);
}

/* Larger of two values. */
static __inline__ const unsigned int *MaxUnsigned(const unsigned int *a, const unsigned int *b)
{
    return *a > *b ? a : b;
}

/* Value at t between two others. */
static __inline__ float Lerp(const float *from, const float *to, float t)
{
    return (*to - *from) * t + *from;
}

/* Normalizes a vector and returns its length, 0 when it is too short. */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length, scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

static __inline__ void SetVertex(BeamVertex *out, float u, float v, unsigned int color, float x, float y, float z)
{
    out->u = u;
    out->v = v;
    out->color = color;
    out->pos.x = x;
    out->pos.y = y;
    out->pos.z = z;
}

/* KEEP: second function of the unit. Writes the ribbons of the beams of a group, ten vertices per segment, and
 * returns the number of vertices written. */
static int SparkSprite_TesselateBeams(BeamVertex *buffer, int capacity, BeamGroup *group, const RenderContext *context)
{
    BeamVertex *out = buffer;
    BeamVertex *bufferEnd = buffer + capacity;
    const BeamConfig *config;
    unsigned int edgeColor, coreColor;
    float edgeHalf, coreHalf;
    int scaledByLength;
    ParBlock *block;

    if (group->hidden) {
        return 0;
    }
    config = group->config;
    edgeHalf = config->width * 0.5f;
    coreHalf = edgeHalf * config->coreRatio;
    edgeColor = config->edgeColor;
    coreColor = config->coreColor;
    scaledByLength = group->scaledByLength != 0;
    for (block = group->next; block != (ParBlock *)group; block = block->next) {
        Beam *p = (Beam *)block->data + block->start;
        Beam *last = p + block->count;

        do {
            const VEC3 *start = p->start;
            const VEC3 *end = p->end;
            const VEC3 *eye = &context->camera->eye;
            VEC3 dir, norm, next;
            unsigned int segments, minSegments, blockVertices, i;
            float enter, leave, length, step, t;
            float low, high;
            float coreAx, coreAy, coreAz, coreBx, coreBy, coreBz, coreCx, coreCy, coreCz, coreDx, coreDy, coreDz;
            float edgeAx, edgeAy, edgeAz, edgeCx, edgeCy, edgeCz, edgeBx, edgeBy, edgeBz, edgeDx, edgeDy, edgeDz;
            float coreLow, coreHigh, center, rightEdge, leftEdge;

            SubVec3(&dir, end, start);
            SetVec3(&norm, dir.x, dir.y, dir.z);
            length = Normalize(&norm);
            segments = CountSegments(config, length);
            minSegments = 1;
            segments = *MaxUnsigned(&segments, &minSegments);
            step = 1.0f / (float)segments;
            AddScaled(&next, start, &dir, step);
            blockVertices = block->count * 10;
            if (segments * blockVertices > bufferEnd - out) {
                p++;
                continue;
            }
            DISPLAY_ClipRayByFrustum__FPfT0PC4VEC3T2ff(&enter, &leave, start, &norm, length, config->width);
            if (enter > leave) {
                p++;
                continue;
            }
            /* Corners of the bright core: A and C on the start side, B and D on the end side. */
            do {
                float startX = start->x, startY = start->y, startZ = start->z;
                float endX = next.x, endY = next.y, endZ = next.z;
                float dirX = dir.x, dirY = dir.y, dirZ = dir.z;
                float eyeX = startX - eye->x, eyeY = startY - eye->y, eyeZ = startZ - eye->z;
                float sideX = eyeY * dirZ - eyeZ * dir.y;
                float sideY = eyeZ * dirX - eyeX * dir.z;
                float sideZ = eyeX * dirY - eyeY * dir.x;
                float lengthSq = sideX * sideX + sideY * sideY + sideZ * sideZ;
                float nextEyeX, nextEyeY, nextEyeZ, nextX, nextY, nextZ, nextLengthSq, scale, nextScale;
                float offX, offY, offZ, nextOffX, nextOffY, nextOffZ;

                if (lengthSq < 9.5367431640625e-7f) {
                    goto next;
                }
                nextEyeX = endX - eye->x;
                nextEyeY = endY - eye->y;
                nextEyeZ = endZ - eye->z;
                nextZ = nextEyeX * dirY - nextEyeY * dir.x;
                nextX = nextEyeY * dirZ - nextEyeZ * dir.y;
                nextY = nextEyeZ * dirX - nextEyeX * dir.z;
                nextLengthSq = nextX * nextX + nextY * nextY + nextZ * nextZ;
                if (nextLengthSq < 9.5367431640625e-7f) {
                    goto next;
                }
                scale = coreHalf * (1.0f / sqrtf(lengthSq));
                offX = sideX * scale;
                offY = sideY * scale;
                offZ = sideZ * scale;
                nextScale = coreHalf * (1.0f / sqrtf(nextLengthSq));
                nextOffX = nextX * nextScale;
                nextOffY = nextY * nextScale;
                nextOffZ = nextZ * nextScale;
                coreCx = startX - offX;
                coreCy = startY - offY;
                coreCz = startZ - offZ;
                coreDx = endX - nextOffX;
                coreDy = endY - nextOffY;
                coreDz = endZ - nextOffZ;
                coreAx = startX + offX;
                coreAy = startY + offY;
                coreAz = startZ + offZ;
                coreBx = endX + nextOffX;
                coreBy = endY + nextOffY;
                coreBz = endZ + nextOffZ;
            } while (0);
            /* Same for the outer edge. */
            do {
                float startX = start->x, startY = start->y, startZ = start->z;
                float endX = next.x, endY = next.y, endZ = next.z;
                float dirX = dir.x, dirY = dir.y, dirZ = dir.z;
                float eyeX = startX - eye->x, eyeY = startY - eye->y, eyeZ = startZ - eye->z;
                float sideX = eyeY * dirZ - eyeZ * dir.y;
                float sideY = eyeZ * dirX - eyeX * dir.z;
                float sideZ = eyeX * dirY - eyeY * dir.x;
                float lengthSq = sideX * sideX + sideY * sideY + sideZ * sideZ;
                float nextEyeX, nextEyeY, nextEyeZ, nextX, nextY, nextZ, nextLengthSq, scale, nextScale;
                float offX, offY, offZ, nextOffX, nextOffY, nextOffZ;

                if (lengthSq < 9.5367431640625e-7f) {
                    goto next;
                }
                nextEyeX = endX - eye->x;
                nextEyeY = endY - eye->y;
                nextEyeZ = endZ - eye->z;
                nextZ = nextEyeX * dirY - nextEyeY * dir.x;
                nextX = nextEyeY * dirZ - nextEyeZ * dir.y;
                nextY = nextEyeZ * dirX - nextEyeX * dir.z;
                nextLengthSq = nextX * nextX + nextY * nextY + nextZ * nextZ;
                if (nextLengthSq < 9.5367431640625e-7f) {
                    goto next;
                }
                scale = edgeHalf * (1.0f / sqrtf(lengthSq));
                offX = sideX * scale;
                offY = sideY * scale;
                offZ = sideZ * scale;
                nextScale = edgeHalf * (1.0f / sqrtf(nextLengthSq));
                nextOffX = nextX * nextScale;
                nextOffY = nextY * nextScale;
                nextOffZ = nextZ * nextScale;
                edgeCx = startX - offX;
                edgeCy = startY - offY;
                edgeCz = startZ - offZ;
                edgeDx = endX - nextOffX;
                edgeDy = endY - nextOffY;
                edgeDz = endZ - nextOffZ;
                edgeAx = startX + offX;
                edgeAy = startY + offY;
                edgeAz = startZ + offZ;
                edgeBx = endX + nextOffX;
                edgeBy = endY + nextOffY;
                edgeBz = endZ + nextOffZ;
            } while (0);
            low = (end->x + end->z + end->y) * config->textureShift;
            high = low + config->textureHeight;
            center = 0.5f;
            rightEdge = 1.0f;
            leftEdge = 0.0f;
            coreLow = Lerp(&low, &high, Lerp(&center, &leftEdge, config->coreRatio));
            coreHigh = Lerp(&low, &high, Lerp(&center, &rightEdge, config->coreRatio));
            if (scaledByLength) {
                p->phase += config->textureSpeed * length;
            } else {
                p->phase += config->textureSpeed;
            }
            t = 0.0f;
            for (i = 0; i < segments; i++, out += 10) {
                float x = dir.x * t, y = dir.y * t, z = dir.z * t;
                float textureStart = 0.0f, v0, v1;
                float eAx = edgeAx + x, eAy = edgeAy + y, eAz = edgeAz + z;
                float eBx = edgeBx + x, eBy = edgeBy + y, eBz = edgeBz + z;
                float eCx = edgeCx + x, eCy = edgeCy + y, eCz = edgeCz + z;
                float eDx = edgeDx + x, eDy = edgeDy + y, eDz = edgeDz + z;
                float cAx = coreAx + x, cAy = coreAy + y, cAz = coreAz + z;
                float cBx = coreBx + x, cBy = coreBy + y, cBz = coreBz + z;
                float cCx = coreCx + x, cCy = coreCy + y, cCz = coreCz + z;
                float cDx = coreDx + x, cDy = coreDy + y, cDz = coreDz + z;

                if (scaledByLength) {
                    float repeat = config->textureRepeat * length;

                    v0 = p->phase + Lerp(&textureStart, &repeat, t);
                    v1 = p->phase + Lerp(&textureStart, &repeat, t + step);
                } else {
                    float repeat = config->textureRepeat;

                    v0 = p->phase + Lerp(&textureStart, &repeat, t);
                    v1 = p->phase + Lerp(&textureStart, &repeat, t + step);
                }
                do {
                    SetVertex(&out[0], low, v0, edgeColor, eAx, eAy, eAz);
                } while (0);
                do {
                    SetVertex(&out[1], low, v0, edgeColor, eAx, eAy, eAz);
                } while (0);
                do {
                    SetVertex(&out[2], low, v1, edgeColor, eBx, eBy, eBz);
                } while (0);
                do {
                    SetVertex(&out[3], coreLow, v0, coreColor, cAx, cAy, cAz);
                } while (0);
                do {
                    SetVertex(&out[4], coreLow, v1, coreColor, cBx, cBy, cBz);
                } while (0);
                do {
                    SetVertex(&out[5], coreHigh, v0, coreColor, cCx, cCy, cCz);
                } while (0);
                do {
                    SetVertex(&out[6], coreHigh, v1, coreColor, cDx, cDy, cDz);
                } while (0);
                do {
                    SetVertex(&out[7], high, v0, edgeColor, eCx, eCy, eCz);
                } while (0);
                do {
                    SetVertex(&out[8], high, v1, edgeColor, eDx, eDy, eDz);
                } while (0);
                do {
                    SetVertex(&out[9], high, v1, edgeColor, eDx, eDy, eDz);
                } while (0);
                t += step;
            }
next:
            p++;
        } while (p != last);
        block->count = last - ((Beam *)block->data + block->start);
    }
    return out - buffer;
}
