/* DanceLightShard_InitType__FP8MobyType -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the material of the glass shards, registers a particle system for each
 * of its two textures and refreshes the configuration of the first one.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;

extern int g_ParticleTextureHandles[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(
    GENPAR_UVColorRotVelGravConfig *config, unsigned int material);

extern int D_L07_0025B0E0;
extern int D_L07_0025B0E4;
extern GENPAR_UVColorRotVelGravConfig D_L07_0025B0E8;

void DanceLightShard_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        16, g_ParticleTextureHandles[163], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L07_0025B0E0 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L07_0025B0E8, material);
    D_L07_0025B0E4 = GENPAR_UVColorRotVelGravRegister__FUi(
        DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[164]));
}
