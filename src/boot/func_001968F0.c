/* func_001968F0 -- 704 bytes.
 *
 * A function of the boot executable at 0x001968F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes a buffer to an open file through the file service of the I/O
 * processor. Copies the bytes in front of the first 16-byte boundary into the
 * request, writes the cache back unless the file mode forbids it, and sends
 * the request. In no-wait mode it records the completion semaphore in a table
 * and returns 0 at once; otherwise it waits and returns the result. Returns -9
 * for an unusable descriptor and -11 when the request fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceWrite.c.
 */

typedef struct {
    int handle;
    int mode;
    int reserved8;
    int reservedC;
} FsIob;

typedef struct {
    int sema;
    int *result;
    int result_size;
    int handle;
    const void *buffer;
    int size;
    int head_size;
    unsigned char head[16];
    int slot;
} FsWriteRequest;

typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    int attr;
    const char *name;
} FsSemaParam;

extern FsWriteRequest D_00291840;
extern unsigned char D_00292480[];
extern FsIob D_00292D40[];
extern unsigned char D_00292F40[];
extern int D_001D01A4;
extern int D_001D01B4;
extern volatile int D_001D0120[32];
extern const char D_00205940[];

extern FsIob *func_00195590(unsigned int fd);
extern int func_00195A10(int function);
extern void func_00195A40(void);
extern int func_00190D60(FsSemaParam *param);
extern int func_00190D70(int sid);
extern int func_00190DA0(int sid);
extern int func_00190D80(int sid);
extern void func_001941C0(void *address, int size);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_001968F0(int fd, const void *buffer, int size)
{
    FsWriteRequest *request = &D_00291840;
    FsSemaParam param;
    int result;
    FsIob *iob;
    int mode;
    int sid;
    int head;
    int status;
    int i;
    int j;

    iob = func_00195590(fd);
    func_00195A10(3);
    if (D_001D01A4 == 0 || iob == 0 || iob->mode == 0) {
        func_00195A40();
        return -9;
    }
    mode = iob->mode;
    request->handle = iob->handle;
    request->slot = iob - D_00292D40;
    request->size = size;
    request->buffer = buffer;
    param.max_count = 1;
    param.init_count = 0;
    param.name = D_00205940;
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

    /* The bytes in front of the first quadword boundary travel in the request. */
    if (((unsigned int)buffer & 0xF) == 0)
        head = 0;
    else
        head = ((unsigned int)buffer >> 4 << 4) + 0x10 - (unsigned int)buffer;
    if (size < head)
        head = size;
    if (!(mode & 0x20000000))
        func_001941C0((void *)buffer, size);
    buffer = (const void *)((unsigned int)buffer | 0x20000000);
    request->head_size = head;
    for (j = 0; j < head; j++)
        request->head[j] = ((const unsigned char *)buffer)[j];

    if (func_001954A0(D_00292F40, 3, 0, &D_00291840, 0x30, D_00292480, 4, 0, 0, mode & 0x8000) < 0) {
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
