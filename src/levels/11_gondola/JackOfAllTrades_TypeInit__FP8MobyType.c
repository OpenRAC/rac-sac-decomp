/* JackOfAllTrades_TypeInit__FP8MobyType -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the charge, firecracker and spark effects of the boss, creates his
 * laser bolts and looks up his two sounds.
 */

struct SOUND_ASSET_HANDLE;
struct LASERBOLT_Config;
struct LASERBOLT_Troupe;
struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;             /* 0x0C */
} MobyType;

extern int g_ParticleTextureHandles[];
extern int D_L11_00284EB4;
extern int D_L11_00284EA8;
extern struct LASERBOLT_Config D_L11_003C9308;
extern struct LASERBOLT_Troupe D_L11_003CC030;
extern struct SOUND_ASSET_HANDLE D_L11_003C92F8;
extern const unsigned int D_L11_002C5C68[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int EnergyCharge_Register__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(struct LASERBOLT_Config *config);
extern void LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
    struct LASERBOLT_Troupe *troupe, unsigned int type, unsigned int id,
    const struct LASERBOLT_Config *config, struct Moby *owner, const void *audio);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *handles,
    unsigned int id, const unsigned int *list, int count);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);

void JackOfAllTrades_TypeInit__FP8MobyType(MobyType *type)
{
    D_L11_00284EB4 = EnergyCharge_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 10, 0));
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0);
    LASERBOLT_ConfigRefresh__FP16LASERBOLT_Config(&D_L11_003C9308);
    LASERBOLT_TroupeCreate__FP16LASERBOLT_TroupeUiUiPC16LASERBOLT_ConfigP4MobyPC16AudioEventParams(
        &D_L11_003CC030, 0xFBD8CFB5, 0xFBD8CFB5, &D_L11_003C9308, type->mobys, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L11_003C92F8, 0x9EEF046C, D_L11_002C5C68, 2);
    D_L11_00284EA8 = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0));
}
