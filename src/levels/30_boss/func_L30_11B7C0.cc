/* func_L30_11B7C0 -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Update of the sparkles: moves each sparkle between its two points, slows it down and drops
 * it at the end of its time. It draws nothing, but still works out the size, the faded color
 * and the screen test of the card that a draw would use; the retail keeps the call to Remap,
 * the first compare and the saves of the registers of this work, all without effect.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

/* A sparkle; it lies between its two end points at the fraction given by its time. */
typedef struct Sparkle {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float rate;                             /* 0x18 */
    float drag;                             /* 0x1C */
    float startSize;                        /* 0x20 */
    float middleSize;                       /* 0x24 */
    float endSize;                          /* 0x28 */
    unsigned int color;                     /* 0x2C */
    float middleTime;                       /* 0x30 */
    float time;                             /* 0x34 */
    float fadeTime;                         /* 0x38 */
} Sparkle;

extern "C" float fabsf(float x);
extern "C" float Remap__Ffff(float low, float high, float value);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ void LimitAbove(float *value, const float *limit)
{
    if (*value > *limit)
        *value = *limit;
}

static __inline__ void Increase(float *value, float step)
{
    float limit = 1.0f;

    *value += step;
    LimitAbove(value, &limit);
}

static __inline__ void Decrease(float *value, float step)
{
    float limit;

    *value -= step;
    limit = 0.0001f;
    *value = *Max(value, &limit);
}

static __inline__ float Interpolate(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void GetPosition(VEC3 *out, const Sparkle *sparkle)
{
    float time = sparkle->time;

    out->x = Interpolate(sparkle->start.x, sparkle->end.x, time);
    out->y = Interpolate(sparkle->start.y, sparkle->end.y, time);
    out->z = Interpolate(sparkle->start.z, sparkle->end.z, time);
}

static __inline__ unsigned int GetAlpha(unsigned int color)
{
    return (color >> 24) & 0xFF;
}

static __inline__ unsigned int SetAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

extern "C" int func_L30_11B7C0(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    float limitX = render->limitX, limitY = render->limitY;
    float scaleX = render->scaleX, scaleY = render->scaleY;
    float m00 = render->m[0][0], m01 = render->m[0][1], m03 = render->m[0][3];
    float m10 = render->m[1][0], m11 = render->m[1][1], m13 = render->m[1][3];
    float m20 = render->m[2][0], m21 = render->m[2][1], m23 = render->m[2][3];
    float m30 = render->m[3][0], m31 = render->m[3][1], m33 = render->m[3][3];
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        Sparkle *first = (Sparkle *)block->data + block->first;
        Sparkle *end = first + block->count;
        Sparkle *p = first;

        do {
            if (p->time >= 1.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
            } else {
                VEC3 position;
                float size;
                unsigned int color;

                Increase(&p->time, p->rate);
                Decrease(&p->rate, p->drag);
                GetPosition(&position, p);
                if (p->time < p->middleTime)
                    size = Interpolate(p->startSize, p->middleSize, Remap__Ffff(p->middleTime, 1.0f, p->time));
                else
                    size = Interpolate(p->middleSize, p->endSize, (p->time - p->middleTime) / (1.0f - p->middleTime));
                color = p->color;
                if (p->time > p->fadeTime)
                    color = SetAlpha(color, (int)Interpolate(GetAlpha(color), 0.0f,
                        (p->time - p->fadeTime) / (1.0f - p->fadeTime)));
                /* Whether the sparkle is behind the camera or off screen; nothing is drawn. */
                do {
                    float x = position.x * m00 + position.y * m10 + position.z * m20 + m30;
                    float y = position.x * m01 + position.y * m11 + position.z * m21 + m31;
                    float w = position.x * m03 + position.y * m13 + position.z * m23 + m33;
                    float inv;

                    if (w < 0.1f)
                        goto next;
                    inv = 1.0f / w;
                    if (limitX < fabsf(x * inv) - scaleX * (size * inv))
                        goto next;
                    if (limitY < fabsf(y * inv) - scaleY * (size * inv))
                        goto next;
                } while (0);
            next:
                p++;
            }
        } while (p != end);
        block->count = end - first;
        block->first = first - (Sparkle *)block->data;
    }
    return 0;
}
