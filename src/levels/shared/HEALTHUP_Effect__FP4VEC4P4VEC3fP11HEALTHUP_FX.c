/* HEALTHUP_Effect__FP4VEC4P4VEC3fP11HEALTHUP_FX -- 1760 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the line particles of the health-up effect: a streak that trails
 * behind the given point, and on every other call a second, wider one.
 *
 * The shifted origin is computed, with three random numbers, and never used; the
 * retail code does the same.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct ParticleTypeC {
    void (*update)(struct ParticleTypeC *particle); /* 0x00 */
    char pad_04[0x14];
    float width;                            /* 0x18 */
    char pad_1C[0x10];
    float endWidth;                         /* 0x2C */
    char pad_30[0xE];
    unsigned short userData;                /* 0x3E */
} ParticleTypeC;

typedef struct HEALTHUP_FX {
    float length;                           /* 0x00 */
    float spread;                           /* 0x04 */
    float wideSpread;                       /* 0x08 */
    char pad_0C[0x28];
    int texture;                            /* 0x34 */
    int wideTexture;                        /* 0x38 */
    float widthMin;                         /* 0x3C */
    float widthMax;                         /* 0x40 */
    float offset;                           /* 0x44 */
    float lifeMin;                          /* 0x48 */
    float lifeMax;                          /* 0x4C */
    float widthScale;                       /* 0x50 */
    union {
        unsigned int value;
        unsigned char c[4];
    } color;                                /* 0x54 */
    union {
        unsigned int value;
        unsigned char c[4];
    } wideColor;                            /* 0x58 */
    unsigned short userData;                /* 0x5C */
    char pad_5E[2];
    unsigned short wideUserData;            /* 0x60 */
} HEALTHUP_FX;

typedef struct HealthupState {
    char pad_00[0x10];
    unsigned char spawnWide;                /* 0x10 */
} HealthupState;

extern HealthupState g_Healthup;
extern VEC4 G_ZeroVector;
extern int rand(void);
extern void HEALTHUP_ParicleExtravaganza__FP13ParticleTypeC(ParticleTypeC *particle);
extern ParticleTypeC *SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(
    unsigned char layer, const VEC4 *start, const VEC4 *end, float width, VEC4 *velocity, unsigned int startColor,
    unsigned int endColor, float life, unsigned char fadeIn, unsigned char fadeOut, int blendMode, int texture,
    int flagA, int flagB);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Scale(VEC4 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* A colour with its alpha scaled by the alpha of the effect. */
#define FADE_COLOR(color, alpha) \
    (((color) & 0xFFFFFF) | ((unsigned int)((float)((color) >> 24) * (alpha)) << 24))

void HEALTHUP_Effect__FP4VEC4P4VEC3fP11HEALTHUP_FX(VEC4 *pos, VEC3 *dir, float alpha, HEALTHUP_FX *fx)
{
    VEC4 start;
    VEC4 trail;
    VEC4 end;
    VEC4 shift;
    VEC4 origin;
    ParticleTypeC *particle;

    Copy(&start, pos);
    start.x += RandomRange(-0.1f, 0.1f);
    start.y += RandomRange(-0.1f, 0.1f);
    start.z += RandomRange(-0.1f, 0.1f);
    Scale(&trail, dir, -fx->length);
    trail.x += RandomRange(-fx->spread, fx->spread);
    trail.y += RandomRange(-fx->spread, fx->spread);
    trail.z += RandomRange(-fx->spread, fx->spread);
    Add(&end, &start, &trail);
    Scale(&shift, dir, -fx->offset);
    Copy(&origin, pos);
    origin.x += RandomRange(-0.03f, 0.03f);
    origin.y += RandomRange(-0.03f, 0.03f);
    origin.z += RandomRange(-0.03f, 0.03f);
    Add(&origin, &origin, &shift);
    particle = 0;
    if (fx->color.c[3] != 0) {
        float width = RandomRange(fx->widthMin, fx->widthMax);
        float life = RandomRange(fx->lifeMin, fx->lifeMax);

        particle = SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(
            2, pos, &end, width, &G_ZeroVector, FADE_COLOR(fx->color.value, alpha),
            fx->color.value & 0xFFFFFF, life, 1, 1, 3, fx->texture, 0, 0);
    }
    if (particle != 0) {
        particle->update = HEALTHUP_ParicleExtravaganza__FP13ParticleTypeC;
        particle->endWidth = particle->width * fx->widthScale;
        particle->userData = fx->userData;
    }
    if (g_Healthup.spawnWide) {
        Scale(&trail, dir, -fx->length * 0.8f);
        trail.x += RandomRange(-fx->wideSpread, fx->wideSpread);
        trail.y += RandomRange(-fx->wideSpread, fx->wideSpread);
        trail.z += RandomRange(-fx->wideSpread, fx->wideSpread);
        Add(&end, pos, &trail);
        particle = 0;
        if (fx->wideColor.c[3] != 0) {
            float width = RandomRange(fx->widthMin, fx->widthMax) * 2.0f;
            float life = RandomRange(fx->lifeMin, fx->lifeMax);

            particle = SimpleLinePart_Spawn__FUcPC4VEC4T1fP4VEC4UiUifUcUc14DRAW_BlendMode16ParticleTexturesbT12_(
                2, pos, &end, width, &G_ZeroVector, FADE_COLOR(fx->wideColor.value, alpha),
                fx->wideColor.value & 0xFFFFFF, life, 1, 1, 3, fx->wideTexture, 0, 0);
        }
        if (particle != 0) {
            particle->update = HEALTHUP_ParicleExtravaganza__FP13ParticleTypeC;
            particle->endWidth = particle->width * fx->widthScale;
            particle->userData = fx->wideUserData;
        }
    }
    g_Healthup.spawnWide ^= 1;
}
