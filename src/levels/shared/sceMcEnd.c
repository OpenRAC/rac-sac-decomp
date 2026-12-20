/* sceMcEnd -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcEnd.c (commit 3470a58cb).
 */

/* sceMcEnd: removes the RPC queue and client, deletes both semaphores and
 * invalidates the command semaphore. */
extern int D_FE_0010A904[];
extern int D_FE_0010A908[];
extern int D_FE_0010A90C[];
extern int sceMcSync(int, int *, int *);
extern int TerminateThread(int);
extern int DeleteThread(int);
extern int DeleteSema(int);
extern int sceSifRemoveRpc(void *, void *);
extern int sceSifRemoveRpcQueue(void *);
extern int D_FE_002538C0[];
extern int D_FE_002538D8[];

int sceMcEnd(void) {
    if (D_FE_0010A904[0] >= 0) {
        sceMcSync(0, 0, 0);
        if (D_FE_0010A90C[0] >= 0) {
            TerminateThread(D_FE_0010A90C[0]);
            DeleteThread(D_FE_0010A90C[0]);
            D_FE_0010A90C[0] = -1;
            sceSifRemoveRpc(D_FE_002538D8, D_FE_002538C0);
            sceSifRemoveRpcQueue(D_FE_002538C0);
        }
        DeleteSema(D_FE_0010A904[0]);
        D_FE_0010A904[0] = -1;
        DeleteSema(D_FE_0010A908[0]);
    }
    return 1;
}
