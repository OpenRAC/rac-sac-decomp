/* HUDHEALTHBAR_Render__Fv -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the health bar. Nothing of the bar is left in this version of the game:
 * the function only asks for the render context again and again, without using it.
 *
 * The retail code also counts to eight in a loop with an empty body.
 */

typedef struct DRAW_RenderContext DRAW_RenderContext;
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int back);

void HUDHEALTHBAR_Render__Fv(void)
{
    unsigned int i;

    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    DRAW_GetRenderContext__Fb(0);
    for (i = 0; i < 8; i++)
        ;
}
