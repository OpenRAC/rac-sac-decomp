/* OperaController_DrawLights__FPC18DRAW_RenderContextPv -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the three stage lights: two counter-rotating glows and two turning beams
 * each.
 * The sine of a beam's angle is computed, square root included, and not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DRAW_RenderContext {
    char pad_00[0x60];
    float time;                     /* 0x60 */
} DRAW_RenderContext;

extern int g_ParticleTextureHandles[];
extern const float D_L18_0024CB20[3];
extern const float D_L18_0024CB30[3];
extern const float D_L18_0024CB40[2];
extern const VEC3 D_L18_0024CB48[3];
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float cosine, float sine, int alpha);
extern void DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int alpha);

/* Sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void CosSin(float angle, float *cosine, float *sine)
{
    float c = cosf(angle);

    *sine = SineFromCosine(angle, c);
    *cosine = c;
}

static __inline__ float WrapAngle(float angle)
{
    float turns = floorf(angle * 0.15915494f + 0.5f);

    return angle - turns * 6.2831855f;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

/* Angle of a beam: -limit at t = 0, limit at t = 1, wrapped to a single turn. */
static __inline__ float BeamAngle(float limit, float t)
{
    return WrapAngle(Lerp(-limit, limit, t));
}

void OperaController_DrawLights__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data)
{
    float time = context->time;
    unsigned int glow = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[101], 0, 0, 1, 1, 1, 3, 10, 0);
    unsigned int beam = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[160], 0, 0, 1, 1, 1, 3, 10, 0);
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 3; i++) {
        float size = D_L18_0024CB30[i];
        float speed = D_L18_0024CB20[i];
        float cosine;
        float sine;

        CosSin(time * speed, &cosine, &sine);
        DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(&D_L18_0024CB48[i], glow, size * 50.0f, size * 10.0f, 0x45BBBBBB, cosine, sine, 200);
        CosSin(-time * 0.7f * speed, &cosine, &sine);
        DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(&D_L18_0024CB48[i], glow, size * 50.0f, size * 10.0f, 0x45BBBBBB, cosine, sine, 200);
        for (j = 0; j < 2; j++) {
            float angle;
            float swing = D_L18_0024CB40[j];

            angle = BeamAngle(swing, time);
            CosSin(angle, &cosine, &sine);
            DRAW_Draw2DRotatedCard__FPC4VEC3UiffUifi(&D_L18_0024CB48[i], beam, size * 30.0f, size * 15.0f, 0xCC999999, angle, 210);
        }
    }
}
