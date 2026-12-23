/* Lvl01TankShot_DrawGlow__FPC18DRAW_RenderContextPv -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glow of a tank shot as two cards, a wide one and a smaller one inside it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef struct DrawObj DrawObj;

extern int D_L01_0032570C;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom,
    int blend, int format, int prim);
extern DrawObj *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w,
                                                  float h, unsigned int color, int depthOffset,
                                                  float angle);

void Lvl01TankShot_DrawGlow__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context,
                                                       void *object)
{
    Moby *shot = object;
    unsigned int material =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L01_0032570C, 0, 0, 1, 1, 0, 3, 0, 0);
    const VEC3 *pos = (const VEC3 *)&shot->matrix.row[3];

    DRAW_Draw2DCard__FPC4VEC3UiffUiif(pos, material, 0.5f, 0.5f, 0x9900FFFF, -100, 0.0f);
    DRAW_Draw2DCard__FPC4VEC3UiffUiif(pos, material, 0.4f, 0.4f, 0x990000FF, 0x9999, 0.0f);
}
