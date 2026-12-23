/* scePadGetState -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the pad state for a port and slot. A slot that is not open
 * reports 0x63. Otherwise the pad frame is read and its state and request
 * bytes decide the result: the pair (6, 2) reports 5, anything else reports
 * the state byte.
 */

typedef struct PadSlot {
    char pad_00[0x10];
    int open;                    /* 0x10 */
    char pad_14[0x08];           /* 0x14 */
} PadSlot;                       /* size 0x1C */

typedef struct PadPort {
    PadSlot slot[4];             /* 0x00: size 0x70 */
} PadPort;

extern PadPort D_FE_00252010[];
extern void func_FE_0C95F0(int port, int slot, unsigned char *state);

int scePadGetState(int port, int slot)
{
    unsigned char state[0x80];

    if (D_FE_00252010[port].slot[slot].open == 0) {
        return 0x63;
    }
    func_FE_0C95F0(port, slot, state);
    if (state[0x70] == 6) {
        if (state[0x71] == 2) {
            return 5;
        }
    }
    return state[0x70];
}
