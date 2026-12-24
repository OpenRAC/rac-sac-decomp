/* func_00198400 -- 640 bytes.
 *
 * A function of the boot executable at 0x00198400; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a mount request to the file server: copies the mount point, the device
 * name and up to 1024 bytes of argument data into the shared request block,
 * issues command 0x14 and waits on a semaphore for the reply. Returns the
 * server result, -7 when the argument data is too long and -11 when the call
 * fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMount.c.
 */

struct FsMountRequest {
    int semaphore;
    int *result;
    int result_size;
    char mount_point[0x400];
    char device[0x400];
    unsigned char argument[0x400];
    int mode;
    int argument_size;
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsMountRequest D_00291840;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern int D_001D01A4;
extern const char D_00205A78[];
extern int func_00195A10(int operation);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern int func_00190D60(struct SemaParam *parameters);
extern int func_00190D70(int semaphore);
extern int func_00190DA0(int semaphore);
extern void func_001941C0(void *address, int size);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_00198400(const char *mount_point, const char *device,
             int mode, const void *argument, int argument_size)
{
    struct FsMountRequest *request = &D_00291840;
    const unsigned char *bytes = argument;
    struct SemaParam parameters;
    int semaphore;
    int result;
    int status;
    int i;

    func_00195A10(0x14);
    if (D_001D01A4 == 0)
        func_00195B38();

    for (i = 0; i < 0x400; i++) {
        if ((request->mount_point[i] = mount_point[i]) == 0)
            break;
    }
    if (i == 0x400)
        request->mount_point[0x3FF] = 0;
    for (i = 0; i < 0x400; i++) {
        if ((request->device[i] = device[i]) == 0)
            break;
    }
    if (i == 0x400)
        request->device[0x3FF] = 0;

    if (argument_size > 0x400) {
        func_00195A40();
        return -7;
    }
    for (i = 0; i < argument_size; i++)
        request->argument[i] = bytes[i];
    request->argument_size = argument_size;
    request->mode = mode;

    parameters.max_count = 1;
    parameters.option = (unsigned int)D_00205A78;
    parameters.init_count = 0;
    semaphore = func_00190D60(&parameters);

    request->result_size = 4;
    request->result = &result;
    request->semaphore = semaphore;
    func_001941C0(&D_00291840, sizeof(*request));

    if (func_001954A0(D_00292F40, 0x14, 0, &D_00291840, sizeof(*request),
                   D_00292480, 4, 0, 0, 0) < 0) {
        func_00190D70(semaphore);
        func_00195A40();
        return -11;
    }

    status = *(int *)((unsigned int)D_00292480 | 0x20000000U);
    func_00195A40();
    if (status == 0) {
        func_00190D70(semaphore);
        return -11;
    }
    func_00190DA0(semaphore);
    func_00190D70(semaphore);
    return result;
}
