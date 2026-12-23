/* Lvl07CraneCrate_TypeInit__FP8MobyType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the additive material of the crate's dust, registers the dust
 * particle system with it and looks the break sound up.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyType MobyType;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(int handle);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
                                                             const unsigned int *ids, int count);

extern int D_L19_00333B38;
extern int D_L19_002786AC;
extern SOUND_ASSET_HANDLE D_L19_003BEFC8[];
extern const unsigned int D_L19_002BB5C0[];

void Lvl07CraneCrate_TypeInit__FP8MobyType(MobyType *type)
{
    D_L19_002786AC = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, D_L19_00333B38, 0, 0, 1, 1, 0, 1, 0xA, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L19_003BEFC8, 0x6DBE0EA3, D_L19_002BB5C0, 1);
}
