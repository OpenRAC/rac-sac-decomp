/* DanceSniperLaser_Draw__FPC18DRAW_RenderContextPv -- 784 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the laser bolt of a sniper as a short white line with ten glowing cards
 * along it, each turned by a random angle.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

struct DRAW_RenderContext;

extern int g_ParticleTextureHandles[];
extern const VEC4 D_L07_00299208;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float MU_EvaluateCubic__FPC4VEC4f(const VEC4 *polynomial, float t);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void DRAW_DrawLine__FPC4VEC3fUiUiT0fUiUiUi(const VEC3 *from, float fromWidth, unsigned int fromColor, unsigned int fromUV, const VEC3 *to, float toWidth, unsigned int toColor, unsigned int toUV, unsigned int material);
extern void DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(const struct DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfWidth, float halfHeight, unsigned int color, float cosAngle, float sinAngle, int flags);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

void DanceSniperLaser_Draw__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *render, void *data)
{
    Moby *self = data;
    VEC3 from;
    VEC3 to;
    VEC3 pos;
    unsigned int material;
    unsigned int i;
    float t = 0.0f;
    float minAngle;
    float angleRange;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[187], 0, 0, 1, 1, 0, 3, 10, 0);
    minAngle = -3.1415927f;
    angleRange = 6.2831855f;
    AddScaled(&from, &self->matrix.pos, &self->matrix.forward, 0.25f);
    AddScaled(&to, &self->matrix.pos, &self->matrix.forward, -0.25f);
    DRAW_DrawLine__FPC4VEC3fUiUiT0fUiUiUi(&from, 0.05f, 0xFFFFFFFF, 0, &to, 0.05f, 0xFFFFFFFF, 0x8000, material);

    material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[124]);
    for (i = 0; i < 10; i++) {
        float angle, cosAngle, sinAngle, size;

        Set(&pos, (to.x - from.x) * t + from.x, (to.y - from.y) * t + from.y, (to.z - from.z) * t + from.z);
        angle = (float)rand() * 4.656613e-10f * angleRange + minAngle;
        cosAngle = cosf(angle);
        sinAngle = SinFromCos(angle, cosAngle);
        size = MU_EvaluateCubic__FPC4VEC4f(&D_L07_00299208, t);
        DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(render, &pos, material, size, size, 0xFF1111FF, cosAngle, sinAngle, 0);
        size *= 0.5f;
        DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(render, &pos, material, size, size, 0xFF9999FF, cosAngle, sinAngle, 0);
        t += 0.1f;
    }
}
