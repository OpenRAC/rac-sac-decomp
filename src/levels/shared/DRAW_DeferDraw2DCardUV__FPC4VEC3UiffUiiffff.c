/* DRAW_DeferDraw2DCardUV__FPC4VEC3UiffUiiffff -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a 2D card with texture coordinates at once, without a render context.
 */

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef struct VEC3 VEC3;

extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, int flags, float u0, float v0, float u1, float v1);

void DRAW_DeferDraw2DCardUV__FPC4VEC3UiffUiiffff(const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, int flags, float u0, float v0, float u1, float v1)
{
    DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, pos, material, width, height, color, flags, u0, v0, u1, v1);
}
