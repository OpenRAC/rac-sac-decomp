/* DopplegangerMortar_TypeInit__FP8MobyType -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the smoke trail and the explosion of the mortar and finds its sounds.
 */

struct SOUND_ASSET_HANDLE;
struct MobyType;

extern int D_L19_00333F48;
extern int D_L19_002776A4;
extern struct SOUND_ASSET_HANDLE D_L19_003BB510[];
extern const unsigned int D_L19_002BA848[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int FIRESMOKETRAIL_RegisterSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void DopplegangerMortar_TypeInit__FP8MobyType(struct MobyType *type)
{
    D_L19_002776A4 = FIRESMOKETRAIL_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L19_00333F48, 0, 0, 1, 1, 0, 7, 0, 0));
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L19_003BB510, 0xB33C3B99, D_L19_002BA848, 2);
}
