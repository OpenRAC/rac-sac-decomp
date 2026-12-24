/* func_00197DD8 -- 588 bytes.
 *
 * A function of the boot executable at 0x00197DD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Changes the status fields of a file on the I/O processor. Copies a 64-byte
 * status record, a field mask and the path, cut at 1023 characters, into the
 * shared call block, sends it as command 0xD and waits on a private semaphore
 * for the reply. Returns the result of the server, or -11 when the call fails
 * or is refused.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceChstat.c.
 */

struct FileStat {
    unsigned int words[16];
};

struct FsCallCs {
    int sema;               /* +0x00 */
    void *result;           /* +0x04 */
    int result_size;        /* +0x08 */
    unsigned int mask;      /* +0x0C */
    struct FileStat stat;   /* +0x10 */
    unsigned char path[0x400]; /* +0x50 */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

extern struct FsCallCs D_00291840;
extern int D_001D01A4;
extern int D_00292F40[];
extern int D_00292480[];
extern char D_00205A30[];

extern int func_00195A10(int);
extern int func_00195B38(void);
extern int func_00190D60(struct SemaParam *);
extern int func_00190D70(int);
extern int func_00190DA0(int);
extern void func_00195A40(void);
extern void func_001941C0(void *address, int size);
extern int func_001954A0(void *client, int command, int mode, void *request,
                       int request_size, void *reply, int reply_size,
                       void (*completion)(void *), void *argument, int no_retry);

int func_00197DD8(const unsigned char *path, const struct FileStat *stat, unsigned int mask)
{
    struct FsCallCs *call = &D_00291840;
    struct SemaParam sp;
    int sema;
    int result;
    int status;
    int i;

    func_00195A10(0xD);
    if (D_001D01A4 == 0) func_00195B38();
    for (i = 0; i < 0x400; i++) {
        if ((call->path[i] = path[i]) == 0)
            break;
    }
    if (i == 0x400) {
        call->path[0x3FF] = 0;
        i = 0x3FF;
    }
    call->stat = *stat;
    call->mask = mask;
    sp.max_count = 1;
    sp.option = (unsigned)D_00205A30;
    sp.init_count = 0;
    sema = func_00190D60(&sp);
    call->result = &result;
    call->sema = sema;
    call->result_size = 4;
    func_001941C0(&D_00291840, sizeof(D_00291840));
    if (func_001954A0(D_00292F40, 0xD, 0, &D_00291840, i + 0x51, D_00292480,
                    4, 0, 0, 0) < 0) {
        func_00190D70(sema);
        func_00195A40();
        return -11;
    }
    status = *(int *)((unsigned)D_00292480 | 0x20000000);
    func_00195A40();
    if (status == 0) {
        func_00190D70(sema);
        return -11;
    }
    func_00190DA0(sema);
    func_00190D70(sema);
    return result;
}
