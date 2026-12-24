/* AcidSplat_Emit__FiPC4VEC3N21ffUiUiUiUiUi -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one acid splat at a point with its two axes, a size that grows from one
 * value to another, a color that fades out, and a random rotation.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct AcidSplat {
    VEC3 pos;                               /* 0x00 */
    VEC3 axis;                              /* 0x0C */
    VEC3 normal;                            /* 0x18 */
    unsigned int color;                     /* 0x24 */
    float size;                             /* 0x28 */
    float sinA;                             /* 0x2C */
    float cosA;                             /* 0x30 */
    float growth;                           /* 0x34 */
    float fade;                             /* 0x38 */
    unsigned int life;                      /* 0x3C */
    unsigned int fadeTime;                  /* 0x40 */
    unsigned int growthEnd;                 /* 0x44 */
    int unk_48;                             /* 0x48 */
    unsigned int unk_4C;                    /* 0x4C */
} AcidSplat;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosA)
{
    float sinA = sqrtf(1.0f - cosA * cosA);

    if (angle < 0.0f)
        sinA = -sinA;
    return sinA;
}

void AcidSplat_Emit__FiPC4VEC3N21ffUiUiUiUiUi(int system, const VEC3 *pos, const VEC3 *axis, const VEC3 *normal,
    float startSize, float endSize, unsigned int life, unsigned int growthTime, unsigned int fadeTime,
    unsigned int color, unsigned int arg10)
{
    int count;
    AcidSplat *splat = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        float angle, cosA;

        splat->pos = *pos;
        splat->axis = *axis;
        splat->normal = *normal;
        splat->size = startSize;
        splat->color = color;
        splat->life = life;
        splat->growthEnd = life - growthTime;
        splat->growth = (endSize - startSize) / (float)growthTime;
        splat->fadeTime = fadeTime;
        splat->fade = (float)(color >> 24) / (float)fadeTime;
        splat->unk_48 = 0;
        splat->unk_4C = arg10;
        angle = RandomFloat(-3.14159265f, 3.14159265f);
        cosA = cosf(angle);
        splat->sinA = SinFromCos(angle, cosA);
        splat->cosA = cosA;
    }
}
