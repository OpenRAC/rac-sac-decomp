/* ZillaBot_InitType__FP8MobyType -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems of the giant robot, looks up its sounds and
 * makes its help message available again.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Electric_Config {
    char pad_00[0x10];
    int system;                     /* 0x10 */
} Electric_Config;

struct MobyType;
struct GENPAR_UVColorRotVelGravConfig;

extern int g_ParticleTextureHandles[];
extern int D_L05_00203558;
extern int D_L05_0020355C;
extern int D_L05_00203564;
extern Electric_Config D_L05_00203590;
extern struct GENPAR_UVColorRotVelGravConfig D_L05_002035D8;
extern const unsigned int D_L05_00238F28[];
extern SOUND_ASSET_HANDLE D_L05_00336C70[5];
extern SOUND_ASSET_HANDLE D_L05_00336C98;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern int Electric_RegisterSystem__FUi(unsigned int material);
extern int EnergyCharge_Register__FUi(unsigned int material);
extern void ZillaBotBeam_Register__Fv(void);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
                                                            const unsigned int *ids, int count);
extern SOUND_ASSET_HANDLE *LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *out, unsigned int bank,
                                                   unsigned int id);
extern int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(
    struct GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

static __inline__ void FindSound(SOUND_ASSET_HANDLE *handle, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *handle = found;
}

static __inline__ void RegisterElectricConfig(Electric_Config *config, unsigned int material)
{
    config->system = Electric_RegisterSystem__FUi(material);
}

void ZillaBot_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    D_L05_00203558 = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            24, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0));
    RegisterElectricConfig(
        &D_L05_00203590,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, g_ParticleTextureHandles[63], 0, 1, 1, 0, 1, 3, 6, 0));
    D_L05_0020355C = EnergyCharge_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            24, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 10, 0));
    ZillaBotBeam_Register__Fv();

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L05_00336C70, 0xDE9FDF43, D_L05_00238F28, 5);
    FindSound(&D_L05_00336C98, 0x6DBE0EA3, 0xFA0158A0);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        17, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L05_00203564 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L05_002035D8, material);

    HUDHELP_ForgetHelpWasShown__Fi(-186);
}
