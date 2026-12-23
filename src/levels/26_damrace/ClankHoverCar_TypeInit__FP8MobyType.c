/* ClankHoverCar_TypeInit__FP8MobyType -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Type setup for the Clank hover car: keeps the car object, refreshes the vehicle
 * and streak configs, and registers the jet, dust, streak and spark particles.
 */

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;         /* 0x0C */
} MobyType;

extern struct Moby *g_cvPMoby;
extern int g_ParticleTextureHandles[];
extern char D_L26_00203610[];
extern char D_L26_00203778[];
extern int D_L26_00203600;
extern int D_L26_00203604;
extern int D_L26_00203608;
extern int D_L26_002037A4;
extern char D_L26_002036A8[];
extern char D_L26_002036E8[];
extern char D_L26_00203730[];
extern void Vehicle_ConfigRefresh__FP13VehicleConfig(void *config);
extern void GCSPAR_RefreshStreckConfig__FP26GCSPAR_StreckEmitterConfig(void *config);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int GENPAR_HoverCarJetRegister__FUi(unsigned int material);
extern void GENPAR_HoverCarJetRefreshConfig__FP24GENPAR_HoverCarJetConfigUi(void *config, unsigned int material);
extern int GENPAR_HoverCarDustRegister__FUi(unsigned int material);
extern void GENPAR_HoverCarDustRefreshConfig__FP25GENPAR_HoverCarDustConfigUi(void *config, unsigned int material);
extern int GCSPAR_StreckRegisterParticleSystem__FUi(unsigned int material);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern void ClankVehicleHover_TypeInit__Fv(void);

#define SetMaterial DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

void ClankHoverCar_TypeInit__FP8MobyType(MobyType *type)
{
    unsigned int jetMaterial;
    unsigned int dustMaterial;
    unsigned int streckMaterial;
    unsigned int sparkMaterial;

    g_cvPMoby = type->mobys;
    Vehicle_ConfigRefresh__FP13VehicleConfig(D_L26_00203610);
    GCSPAR_RefreshStreckConfig__FP26GCSPAR_StreckEmitterConfig(D_L26_00203778);

    jetMaterial = SetMaterial(0x15, g_ParticleTextureHandles[197], 0, 0, 1, 1, 0, 3, 10, 2);
    D_L26_00203600 = GENPAR_HoverCarJetRegister__FUi(jetMaterial);
    GENPAR_HoverCarJetRefreshConfig__FP24GENPAR_HoverCarJetConfigUi(D_L26_002036A8, jetMaterial);

    dustMaterial = SetMaterial(0x14, g_ParticleTextureHandles[60], 0, 0, 1, 1, 0, 1, 10, 0);
    D_L26_00203604 = GENPAR_HoverCarDustRegister__FUi(dustMaterial);
    GENPAR_HoverCarDustRefreshConfig__FP25GENPAR_HoverCarDustConfigUi(D_L26_002036E8, dustMaterial);
    GENPAR_HoverCarDustRefreshConfig__FP25GENPAR_HoverCarDustConfigUi(D_L26_00203730, dustMaterial);

    streckMaterial = SetMaterial(0x10, g_ParticleTextureHandles[187], 0, 0, 1, 1, 0, 1, 0, 0);
    D_L26_00203608 = GCSPAR_StreckRegisterParticleSystem__FUi(streckMaterial);

    sparkMaterial = SetMaterial(0x18, g_ParticleTextureHandles[96], 0, 0, 0, 1, 0, 2, 0, 0);
    D_L26_002037A4 = SPARK_RegisterParticleSystem__FUi(sparkMaterial);

    ClankVehicleHover_TypeInit__Fv();
}
