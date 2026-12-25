/* Init__16MobyBoneGlowType -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the bone glow effects, then the material and the
 * particle system they draw with.
 */

extern char D_L03_003DEF18[];
extern const char D_L03_002DA018[];
extern char D_L03_00297300[];
extern int D_L03_00350620;
extern int D_L03_002972FC;
extern struct { unsigned int id; } g_mbg_glowmat;
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void GENPAR_MobyBoneGlowRefreshConfig__FP25GENPAR_MobyBoneGlowConfigUi(void *config, unsigned int material);
extern int GENPAR_MobyBoneGlowRegister__FUi(unsigned int material);

void Init__16MobyBoneGlowType(void *self)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L03_003DEF18, D_L03_002DA018);
    g_mbg_glowmat.id = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(11, D_L03_00350620, 0, 0, 1, 0, 0, 3, 10, 0);
    GENPAR_MobyBoneGlowRefreshConfig__FP25GENPAR_MobyBoneGlowConfigUi(D_L03_00297300, g_mbg_glowmat.id);
    D_L03_002972FC = GENPAR_MobyBoneGlowRegister__FUi(g_mbg_glowmat.id);
}
