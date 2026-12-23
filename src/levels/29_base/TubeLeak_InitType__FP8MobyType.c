/* TubeLeak_InitType__FP8MobyType -- 740 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the materials of the tube leak, registers its water spout, spark,
 * dust, sprite and generic particle systems with them (a near and a far
 * layer each), and looks up its three sounds.
 */

typedef struct MobyType MobyType;
struct SOUND_ASSET_HANDLE;
struct GENPAR_UVColorRotVelGravConfig;

extern int g_ParticleTextureHandles[];
extern int D_L29_0027F868[];
extern int D_L29_0027F870[];
extern int D_L29_0027F878[];
extern int D_L29_0027F880[];
extern int D_L29_0027F888[];
extern int D_L29_0027F890;
extern int D_L29_0027F894;
extern unsigned int D_L29_0027F89C;
extern unsigned int D_L29_0027F8A0;
extern struct GENPAR_UVColorRotVelGravConfig D_L29_0027F918;
extern struct SOUND_ASSET_HANDLE D_L29_003C4F88;
extern const unsigned int D_L29_002C2950[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int WaterSpout_RegisterStreak__FUi(unsigned int material);
extern int WaterSpout_RegisterQuad__FUi(unsigned int material);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int SparkSpriteNew_RegisterFlatParticleSystem__FUi(unsigned int material);
extern int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(struct GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);

#define SET_MATERIAL DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType

void TubeLeak_InitType__FP8MobyType(MobyType *type)
{
    unsigned int water;
    unsigned int splash;
    unsigned int spark;
    unsigned int dust;
    unsigned int sprite;

    water = SET_MATERIAL(0x13, g_ParticleTextureHandles[312], 0, 0, 1, 0, 0, 1, 0, 0);
    D_L29_0027F868[0] = WaterSpout_RegisterStreak__FUi(water);
    D_L29_0027F870[0] = WaterSpout_RegisterQuad__FUi(water);
    water = DRAW_SetMaterialLayer__FUi10DRAW_Layer(water, 0xF);
    D_L29_0027F868[1] = WaterSpout_RegisterStreak__FUi(water);
    D_L29_0027F870[1] = WaterSpout_RegisterQuad__FUi(water);

    spark = SET_MATERIAL(0x12, g_ParticleTextureHandles[316], 0, 0, 1, 1, 0, 3, 0, 0);
    D_L29_0027F878[0] = SPARK_RegisterParticleSystem__FUi(spark);
    water = DRAW_SetMaterialLayer__FUi10DRAW_Layer(water, 0xE);
    D_L29_0027F878[1] = SPARK_RegisterParticleSystem__FUi(spark);

    dust = SET_MATERIAL(0x12, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 3, 10, 0);
    D_L29_0027F880[0] = DUST_RegisterParticleSystem__FUi(dust);
    water = DRAW_SetMaterialLayer__FUi10DRAW_Layer(water, 0xA);
    D_L29_0027F880[1] = DUST_RegisterParticleSystem__FUi(dust);

    sprite = SET_MATERIAL(0x11, g_ParticleTextureHandles[264], 0, 0, 0, 1, 0, 3, 0, 0);
    D_L29_0027F888[0] = SparkSpriteNew_RegisterFlatParticleSystem__FUi(sprite);
    DRAW_SetMaterialLayer__FUi10DRAW_Layer(water, 0xA);
    D_L29_0027F888[1] = SparkSpriteNew_RegisterFlatParticleSystem__FUi(sprite);

    D_L29_0027F89C = SET_MATERIAL(0xF, g_ParticleTextureHandles[318], 0, 0, 1, 1, 0, 1, 7, 0);
    D_L29_0027F8A0 = SET_MATERIAL(0xF, g_ParticleTextureHandles[313], 0, 0, 1, 1, 0, 1, 7, 0);

    splash = SET_MATERIAL(0x10, g_ParticleTextureHandles[163], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L29_0027F890 = GENPAR_UVColorRotVelGravRegister__FUi(splash);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L29_0027F918, splash);
    D_L29_0027F894 = GENPAR_UVColorRotVelGravRegister__FUi(DRAW_SetMaterialTexHandle__FUii(splash, g_ParticleTextureHandles[164]));

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L29_003C4F88, 0x6DBE0EA3, D_L29_002C2950, 3);
}
