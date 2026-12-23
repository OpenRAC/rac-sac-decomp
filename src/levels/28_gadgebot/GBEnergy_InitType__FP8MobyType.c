/* GBEnergy_InitType__FP8MobyType -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the electric effect of the energy moby with its material and looks
 * its sound up.
 */

typedef struct MobyType MobyType;

typedef struct {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct ElectricParams {
    char pad_00[0x10];
    unsigned int system; /* 0x10 */
} ElectricParams;

extern int D_L28_002B3424; /* texture */
extern ElectricParams D_L28_00204E50;
extern SOUND_ASSET_HANDLE D_L28_00338DA8;
extern int Electric_RegisterSystem__FUi(unsigned int material);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

static __inline__ void RegisterElectric(ElectricParams *params, unsigned int material)
{
    params->system = Electric_RegisterSystem__FUi(material);
}

static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

void GBEnergy_InitType__FP8MobyType(MobyType *type)
{
    RegisterElectric(&D_L28_00204E50, DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xB, D_L28_002B3424, 0, 1, 1, 0, 0, 3, 6, 0));
    LoadSound(&D_L28_00338DA8, 0x6DBE0EA3, 0x6157EBA9);
}
