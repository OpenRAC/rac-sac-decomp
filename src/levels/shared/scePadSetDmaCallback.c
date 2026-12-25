/* scePadSetDmaCallback -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the function that is called when new controller data has arrived, and
 * keeps the global pointer of the caller for it. The server on the I/O processor
 * is told to send the event when the first function is set and to stop when the
 * function is taken away. Returns the function set before.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/0013C2E8.c (GPL-3.0).
 */

/* Stores the global pointer, which C cannot name, in memory. */
static __inline__ void EeStoreGp(void **p)
{
    __asm__ __volatile__("sw $28,%0" : "=m"(*p));
}

typedef struct PadEventRequest {
    int command;
    int enabled;
} PadEventRequest;

extern int sceSifCallRpc(void *client, int number, int mode, void *send, int sendSize, void *receive, int receiveSize, void *callback, void *argument);
extern int DIntr(void);
extern int EIntr(void);
extern unsigned char D_FE_00251FC0[];
extern int D_FE_0010A850;
extern PadEventRequest D_FE_00252200;
extern void *D_FE_00252280;

int scePadSetDmaCallback(int callback)
{
    int previous;
    int enabled;
    PadEventRequest *request;

    previous = D_FE_0010A850;
    if (callback == 0) {
        request = &D_FE_00252200;
        request->command = 0x18;
        D_FE_0010A850 = 0;
        request->enabled = 0;
        while (sceSifCallRpc(D_FE_00251FC0, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
        return previous;
    }
    if (previous == 0) {
        request = &D_FE_00252200;
        request->command = 0x18;
        request->enabled = 1;
        while (sceSifCallRpc(D_FE_00251FC0, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
    }
    enabled = DIntr();
    EeStoreGp(&D_FE_00252280);
    D_FE_0010A850 = callback;
    if (enabled == 1) {
        EIntr();
    }
    return previous;
}
