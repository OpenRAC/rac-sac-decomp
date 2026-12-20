/* scePadEnd -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/scePadEnd.c (commit 3470a58cb).
 */

/* scePadEnd -- libpad teardown. */
typedef unsigned int u32;

extern int scePadSetDmaCallback(int callback);
extern int sceSifCallRpc(void *cd, unsigned int rpcNum, unsigned int mode,
                         void *send, int ssize, void *receive, int rsize,
                         void *end_func, void *end_param);
extern void sceSifRemoveCmdHandler(unsigned int id);
extern u32 D_FE_0010A848;
extern u32 D_FE_0010A854;
extern u32 D_FE_00251FC0[];
extern u32 D_FE_00252200[];

int scePadEnd(void) {
    if (D_FE_0010A848 == 0)
        return 1;
    scePadSetDmaCallback(0);
    D_FE_00252200[0] = 0xF;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, D_FE_00252200, 0x80,
                      D_FE_00252200, 0x80, 0, 0) < 0)
        return 0;
    sceSifRemoveCmdHandler(0x80000019);
    if (D_FE_00252200[3] == 1)
        D_FE_0010A848 = 0;
    D_FE_0010A854 = 0;
    return D_FE_00252200[3];
}
