/* SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams -- 3280 bytes.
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

extern unsigned int PAR_GetSystemMaterial__Fi(int index);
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

/* A wind-driven group: the wind moves every sprite of it. */
typedef struct DriftGroup {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
    VEC3 wind;                              /* 0x14 */
    int pad_20;
    int alive;                              /* 0x24 */
} DriftGroup;

typedef struct DriftSprite {
    VEC3 pos;                               /* 0x00 */
    float size;                             /* 0x0C */
    float age;                              /* 0x10 */
    float ageStep;                          /* 0x14 */
    float fadeStart;                        /* 0x18 */
    VEC3 dir;                               /* 0x1C */
    float speed;                            /* 0x28 */
    float bobSin, bobCos;                   /* 0x2C */
    float stepSin, stepCos;                 /* 0x34 */
    union {
        unsigned int rgba;
        unsigned char channel[4];
    } color;                                /* 0x3C */
    float bob;                              /* 0x40 */
    float drag;                             /* 0x44 */
    unsigned short row;                     /* 0x48 */
    unsigned short column;                  /* 0x4A */
} DriftSprite;

extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float angle, float depth, int index,
    float u0, float v0, float u1, float v1);

/* Draws the texture cell of a sprite as a square card. The corners are packed as
u | v << 16. */
static __inline__ void DrawSprite(const RenderContext *context, const VEC3 *pos, unsigned int material,
    const DriftSprite *p, unsigned int color, unsigned int uv0, unsigned int uv1)
{
    float u0 = (float)(uv0 & 0xFFFF) / context->width;
    float u1 = (float)(uv1 & 0xFFFF) / context->width;
    float v0 = (float)((uv0 >> 16) & 0xFFFF) / context->height;
    float v1 = (float)((uv1 >> 16) & 0xFFFF) / context->height;

    DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, pos, material, p->size, p->size, color,
        0.0f, 0.0f, 0, u0, u1, v0, v1);
}

static __inline__ unsigned int PackUV(unsigned int u, unsigned int v)
{
    return u | (v << 16);
}

static __inline__ void AddVec3(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ void ScaleVec3(VEC3 *v, const VEC3 *d, float scale)
{
    v->x = scale * d->x;
    v->y = scale * d->y;
    v->z = scale * d->z;
}

static __inline__ const VEC3 *MakeVec3(VEC3 *v, float x, float y, float z)
{
    SetVec3(v, x, y, z);
    return v;
}

void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(int index, const VEC4 *origin, const VEC4 *normal,
    const SpriteFlatEmitParams *params),
    *SparkSprite_DrawDrifting(VEC4 *packet, int packetSize, DriftGroup *group, const RenderContext *context);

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

/* Moves the drifting sprites of a group, fades the old ones and draws them. */
static void *SparkSprite_DrawDrifting(VEC4 *packet, int packetSize, DriftGroup *group, const RenderContext *context)
{
    VEC4 *packetEnd = packet + packetSize;
    ParBlock *block;
    const VEC3 *wind = &group->wind;

    for (block = group->next; block != (ParBlock *)group; block = block->next) {
        unsigned int room = packetEnd - packet;
        DriftSprite *p, *last;

        if (block->count * 2 > room) {
            block->count = room / 2;
            if (block->count == 0) {
                continue;
            }
        }
        p = (DriftSprite *)block->data + block->start;
        last = p + block->count;
        do {
            int cell = 21;

            p->age += p->ageStep;
            if (p->age >= 1.0f) {
                *p = *--last;
                group->alive--;
            } else {
                unsigned int color = p->color.rgba;
                VEC3 move, pos;
                const VEC3 *drawPos;
                float turnSin, turnCos, x, y, z;
                int row, column;
                unsigned int uv0, uv1, material;

                ScaleVec3(&move, &p->dir, p->speed);
                AddVec3(&move, wind);
                x = p->pos.x += move.x;
                y = p->pos.y += move.y;
                z = p->pos.z += move.z;
                turnSin = p->bobSin * p->stepCos - p->bobCos * p->stepSin;
                turnCos = p->bobCos * p->stepCos + p->bobSin * p->stepSin;
                p->bobSin = turnSin;
                p->bobCos = turnCos;
                p->speed *= p->drag;
                y += turnSin * p->bob;
                p->pos.y = y;
                if (p->age >= p->fadeStart) {
                    int alpha = p->color.channel[3];
                    float t = (p->age - p->fadeStart) / (1.0f - p->fadeStart);

                    color = (color & 0xFFFFFF) | (((int)(-alpha * t) + alpha) << 24);
                }
                row = p->row;
                column = p->column;
                uv0 = PackUV((column + 1) * cell, row * cell);
                uv1 = PackUV(column * cell, (row + 1) * cell);
                drawPos = MakeVec3(&pos, x, y, z);
                material = PAR_GetSystemMaterial__Fi(group->material);
                DrawSprite(context, drawPos, material, p, color, uv0, uv1);
                p++;
            }
        } while (p != last);
        block->count = last - ((DriftSprite *)block->data + block->start);
    }
    return 0;
}
