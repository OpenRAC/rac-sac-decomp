/* Lvl07Generator_InitType__FP8MobyType -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the spark system and the two electric arc systems of the generator,
 * which share one material, and loads its two sounds.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct GeneratorArc {
    char pad_00[0x10];
    int system;                 /* 0x10 */
    char pad_14[0x34];
} GeneratorArc;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L20_00206C70;
extern GeneratorArc D_L20_00206C78;
extern GeneratorArc D_L20_00206CC0;
extern SOUND_ASSET_HANDLE D_L20_0033AA50[];
extern const unsigned int D_L20_0023E4B8[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern unsigned int Electric_RegisterSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *sounds, unsigned int bank, const unsigned int *ids, int count);

static __inline__ void RegisterArc(GeneratorArc *arc, unsigned int material)
{
    arc->system = Electric_RegisterSystem__FUi(material);
}

void Lvl07Generator_InitType__FP8MobyType(MobyType *self)
{
    unsigned int material;

    D_L20_00206C70 = SPARK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, g_ParticleTextureHandles[0x60], 0, 0, 0, 1, 0, 2, 0, 0));
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0xB, g_ParticleTextureHandles[0x3F], 0, 1, 1, 0, 1, 3, 6, 0);
    RegisterArc(&D_L20_00206C78, material);
    RegisterArc(&D_L20_00206CC0, material);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L20_0033AA50, 0x6DBE0EA3, D_L20_0023E4B8, 2);
}
