/* Lvl01TimingController_InitType__FP8MobyType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the smoke system and the flares used by the timing section and sets up its
 * laser beams.
 */

struct MobyType;

typedef struct FlareConfig {
    char pad_00[0xA0];
} FlareConfig;

extern int D_L02_002C1A00;          /* smoke texture */
extern int D_L02_002120CC;          /* smoke system */
extern FlareConfig g_AttentionGetter_flareConfig[];

extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int FIRESMOKE_RegisterSystem__FUi(unsigned int material);
extern void SecurityLaserBeam_Init__Fv(void);
extern void AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(FlareConfig *config);

void Lvl01TimingController_InitType__FP8MobyType(struct MobyType *type)
{
    D_L02_002120CC = FIRESMOKE_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, D_L02_002C1A00, 0, 1, 1, 1, 0, 7, 0xA, 2));
    SecurityLaserBeam_Init__Fv();
    AttentionGetter_FlareRegister__FP27AttentionGetter_FlareConfig(g_AttentionGetter_flareConfig);
}
