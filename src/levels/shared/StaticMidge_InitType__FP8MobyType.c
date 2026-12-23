/* StaticMidge_InitType__FP8MobyType -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the materials and particle systems the static midge draws with (dust,
 * sparks, electric arcs, streaks and firecrackers) and finds its sound.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Electric_Config {
    char pad_00[0x10];
    int system;                     /* 0x10 */
} Electric_Config;

extern int g_ParticleTextureHandles[];
extern int D_L19_00278C0C;          /* dust particle system */
extern int D_L19_00278C04;          /* spark particle system */
extern Electric_Config D_L19_00278C58;
extern int D_L19_00278C9C;          /* streak particle system */
extern SOUND_ASSET_HANDLE D_L19_003BF3B0[];
extern const unsigned int D_L19_002BC410[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern int SPARK_RegisterParticleSystem__FUi(unsigned int material);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void Electric_Init__Fv(void);
extern int Electric_RegisterSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

/* Gives an electric effect the particle system that draws it. */
static __inline__ void RegisterElectric(Electric_Config *config, unsigned int material)
{
    config->system = Electric_RegisterSystem__FUi(material);
}

void StaticMidge_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[71], 0, 0, 1, 0, 1, 3, 5, 0);
    D_L19_00278C0C = DUST_RegisterParticleSystem__FUi(material);

    DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[187], 0, 0, 0, 1, 0, 3, 10, 0);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[187], 0, 0, 1, 1, 0, 3, 8, 3);
    D_L19_00278C04 = SPARK_RegisterParticleSystem__FUi(material);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[8], 0, 1, 1, 0, 1, 1, 0, 0);
    Electric_Init__Fv();
    RegisterElectric(&D_L19_00278C58, material);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[288], 0, 0, 1, 0, 1, 3, 5, 0);
    D_L19_00278C9C = STREAK_RegisterParticleSystem__FUi(material);

    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(22);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L19_003BF3B0, 0xF29C4C65, D_L19_002BC410, 1);
}
