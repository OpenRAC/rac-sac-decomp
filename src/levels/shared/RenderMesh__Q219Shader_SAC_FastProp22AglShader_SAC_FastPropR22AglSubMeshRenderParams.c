/* RenderMesh__Q219Shader_SAC_FastProp22AglShader_SAC_FastPropR22AglSubMeshRenderParams -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Modulates the material color with the instance color, uploads it after the
 * parameter block through a VIF1 unpack packet and draws the sub-mesh.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RenderMesh__Q215Shader_SAC_Prop18AglShader_SAC_PropR22AglSubMeshRenderParams.c.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

struct AglSubMesh;

typedef union IVec4 {
    struct {
        int x;
        int y;
        int z;
        int w;
    } v;
    u128 quad;
} IVec4;

typedef struct AglMaterial {
    char pad_00[0x8C];
    unsigned int *shaderData;       /* 0x8C */
} AglMaterial;

typedef struct AglSubMeshRenderParams {
    char pad_00[0x40];
    struct AglSubMesh *mesh;        /* 0x40 */
    AglMaterial *material;          /* 0x44 */
    char pad_48[0xE];
    unsigned char level;            /* 0x56 */
    unsigned char color[3];         /* 0x57 */
} AglSubMeshRenderParams;

extern unsigned int _15AglMaterialBase$s_nullShaderParam;

extern void sceVif1PkCnt(unsigned int fifo, unsigned int count);
extern void sceVif1PkOpenUpkCode(unsigned int fifo, unsigned int a1, unsigned int a2,
                                 unsigned int a3, unsigned int a4);
extern void sceVif1PkAddUpkData128(unsigned int fifo, u128 data);
extern void sceVif1PkAddUpkData128N(unsigned int fifo, void *data, unsigned int count);
extern void sceVif1PkCloseUpkCode(unsigned int fifo);
extern void sceVif1PkAddData(unsigned int fifo, unsigned int data);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(struct AglSubMesh *self,
                                                            AglSubMeshRenderParams *params);

static __inline__ unsigned int *GetShaderParam(AglMaterial *material)
{
    return material->shaderData != 0 ? material->shaderData : &_15AglMaterialBase$s_nullShaderParam;
}

void RenderMesh__Q219Shader_SAC_FastProp22AglShader_SAC_FastPropR22AglSubMeshRenderParams(void *self,
                                                                                         AglSubMeshRenderParams *params)
{
    IVec4 color;
    unsigned int base = *GetShaderParam(params->material);
    const unsigned char *tint = params->color;

    color.v.x = (int)((base & 0xFF) * tint[0]) >> 9;
    color.v.y = (int)(((base >> 8) & 0xFF) * tint[1]) >> 9;
    color.v.z = (int)(((base >> 16) & 0xFF) * tint[2]) >> 9;
    color.v.w = (params->level + 1) >> 1;
    sceVif1PkCnt(0x70000010, 0);
    sceVif1PkOpenUpkCode(0x70000010, 0x8000, 0x6C, 4, 4);
    sceVif1PkAddUpkData128N(0x70000010, params, 4);
    sceVif1PkAddUpkData128(0x70000010, color.quad);
    sceVif1PkCloseUpkCode(0x70000010);
    sceVif1PkAddData(0x70000010, 0x14000004);
    sceVif1PkAddData(0x70000010, 0x17000000);
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
