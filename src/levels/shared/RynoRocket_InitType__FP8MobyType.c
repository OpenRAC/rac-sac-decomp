/* RynoRocket_InitType__FP8MobyType -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion and trail effects of the rocket, finds its sounds
 * and creates the particle system of its smoke.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L03_003DAA78[2];
extern const unsigned int D_L03_002D80C8[2];
extern int D_L03_00350338;
extern unsigned int D_L03_002960A8;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void FIRECRACKER_Register__F32FIRECRACKER_SortedTrailBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int Smoke_RegisterParticleSystem__FUi(unsigned int material);

void RynoRocket_InitType__FP8MobyType(MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x20);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003DAA78, 0xABB43380, D_L03_002D80C8, 2);
    FIRECRACKER_Register__F32FIRECRACKER_SortedTrailBuiltinID(1);
    D_L03_002960A8 = Smoke_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, D_L03_00350338, 0, 1, 1, 1, 0, 1, 6, 0));
}
