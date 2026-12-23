/* ArenaSpiderBot_InitType__FP8MobyType -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares everything the spider bots share: particle systems, laser lines,
 * footstep surface names and sounds, and the voice sounds.
 */

typedef struct MobyType MobyType;
typedef struct PAR_Group PAR_Group;
typedef struct PAR_UpdateAndTesselateContext PAR_UpdateAndTesselateContext;
typedef struct { unsigned int handle; } SOUND_ASSET_HANDLE;

typedef struct FootstepSounds {
    char pad_000[0x240];
} FootstepSounds;

typedef int (*UpdateFn)(void *data, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

extern int g_ParticleTextureHandles[];
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int STREAK_RegisterParticleSystem__FUi(unsigned int material);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern int Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(
    void *data, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);
extern int Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend, UpdateFn update);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(FootstepSounds *sounds, unsigned int bank, unsigned int name);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(
    SOUND_ASSET_HANDLE *sounds, unsigned int bank, const unsigned int *names, int count);

extern int D_L03_00295100;                  /* streak particles */
extern int D_L03_00295104;                  /* dust particles */
extern unsigned int D_L03_00295108;         /* surface names */
extern unsigned int D_L03_0029510C;
extern unsigned int D_L03_00295110;
extern int D_L03_00295118;                  /* additive streaks */
extern int D_L03_002951B0;                  /* additive dust */
extern int D_L03_002951B4;                  /* laser lines */
extern int D_L03_002951B8;
extern FootstepSounds D_L03_003D7730[3];
extern SOUND_ASSET_HANDLE D_L03_003D7DF0[4];
extern const unsigned int D_L03_002D5AD0[];
extern const char D_L03_002D07E0[];         /* "foot_metal" */
extern const char D_L03_002D07F0[];         /* "foot_stone" */
extern const char D_L03_002D0800[];         /* "foot_sand" */

void ArenaSpiderBot_InitType__FP8MobyType(MobyType *type)
{
    unsigned int material;

    if (D_L03_00295100 == -1)
        D_L03_00295100 = STREAK_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x12, g_ParticleTextureHandles[94], 0, 0, 1, 1, 0, 3, 10, 0));
    if (D_L03_00295104 == -1)
        D_L03_00295104 = DUST_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
                0x12, g_ParticleTextureHandles[125], 0, 0, 1, 1, 0, 1, 10, 0));

    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x15);

    D_L03_00295108 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L03_002D07E0);
    D_L03_0029510C = SIG_CalcCaseInsensitiveSignature__FPCc(D_L03_002D07F0);
    D_L03_00295110 = SIG_CalcCaseInsensitiveSignature__FPCc(D_L03_002D0800);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0xB, g_ParticleTextureHandles[288], 0, 0, 1, 0, 1, 3, 5, 0);
    D_L03_00295118 = STREAK_RegisterParticleSystem__FUi(material);
    D_L03_002951B0 = DUST_RegisterParticleSystem__FUi(material);

    D_L03_002951B4 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        0xB, g_ParticleTextureHandles[102], 0, 0, 1, 3,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);
    D_L03_002951B8 = Line_RegisterSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendModePFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_i(
        0xA, g_ParticleTextureHandles[102], 0, 0, 1, 2,
        Line_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext);

    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D7730[0], 0x6DBE0EA3, 0xFB100AD1);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D7730[1], 0x6DBE0EA3, 0xFB100AD1);
    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L03_003D7730[2], 0x6DBE0EA3, 0x678A6238);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L03_003D7DF0, 0x24446D92, D_L03_002D5AD0, 4);
}
