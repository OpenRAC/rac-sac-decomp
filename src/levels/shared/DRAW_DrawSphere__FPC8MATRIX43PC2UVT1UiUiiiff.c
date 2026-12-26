/* DRAW_DrawSphere__FPC8MATRIX43PC2UVT1UiUiiiff -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forms the vertices of a sphere and draws them, when there is room for them.
 */

struct MATRIX43;
struct UV;
struct DRAW_VertexUVPos;

extern unsigned int DRAW_GetSphereVertexCount__Fii(int slices, int stacks);
extern struct DRAW_VertexUVPos *_DRAW_AllocateVertex__FUi15DRAW_VertFormat(unsigned int count, int format);
extern void DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(struct DRAW_VertexUVPos *vertices, int count, int slices, int stacks, float radius, float arc);
struct DrawObj;
extern struct DrawObj *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const struct DRAW_VertexUVPos *vertices, unsigned int count, const struct MATRIX43 *matrix, const struct UV *offset,
    const struct UV *scale, unsigned int color, unsigned int material, int cull);

void DRAW_DrawSphere__FPC8MATRIX43PC2UVT1UiUiiiff(const struct MATRIX43 *matrix, const struct UV *offset, const struct UV *scale,
    unsigned int color, unsigned int material, int slices, int stacks, float radius, float arc)
{
    unsigned int count = DRAW_GetSphereVertexCount__Fii(slices, stacks);
    struct DRAW_VertexUVPos *vertices = _DRAW_AllocateVertex__FUi15DRAW_VertFormat(count, 9);

    if (vertices != 0) {
        DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(vertices, count, slices, stacks, radius, arc);
        DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
            vertices, count, matrix, offset, scale, color, material, 2);
    }
}
