/* PAUSEMENU_SetScrollBar__FP10tPAUSEMENUssss20ePAUSEMENU_SCROLLBARbi -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_0B9F58.c (commit 3470a58cb).
 */

static __inline__ int Abs(int v)
{
    return v < 0 ? -v : v;
}

int PAUSEMENU_SetScrollBar__FP10tPAUSEMENUssss20ePAUSEMENU_SCROLLBARbi(char *record, short left, short top, short right,
                short bottom, int value, unsigned char mode, int size)
{
    int width;

    *(int *)(record + 0x8c) = bottom;
    *(int *)(record + 0x88) = top;
    *(int *)(record + 0x98) = value;
    *(unsigned char *)(record + 0x9c) = mode;
    *(int *)(record + 0x90) = left;
    *(int *)(record + 0x94) = right;
    width = Abs(right - left);
    if ((size << 1) >= width + 1)
        size = width / 5;
    *(int *)(record + 0xa0) = size;
    return 1;
}
