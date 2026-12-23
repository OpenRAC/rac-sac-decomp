/* Walloper_InitType__FP8MobyType -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the shock sphere, creates the materials, particle systems and
 * shockwave of the Walloper and looks up its sounds.
 */

typedef struct DRAW_VertexUVPos {
    unsigned short u;           /* 0x00 */
    unsigned short v;           /* 0x02 */
    short x;                    /* 0x04 */
    short y;                    /* 0x06 */
    short z;                    /* 0x08 */
} DRAW_VertexUVPos;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;          /* 0x00 */
    unsigned int id;            /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int g_walloper_sphereDrawMaterial;
extern unsigned int g_walloper_sphereCardMaterial;
extern int D_L03_003DDC0C;
extern DRAW_VertexUVPos *D_L03_003DDC08;
extern char D_L03_002966C0[];
extern char D_L03_002966F8[];
extern int D_L03_002966B8;
extern char D_L03_003DDBE8[];
extern int D_L03_00296750;
extern int D_L03_00296798;
extern SOUND_ASSET_HANDLE D_L03_003DACF0;
extern SOUND_ASSET_HANDLE D_L03_003DACF8[];
extern const unsigned int D_L03_002D86A0[];

extern int DRAW_GetSphereVertexCount__Fii(int rings, int segments);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(DRAW_VertexUVPos *vertices, int count, int rings, int segments, float start, float end);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void WalloperWisp_RefreshConfig__FP26WalloperWisp_EmitterConfigUi(void *config, unsigned int material);
extern int WalloperWisp_RegisterSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void ShockWave_Init__FP15ShockwaveTroupeUi(void *troupe, unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

static __inline__ void *AllocVertices(unsigned int size)
{
    void *mem = VRAM_Alloc__FUi(size);

    if (mem == 0 && size != 0) {
        mem = _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    }
    return mem;
}

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Walloper_InitType__FP8MobyType(struct MobyType *type)
{
    int count = DRAW_GetSphereVertexCount__Fii(6, 15);
    DRAW_VertexUVPos *vertices = AllocVertices(count * sizeof(DRAW_VertexUVPos));
    unsigned int wispMaterial;
    unsigned int trailMaterial;

    DRAW_FormSphere__FP16DRAW_VertexUVPosiiiff(vertices, count, 6, 15, 0.0f, 3.14159274f);
    D_L03_003DDC08 = vertices;
    D_L03_003DDC0C = count;
    g_walloper_sphereDrawMaterial = DRAW_SetMaterialTexHandle__FUii(g_walloper_sphereDrawMaterial, g_ParticleTextureHandles[21]);
    g_walloper_sphereCardMaterial = DRAW_SetMaterialTexHandle__FUii(g_walloper_sphereCardMaterial, g_ParticleTextureHandles[166]);
    wispMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[232], 0, 1, 0, 0, 1, 3, 6, 0);
    trailMaterial = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[288], 0, 0, 1, 1, 0, 3, 10, 0);
    WalloperWisp_RefreshConfig__FP26WalloperWisp_EmitterConfigUi(D_L03_002966C0, trailMaterial);
    WalloperWisp_RefreshConfig__FP26WalloperWisp_EmitterConfigUi(D_L03_002966F8, trailMaterial);
    D_L03_002966B8 = WalloperWisp_RegisterSystem__FUi(wispMaterial);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(18);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(43);
    ShockWave_Init__FP15ShockwaveTroupeUi(D_L03_003DDBE8, DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(24, g_ParticleTextureHandles[195], 0, 0, 0, 0, 0, 1, 2, 0));
    D_L03_00296750 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[301], 0, 0, 1, 0, 0, 1, 5, 0));
    D_L03_00296798 = DUST_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[71], 0, 0, 1, 0, 0, 3, 5, 0));
    LoadSound(&D_L03_003DACF0, 0x9A84C967, 0x0A9718F9);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DACF8, 0x9A84C967, D_L03_002D86A0, 2);
}
