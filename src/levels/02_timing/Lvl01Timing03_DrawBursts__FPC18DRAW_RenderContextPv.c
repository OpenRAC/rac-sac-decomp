/* Lvl01Timing03_DrawBursts__FPC18DRAW_RenderContextPv -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws two flickering glow cards, turned at random, at the start of every laser beam
 * of the timing section.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


/* One beam of the field. */
typedef struct SecurityLaserBeam {
    char pad_00[0x5C];
    unsigned char active;           /* 0x5C */
    char pad_5D[0x5F];
    unsigned char startBurstActive; /* 0xBC */
    char pad_BD[0x3];
    VEC3 start;                     /* 0xC0 */
    VEC3 end;                       /* 0xCC */
    char pad_D8[0x18];
    unsigned char endBurstActive;   /* 0xF0 */
    char pad_F1[0x23];
} SecurityLaserBeam;

typedef struct Moby {
    char pad_00[0x58];
    SecurityLaserBeam *lasers;      /* 0x58 */
} Moby;

typedef struct FloatRange {
    float min;                      /* 0x00 */
    float max;                      /* 0x04 */
} FloatRange;

struct DRAW_RenderContext;

extern int D_L02_002C190C;
extern const FloatRange D_L02_00249A68;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(const struct DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfWidth, float halfHeight, unsigned int color, float cosAngle, float sinAngle, int depth);

/* A random number between zero and one. */
static __inline__ float Random(void)
{
    return rand() * 4.65661287e-10f;
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * Random();
}

/* The sine and cosine of an angle of [-pi, pi]. */
static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *cosine = c;
    *sine = s;
}

void Lvl01Timing03_DrawBursts__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *arg)
{
    Moby *self = arg;
    unsigned int material =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L02_002C190C, 0, 0, 1, 1, 0, 3, 10, 0);
    SecurityLaserBeam *lasers = self->lasers;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        const VEC3 *pos = &lasers[i].start;
        float angle;
        float cosAngle;
        float sinAngle;
        float size;

        angle = RandomRange(-3.14159274f, 3.14159274f);
        SinCos(angle, &sinAngle, &cosAngle);
        size = RandomRange(D_L02_00249A68.min, D_L02_00249A68.max);
        DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(context, pos, material, size, size, 0xFF9999FF, cosAngle, sinAngle, 200);

        angle = RandomRange(-3.14159274f, 3.14159274f);
        SinCos(angle, &sinAngle, &cosAngle);
        size = RandomRange(D_L02_00249A68.min, D_L02_00249A68.max);
        DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(context, pos, material, size, size, 0xFF9999FF, cosAngle, sinAngle, 200);
    }
}
