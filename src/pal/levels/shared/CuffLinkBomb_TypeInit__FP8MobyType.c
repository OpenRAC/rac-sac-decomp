/* CuffLinkBomb_TypeInit__FP8MobyType -- 532 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Registers the particle systems, materials and sounds of the cuff link bomb
 * and precomputes the cosine and sine of the angle its spin turns by.
 * The retail code registers one material twice with the same arguments.
 */

typedef struct MobyType MobyType;
typedef struct SOUND_ASSET_HANDLE { unsigned int word_00, word_04; } SOUND_ASSET_HANDLE;
typedef struct ParticleSystemHandle { int id; } ParticleSystemHandle;
typedef struct CosSin { float c, s; } CosSin;

extern int g_ParticleTextureHandles[];
extern CosSin D_L01_003B1D40;
extern ParticleSystemHandle D_L01_0026B694;
extern ParticleSystemHandle D_L01_0026B698;
extern unsigned int D_L01_003B1D2C;
extern unsigned int D_L01_003B1D30;
extern unsigned int D_L01_003B1D34;
extern unsigned int D_L01_003B1D38;
extern SOUND_ASSET_HANDLE D_L01_003ACD20[4];
extern const unsigned int D_L01_002AB988[4];
extern void KABOOM_Register__F22KABOOM_SortedBuiltinID(int id);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern int RIBBON_RegisterLinear2DFlatSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(int layer, int texture, int zwrite, int colorKey, int bloom, int blend);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank, const unsigned int *ids, int count);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ void SetAngle(CosSin *out, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    out->s = s;
    out->c = c;
}

void CuffLinkBomb_TypeInit__FP8MobyType(MobyType *type)
{
    KABOOM_Register__F22KABOOM_SortedBuiltinID(12);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(53);
    D_L01_0026B694.id = RIBBON_RegisterLinear2DFlatSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(11, -2, 0, 0, 1, 1);
    D_L01_003B1D2C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[0x40C / 4], 0, 0, 1, 1, 0, 2, 10, 0);
    D_L01_003B1D30 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[0x4A0 / 4], 0, 0, 1, 1, 0, 3, 10, 0);
    D_L01_003B1D34 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[0x2EC / 4], 0, 0, 1, 1, 0, 3, 10, 2);
    D_L01_003B1D38 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(16, g_ParticleTextureHandles[0x2EC / 4], 0, 0, 1, 1, 0, 3, 10, 2);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L01_003ACD20, 0x29E37190, D_L01_002AB988, 4);
    SetAngle(&D_L01_003B1D40, 6.2831855f / 16.0f);
    D_L01_0026B698.id = STREAK_RegisterParticleSystem__FUi(DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, g_ParticleTextureHandles[0x480 / 4], 0, 0, 1, 0, 1, 3, 5, 0));
}
