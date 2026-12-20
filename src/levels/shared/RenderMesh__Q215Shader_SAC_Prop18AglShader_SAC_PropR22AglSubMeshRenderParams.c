/* RenderMesh__Q215Shader_SAC_Prop18AglShader_SAC_PropR22AglSubMeshRenderParams -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the normalised byte at offset 0x56 as a float at 0x3C, uploads the
 * parameter block through a VIF1 unpack packet and draws the sub-mesh.
 */

struct AglSubMeshRenderParams {
    char pad_00[0x3C];
    float scale;                /* 0x3C */
    void *mesh;                 /* 0x40 */
    char pad_44[0x12];
    unsigned char level;        /* 0x56 */
};

extern void sceVif1PkCnt(unsigned int fifo, unsigned int count);
extern void sceVif1PkOpenUpkCode(unsigned int fifo, unsigned int a1, unsigned int a2,
                                 unsigned int a3, unsigned int a4);
extern void sceVif1PkAddUpkData128N(unsigned int fifo, void *data, unsigned int count);
extern void sceVif1PkCloseUpkCode(unsigned int fifo);
extern void sceVif1PkAddData(unsigned int fifo, unsigned int data);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(void *mesh,
                                                           struct AglSubMeshRenderParams *params);

void RenderMesh__Q215Shader_SAC_Prop18AglShader_SAC_PropR22AglSubMeshRenderParams(void *self,
                                                                                 struct AglSubMeshRenderParams *params)
{
    params->scale = (float)params->level * (1.0f / 255.0f);
    sceVif1PkCnt(0x70000010, 0);
    sceVif1PkOpenUpkCode(0x70000010, 0x8000, 0x6C, 4, 4);
    sceVif1PkAddUpkData128N(0x70000010, params, 4);
    sceVif1PkCloseUpkCode(0x70000010);
    sceVif1PkAddData(0x70000010, 0x14000004);
    sceVif1PkAddData(0x70000010, 0x17000000);
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
