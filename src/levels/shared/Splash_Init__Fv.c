/* Splash_Init__Fv -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of the splash effect and its material, the first time it
 * is called.
 */

typedef struct ACTOR_Type ACTOR_Type;
typedef struct ACTOR_Troupe ACTOR_Troupe;

extern unsigned char D_L01_0026CB99;            /* already initialised */
extern ACTOR_Troupe D_L01_003B2AF0;
extern const ACTOR_Type D_L01_002AE8A0;
extern int D_L01_00325908;                      /* texture */
extern unsigned int D_L01_003B2AEC;             /* material */

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(ACTOR_Troupe *troupe, const ACTOR_Type *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);

void Splash_Init__Fv(void)
{
    if (!D_L01_0026CB99) {
        ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B2AF0, &D_L01_002AE8A0);
        D_L01_0026CB99 = 1;
        D_L01_003B2AEC = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x18, D_L01_00325908, 0, 0, 0, 0, 0, 3, 2, 0);
    }
}
