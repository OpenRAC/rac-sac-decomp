/* Arena2CartKnives_InitType__FP8MobyType -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the knife type, registers its ribbon system and firecracker effect
 * and finds its sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct MobyType MobyType;

extern MobyType *D_L09_00292B80;
extern int D_L09_0034DE48;
extern int g_arena2CartKnife_ribbonSys;
extern SOUND_ASSET_HANDLE D_L09_003D3770;
extern const unsigned int D_L09_002D2130[];

extern int RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int group, int zwrite, int colorkey, int alphakey, int bloom, int blend);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void Arena2CartKnives_InitType__FP8MobyType(MobyType *type)
{
    D_L09_00292B80 = type;
    g_arena2CartKnife_ribbonSys =
        RIBBON_RegisterLinearSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode14DRAW_BloomMode14DRAW_BlendMode(
            0x10, D_L09_0034DE48, 0, 0, 0, 0, 3);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(14);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L09_003D3770, 0x6DBE0EA3, D_L09_002D2130, 1);
}
