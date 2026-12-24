/* func_001962C8 -- 376 bytes.
 *
 * A function of the boot executable at 0x001962C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes an open file through the file server and waits for the reply. Clears
 * the slot when the call succeeds. Returns 0, a negative server result as it
 * is, -9 for a bad descriptor or an unready server, or -11 when the call
 * fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceClose.c.
 */

typedef struct {
    int handle;
    int active;
} CloseIob;

typedef struct {
    int sema;
    int result;
    int size;
    int handle;
    int slot;
} CloseState;

typedef struct {
    int count;
    int maxCount;
    int initialCount;
    int waitThreads;
    int attr;
    const char *name;
} CloseSema;

extern CloseState D_00291840;
extern unsigned char D_00292D40[];
extern unsigned char D_00292480[];
extern unsigned char D_00292F40[];
extern int D_001D01A4;
extern const char D_002058F8[];

extern CloseIob *func_00195590(unsigned int fd);
extern int func_00195A10(int n);
extern void func_00195A40(void);
extern int func_00190D60(CloseSema *sema);
extern int func_00190D70(int sid);
extern int func_00190DA0(int sid);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_001962C8(unsigned int fd) {
    CloseSema sema;
    int result;
    int sid;
    int rpcResult;
    CloseIob *iob;
    CloseState *state = &D_00291840;

    iob = func_00195590(fd);
    func_00195A10(1);
    if (D_001D01A4 == 0 || iob == 0 || iob->active == 0) {
        func_00195A40();
        return -9;
    }
    state->handle = iob->handle;
    state->slot = ((char *)iob - (char *)D_00292D40) >> 4;
    sema.maxCount = 1;
    sema.name = D_002058F8;
    sema.initialCount = 0;
    sid = func_00190D60(&sema);
    state->sema = sid;
    state->result = (int)&result;
    state->size = 4;
    rpcResult = func_001954A0(D_00292F40, 1, 0, state, 0x14,
                           D_00292480, 4, 0, 0, 0);
    if (rpcResult < 0) {
        func_00190D70(sid);
        func_00195A40();
        return -11;
    }
    iob->active = 0;
    rpcResult = *(int *)((unsigned int)D_00292480 | 0x20000000);
    func_00195A40();
    if (rpcResult == 0) {
        func_00190D70(sid);
        return -11;
    }
    func_00190DA0(sid);
    func_00190D70(sid);
    if (result < 0) {
        return result;
    }
    return 0;
}
