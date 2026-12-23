/* ZillaBotWave_InitType__FP8MobyType -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems of the shock wave: glow, debris and fire
 * smoke.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;

extern int g_ParticleTextureHandles[];
extern int D_L05_002038E0;
extern int D_L05_002038E4;
extern int D_L05_002038E8;
extern GENPAR_UVColorRotVelGravConfig D_L05_002038F0;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern int DEBRIS_RegisterParticleSystem__FUi(unsigned int material);
extern int FIRESMOKE_RegisterSystem__FUi(unsigned int material);

void ZillaBotWave_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x11, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);

    D_L05_002038E0 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L05_002038F0, material);
    D_L05_002038E4 = DEBRIS_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x13, g_ParticleTextureHandles[50], 0, 1, 1, 1, 0, 1, 10, 2));
    D_L05_002038E8 = FIRESMOKE_RegisterSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, g_ParticleTextureHandles[88], 0, 1, 1, 1, 0, 1, 10, 2));
}
