/* func_00198B88 -- 504 bytes.
 *
 * A function of the boot executable at 0x00198B88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates a symbolic link: copies both paths, each limited to 1024 bytes with
 * a forced terminator, into the shared request record and sends it to the I/O
 * processor as command 0x18. Waits on a private semaphore for the completion
 * and returns the result of the server, or -11 when the call fails or the
 * server refuses the request. The file lock is taken with 0x11, the number of
 * the rename command.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceRename.c.
 */

struct FsLinkCall {
    int sema;
    int *result;
    int result_size;
    char target[0x400];
    char link[0x400];
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsLinkCall D_00291840;
extern int D_001D01A4;
extern int D_00292F40[];
extern int D_00292480[];
extern const char D_00205AC0[];

extern int func_00195A10(int);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern int func_00190D60(struct SemaParam *);
extern int func_00190D70(int);
extern int func_00190DA0(int);
extern int func_001954A0(void *client, int command, int mode, void *request, int request_size,
                      void *reply, int reply_size, void (*completion)(void *), void *argument, int no_retry);

int func_00198B88(char *target, char *link)
{
    struct FsLinkCall *call = &D_00291840;
    struct SemaParam param;
    int result;
    int sema;
    int status;
    int i;

    func_00195A10(0x11);
    if (D_001D01A4 == 0)
        func_00195B38();
    for (i = 0; i < 0x400; i++) {
        if ((call->target[i] = target[i]) == 0)
            break;
    }
    if (i == 0x400)
        call->target[0x3FF] = 0;
    for (i = 0; i < 0x400; i++) {
        if ((call->link[i] = link[i]) == 0)
            break;
    }
    if (i == 0x400)
        call->link[0x3FF] = 0;
    param.max_count = 1;
    param.init_count = 0;
    param.option = (unsigned int)D_00205AC0;
    sema = func_00190D60(&param);
    call->result = &result;
    call->sema = sema;
    call->result_size = 4;
    if (func_001954A0(D_00292F40, 0x18, 0, &D_00291840, sizeof(D_00291840), D_00292480, 4, 0, 0, 0) < 0) {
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
