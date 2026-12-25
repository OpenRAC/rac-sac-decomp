/* OperaSandbag_InitType__FP8MobyType -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the sandbag type, registers the smoke and debris particle systems
 * and looks up the two sounds.
 */

typedef struct MobyType MobyType;
typedef struct GENPAR_UVColorRotVelGravConfig GENPAR_UVColorRotVelGravConfig;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SandbagTypes {
    MobyType *type;                 /* 0x00 */
} SandbagTypes;

extern int g_ParticleTextureHandles[];
extern SandbagTypes D_L18_00214470;
extern GENPAR_UVColorRotVelGravConfig D_L18_00214478;
extern int D_L18_0034D580;
extern int D_L18_0034D584;
extern SOUND_ASSET_HANDLE D_L18_0034AFF8[2];
extern const unsigned int D_L18_0024D0B8[2];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);
extern int FIRESMOKE_RegisterSystem__FUi(unsigned int material);
extern int GENPAR_UVColorRotVelGravRegister__FUi(unsigned int material);
extern void GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(
    GENPAR_UVColorRotVelGravConfig *config, unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void OperaSandbag_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    D_L18_00214470.type = type;
    D_L18_0034D580 = FIRESMOKE_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[99], 0, 0, 1, 1, 0, 7, 0, 0));
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        20, g_ParticleTextureHandles[291], 0, 0, 1, 1, 0, 3, 10, 0);
    D_L18_0034D584 = GENPAR_UVColorRotVelGravRegister__FUi(material);
    GENPAR_UVColorRotVelGravRefreshConfig__FP30GENPAR_UVColorRotVelGravConfigUi(&D_L18_00214478, material);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L18_0034AFF8, 0x6DBE0EA3, D_L18_0024D0B8, 2);
}
