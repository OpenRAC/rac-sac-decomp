/* DamHydro_InitType__FP8MobyType -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material of the hydro electric arc, registers its effect
 * system and looks up the arc sound.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct ElectricConfig {
    char pad_00[0x10];
    unsigned int system;        /* 0x10 */
} ElectricConfig;

extern int D_L26_002B0FA0;
extern ElectricConfig D_L26_00203840;
extern SOUND_ASSET_HANDLE D_L26_00336A48;
extern const unsigned int D_L26_00237140[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap,
    int bloom, int blend, int format, int prim);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids,
    int count);

static __inline__ void RegisterConfig(ElectricConfig *config,
                                      unsigned int material)
{
    config->system = Electric_RegisterSystem__FUi(material);
}

void DamHydro_InitType__FP8MobyType(struct MobyType *type)
{
    RegisterConfig(&D_L26_00203840,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, D_L26_002B0FA0, 0, 1, 1, 0, 1, 1, 6, 0));
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
        &D_L26_00336A48, 0x6DBE0EA3, D_L26_00237140, 1);
}
