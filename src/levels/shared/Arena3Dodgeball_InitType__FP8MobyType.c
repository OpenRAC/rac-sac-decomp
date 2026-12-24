/* Arena3Dodgeball_InitType__FP8MobyType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the firecracker and the ribbon system of the dodgeballs and looks up their sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L14_003D5850;
extern int D_L14_00294A00;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int RIBBON_RegisterLinear2DFlatSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int order, int zWrite, int colorKey, int bloom, int blend);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void Arena3Dodgeball_InitType__FP8MobyType(void *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(14);
    D_L14_00294A00 = RIBBON_RegisterLinear2DFlatSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(11, -2, 0, 0, 1, 1);
    LoadSound(&D_L14_003D5850, 0xBB83FFC5, 0x4DDB8330);
}
