/* ElectricFloorSwitch_InitType__FP8MobyType -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the lightning material of the electric floor switches and finds their two sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;
    unsigned int id;
} SOUND_ASSET_HANDLE;

struct MobyType;

extern int D_L29_00339828;
extern unsigned int D_L29_003C6AE8;
extern SOUND_ASSET_HANDLE D_L29_003C1158[2];
extern const unsigned int D_L29_002C0168[2];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);

void ElectricFloorSwitch_InitType__FP8MobyType(struct MobyType *type)
{
    D_L29_003C6AE8 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        18, D_L29_00339828, 0, 0, 1, 0, 0, 3, 7, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L29_003C1158, 0x6DBE0EA3, D_L29_002C0168, 2);
}
