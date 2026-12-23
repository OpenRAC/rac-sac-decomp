/* Arena4Dryer_InitType__FP8MobyType -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the dryer's shimmer and dust particle systems, remembers the range
 * of mobys of one enemy type, and looks up the dryer's sounds.
 */

typedef struct Moby {
    char pad_00[0x80];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    int numMobys;               /* 0x3C */
} MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int D_L21_00347614;
extern struct {
    Moby *mobys;
} D_L21_0028D204, D_L21_0028D208;
extern int D_L21_0028D20C;
extern int D_L21_0028D210;
extern SOUND_ASSET_HANDLE D_L21_003CCD58[5];
extern const unsigned int D_L21_002CC3D8[5];

extern int XPAR_RegisterShimmerParticleSystem__F10DRAW_Layer15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int zwrite, int colorKey, int bloom, int blend);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void Arena4Dryer_InitType__FP8MobyType(MobyType *self)
{
    MobyType *type;

    D_L21_0028D20C = XPAR_RegisterShimmerParticleSystem__F10DRAW_Layer15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(12, 0, 0, 0, 1);
    D_L21_0028D210 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L21_00347614, 0, 0, 1, 1, 0, 1, 10, 0));
    type = MOBY_GetType__FUi(0x3ECF473D);
    D_L21_0028D204.mobys = type->mobys;
    D_L21_0028D208.mobys = type->mobys + type->numMobys;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L21_003CCD58, 0x6DBE0EA3, D_L21_002CC3D8, 5);
}
