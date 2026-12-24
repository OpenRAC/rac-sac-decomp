/* func_00197AC8 -- 340 bytes.
 *
 * A function of the boot executable at 0x00197AC8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the next directory entry through the file server and waits for the
 * reply. Returns the server result, -9 for a bad descriptor or an unready
 * server and -11 when the call fails. In that last case the retail code waits
 * on the semaphore instead of deleting it.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceDread.c.
 */

struct FsIob {
    int fd;
    int mode;
    int pad8;
    int padC;
};

struct FsCall {
    int sema;            /* +0x00 */
    void *result;        /* +0x04 */
    int result_size;     /* +0x08 */
    int fd;              /* +0x0C */
    void *buf;           /* +0x10 */
    int size;            /* +0x14 */
    int unk18;           /* +0x18 */
    int iob;             /* +0x1C */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

extern struct FsCall D_00291840;
extern int D_001D01A4;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern char D_00205A00[];

extern struct FsIob *func_00195590(int fd);
extern int func_00195A10(int);
extern void func_00195A40(void);
extern int func_00190D60(struct SemaParam *);
extern int func_00190D70(int);
extern int func_00190DA0(int);
extern int func_001954A0(void *client, int command, int mode, void *request,
                       int request_size, void *reply, int reply_size,
                       void (*completion)(void *), void *argument, int no_retry);

int func_00197AC8(int fd, void *buf) {
    struct FsCall *call = &D_00291840;
    struct FsIob *iob;
    struct SemaParam sp;
    int result;
    int sema;
    int ret;

    iob = func_00195590(fd);
    func_00195A10(0xB);
    if (D_001D01A4 == 0 || iob == 0 || iob->mode == 0) {
        func_00195A40();
        return -9;
    }
    call->fd = iob->fd;
    call->buf = buf;
    sp.max_count = 1;
    sp.option = (unsigned)D_00205A00;
    sp.init_count = 0;
    sema = func_00190D60(&sp);
    call->sema = sema;
    call->result = &result;
    call->result_size = 4;
    if (func_001954A0(D_00292F40, 0xB, 0, call, 0x20, D_00292480, 4, 0, 0, 0) < 0) {
        func_00190DA0(sema);
        func_00195A40();
        return -11;
    }
    ret = *(int *)((unsigned)D_00292480 | 0x20000000);
    func_00195A40();
    if (ret == 0) {
        func_00190D70(sema);
        return -11;
    }
    func_00190DA0(sema);
    func_00190D70(sema);
    return result;
}
