/* func_00197960 -- 356 bytes.
 *
 * A function of the boot executable at 0x00197960; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a directory descriptor through the file server and waits for the
 * reply. Returns 0 on success, a negative server result as it is, -9 for a bad
 * descriptor or an unready server and -11 when the call fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceDclose.c.
 */

struct FsIob {
    int fd;
    int mode;
    int pad8;
    int padC;
};

struct FsCall {
    int sema;
    void *result;
    int result_size;
    int fd;
    void *buf;
    int size;
    int field18;
    int iob;
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsCall D_00291840;
extern int D_001D01A4;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern const char D_002059E8[];
extern struct FsIob *func_00195590(int);
extern int func_00195A10(int);
extern void func_00195A40(void);
extern int func_00190D60(struct SemaParam *);
extern int func_00190D70(int);
extern int func_00190DA0(int);
extern int func_001954A0(void *, int, int, void *, int, void *, int, void *, void *, void *);

int func_00197960(int fd)
{
    struct FsCall *call = &D_00291840;
    struct SemaParam params;
    struct FsIob *iob = func_00195590(fd);
    int result;
    int sema;
    int queued;

    func_00195A10(10);
    if (D_001D01A4 == 0 || iob == 0 || iob->mode == 0) {
        func_00195A40();
        return -9;
    }

    call->fd = iob->fd;
    params.max_count = 1;
    params.option = (unsigned int)D_002059E8;
    params.init_count = 0;
    sema = func_00190D60(&params);
    call->sema = sema;
    call->result = &result;
    call->result_size = sizeof(result);

    if (func_001954A0(D_00292F40, 10, 0, call, 20, D_00292480, 4, 0, 0, 0) < 0) {
        func_00190D70(sema);
        func_00195A40();
        return -11;
    }
    iob->mode = 0;
    queued = *(int *)((unsigned int)D_00292480 | 0x20000000);
    func_00195A40();
    if (!queued) {
        func_00190D70(sema);
        return -11;
    }
    func_00190DA0(sema);
    func_00190D70(sema);
    if (result < 0)
        return result;
    return 0;
}
