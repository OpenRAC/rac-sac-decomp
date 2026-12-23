/* PulseRing_Init__Fv -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the pulse ring effect and its material, the first time it
 * is called.
 */

typedef struct ACTOR_Type ACTOR_Type;
typedef struct ACTOR_Troupe ACTOR_Troupe;

extern unsigned char D_L11_00285A6C;            /* already initialised */
extern ACTOR_Troupe D_L11_003CD998;
extern const ACTOR_Type D_L11_002C78D8;
extern int D_L11_0033EBF0;                      /* texture */
extern unsigned int D_L11_003CD990;             /* material */

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe, const ACTOR_Type *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

void PulseRing_Init__Fv(void)
{
    if (!D_L11_00285A6C) {
        ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L11_003CD998, &D_L11_002C78D8);
        D_L11_00285A6C = 1;
        D_L11_003CD990 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L11_0033EBF0, 0, 0, 0, 0, 0, 2, 5, 0);
    }
}
