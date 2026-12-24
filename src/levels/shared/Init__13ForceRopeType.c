/* Init__13ForceRopeType -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the troupe of rope actors and builds the material the ropes are
 * drawn with.
 */

struct ACTOR_Troupe;
struct ACTOR_Type;

extern struct ACTOR_Troupe D_L01_003B2C68;          /* rope actors */
extern const struct ACTOR_Type D_L01_002AF288;
extern int D_L01_0032543C;                          /* rope texture */
extern unsigned int D_L01_003B2C84;                 /* rope material */

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(
    struct ACTOR_Troupe *troupe, const struct ACTOR_Type *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);

void Init__13ForceRopeType(void)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B2C68, &D_L01_002AF288);
    D_L01_003B2C84 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        11, D_L01_0032543C, 0, 0, 1, 1, 1, 1, 7, 0);
}
