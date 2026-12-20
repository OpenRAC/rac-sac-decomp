/* scePadSetMainMode -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/scePadSetMainMode.c (commit 3470a58cb).
 */

/* scePadSetMainMode -- sends the main-mode request (mode, lock option) for one pad slot to the pad server and commits it when the server answers 1. */
struct PadModeData {
    int type;
    int port;
    int slot;
    int mode;
    int option;
    int result;
};

extern int D_FE_00252200;
extern int D_FE_00251FC0[];

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int func_FE_0C98C8(int, int, int);

int scePadSetMainMode(int port, int slot, int mode, int option) {
    struct PadModeData *d = (struct PadModeData *)&D_FE_00252200;

    d->type = 6;
    d->port = port;
    d->slot = slot;
    d->mode = mode;
    d->option = option;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, d, 0x80, d, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (d->result == 1) {
        func_FE_0C98C8(port, slot, 2);
    }
    return d->result;
}
