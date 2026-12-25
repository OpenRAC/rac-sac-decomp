/* PAUSEMODE_AllocReusableTextBuffer__FUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reserves room in the reusable text buffer and returns where it starts, or 0 when the
 * remaining room is too small.
 */

extern unsigned int g_TextBuffAllocCounter;

extern unsigned int PAUSEMODE_RemainingReusableTextBuffer__Fv(void);

unsigned int PAUSEMODE_AllocReusableTextBuffer__FUi(unsigned int size)
{
    unsigned int start;

    if (PAUSEMODE_RemainingReusableTextBuffer__Fv() < size) {
        return 0;
    }
    start = g_TextBuffAllocCounter;
    g_TextBuffAllocCounter = start + size;
    return start;
}
