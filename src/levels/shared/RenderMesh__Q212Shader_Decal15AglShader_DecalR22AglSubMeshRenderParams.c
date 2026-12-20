/* RenderMesh__Q212Shader_Decal15AglShader_DecalR22AglSubMeshRenderParams -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the decal sub-mesh with the given render parameters, logging the
 * decal diagnostic once before the first draw.
 *
 * Adapted from rac-sac-decomp src/levels/shared/DRAW_AlignVertexBuffer__F15DRAW_VertFormat.c.
 */

struct ApeLog;
struct AglSubMesh;
struct AglSubMeshRenderParams;

extern signed char D_FE_00251C38;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136900[];
extern const char D_FE_001369D8[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(struct AglSubMesh *self, struct AglSubMeshRenderParams *params);

struct AglSubMeshRenderParams {
    unsigned char pad00[0x40];
    struct AglSubMesh *mesh;    /* 0x40 */
};

void RenderMesh__Q212Shader_Decal15AglShader_DecalR22AglSubMeshRenderParams(void *self, struct AglSubMeshRenderParams *params)
{
    if (!D_FE_00251C38) {
        D_FE_00251C38 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136900, 0x14B, D_FE_001369D8);
    }
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
