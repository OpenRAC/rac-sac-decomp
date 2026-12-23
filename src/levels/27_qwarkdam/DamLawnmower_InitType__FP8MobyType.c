/* DamLawnmower_InitType__FP8MobyType -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particle systems, debris and firecracker of the lawnmower and
 * looks up its sounds.
 */

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct {
    char pad_00[0x58];
} GENPAR_UVColorRotVelGravConfig;

struct MobyType;

extern int g_ParticleTextureHandles[];
extern unsigned int D_L27_0020B748;
extern unsigned int D_L27_0020B74C;
extern unsigned int D_L27_0020B750;
extern unsigned int D_L27_0020B754;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B760;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B828;
extern GENPAR_UVColorRotVelGravConfig D_L27_0020B880;
extern SoundHandle D_L27_00340FA0[];
extern const unsigned int D_L27_00242870[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern unsigned int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern unsigned int DEBRIS_RegisterParticleSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SoundHandle *handles, unsigned int bank, const unsigned int *ids, int count);

void DamLawnmower_InitType__FP8MobyType(struct MobyType *type)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x11, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L27_0020B748 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020B760, material);
    D_L27_0020B74C = DEBRIS_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x13, g_ParticleTextureHandles[50], 0, 1, 1, 1, 0, 1, 10, 2));
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x24);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x11, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L27_0020B750 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020B828, material);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x11, g_ParticleTextureHandles[60], 0, 1, 1, 1, 0, 1, 10, 0);
    D_L27_0020B754 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L27_0020B880, material);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L27_00340FA0, 0x6DBE0EA3, D_L27_00242870, 5);
}
