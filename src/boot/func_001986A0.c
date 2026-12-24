/* func_001986A0 -- 572 bytes.
 *
 * A function of the boot executable at 0x001986A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the position of an open file through the file server and returns the
 * new 64-bit position. For a file opened without waiting it puts the
 * completion semaphore into the queue, negates the number in the request and
 * returns 0 at once. Returns -9 for a bad descriptor or an unready server and
 * -11 when the call fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceLseek64.c.
 */

struct FsIob {
    int fd;
    int mode;
    int pad8;
    int padC;
};

struct FsSeekCall {
    int sema;            /* +0x00 */
    void *result;        /* +0x04 */
    int result_size;     /* +0x08 */
    int fd;              /* +0x0C */
    long offset;         /* +0x10 */
    int whence;          /* +0x18 */
    int iob;             /* +0x1C */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsSeekCall D_00291840;
extern struct FsIob D_00292D40[];
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern const char D_00205A90[];
extern int D_001D01A4;
extern int D_001D01B4;
extern volatile int D_001D0120[32];

extern struct FsIob *func_00195590(int fd);
extern int func_00195A10(int operation);
extern void func_00195A40(void);
extern int func_00190D60(struct SemaParam *);
extern int func_00190D70(int);
extern int func_00190D80(int);
extern int func_00190DA0(int);
extern int func_001954A0(void *client, int command, int mode, void *request, int request_size,
                      void *reply, int reply_size, void (*completion)(void *), void *argument,
                      int no_retry);

long func_001986A0(int fd, long offset, int whence)
{
    struct FsSeekCall *call = &D_00291840;
    struct FsIob *iob;
    struct SemaParam sp;
    long result;
    int mode;
    int sema;
    int ret;
    int i;

    iob = func_00195590(fd);
    func_00195A10(0x16);
    if (D_001D01A4 == 0 || iob == 0 || iob->mode == 0) {
        func_00195A40();
        return -9;
    }
    mode = iob->mode;
    call->fd = iob->fd;
    call->offset = offset;
    call->whence = whence;
    call->iob = iob - D_00292D40;
    sp.max_count = 1;
    sp.option = (unsigned int)D_00205A90;
    sp.init_count = 0;
    sema = func_00190D60(&sp);
    call->result = &result;
    call->result_size = 8;
    call->sema = sema;
    if (mode & 0x8000) {
        func_00190DA0(D_001D01B4);
        for (i = 0; i < 32; i++) {
            if (D_001D0120[i] == -1) {
                D_001D0120[i] = call->sema;
                call->sema = -call->sema;
                break;
            }
        }
        func_00190D80(D_001D01B4);
    }
    if (func_001954A0(D_00292F40, 0x16, 0, &D_00291840, 0x20, D_00292480, 4, 0, 0,
                   mode & 0x8000) < 0) {
        func_00190D70(sema);
        func_00195A40();
        return -11;
    }
    ret = *(int *)((unsigned int)D_00292480 | 0x20000000);
    func_00195A40();
    if (ret == 0) {
        func_00190D70(sema);
        return -11;
    }
    if (mode & 0x8000) {
        func_00190D70(sema);
        return 0;
    }
    func_00190DA0(sema);
    func_00190D70(sema);
    return result;
}
