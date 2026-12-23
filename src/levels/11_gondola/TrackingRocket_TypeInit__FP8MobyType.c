/* TrackingRocket_TypeInit__FP8MobyType -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion, dust and smoke effects of the tracking rocket and
 * looks its three sounds up.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SOUND_ASSET_HANDLE;

extern int g_ParticleTextureHandles[];
extern int D_L11_00285A50;
extern int D_L11_00285A54;
extern SOUND_ASSET_HANDLE D_L11_003CAFA0[3];
extern const unsigned int D_L11_002C77F0[3];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

void TrackingRocket_TypeInit__FP8MobyType(void *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x20);
    D_L11_00285A50 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x15, g_ParticleTextureHandles[84], 0, 0, 1, 1, 0, 1, 10, 0));
    D_L11_00285A54 = Smoke_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, g_ParticleTextureHandles[102], 0, 1, 1, 1, 0, 1, 6, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L11_003CAFA0, 0x6DBE0EA3, D_L11_002C77F0, 3);
}
