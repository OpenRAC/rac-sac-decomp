/* func_00196440 -- 572 bytes.
 *
 * A function of the boot executable at 0x00196440; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the position of an open file. It checks the descriptor, fills the seek
 * request and calls the file-system RPC server. For a descriptor opened
 * without waiting it registers the semaphore in a free entry of D_001D0120 and
 * returns 0 at once; otherwise it waits for the reply and returns the new
 * position. It returns -9 for a bad descriptor and -11 when the RPC fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceLseek.c.
 */

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    int attributes;
    const char *name;
} FsSemaParam;

typedef struct {
    int handle;
    int mode;
    int reserved08[2];
} FsIob;

typedef struct {
    int sema;
    int *result;
    int result_size;
    int handle;
    int offset;
    int whence;
    int slot;
} FsSeekRequest;

extern FsSeekRequest D_00291840;
extern FsIob D_00292D40[];
extern unsigned char D_00292480[];
extern unsigned char D_00292F40[];
extern int D_001D01A4;
extern int D_001D01B4;
extern volatile int D_001D0120[32];
extern const char D_00205910[];

extern FsIob *func_00195590(unsigned int fd);
extern int func_00195A10(int operation);
extern void func_00195A40(void);
extern int func_00190D60(FsSemaParam *param);
extern int func_00190D70(int sid);
extern int func_00190DA0(int sid);
extern int func_00190D80(int sid);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_00196440(int fd, int offset, int whence)
{
    FsSeekRequest *request = &D_00291840;
    FsSemaParam param;
    int result;
    FsIob *iob;
    int mode;
    int sid;
    int status;
    int i;

    iob = func_00195590(fd);
    func_00195A10(4);
    if (D_001D01A4 == 0 || iob == 0 || iob->mode == 0) {
        func_00195A40();
        return -9;
    }
    mode = iob->mode;
    request->handle = iob->handle;
    request->offset = offset;
    request->whence = whence;
    request->slot = iob - D_00292D40;
    param.max_count = 1;
    param.init_count = 0;
    param.name = D_00205910;
    sid = func_00190D60(&param);
    request->result = &result;
    request->result_size = 4;
    request->sema = sid;
    if (mode & 0x8000) {
        func_00190DA0(D_001D01B4);
        for (i = 0; i < 32; i++) {
            if (D_001D0120[i] == -1) {
                D_001D0120[i] = request->sema;
                request->sema = -request->sema;
                break;
            }
        }
        func_00190D80(D_001D01B4);
    }
    if (func_001954A0(D_00292F40, 4, 0, &D_00291840, 0x1C, D_00292480, 4, 0, 0, mode & 0x8000) < 0) {
        func_00190D70(sid);
        func_00195A40();
        return -11;
    }
    status = *(int *)((unsigned int)D_00292480 | 0x20000000);
    func_00195A40();
    if (status == 0) {
        func_00190D70(sid);
        return -11;
    }
    if (mode & 0x8000) {
        func_00190D70(sid);
        return 0;
    }
    func_00190DA0(sid);
    func_00190D70(sid);
    return result;
}
