/* Init__17LightningTreeType -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the pool of the lightning trees and the material they are drawn with.
 */

typedef struct ACTOR_Type {
    unsigned int actorOffset;       /* 0x00 */
    unsigned int actorSize;         /* 0x04 */
} ACTOR_Type;

extern int D_L01_003B2D60;          /* the pool of trees */
extern const ACTOR_Type D_L01_002AF2E0;
extern int D_L01_00325890;          /* the lightning texture */
extern unsigned int g_LightningTree_material2;

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend,
    int format, int prim);

void Init__17LightningTreeType(void)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(&D_L01_003B2D60, &D_L01_002AF2E0);
    g_LightningTree_material2 =
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            11, D_L01_00325890, 0, 1, 1, 0, 1, 3, 6, 0);
}
