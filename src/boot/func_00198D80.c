/* func_00198D80 -- 480 bytes.
 *
 * A function of the boot executable at 0x00198D80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a path and the address and size of the caller's buffer to the file
 * server with request 0x19 and waits for the reply. The path is cut to 0x400
 * bytes, the size to 0x3FF, and the buffer is written back from the data cache
 * first. Returns the server's result, or -11 when the call fails or the server
 * refuses the request. The file lock is taken with 0x11, the number of the
 * rename command, and the length sent, 0x80C, is that of the request with two
 * paths that uses the same record.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceSync.c.
 */

typedef struct {
    int sema;            /* 0x00 */
    void *result;        /* 0x04 */
    int result_size;     /* 0x08 */
    int size;            /* 0x0C */
    void *buffer;        /* 0x10 */
    char path[0x400];    /* 0x14 */
} BufferCall;

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    const char *name;
} CallSema;

extern BufferCall D_00291840;
extern int D_001D01A4;
extern int D_00292F40[];
extern int D_00292480[];
extern const char D_00205AD8[];

extern int func_00195A10(int function);
extern void func_00195B38(void);
extern void func_001941C0(void *address, int size);
extern int func_00190D60(CallSema *sema);
extern int func_00190D70(int sid);
extern int func_00190DA0(int sid);
extern void func_00195A40(void);
extern int func_001954A0(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument, int no_retry);

int func_00198D80(char *path, void *buffer, unsigned int size) {
    BufferCall *call = &D_00291840;
    CallSema sp;
    int sema;
    int result;
    int status;
    int i;

    func_00195A10(0x11);
    if (D_001D01A4 == 0) func_00195B38();
    for (i = 0; i < 0x400; i++) {
        if ((call->path[i] = path[i]) == 0)
            break;
    }
    if (i == 0x400)
        call->path[0x3FF] = 0;
    if (size >= 0x400) size = 0x3FF;
    call->buffer = buffer;
    call->size = size;
    func_001941C0(buffer, size);
    sp.max_count = 1;
    sp.name = D_00205AD8;
    sp.init_count = 0;
    sema = func_00190D60(&sp);
    call->result = &result;
    call->sema = sema;
    call->result_size = 4;
    if (func_001954A0(D_00292F40, 0x19, 0, &D_00291840, 0x80C, D_00292480, 4, 0,
                      0, 0) < 0) {
        func_00190D70(sema);
        func_00195A40();
        return -11;
    }
    status = *(int *)((unsigned int)D_00292480 | 0x20000000);
    func_00195A40();
    if (status == 0) {
        func_00190D70(sema);
        return -11;
    }
    func_00190DA0(sema);
    func_00190D70(sema);
    return result;
}
