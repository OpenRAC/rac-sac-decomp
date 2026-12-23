/* QWARK_PostInit__FP6PLAYER -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Second part of Qwark's setup: registers his two smoke trails and finds his
 * footstep sounds.
 */

struct PLAYER;
struct GENPAR_SmokeTrailConfig;
struct FootstepSounds;

extern int g_ParticleTextureHandles[];
extern struct GENPAR_SmokeTrailConfig D_L11_002855E0;
extern struct GENPAR_SmokeTrailConfig D_L11_00285628;
extern unsigned int D_L11_00285684;                                 /* the first smoke trail */
extern unsigned int D_L11_00285688;                                 /* the second smoke trail */
extern struct FootstepSounds D_L11_003CABB0;

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void GENPAR_SmokeTrailRefreshConfig__FP23GENPAR_SmokeTrailConfigUi(struct GENPAR_SmokeTrailConfig *config, unsigned int material);
extern unsigned int GENPAR_SmokeTrailRegister__FUi(unsigned int material);
extern void Footstep_InitSounds__FP14FootstepSoundsUiUi(struct FootstepSounds *sounds, unsigned int footLibrary, unsigned int library);

void QWARK_PostInit__FP6PLAYER(struct PLAYER *self)
{
    unsigned int material;

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(14, g_ParticleTextureHandles[6], 0, 0, 1, 1, 0, 1, 10, 0);
    GENPAR_SmokeTrailRefreshConfig__FP23GENPAR_SmokeTrailConfigUi(&D_L11_002855E0, material);
    D_L11_00285684 = GENPAR_SmokeTrailRegister__FUi(material);

    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(15, g_ParticleTextureHandles[6], 0, 0, 1, 1, 0, 3, 10, 0);
    GENPAR_SmokeTrailRefreshConfig__FP23GENPAR_SmokeTrailConfigUi(&D_L11_00285628, material);
    D_L11_00285688 = GENPAR_SmokeTrailRegister__FUi(material);

    Footstep_InitSounds__FP14FootstepSoundsUiUi(&D_L11_003CABB0, 0x6DBE0EA3, 0x8D506644);
}
