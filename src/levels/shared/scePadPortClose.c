/* scePadPortClose -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the pad server to close a port and marks the slot as closed. Returns 0
 * when the port is not open or the call fails.
 */

typedef struct {
    int w0[4];
    int open;
    int w14[2];
} PadSlot;

extern PadSlot D_FE_00252010[2][4];
extern int D_FE_00252200[32];
extern int D_FE_00251FC0[];
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int scePadPortClose(int port, int slot)
{
    if (D_FE_00252010[port][slot].open == 0) {
        return 0;
    }
    D_FE_00252200[0] = 14;
    D_FE_00252200[1] = port;
    D_FE_00252200[2] = slot;
    D_FE_00252200[4] = 1;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, D_FE_00252200, 128, D_FE_00252200, 128, 0, 0) < 0) {
        return 0;
    }
    D_FE_00252010[port][slot].open = 0;
    return D_FE_00252200[3];
}
