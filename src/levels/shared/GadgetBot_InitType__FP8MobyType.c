/* GadgetBot_InitType__FP8MobyType -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the shared robot data, hooks the robot's handlers into the dummy player
 * and registers the effects and sounds the robots use.
 */

struct MobyType;
struct PLAYER;
struct CircleConfig;
struct DistortPulseConfig;
struct DistortWaveConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct PlayerVTable {
    char pad_00[0x30];
    void (*activate)(struct PLAYER *player);            /* 0x30 */
    char pad_34[8];
    void (*updateOverride)(struct PLAYER *player);      /* 0x3C */
    void (*kill)(struct PLAYER *player, int type);      /* 0x40 */
} PlayerVTable;

typedef struct ElectricConfig {
    char pad_00[0x10];
    unsigned int system;            /* 0x10 */
    char pad_14[0x34];
} ElectricConfig;

extern struct Moby *D_L04_00289A14;
extern int D_L04_00289A18;
extern unsigned char D_L04_00289A1D;
extern struct MobyType *D_L04_00289A20;
extern unsigned int D_L04_00289A24;
extern unsigned int D_L04_00289A28;
extern unsigned int D_L04_00289A2C;
extern unsigned int D_L04_00289A30;
extern struct DistortPulseConfig D_L04_00289A40;
extern struct DistortWaveConfig D_L04_00289A88;
extern ElectricConfig D_L04_00289AD0;
extern ElectricConfig D_L04_00289B18;
extern const unsigned int D_L04_002CCC70[];
extern const struct CircleConfig D_L04_002CCD48;
extern SOUND_ASSET_HANDLE D_L04_003CD910[];
extern int g_ParticleTextureHandles[];

extern void GadgetBot_ResetStackData__Fv(void);
extern PlayerVTable *DummyPlayer_GetVTable__Fv(void);
extern void GadgetBot_PlayerUpdateOverride__FP6PLAYER(struct PLAYER *player);
extern void GadgetBot_ActivatePlayer__FP6PLAYER(struct PLAYER *player);
extern void GadgetBot_PlayerKill__FP6PLAYER13PLR_KILL_TYPE(struct PLAYER *player, int type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int Circle_Register__FUiPC12CircleConfig(unsigned int material,
                                                         const struct CircleConfig *config);
extern unsigned int DistortPulse_Register__FUiPC18DistortPulseConfig(
    unsigned int material, const struct DistortPulseConfig *config);
extern void DistortPulse_RefreshConfig__FP18DistortPulseConfig(struct DistortPulseConfig *config);
extern unsigned int DistortWave_Register__FUiPC17DistortWaveConfig(
    unsigned int material, const struct DistortWaveConfig *config);
extern void DistortWave_RefreshConfig__FP17DistortWaveConfig(struct DistortWaveConfig *config);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);
extern unsigned int SparkSpriteNew_RegisterFlatParticleSystem__FUi(unsigned int material);
extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles,
                                                             unsigned int id,
                                                             const unsigned int *list, int count);

static __inline__ void RegisterElectric(ElectricConfig *config, unsigned int material)
{
    config->system = Electric_RegisterSystem__FUi(material);
}

void GadgetBot_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    D_L04_00289A20 = type;
    D_L04_00289A14 = 0;
    D_L04_00289A18 = 0;
    GadgetBot_ResetStackData__Fv();

    DummyPlayer_GetVTable__Fv()->updateOverride = GadgetBot_PlayerUpdateOverride__FP6PLAYER;
    DummyPlayer_GetVTable__Fv()->activate = GadgetBot_ActivatePlayer__FP6PLAYER;
    DummyPlayer_GetVTable__Fv()->kill = GadgetBot_PlayerKill__FP6PLAYER13PLR_KILL_TYPE;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[0x107], 0, 0, 1, 1, 0, 3, 7, 0);
    D_L04_00289A24 = Circle_Register__FUiPC12CircleConfig(material, &D_L04_002CCD48);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        12, -4, 0, 0, 1, 1, 0, 1, 0, 0);
    D_L04_00289A28 =
        DistortPulse_Register__FUiPC18DistortPulseConfig(material, &D_L04_00289A40);
    DistortPulse_RefreshConfig__FP18DistortPulseConfig(&D_L04_00289A40);
    D_L04_00289A2C = DistortWave_Register__FUiPC17DistortWaveConfig(material, &D_L04_00289A88);
    DistortWave_RefreshConfig__FP17DistortWaveConfig(&D_L04_00289A88);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[0x40], 0, 1, 1, 0, 1, 3, 6, 0);
    RegisterElectric(&D_L04_00289AD0, material);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, g_ParticleTextureHandles[0x40], 0, 1, 1, 0, 1, 3, 6, 0);
    RegisterElectric(&D_L04_00289B18, material);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[0x108], 0, 0, 0, 1, 0, 3, 0, 0);
    D_L04_00289A30 = SparkSpriteNew_RegisterFlatParticleSystem__FUi(material);

    D_L04_00289A1D = MOBY_GetType__FUi(0x90645DB6) != 0;
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L04_003CD910, 0x66B80B74, D_L04_002CCC70, 5);
}
