/* Lvl04ChaseGondola_InitType__FP8MobyType -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the effects, sounds and texture used by the chase gondolas.
 */

typedef struct MobyType {
    char pad_00[0x4];
    struct MobyForm *forms;         /* 0x04 */
} MobyType;

typedef struct JET_EffectConfig {
    char pad_00[0x1A0];
} JET_EffectConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern JET_EffectConfig D_L11_003C9C40[3];
extern struct LWSHRAPNEL_Config D_L11_002851F8;
extern struct LWSHRAPNEL_Group D_L11_003CC618;
extern const unsigned int D_L11_002C5FD0[4];
extern SOUND_ASSET_HANDLE D_L11_003CA120[4];
extern int D_L11_00285278;
extern struct Confetti_EmitterConfig D_L11_00285280;
extern int D_L11_0028527C;

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void JET_EffectRegister__FP16JET_EffectConfig(JET_EffectConfig *config);
extern void JET_EffectRefreshConfig__FP16JET_EffectConfig(JET_EffectConfig *config);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(struct LWSHRAPNEL_Config *config);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
    struct LWSHRAPNEL_Group *group, const struct MobyForm *form, const struct LWSHRAPNEL_Config *config);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern int LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(unsigned int asset, int kind);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern void Confetti_RefreshConfig__FP22Confetti_EmitterConfig(struct Confetti_EmitterConfig *config);
extern int Confetti_Register__FUi(unsigned int material);

void Lvl04ChaseGondola_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;
    unsigned int material;

    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(30);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(21);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(22);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(39);
    for (i = 0; i < 3; i++) {
        JET_EffectRegister__FP16JET_EffectConfig(&D_L11_003C9C40[i]);
        JET_EffectRefreshConfig__FP16JET_EffectConfig(&D_L11_003C9C40[i]);
    }
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(&D_L11_002851F8);
    LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(
        &D_L11_003CC618, type->forms, &D_L11_002851F8);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L11_003CA120, 0x6DBE0EA3, D_L11_002C5FD0, 4);
    D_L11_00285278 = LOADER_LoadTexture__FUi14WAD_ASSET_TYPE(0x78F1202D, 9);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, D_L11_00285278, 0, 0, 0, 1, 0, 1, 6, 0);
    Confetti_RefreshConfig__FP22Confetti_EmitterConfig(&D_L11_00285280);
    D_L11_0028527C = Confetti_Register__FUi(material);
}
