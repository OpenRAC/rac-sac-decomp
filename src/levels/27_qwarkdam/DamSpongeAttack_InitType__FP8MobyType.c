/* DamSpongeAttack_InitType__FP8MobyType -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the type and registers the spark, dust wave and debris particle systems
 * of the attack with their materials.
 */

struct MobyType;

typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;

extern int g_ParticleTextureHandles[];
typedef struct DamSpongeAttackGlobals {
    struct MobyType *type;                  /* 0x00 */
} DamSpongeAttackGlobals;

extern DamSpongeAttackGlobals D_L27_0020BAAC;
extern int D_L27_0020BAB0;                  /* sparks */
extern int D_L27_0020BAB4;                  /* dust wave */
extern int D_L27_0020BAB8;                  /* debris */
extern GENPAR_UVColorRotVelGravConfig D_L27_0020BAC0;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(
    GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern int DUST_RegisterWaveSystem__FUi(unsigned int material);
extern int DEBRIS_RegisterParticleSystem__FUi(unsigned int material);

void DamSpongeAttack_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    D_L27_0020BAAC.type = type;
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x11, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L27_0020BAB0 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020BAC0, material);
    D_L27_0020BAB4 = DUST_RegisterWaveSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 6, 0));
    D_L27_0020BAB8 = DEBRIS_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x13, g_ParticleTextureHandles[50], 0, 1, 1, 1, 0, 1, 10, 2));
}
