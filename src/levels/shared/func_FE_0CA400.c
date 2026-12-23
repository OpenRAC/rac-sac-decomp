/* func_FE_0CA400 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends request 0x12 to the pad server over SIF RPC and returns the fourth word of its answer,
 * or 0 when the call fails.
 */

struct PadRpcRecord {
    int type;       /* 0x00 */
    int a0;         /* 0x04 */
    int a1;         /* 0x08 */
    int result;     /* 0x0C */
};

extern int D_FE_00251FC0[];
extern struct PadRpcRecord D_FE_00252200;

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int func_FE_0CA400(void)
{
    struct PadRpcRecord *d = &D_FE_00252200;

    d->type = 0x12;
    if (sceSifCallRpc(D_FE_00251FC0, 1, 0, d, 0x80, d, 0x80, 0, 0) < 0) {
        return 0;
    }
    return d->result;
}
