/* func_FE_0CA080 -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends a four-word request record to the pad server over SIF RPC and,
 * when the server answers 1, runs the follow-up helper.
 *
 * Adapted from rac5-sm-decomp src/boot/scePadSetMainMode.c.
 */
struct PadRpcRecord {
    int type;       /* 0x00 */
    int a0;         /* 0x04 */
    int a1;         /* 0x08 */
    int a2;         /* 0x0C */
    int result;     /* 0x10 */
};

extern int D_FE_00251FC0[];
extern struct PadRpcRecord D_FE_00252200;

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, int);
extern int func_FE_0C98C8(int, int, int);

int func_FE_0CA080(int a0, int a1, int a2) {
    struct PadRpcRecord *d = &D_FE_00252200;

    d->type = 10;
    d->a0 = a0;
    d->a1 = a1;
    d->a2 = a2;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, d, 0x80, d, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (d->result == 1) {
        func_FE_0C98C8(a0, a1, 2);
    }
    return d->result;
}
