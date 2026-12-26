/* OperaMothra_InitType__FP8MobyType -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the sine and cosine of the Mothra's attack cone, registers its particle
 * systems and materials, sets up the laser beams and looks up its sounds.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;
struct PAR_Group;
struct PAR_UpdateAndTesselateContext;

typedef void *(*PAR_UpdateFn)(void *data, int unused, const struct PAR_Group *group,
                              const struct PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern float D_L18_00214438;
extern float D_L18_0021443C;
extern int D_L18_00214440;
extern int D_L18_00214444;
extern int D_L18_00214448;
extern int D_L18_0021444C;
extern SOUND_ASSET_HANDLE D_L18_0034AFC0[];
extern const unsigned int D_L18_0024CF00[];
extern float cosf(float x);
extern float sqrtf(float x);

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);

extern int EnergyCharge_Register__FUi(unsigned int material);
extern int FIRESMOKE_RegisterSystem__FUi(unsigned int material);
extern int Sparkle_Register__FUi(unsigned int material);
extern void SecurityLaserBeam_Init__Fv(void);

extern void *Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *data, int unused, const struct PAR_Group *group, const struct PAR_UpdateAndTesselateContext *context);

extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, PAR_UpdateFn update);

extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles, unsigned int bank,
                                                             const unsigned int *list, int count);

static __inline__ float SineFromCosine(float cosine)
{
    return sqrtf(1.0f - cosine * cosine);
}

static __inline__ void SinCos2(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);

    *sine = SineFromCosine(c);
    *cosine = c;
}

void OperaMothra_InitType__FP8MobyType(struct MobyType *type)
{
     SinCos2(0.2f, &D_L18_00214438, &D_L18_0021443C);
    D_L18_00214440 = EnergyCharge_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            24, g_ParticleTextureHandles[187], 0, 1, 1, 1, 0, 3, 10, 0));
    D_L18_00214444 =
        Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
            16, g_ParticleTextureHandles[7], 0, 0, 0, 3,
            Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L18_00214448 = FIRESMOKE_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            20, g_ParticleTextureHandles[99], 0, 0, 1, 1, 0, 7, 0, 0));
    D_L18_0021444C = Sparkle_Register__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[19], 0, 0, 1, 1, 0, 3, 0, 0));
    SecurityLaserBeam_Init__Fv();
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L18_0034AFC0, 0x6DBE0EA3, D_L18_0024CF00, 7);
}
