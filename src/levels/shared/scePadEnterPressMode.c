/* scePadEnterPressMode -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts pressure mode on the pad of the given port and slot when that pad
 * is open; returns 0 when it is not.
 *
 * Adapted from rac-sac-decomp src/levels/shared/scePadGetFrameCount.c.
 */

typedef struct PadSlot {
    char pad_00[0x10];
    int opened;                     /* 0x10 */
    char pad_14[8];
} PadSlot;

extern PadSlot D_FE_00252010[][4];

extern int func_FE_0CA080(int port, int slot, int flags);

int scePadEnterPressMode(int port, int slot)
{
    int r;

    if (D_FE_00252010[port][slot].opened == 0) {
        r = 0;
    } else {
        r = func_FE_0CA080(port, slot, 0xFFF);
    }
    return r;
}
