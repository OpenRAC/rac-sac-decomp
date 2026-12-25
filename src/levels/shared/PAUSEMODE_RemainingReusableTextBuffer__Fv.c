/* PAUSEMODE_RemainingReusableTextBuffer__Fv -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many bytes of the reusable text buffer are still free.
 */

extern char D_FE_001B27D8[];
extern char *g_TextBuffAllocCounter;

extern int PAUSEMODE_GetReusableTextBufferSize__Fv(void);

int PAUSEMODE_RemainingReusableTextBuffer__Fv(void)
{
    return PAUSEMODE_GetReusableTextBufferSize__Fv() - (g_TextBuffAllocCounter - D_FE_001B27D8);
}
