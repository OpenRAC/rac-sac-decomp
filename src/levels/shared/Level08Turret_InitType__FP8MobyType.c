/* Level08Turret_InitType__FP8MobyType -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the turret's explosion, finds its four sounds and registers the two
 * fire particle systems of the burning turret.
 */

typedef struct SoundHandle {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SoundHandle;

struct MobyType;
struct GENPAR_FireConfig;

extern SoundHandle D_L22_003C2020[];
extern const unsigned int D_L22_002BB240[];
extern int D_L22_003C404C;
extern int D_L22_003C4050;
extern struct GENPAR_FireConfig D_L22_0027D098;
extern struct GENPAR_FireConfig D_L22_0027D0D8;
extern int g_ParticleTextureHandles[];

extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SoundHandle *h, unsigned int id,
                                                             const unsigned int *list, int count);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int GENPAR_FireRegister__FUi(unsigned int material);
extern void GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(struct GENPAR_FireConfig *config, unsigned int material);

#define FIRE_TEXTURE 0x54

void Level08Turret_InitType__FP8MobyType(struct MobyType *type)
{
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L22_003C2020, 0xC62424EA, D_L22_002BB240, 4);
    {
        unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, FIRE_TEXTURE, 0, 0, 0, 1, 1, 3, 10, 0);

        material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[FIRE_TEXTURE]);
        D_L22_003C404C = GENPAR_FireRegister__FUi(material);
        GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L22_0027D098, material);
    }
    {
        unsigned int material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, FIRE_TEXTURE, 0, 0, 0, 1, 1, 3, 10, 0);

        material = DRAW_SetMaterialTexHandle__FUii(material, g_ParticleTextureHandles[FIRE_TEXTURE]);
        D_L22_003C4050 = GENPAR_FireRegister__FUi(material);
        GENPAR_FireRefreshConfig__FP17GENPAR_FireConfigUi(&D_L22_0027D0D8, material);
    }
}
