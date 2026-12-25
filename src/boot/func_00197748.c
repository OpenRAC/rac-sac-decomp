/* func_00197748 -- 300 bytes.
 *
 * A function of the boot executable at 0x00197748; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends file command 15, whose only argument is one word, to the file server
 * and waits for the answer. Starts the file server connection when it is not
 * ready. Returns the result of the server or -11 when the call fails.
 */

struct FsWordRequest {
    int semaphore;
    int *result;
    int result_size;
    int argument;
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsWordRequest D_00291840;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern int D_001D01A4;
extern const char D_002059D0[];
extern int func_00195A10(int operation);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern int func_00190D60(struct SemaParam *parameters);
extern int func_00190D70(int semaphore);
extern int func_00190DA0(int semaphore);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_00197748(int argument)
{
    struct FsWordRequest *request = &D_00291840;
    struct SemaParam parameters;
    int result;
    int semaphore;
    int status;

    func_00195A10(15);
    if (D_001D01A4 == 0)
        func_00195B38();

    request->argument = argument;
    parameters.max_count = 1;
    parameters.option = (unsigned int)D_002059D0;
    parameters.init_count = 0;
    semaphore = func_00190D60(&parameters);
    request->semaphore = semaphore;
    request->result = &result;
    request->result_size = 4;

    if (func_001954A0(D_00292F40, 15, 0, &D_00291840, sizeof(*request),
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
