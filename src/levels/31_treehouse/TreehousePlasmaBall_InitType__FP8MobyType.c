/* TreehousePlasmaBall_InitType__FP8MobyType -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares what all plasma balls share: the textured sphere, its material and
 * the particle system of the wisps inside.
 */

typedef struct MobyType MobyType;
typedef struct WalloperWisp_EmitterConfig WalloperWisp_EmitterConfig;

typedef struct DRAW_VertexUVPos {
    unsigned short u;               /* 0x00 */
    unsigned short v;               /* 0x02 */
    short x;                        /* 0x04 */
    short y;                        /* 0x06 */
    short z;                        /* 0x08 */
} DRAW_VertexUVPos;

extern DRAW_VertexUVPos *D_L31_0038A370;
extern int D_L31_0038A374;
extern unsigned int g_tPB_sphereDrawMaterial;
extern int g_ParticleTextureHandles[];
extern WalloperWisp_EmitterConfig D_L31_002496E0;
extern int D_L31_002496D8;

extern int DRAW_GetSphereVertexCount__Fii(int rings, int segments);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(DRAW_VertexUVPos *verts, int count, int rings, int segments, float start, float end);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void WalloperWisp_RefreshConfig__FP26WalloperWisp_EmitterConfigUi(WalloperWisp_EmitterConfig *config, unsigned int material);
extern int WalloperWisp_RegisterSystem__FUi(unsigned int material);

static __inline__ void *AllocVerts(unsigned int size)
{
    void *mem = VRAM_Alloc__FUi(size);

    if (mem == 0 && size != 0) {
        mem = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return mem;
}

void TreehousePlasmaBall_InitType__FP8MobyType(MobyType *type)
{
    int count;
    DRAW_VertexUVPos *verts;
    unsigned int wispMaterial;
    unsigned int glowMaterial;

    count = DRAW_GetSphereVertexCount__Fii(6, 15);
    verts = AllocVerts(count * sizeof(DRAW_VertexUVPos));
    DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(verts, count, 6, 15, 0.0f, 3.14159274f);
    D_L31_0038A370 = verts;
    D_L31_0038A374 = count;
    g_tPB_sphereDrawMaterial = DRAW_SetMaterialTexHandle__FUii(g_tPB_sphereDrawMaterial, g_ParticleTextureHandles[318]);
    wispMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[232], 0, 1, 0, 0, 1, 3, 6, 0);
    glowMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[288], 0, 1, 1, 1, 1, 3, 10, 0);
    WalloperWisp_RefreshConfig__FP26WalloperWisp_EmitterConfigUi(&D_L31_002496E0, glowMaterial);
    D_L31_002496D8 = WalloperWisp_RegisterSystem__FUi(wispMaterial);
}
