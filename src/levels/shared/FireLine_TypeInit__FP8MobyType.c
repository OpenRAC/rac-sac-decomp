/* FireLine_TypeInit__FP8MobyType -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the eight upgrade levels of the fire line their flame and fire base
 * materials and particle systems, then sets up the shared ember and smoke systems.
 */

#define NUM_LEVELS 8

struct MobyType;
struct GENPAR_PlasmaWhipFireConfig;
struct GENPAR_FireBaseConfig;
typedef struct GENPAR_FireLineSmokeConfig GENPAR_FireLineSmokeConfig;

extern unsigned int D_L03_003DA648[NUM_LEVELS];
extern unsigned int D_L03_003DA668[NUM_LEVELS];
extern const int D_L03_002D6F98[NUM_LEVELS];
extern struct GENPAR_PlasmaWhipFireConfig *D_L03_00295960[NUM_LEVELS];
extern struct GENPAR_FireBaseConfig *D_L03_00295A40[NUM_LEVELS];
extern int D_L03_002957E0[NUM_LEVELS];
extern int D_L03_00295A60[NUM_LEVELS];
extern int D_L03_00295788;
extern int D_L03_0029578C;
extern GENPAR_FireLineSmokeConfig D_L03_00295790;
extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void GENPAR_PlasmaWhipFireRefreshConfig__FP27GENPAR_PlasmaWhipFireConfigUi(struct GENPAR_PlasmaWhipFireConfig *config, unsigned int material);
extern int GENPAR_PlasmaWhipFireRegister__FUi(unsigned int material);
extern void GENPAR_FireBaseRefreshConfig__FP21GENPAR_FireBaseConfigUi(struct GENPAR_FireBaseConfig *config, unsigned int material);
extern int GENPAR_FireBaseRegister__FUi(unsigned int material);
extern void GENPAR_FireLineSmokeRefreshConfig__FP26GENPAR_FireLineSmokeConfigUi(GENPAR_FireLineSmokeConfig *config, unsigned int material);
extern int GENPAR_FireLineSmokeRegister__FUi(unsigned int material);

void FireLine_TypeInit__FP8MobyType(struct MobyType *type)
{
    unsigned int *fireMaterial = D_L03_003DA648;
    const int *textureId = D_L03_002D6F98;
    struct GENPAR_PlasmaWhipFireConfig **fireConfig = D_L03_00295960;
    int *fireSystem = D_L03_002957E0;
    unsigned int *baseMaterial = D_L03_003DA668;
    struct GENPAR_FireBaseConfig **baseConfig = D_L03_00295A40;
    int *baseSystem = D_L03_00295A60;
    int i;
    unsigned int material;

    for (i = 0; i < NUM_LEVELS; i++) {
        unsigned int *flame = &fireMaterial[i];
        int *texture = &g_ParticleTextureHandles[textureId[i]];

        *flame = DRAW_SetMaterialTexHandle__FUii(*flame, *texture);
        GENPAR_PlasmaWhipFireRefreshConfig__FP27GENPAR_PlasmaWhipFireConfigUi(fireConfig[i], *flame);
        fireSystem[i] = GENPAR_PlasmaWhipFireRegister__FUi(*flame);

        baseMaterial[i] = DRAW_SetMaterialTexHandle__FUii(baseMaterial[i], *texture);
        GENPAR_FireBaseRefreshConfig__FP21GENPAR_FireBaseConfigUi(baseConfig[i], baseMaterial[i]);
        baseSystem[i] = GENPAR_FireBaseRegister__FUi(baseMaterial[i]);
    }

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(23, g_ParticleTextureHandles[85], 0, 0, 1, 0, 0, 2, 10, 0);
    D_L03_00295788 = GENPAR_PlasmaWhipFireRegister__FUi(material);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(21, g_ParticleTextureHandles[102], 0, 0, 1, 0, 0, 1, 10, 0);
    GENPAR_FireLineSmokeRefreshConfig__FP26GENPAR_FireLineSmokeConfigUi(&D_L03_00295790, material);
    D_L03_0029578C = GENPAR_FireLineSmokeRegister__FUi(material);
}
