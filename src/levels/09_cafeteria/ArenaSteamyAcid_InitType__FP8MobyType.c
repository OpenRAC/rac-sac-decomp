/* ArenaSteamyAcid_InitType__FP8MobyType -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the acid's type, sets up the materials of its steam and its stream, and finds
 * its two sounds.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyTypeRef {
    struct MobyType *type;
} MobyTypeRef;

extern MobyTypeRef D_L09_00293398;
extern int D_L09_002933AC;
extern unsigned int g_aSteamyAcid_streammat;
extern int g_ParticleTextureHandles[];
extern SOUND_ASSET_HANDLE D_L09_003D5D28[2];
extern const unsigned int D_L09_002D3F10[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);

void ArenaSteamyAcid_InitType__FP8MobyType(struct MobyType *type)
{
    D_L09_00293398.type = type;
    D_L09_002933AC = STREAK_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[279], 0, 0, 1, 1, 0, 1, 10, 0));
    g_aSteamyAcid_streammat =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            10, g_ParticleTextureHandles[284], 0, 0, 1, 0, 0, 1, 7, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L09_003D5D28, 0x6DBE0EA3, D_L09_002D3F10, 2);
}
