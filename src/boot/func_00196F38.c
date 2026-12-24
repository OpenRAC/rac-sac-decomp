/* func_00196F38 -- 488 bytes.
 *
 * A function of the boot executable at 0x00196F38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a control command for an open file to the file server and waits for
 * the answer. The request carries up to 1024 input bytes and the address and
 * size of the output buffer. Returns the server result, -9 for a bad
 * descriptor, -22 when a size is above 1024 or -11 when the call fails. When
 * there is no input the retail code stores 0 as the input size and then
 * overwrites it with the size passed in.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceIoctl2.c.
 */

struct IoctlFileSlot {
    int fd;
    int flags;
    int reserved8;
    int reservedC;
};

struct FsIoctlRequest {
    int semaphore;
    int *result;
    int result_size;
    int handle;
    unsigned int command;
    unsigned char input[0x400];
    void *output;
    unsigned int output_size;
    unsigned int input_size;
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

typedef char FsIoctlRequest_size[sizeof(struct FsIoctlRequest) == 0x420 ? 1 : -1];

extern struct FsIoctlRequest D_00291840;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern int D_001D01A4;
extern const char D_00205970[];
extern struct IoctlFileSlot *func_00195590(unsigned int fd);
extern int func_00195A10(int operation);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern int func_00190D60(struct SemaParam *parameters);
extern int func_00190D70(int semaphore);
extern int func_00190DA0(int semaphore);
extern void func_001941C0(void *address, int size);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_00196F38(int fd, unsigned int command, void *input,
              unsigned int input_size, void *output, unsigned int output_size)
{
    struct FsIoctlRequest *request = &D_00291840;
    struct IoctlFileSlot *slot;
    struct SemaParam parameters;
    int result;
    int semaphore;
    int status;

    slot = func_00195590(fd);
    func_00195A10(0x1A);
    if (D_001D01A4 == 0)
        func_00195B38();

    if (slot == 0 || slot->flags == 0) {
        func_00195A40();
        return -9;
    }
    if (input_size > 0x400 || output_size > 0x400) {
        func_00195A40();
        return -22;
    }
    if (input == 0)
        request->input_size = 0;
    else
        func_00184704(request->input, input, input_size);

    request->handle = slot->fd;
    request->command = command;
    /* The request keeps the supplied length even when input is null. */
    request->input_size = input_size;
    parameters.max_count = 1;
    parameters.option = (unsigned int)D_00205970;
    parameters.init_count = 0;
    semaphore = func_00190D60(&parameters);

    request->output_size = output_size;
    request->result = &result;
    request->result_size = 4;
    request->output = output;
    request->semaphore = semaphore;
    func_001941C0(&D_00291840, sizeof(*request));

    if (func_001954A0(D_00292F40, 0x1A, 0, &D_00291840, sizeof(*request),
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
