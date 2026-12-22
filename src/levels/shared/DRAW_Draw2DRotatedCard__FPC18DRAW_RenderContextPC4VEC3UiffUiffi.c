/* DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards to the rotated 2D card drawing helper, with the render
 * context's arguments.
 *
 * Adapted from src/levels/shared/KickoffMoby__21ArenaSpiderBotContentP4MobyN21Pv.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

extern unsigned int DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(unsigned long long, unsigned long long, unsigned long long, unsigned long long);

unsigned int DRAW_Draw2DRotatedCard__FPC18DRAW_RenderContextPC4VEC3UiffUiffi(unsigned long long argument1, unsigned long long argument2, unsigned long long argument3, unsigned long long argument4, unsigned long long argument5)
{
    return DRAW_Draw2DRotatedCard__FPC4VEC3UiffUiffi(argument2, argument3, argument4, argument5);
}
