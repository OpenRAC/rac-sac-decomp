/* PirateCannonShot_Draw__FPC18DRAW_RenderContextPv -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the cannon ball: two glowing cards turned at random and two cards whose normals are its forward and up axes.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct Moby {
    char pad_00[0x10];
    VEC3 forward;                   /* 0x10 */
    char pad_1C[4];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern int g_ParticleTextureHandles[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(const DRAW_RenderContext *context, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused);
extern void *DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color);

static __inline__ float RandomRange(float min, float max)
{
    return (float)rand() * (1.0f / 2147483648.0f) * (max - min) + min;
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

/* Draws a card facing the camera, turned by a random angle. */
static __inline__ void DrawRandomCard(const DRAW_RenderContext *context, const Moby *self, unsigned int material)
{
    float angle = RandomRange(-3.14159274f, 3.14159274f);
    float cosA = cosf(angle);
    float sinA = SinFromCos(angle, cosA);

    DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(context, &self->pos, material, 1.0f, 1.0f, 0xFFFFFFFF, cosA, sinA, 0);
}

void PirateCannonShot_Draw__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *data)
{
    Moby *self = data;
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[0x129], 0, 0, 1, 1, 0, 3, 10, 0);

    DrawRandomCard(context, self, material);
    DrawRandomCard(context, self, material);
    material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[0x107]);
    DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(&self->pos, &self->forward, material, 1.0f, 1.0f, 0xFF00FF00);
    material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[0x107]);
    DRAW_DrawCardWithNormal__FPC4VEC3T0UiffUi(&self->pos, &self->up, material, 1.0f, 1.0f, 0xFF00FF00);
}
