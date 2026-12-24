/* FloatingMine2_TypeInit__FP8MobyType -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the mine type: the flashlight system, the reciprocals of its
 * flashlight's sizes, a firecracker effect, two sounds, a help text and a
 * material.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00; /* 0x00 */
    unsigned int word_04; /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct FlashlightParams {
    float field_00;    /* 0x00 */
    float size[3];     /* 0x04 */
    float invSize[3];  /* 0x10 */
} FlashlightParams;

extern FlashlightParams D_L29_0027E3B0;
extern SOUND_ASSET_HANDLE D_L29_003C1228[2];
extern const unsigned int D_L29_002C05F8[2];
extern int g_ParticleTextureHandles[];
extern unsigned int D_L29_003C6B38;

extern void Flashlight_Init__Fv(void);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

static __inline__ float Reciprocal(float x)
{
    return 1.0f / x;
}

void FloatingMine2_TypeInit__FP8MobyType(struct MobyType *type)
{
    Flashlight_Init__Fv();
    D_L29_0027E3B0.invSize[0] = Reciprocal(D_L29_0027E3B0.size[0]);
    D_L29_0027E3B0.invSize[1] = Reciprocal(D_L29_0027E3B0.size[1]);
    D_L29_0027E3B0.invSize[2] = Reciprocal(D_L29_0027E3B0.size[2]);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x2F);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L29_003C1228, 0x6DBE0EA3, D_L29_002C05F8, 2);
    HUDHELP_ForgetHelpWasShown__Fi(-0x184);
    D_L29_003C6B38 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        17, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 2, 0);
}
