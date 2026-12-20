/* scePadGetReqState -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the request state byte of the pad on the given port and slot, or 0
 * when that pad has not been opened.
 */

typedef struct PadSlot {
    char pad_00[0x10];
    int opened;                     /* 0x10 */
    char pad_14[8];
} PadSlot;

extern PadSlot D_FE_00252010[][4];

extern unsigned char *func_FE_0C95F0(int port, int slot, int flag);

int scePadGetReqState(int port, int slot)
{
    int state;

    if (D_FE_00252010[port][slot].opened == 0) {
        state = 0;
    } else {
        state = func_FE_0C95F0(port, slot, 0)[0x71];
    }
    return state;
}
