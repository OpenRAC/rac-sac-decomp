/* Init__14MobyPoisonType -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the pool of poison effects and registers the smoke they give off.
 */

typedef struct ACTOR_Type ACTOR_Type;
typedef struct ACTOR_Troupe ACTOR_Troupe;

extern ACTOR_Troupe D_L03_003DF380;
extern const ACTOR_Type D_L03_002DA068;
extern int D_L03_00350238;
extern int D_L03_00297460;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe, const ACTOR_Type *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);

void Init__14MobyPoisonType(void *self)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L03_003DF380, &D_L03_002DA068);
    D_L03_00297460 = Smoke_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x14, D_L03_00350238, 0, 1, 1, 1, 0, 3, 6, 0));
}
