/* JackChaseBomb_TypeInit__FP8MobyType -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion effect, finds the bomb's sounds and creates the two materials
 * of its reticle.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;

extern SOUND_ASSET_HANDLE D_L10_003B1CA0[];
extern const unsigned int D_L10_002AE9E8[];
extern int g_ParticleTextureHandles[];
extern unsigned int D_L10_003B5AC4;
extern unsigned int D_L10_003B5AC8;
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank,
                                                             const unsigned int *ids, int count);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);

void JackChaseBomb_TypeInit__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L10_003B1CA0, 0x6DBE0EA3, D_L10_002AE9E8, 2);
    D_L10_003B5AC4 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[61], 0, 0, 0, 1, 0, 10, 10, 0);
    D_L10_003B5AC8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x18, g_ParticleTextureHandles[62], 0, 0, 0, 1, 0, 10, 10, 0);
}
