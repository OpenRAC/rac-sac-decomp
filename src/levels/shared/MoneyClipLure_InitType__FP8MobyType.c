/* MoneyClipLure_InitType__FP8MobyType -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the lure's sounds, builds its beam cylinder and registers the
 * materials and the confetti, streak and flash particle systems it uses.
 */

typedef struct FLASH_EmitterConfig {
    char pad_00[0x48];
} FLASH_EmitterConfig;

typedef struct DRAW_VertexUVPos {
    unsigned short u, v;
    short x, y, z;
} DRAW_VertexUVPos;

extern int D_L01_003B08D8[];
extern const unsigned int D_L01_002AD438[];
extern int D_L01_0026C5F8;
extern DRAW_VertexUVPos *D_L01_0026C5FC;
extern unsigned int D_L01_003B2514;
extern unsigned int D_L01_003B2518;
extern char D_L01_0026C618[];
extern int D_L01_0026C600;
extern int D_L01_0026C6CC;
extern int D_L01_0026C6C8;
extern FLASH_EmitterConfig D_L01_003B0800[3];
extern int D_L01_0026C678;
extern FLASH_EmitterConfig D_L01_0026C680;
extern int g_ParticleTextureHandles[];

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(int *handles, unsigned int bank, const unsigned int *list, int count);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int DRAW_GetCylinderVertexCount__Fi(int sides);
extern void *VRAM_Alloc__FUi(unsigned int size);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(DRAW_VertexUVPos *verts, int count, int sides, float bottom, float top, int flag);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void Confetti_RefreshConfig__FP22Confetti_EmitterConfig(void *config);
extern int Confetti_Register__FUi(unsigned int material);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern int FLASH_OrientedRegisterSystem__FUi(unsigned int material);
extern int FLASH_RegisterSystem__FUi(unsigned int material);
extern void FLASH_RefreshConfig__FP19FLASH_EmitterConfig(FLASH_EmitterConfig *config);

static __inline__ void *AllocMemory(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ void AllocVertices(DRAW_VertexUVPos **out, unsigned int size)
{
    *out = (DRAW_VertexUVPos *)VRAM_Alloc__FUi(size);
    if (*out == 0) {
        *out = (DRAW_VertexUVPos *)AllocMemory(size);
    }
}

void MoneyClipLure_InitType__FP8MobyType(void *type)
{
    unsigned int material;
    unsigned int i;

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L01_003B08D8, 0xFD3A3E31, D_L01_002AD438, 3);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x23);
    D_L01_0026C5F8 = DRAW_GetCylinderVertexCount__Fi(12);
    AllocVertices(&D_L01_0026C5FC, D_L01_0026C5F8 * sizeof(DRAW_VertexUVPos));
    DRAW_FormTaperedCylinder__FP16DRAW_VertexUVPosiiffb(D_L01_0026C5FC, D_L01_0026C5F8, 12, 0.2f, 1.0f, 1);

    D_L01_003B2514 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x11, g_ParticleTextureHandles[9], 0, 1, 1, 1, 0, 3, 2, 0);
    D_L01_003B2518 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x11, g_ParticleTextureHandles[52], 0, 1, 1, 1, 0, 3, 2, 0);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[126], 0, 0, 0, 1, 0, 1, 6, 0);
    Confetti_RefreshConfig__FP22Confetti_EmitterConfig(D_L01_0026C618);
    D_L01_0026C600 = Confetti_Register__FUi(material);

    D_L01_0026C6CC = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, g_ParticleTextureHandles[289], 0, 1, 1, 1, 0, 1, 10, 0));

    D_L01_0026C6C8 = FLASH_OrientedRegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, g_ParticleTextureHandles[137], 0, 1, 1, 1, 1, 3, 6, 0));
    for (i = 0; i < 3; i++) {
        FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L01_003B0800[i]);
    }

    D_L01_0026C678 = FLASH_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x14, g_ParticleTextureHandles[187], 0, 0, 0, 1, 1, 3, 10, 2));
    FLASH_RefreshConfig__FP19FLASH_EmitterConfig(&D_L01_0026C680);
}
