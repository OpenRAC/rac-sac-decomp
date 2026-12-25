/* HenchbotHS_TypeInit__FP8MobyType -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the henchbot type: registers its electric effect and its firecracker, runs
 * the set-up shared by all henchbots and looks up its sound.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct ShockConfig {
    char pad_00[0x10];
    unsigned int system;            /* 0x10 */
} ShockConfig;

extern int D_L15_00311AA0;
extern ShockConfig D_L15_00259728;
extern SOUND_ASSET_HANDLE D_L15_00397730[];
extern const unsigned int D_L15_002982B8[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);
extern void HenchbotShared_TypeInit__FP8MobyType(MobyType *type);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles,
                                                             unsigned int bank,
                                                             const unsigned int *ids, int count);

static __inline__ void RegisterShock(ShockConfig *config, unsigned int material)
{
    config->system = Electric_RegisterSystem__FUi(material);
}

void HenchbotHS_TypeInit__FP8MobyType(MobyType *type)
{
    RegisterShock(
        &D_L15_00259728,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0xB, D_L15_00311AA0, 0, 1, 1, 0, 1, 3, 6, 0));
    HenchbotShared_TypeInit__FP8MobyType(type);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0xF);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L15_00397730, 0x6DBE0EA3, D_L15_002982B8, 1);
}
