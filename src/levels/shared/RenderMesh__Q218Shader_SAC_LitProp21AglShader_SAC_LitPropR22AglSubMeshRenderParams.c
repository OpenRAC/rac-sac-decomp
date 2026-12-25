/* RenderMesh__Q218Shader_SAC_LitProp21AglShader_SAC_LitPropR22AglSubMeshRenderParams -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the halved opacity and the inverse of the largest scale of the world
 * matrix, uploads the parameter block through a VIF1 unpack packet and draws the
 * sub-mesh.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RenderMesh__Q215Shader_SAC_Prop18AglShader_SAC_PropR22AglSubMeshRenderParams.c.
 */

typedef struct AVec3 {
    float x;
    float y;
    float z;
    float w;
} AVec3 __attribute__((aligned(16)));

typedef struct AglSubMeshRenderParams {
    float world[11];            /* 0x00 */
    float invScale;             /* 0x2C */
    char pad_30[0xC];
    int alpha;                  /* 0x3C */
    void *mesh;                 /* 0x40 */
    char pad_44[0x12];
    unsigned char opacity;      /* 0x56 */
} AglSubMeshRenderParams;

extern void CalcScale__C4AMtxR5AVec3(const void *self, AVec3 *scale);
extern void sceVif1PkCnt(unsigned int fifo, unsigned int count);
extern void sceVif1PkOpenUpkCode(unsigned int fifo, unsigned int a1, unsigned int a2,
                                 unsigned int a3, unsigned int a4);
extern void sceVif1PkAddUpkData128N(unsigned int fifo, void *data, unsigned int count);
extern void sceVif1PkCloseUpkCode(unsigned int fifo);
extern void sceVif1PkAddData(unsigned int fifo, unsigned int data);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(void *mesh,
                                                           struct AglSubMeshRenderParams *params);

static __inline__ float Max(float a, float b)
{
    return a - b >= 0.0f ? a : b;
}

void RenderMesh__Q218Shader_SAC_LitProp21AglShader_SAC_LitPropR22AglSubMeshRenderParams(
    void *self, AglSubMeshRenderParams *params)
{
    AVec3 scale;

    params->alpha = (params->opacity + 1) >> 1;
    CalcScale__C4AMtxR5AVec3(params, &scale);
    params->invScale = 1.0f / Max(scale.z, Max(scale.x, scale.y));
    sceVif1PkCnt(0x70000010, 0);
    sceVif1PkOpenUpkCode(0x70000010, 0x8000, 0x6C, 4, 4);
    sceVif1PkAddUpkData128N(0x70000010, params, 4);
    sceVif1PkCloseUpkCode(0x70000010);
    sceVif1PkAddData(0x70000010, 0x14000004);
    sceVif1PkAddData(0x70000010, 0x17000000);
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
