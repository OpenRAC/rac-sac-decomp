/* PAUSEMODE_ResetReusableTextBuffer__Fv -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

extern char g_reusableTextBuffer_FE_1B27D8[];
extern char *g_TextBuffAllocCounter;

void PAUSEMODE_ResetReusableTextBuffer__Fv(void)
{
    g_TextBuffAllocCounter = g_reusableTextBuffer_FE_1B27D8;
}
