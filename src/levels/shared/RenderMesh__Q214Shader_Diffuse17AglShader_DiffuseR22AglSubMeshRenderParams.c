/* RenderMesh__Q214Shader_Diffuse17AglShader_DiffuseR22AglSubMeshRenderParams -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Uploads the parameter block and the material's animated texture offset through a
 * VIF1 unpack packet and draws the sub-mesh.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RenderMesh__Q215Shader_SAC_Prop18AglShader_SAC_PropR22AglSubMeshRenderParams.c.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

struct AglSubMesh;
struct AglMaterialAnim;

typedef struct AVec4 {
    float x;
    float y;
    float z;
    float w;
} AVec4;

typedef struct AglMaterial {
    char pad_00[0x90];
    struct AglMaterialAnim *anim;   /* 0x90 */
} AglMaterial;

typedef struct AglSubMeshRenderParams {
    char pad_00[0x40];
    struct AglSubMesh *mesh;        /* 0x40 */
    AglMaterial *material;          /* 0x44 */
} AglSubMeshRenderParams;

/* Work area in the scratchpad. */
#define UV_TRANS ((float *)0x700001B0)

extern void CalcUVTrans__15AglMaterialAnimR5AVec4(struct AglMaterialAnim *self, AVec4 *out);
extern void sceVif1PkCnt(unsigned int fifo, unsigned int count);
extern void sceVif1PkOpenUpkCode(unsigned int fifo, unsigned int a1, unsigned int a2,
                                 unsigned int a3, unsigned int a4);
extern void sceVif1PkAddUpkData128(unsigned int fifo, u128 data);
extern void sceVif1PkAddUpkData128N(unsigned int fifo, void *data, unsigned int count);
extern void sceVif1PkCloseUpkCode(unsigned int fifo);
extern void sceVif1PkAddData(unsigned int fifo, unsigned int data);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(struct AglSubMesh *self,
                                                            AglSubMeshRenderParams *params);

void RenderMesh__Q214Shader_Diffuse17AglShader_DiffuseR22AglSubMeshRenderParams(void *self,
                                                                               AglSubMeshRenderParams *params)
{
    struct AglMaterialAnim *anim = params->material->anim;

    if (anim != 0) {
        CalcUVTrans__15AglMaterialAnimR5AVec4(anim, (AVec4 *)UV_TRANS);
    } else {
        UV_TRANS[0] = 0.0f;
        UV_TRANS[1] = 0.0f;
    }
    sceVif1PkCnt(0x70000010, 0);
    sceVif1PkOpenUpkCode(0x70000010, 0x8000, 0x6C, 4, 4);
    sceVif1PkAddUpkData128N(0x70000010, params, 4);
    sceVif1PkAddUpkData128(0x70000010, *(u128 *)UV_TRANS);
    sceVif1PkCloseUpkCode(0x70000010);
    sceVif1PkAddData(0x70000010, 0x14000004);
    sceVif1PkAddData(0x70000010, 0x17000000);
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
