/* BackgroundPersonMoby_TypeInit__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the confetti and sounds of the background people and
 * initializes their moby type.
 */

typedef struct MobyType MobyType;
typedef struct Confetti_EmitterConfig Confetti_EmitterConfig;
typedef struct BackgroundPersonConfig BackgroundPersonConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct BackgroundPersonDamageParam {
    char pad_00[0x0C];
    Confetti_EmitterConfig *confetti; /* 0x0C */
    char pad_10[0x08];
    unsigned int confettiSystem;      /* 0x18 */
} BackgroundPersonDamageParam;

extern int D_L10_00327560;
extern BackgroundPersonDamageParam D_L10_0026CEB8[6];
extern SOUND_ASSET_HANDLE D_L10_003ACD58[4];
extern const unsigned int D_L10_002AD080[4];
extern const BackgroundPersonConfig D_L10_002AD018;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void Confetti_RefreshConfig__FP22Confetti_EmitterConfig(Confetti_EmitterConfig *config);
extern unsigned int Confetti_Register__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *out, unsigned int bank, const unsigned int *ids, int count);
extern void BackgroundPerson_Init__FPC8MobyTypePC22BackgroundPersonConfigPC27BackgroundPersonDamageParamUi(const MobyType *type, const BackgroundPersonConfig *config, const BackgroundPersonDamageParam *params, unsigned int count);

void BackgroundPersonMoby_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, D_L10_00327560, 0, 0, 0, 1, 0, 1, 6, 0);
    unsigned int i;

    for (i = 0; i < 6; i++) {
        if (D_L10_0026CEB8[i].confetti != 0) {
            Confetti_RefreshConfig__FP22Confetti_EmitterConfig(D_L10_0026CEB8[i].confetti);
            D_L10_0026CEB8[i].confettiSystem = Confetti_Register__FUi(material);
        }
    }
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L10_003ACD58, 0x6DBE0EA3, D_L10_002AD080, 4);
    BackgroundPerson_Init__FPC8MobyTypePC22BackgroundPersonConfigPC27BackgroundPersonDamageParamUi(type, &D_L10_002AD018, D_L10_0026CEB8, 6);
}
