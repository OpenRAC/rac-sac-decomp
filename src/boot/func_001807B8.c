/* func_001807B8 -- 172 bytes.
 *
 * A function of the boot executable at 0x001807B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Shuts down the memory card library when it is set up. It waits for the
 * running command, stops and deletes the library's thread, removes its handler
 * from the queue and the queue itself, and deletes both semaphores. Always
 * returns 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcEnd.c.
 */

extern int D_001CD8E4[];
extern int D_001CD8E8[];
extern int D_001CD8EC[];
extern int func_00181038(int, int *, int *);
extern int func_00190BB0(int);
extern int func_00190B70(int);
extern int func_00190D70(int);
extern int func_00194FA0(void *, void *);
extern int sceSifRemoveRpcQueue(void *);
extern int D_0028C2C0[];
extern int D_0028C2D8[];

int func_001807B8(void) {
    if (D_001CD8E4[0] >= 0) {
        func_00181038(0, 0, 0);
        if (D_001CD8EC[0] >= 0) {
            func_00190BB0(D_001CD8EC[0]);
            func_00190B70(D_001CD8EC[0]);
            D_001CD8EC[0] = -1;
            func_00194FA0(D_0028C2D8, D_0028C2C0);
            sceSifRemoveRpcQueue(D_0028C2C0);
        }
        func_00190D70(D_001CD8E4[0]);
        D_001CD8E4[0] = -1;
        func_00190D70(D_001CD8E8[0]);
    }
    return 1;
}
