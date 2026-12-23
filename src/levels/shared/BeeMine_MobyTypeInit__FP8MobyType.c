/* BeeMine_MobyTypeInit__FP8MobyType -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the two smoke particle systems, the sounds and the firecracker
 * effect the bee mine uses.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L03_00295258;
extern unsigned int D_L03_0029525C;
extern SOUND_ASSET_HANDLE g_beemine_soundHandles[];
extern const unsigned int D_L03_002D6558[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

void BeeMine_MobyTypeInit__FP8MobyType(struct MobyType *type)
{
    D_L03_00295258 = Smoke_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, g_ParticleTextureHandles[38], 0, 1, 1, 1, 0, 3, 6, 0));
    D_L03_0029525C = Smoke_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x10, g_ParticleTextureHandles[278], 0, 1, 1, 1, 0, 3, 6, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(g_beemine_soundHandles, 0xC83AEBCD, D_L03_002D6558, 12);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
}
