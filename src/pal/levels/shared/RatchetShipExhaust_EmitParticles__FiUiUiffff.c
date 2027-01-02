/* RatchetShipExhaust_EmitParticles__FiUiUiffff -- 2492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits exhaust particles for one engine part on its emission period, and
 * (following it in the same body) the particle system's update callback that
 * ages, moves, bounces and draws the particles.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[16]; } MATRIX4;

typedef struct ExhaustParticle {
    VEC3 pos;               /* 0x00 */
    VEC3 vel;               /* 0x0C */
    float age;              /* 0x18 */
    float ageRate;          /* 0x1C */
    float angle;            /* 0x20 */
    float spin;             /* 0x24 */
    float size0;            /* 0x28 */
    float size1;            /* 0x2C */
    unsigned int color0;    /* 0x30 */
    unsigned int color1;    /* 0x34 */
    float camOffset;        /* 0x38 */
    float ground;           /* 0x3C */
    float bounce;           /* 0x40 */
} ExhaustParticle;

typedef struct EnginePart {
    VEC3 pos;               /* 0x00 */
    VEC3 jitter;            /* 0x0C */
    VEC3 dir;               /* 0x18 */
    float speedMin;         /* 0x24 */
    float speedMax;         /* 0x28 */
    float size0Min;         /* 0x2C */
    float size0Max;         /* 0x30 */
    float size1Min;         /* 0x34 */
    float size1Max;         /* 0x38 */
    unsigned int color0A;   /* 0x3C */
    unsigned int color0B;   /* 0x40 */
    unsigned int color1A;   /* 0x44 */
    unsigned int color1B;   /* 0x48 */
    float lifeMin;          /* 0x4C */
    float lifeMax;          /* 0x50 */
    int period;             /* 0x54 */
    int multiplier;         /* 0x58 */
    int delay;              /* 0x5C */
    float spinMin;          /* 0x60 */
    float spinMax;          /* 0x64 */
    MATRIX4 *mat;           /* 0x68 */
    float camOffset;        /* 0x6C */
    float bounce;           /* 0x70 */
    char pad_74[0xC];
} EnginePart;

typedef struct PAR_Group {
    char pad_00[4];
    struct PAR_Group *next;     /* 0x04 */
    ExhaustParticle *base;      /* 0x08 */
    unsigned short first;       /* 0x0C */
    unsigned short count;       /* 0x0E */
    unsigned short system;      /* 0x10 */
} PAR_Group;

typedef struct ExhaustCamera {
    char pad_00[0x70];
    VEC3 pos;                   /* 0x70 */
} ExhaustCamera;

typedef struct PAR_UpdateAndTesselateContext {
    ExhaustCamera *cam;         /* 0x00 */
    unsigned short texWidth;    /* 0x04 */
    unsigned short texHeight;   /* 0x06 */
} PAR_UpdateAndTesselateContext;

extern EnginePart EngineParts[];

extern int rand(void);
extern float sqrtf(float);
extern float fabsf(float);
extern float floorf(float);
extern float sinf(float);
extern float cosf(float);
extern void func_L04_16E9C0(float *out, float *in);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *, const MATRIX4 *, const VEC3 *);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *, const MATRIX4 *, const VEC3 *);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int, unsigned int, float);
extern ExhaustParticle *PAR_Emit__FPiii(int *, int, int);
extern unsigned int PAR_GetSystemMaterial__Fi(int);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const void *, const VEC3 *, unsigned int,
    float, float, unsigned int, float, float, int, float, float, float, float);

static inline float RandRange(float lo, float hi)
{
    float range = hi - lo;
    return lo + range * ((float)rand() * 4.65661287e-10f);
}

static inline float RandScaled(float scale)
{
    return (float)rand() * 4.65661287e-10f * scale;
}

static inline float RandSpan(float lo, float hi)
{
    return (float)rand() * 4.65661287e-10f * (hi - lo) + lo;
}

static inline float VEC3_Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void VEC3_Add(VEC3 *r, const VEC3 *a, const VEC3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static inline void VEC3_Sub(VEC3 *r, const VEC3 *a, const VEC3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static inline void VEC3_ScaleToLength(VEC3 *r, const VEC3 *v, float len)
{
    float s = len / VEC3_Length(v);

    r->x = s * v->x;
    r->y = s * v->y;
    r->z = s * v->z;
}

static inline void VEC3_SetLength(VEC3 *v, float len)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float s;

    if (len2 < 9.53674316e-07f) {
        return;
    }
    s = len / sqrtf(len2);
    v->x = v->x * s;
    v->y = v->y * s;
    v->z = v->z * s;
}

static inline float WrapAngle(float a)
{
    return a - floorf(a * 0.159154937f + 0.5f) * 6.28318548f;
}

static inline float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

void RatchetShipExhaust_EmitParticles__FiUiUiffff(int handle, unsigned int index, unsigned int count,
    float unused0, float unused1, float ground, float depthScale)
{
    EnginePart *part = &EngineParts[index];

    if (part->delay == 0) {
        count *= part->multiplier;
        part->delay = part->period;
        while (count != 0) {
            VEC3 jitter;
            int got;
            ExhaustParticle *parts;
            ExhaustParticle *end;
            ExhaustParticle *p;

            parts = PAR_Emit__FPiii(&got, handle, count);
            if (got == 0)
                break;
            end = parts + got;
            for (p = parts; p != end; p++) {
                float fade;

                func_L04_16E9C0(&jitter.x, &part->jitter.x);
                VEC3_Add(&p->pos, &jitter, &part->pos);
                VEC3_ScaleToLength(&p->vel, &part->dir,
                    RandRange(part->speedMin, part->speedMax) * (1.0f / 25.0f));
                if (part->mat != 0) {
                    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&p->pos, part->mat, &p->pos);
                    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&p->vel, part->mat, &p->vel);
                }
                fade = fabsf(p->pos.z / depthScale);
                if (fade > 1.0f)
                    fade = 1.0f;
                p->size0 = RandRange(part->size0Min, part->size0Max);
                p->size1 = RandRange(part->size1Min, part->size1Max);
                p->color0 = COLOR_Lerp__FUiUif(part->color0A, part->color0B, (float)rand() * 4.65661287e-10f);
                p->color1 = COLOR_Lerp__FUiUif(part->color1A, part->color1B, (float)rand() * 4.65661287e-10f);
                p->color0 = COLOR_Lerp__FUiUif(p->color0, 0xFFFFFF, fade);
                p->color1 = COLOR_Lerp__FUiUif(p->color1, 0xFFFFFF, fade);
                p->ageRate = 1.0f / (RandRange(part->lifeMin, part->lifeMax) * 25.0f);
                p->angle = RandScaled(6.28318548f);
                p->spin = RandRange(part->spinMin, part->spinMax) * 3.14159274f / 180.0f * (1.0f / 25.0f);
                p->age = 0.0f;
                p->camOffset = part->camOffset;
                p->ground = ground;
                p->bounce = part->bounce;
            }
            count -= got;
        }
    }
    part->delay--;
}

static int func_L04_16F270(void *data, int unused, const PAR_Group *group, const PAR_UpdateAndTesselateContext *ctx)
{
    unsigned int texW = ctx->texWidth;
    unsigned int texH = ctx->texHeight;
    PAR_Group *chunk;

    for (chunk = group->next; chunk != group; chunk = chunk->next) {
        ExhaustParticle *begin = chunk->base + chunk->first;
        ExhaustParticle *end = begin + chunk->count;
        ExhaustParticle *p = begin;

        do {
            p->age += p->ageRate;
            if (p->age > 1.0f) {
                if (p == begin) {
                    begin++;
                    p++;
                } else {
                    end--;
                    *p = *end;
                }
            } else {
                VEC3 drawPos;
                VEC3 d;
                float size;
                unsigned int color;
                float c;
                float s;
                unsigned int mat;

                p->angle += p->spin;
                p->angle = WrapAngle(p->angle);
                VEC3_Add(&p->pos, &p->pos, &p->vel);
                size = Lerp(p->size0, p->size1, p->age);
                color = COLOR_Lerp__FUiUif(p->color0, p->color1, p->age);
                if (p->ground > -100000.0f && p->pos.y <= p->ground) {
                    float speed;
                    float a;

                    p->pos.y = p->ground;
                    speed = VEC3_Length(&p->vel) * p->bounce;
                    p->vel.y = 0.0f;
                    a = RandSpan(-3.14159274f, 3.14159274f);
                    p->vel.x += sinf(a) * speed;
                    p->vel.y += cosf(a) * speed;
                }
                drawPos.x = p->pos.x;
                drawPos.y = p->pos.y;
                drawPos.z = p->pos.z;
                if (p->camOffset != 0.0f) {
                    VEC3_Sub(&d, &ctx->cam->pos, &drawPos);
                    VEC3_SetLength(&d, p->camOffset);
                    VEC3_Add(&drawPos, &drawPos, &d);
                }
                c = cosf(p->angle);
                s = sinf(p->angle);
                mat = PAR_GetSystemMaterial__Fi(group->system);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &p->pos, mat, size, size, color, c, s, 0,
                    0.0f / ctx->texWidth, (float)texW / ctx->texWidth,
                    0.0f / ctx->texHeight, (float)texH / ctx->texHeight);
                p++;
            }
        } while (p != end);
        chunk->count = end - begin;
        chunk->first = begin - chunk->base;
    }
    return 0;
}
