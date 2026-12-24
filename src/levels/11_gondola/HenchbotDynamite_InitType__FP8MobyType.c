/* HenchbotDynamite_InitType__FP8MobyType -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion, the material and particle system of the fuse sparks, and
 * the two sounds of the dynamite.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct MobyType;

extern int D_L11_0033ECA4;                          /* spark texture */
extern int D_L11_00284928;                          /* spark particle system */
extern SOUND_ASSET_HANDLE D_L11_003C6210[2];
extern const unsigned int D_L11_002C5678[2];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void HenchbotDynamite_InitType__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    D_L11_00284928 = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, D_L11_0033ECA4, 0, 1, 1, 1, 0, 1, 10, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L11_003C6210, 0x9531FA31, D_L11_002C5678, 2);
}
