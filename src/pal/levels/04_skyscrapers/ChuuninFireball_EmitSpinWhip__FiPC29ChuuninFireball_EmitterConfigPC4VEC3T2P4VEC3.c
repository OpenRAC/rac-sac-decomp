/* ChuuninFireball_EmitSpinWhip__FiPC29ChuuninFireball_EmitterConfigPC4VEC3T2P4VEC3 -- 1092 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the spinning whip of particles of a chuunin fireball: the particles lie along an arm that
 * turns around the axis by a fixed angle from one particle to the next.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Color {
    unsigned char channel[4];
} Color;

typedef union PackedColor {
    unsigned int value;
    Color bytes;
} PackedColor;

typedef struct ChuuninFireball_EmitterConfig {
    float length;                   /* 0x00 */
    float arcMin;                   /* 0x04 */
    float arcMax;                   /* 0x08 */
    float arcStep;                  /* 0x0C */
    float sizeMin;                  /* 0x10 */
    float sizeMax;                  /* 0x14 */
    float sizeGrowth;               /* 0x18 */
    float lifeMin;                  /* 0x1C */
    float lifeMax;                  /* 0x20 */
    float spinMax;                  /* 0x24 */
    unsigned int startColorA;       /* 0x28 */
    unsigned int startColorB;       /* 0x2C */
    unsigned int endColorA;         /* 0x30 */
    unsigned int endColorB;         /* 0x34 */
} ChuuninFireball_EmitterConfig;

typedef struct SpinWhipParticle {
    VEC3 pos;                       /* 0x00 */
    VEC3 vel;                       /* 0x0C */
    unsigned int startColor;        /* 0x18 */
    PackedColor endColor;           /* 0x1C */
    float time;                     /* 0x20 */
    float rate;                     /* 0x24 */
    float angle;                    /* 0x28 */
    float spin;                     /* 0x2C */
    float startSize;                /* 0x30 */
    float endSize;                  /* 0x34 */
    unsigned int alpha;             /* 0x38 */
} SpinWhipParticle;

extern int rand(void);
extern unsigned int fptoui(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern void RotateVec3__FP4VEC3PC4VEC3T1ff(VEC3 *out, const VEC3 *v, const VEC3 *axis, float sine, float cosine);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.656613e-10f);
}

static __inline__ const unsigned int *Max(const unsigned int *a, const unsigned int *b)
{
    return *a > *b ? a : b;
}

static __inline__ float SineOf(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Rotate(VEC3 *v, const VEC3 *axis, float angle)
{
    float cosine = cosf(angle);
    float sine = SineOf(angle, cosine);

    RotateVec3__FP4VEC3PC4VEC3T1ff(v, v, axis, sine, cosine);
}

void ChuuninFireball_EmitSpinWhip__FiPC29ChuuninFireball_EmitterConfigPC4VEC3T2P4VEC3(int system,
    const ChuuninFireball_EmitterConfig *config, const VEC3 *center, const VEC3 *axis, VEC3 *arm)
{
    float ratio = RandRange(config->arcMin, config->arcMax) / config->arcStep;
    unsigned int minimum = 1;
    unsigned int steps = fptoui(ratio);
    unsigned int remaining = *Max(&minimum, &steps);
    float scale = 1.0f / (float)remaining;
    int count;

    while (remaining != 0) {
        SpinWhipParticle *parts = PAR_Emit__FPiii(&count, system, remaining);
        SpinWhipParticle *p;
        SpinWhipParticle *end;
        unsigned int i;

        if (count == 0) {
            break;
        }
        end = parts + count;
        for (p = parts, i = 0; p != end; p++, i++) {
            float size;

            p->endColor.value = COLOR_Lerp__FUiUif(config->endColorA, config->endColorB, (float)remaining);
            p->startColor = COLOR_Lerp__FUiUif(config->startColorA, config->startColorB, rand() * 4.656613e-10f);
            p->time = 0.0f;
            p->rate = 1.0f / (RandRange(config->lifeMin, config->lifeMax) * 50.0f);
            p->angle = RandRange(-3.1415927f, 3.1415927f);
            size = RandRange(config->sizeMin, config->sizeMax) + 0.045f;
            p->startSize = size;
            p->endSize = size * config->sizeGrowth;
            p->spin = RandRange(0.0f, config->spinMax);
            p->alpha = p->endColor.bytes.channel[3];
            Scale(&p->vel, arm, config->length);
            AddScaled(&p->pos, center, arm, config->length * ((float)(remaining - i) * scale) + 0.045f);
            Rotate(arm, axis, config->arcStep);
        }
        remaining -= count;
    }
}
