/* func_00197120 -- 432 bytes.
 *
 * A function of the boot executable at 0x00197120; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Runs a file command that only needs a path, such as removing a file. Copies
 * at most 1023 characters of the path into the request, sends the request and
 * waits for the reply. Returns the result of the server or -11 when the call
 * fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED6478.c.
 */

struct FsPathRequest {
    int semaphore;
    int *result;                    /* 0x04 */
    int result_size;                /* 0x08 */
    char path[0x400];               /* 0x0C */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsPathRequest D_00291840;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern int D_001D01A4;
extern const char D_00205988[];
extern int func_00195A10(int operation);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern int func_00190D60(struct SemaParam *parameters);
extern int func_00190D70(int semaphore);
extern int func_00190DA0(int semaphore);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_00197120(const char *path, int command)
{
    struct FsPathRequest *request = &D_00291840;
    struct SemaParam parameters;
    int result;
    int semaphore;
    int status;
    int length;

    func_00195A10(command);
    if (D_001D01A4 == 0)
        func_00195B38();
    for (length = 0; length < 0x400 && (request->path[length] = path[length]) != 0; length++)
        ;
    if (length == 0x400) {
        request->path[0x3FF] = 0;
        length = 0x3FF;
    }
    parameters.max_count = 1;
    parameters.init_count = 0;
    parameters.option = (unsigned int)D_00205988;
    semaphore = func_00190D60(&parameters);
    request->semaphore = semaphore;
    request->result = &result;
    request->result_size = 4;
    if (func_001954A0(D_00292F40, command, 0, &D_00291840, length + 13,
                   D_00292480, 4, 0, 0, 0) < 0) {
        func_00190D70(semaphore);
        func_00195A40();
        return -11;
    }
    status = *(int *)((unsigned int)D_00292480 | 0x20000000);
    func_00195A40();
    if (status == 0) {
        func_00190D70(semaphore);
        return -11;
    }
    func_00190DA0(semaphore);
    func_00190D70(semaphore);
    return result;
}
