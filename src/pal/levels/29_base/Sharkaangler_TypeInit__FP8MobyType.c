/* Sharkaangler_TypeInit__FP8MobyType -- 340 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares the angler type: the flashlight system, the reciprocals of its
 * flashlight's sizes, the spring that bobs it, two materials and two sounds.
 */

struct MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00; /* 0x00 */
    unsigned int word_04; /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct FlashlightParams {
    float field_00;    /* 0x00 */
    float size[3];     /* 0x04 */
    float invSize[3];  /* 0x10 */
} FlashlightParams;

extern FlashlightParams D_L29_0027F3F8;
extern char D_L29_003C8258[];
extern unsigned int D_L29_003C8268;
extern unsigned int D_L29_003C826C;
extern SOUND_ASSET_HANDLE D_L29_003C4DD8[];
extern SOUND_ASSET_HANDLE D_L29_003C4DE0[];
extern const unsigned int D_L29_002C1D90[];
extern const unsigned int D_L29_002C1D98[];
extern int g_ParticleTextureHandles[];

extern void Flashlight_Init__Fv(void);
extern void MU_UnderdampedSpringSetup__FP11SpringCoefffff(void *spring, float stiffness, float damping, float step);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id, const unsigned int *list, int count);

static __inline__ float Reciprocal(float x)
{
    return 1.0f / x;
}

void Sharkaangler_TypeInit__FP8MobyType(struct MobyType *type)
{
    Flashlight_Init__Fv();
    D_L29_0027F3F8.invSize[0] = Reciprocal(D_L29_0027F3F8.size[0]);
    D_L29_0027F3F8.invSize[1] = Reciprocal(D_L29_0027F3F8.size[1]);
    D_L29_0027F3F8.invSize[2] = Reciprocal(D_L29_0027F3F8.size[2]);
    MU_UnderdampedSpringSetup__FP11SpringCoefffff(D_L29_003C8258, 1.04719758f, 0.0f, 1.0f / 25.0f);
    D_L29_003C8268 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        9, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 1, 10, 2);
    D_L29_003C826C = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        17, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 2, 0);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L29_003C4DD8, 0x6DBE0EA3, D_L29_002C1D90, 1);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L29_003C4DE0, 0xBE5C351D, D_L29_002C1D98, 1);
}
