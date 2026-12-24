/* func_001974C8 -- 640 bytes.
 *
 * A function of the boot executable at 0x001974C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a format request to the file server on the I/O processor and waits for
 * the answer. The request holds the device name, an optional block device name
 * and up to 1024 argument bytes. Names are cut at 1023 characters. Starts the
 * file server connection when it is not ready. Returns the result of the
 * request, -7 when the arguments are too long or -11 when the call fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceFormat.c.
 */

struct FsFormatRequest {
    int semaphore;
    int *result;
    int result_size;
    char device[0x400];
    char block_device[0x400];
    char arguments[0x400];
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

extern struct FsFormatRequest D_00291840;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern int D_001D01A4;
extern const char D_002059B8[];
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

int func_001974C8(const char *device, const char *block_device,
              const void *arguments, int argument_size)
{
    struct FsFormatRequest *request = &D_00291840;
    struct SemaParam parameters;
    int result;
    int semaphore;
    int status;
    int i;

    func_00195A10(0xE);
    if (D_001D01A4 == 0)
        func_00195B38();

    for (i = 0; i < 0x400; i++) {
        if ((request->device[i] = device[i]) == 0)
            break;
    }
    if (i == 0x400)
        request->device[0x3FF] = 0;

    if (block_device == 0) {
        request->block_device[0] = 0;
    } else {
        for (i = 0; i < 0x400; i++) {
            if ((request->block_device[i] = block_device[i]) == 0)
                break;
        }
        if (i == 0x400)
            request->block_device[0x3FF] = 0;
    }

    if (argument_size > 0x400) {
        func_00195A40();
        return -7;
    }
    for (i = 0; i < argument_size; i++)
        request->arguments[i] = ((const char *)arguments)[i];
    request->argument_size = argument_size;

    parameters.max_count = 1;
    parameters.option = (unsigned int)D_002059B8;
    parameters.init_count = 0;
    semaphore = func_00190D60(&parameters);
    request->semaphore = semaphore;
    request->result = &result;
    request->result_size = 4;
    func_001941C0(&D_00291840, sizeof(*request));

    if (func_001954A0(D_00292F40, 0xE, 0, &D_00291840, sizeof(*request),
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
