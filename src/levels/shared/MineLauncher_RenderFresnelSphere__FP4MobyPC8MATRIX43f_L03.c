/* MineLauncher_RenderFresnelSphere__FP4MobyPC8MATRIX43f -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the sphere around the loaded mine with a texture scroll given by the
 * caller. The draw object that the call returns is dropped.
 */

typedef struct UV {
    float u;
    float v;
} UV;

struct Moby;
struct MATRIX43;
struct DRAW_VertexUVColorPos;
struct DrawObj;

extern struct DRAW_VertexUVColorPos *D_L03_003DD73C;
extern unsigned int D_L03_003DD740;
extern unsigned int g_mlSphereDrawMaterial;
extern const UV D_L03_002D77C0;

extern struct DrawObj *DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const struct DRAW_VertexUVColorPos *vertices, unsigned int count, const struct MATRIX43 *matrix,
    const UV *offset, const UV *scale, unsigned int color, unsigned int material, int cullMode);

void MineLauncher_RenderFresnelSphere__FP4MobyPC8MATRIX43f(struct Moby *moby,
    const struct MATRIX43 *matrix, float scroll)
{
    UV offset = { scroll, 0.0f };

    DRAW_DrawVertices__FPC21DRAW_VertexUVColorPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
        D_L03_003DD73C, D_L03_003DD740, matrix, &offset, &D_L03_002D77C0, 0xFFFFFFFF,
        g_mlSphereDrawMaterial, 2);
}
