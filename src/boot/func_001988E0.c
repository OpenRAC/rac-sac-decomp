/* func_001988E0 -- 680 bytes.
 *
 * A function of the boot executable at 0x001988E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a device control command to the file server and waits for the answer.
 * The request holds the device name, up to 1024 argument bytes and the address
 * and size of the output buffer. Command 0x4601 is sent under another request
 * number after its data buffer is written back from the cache; it returns 0 at
 * once when its count is 0. Returns the server result, -22 for bad sizes or
 * -11 when the call fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceDevctl.c.
 */

struct FsDevctlRequest {
    int sema;
    int *result;
    int result_size;
    char device[0x400];
    unsigned char argument[0x400];
    int command;
    unsigned argument_size;
    void *output;
    unsigned output_size;
};

/* Only the fields used by the special request are described here. */
struct FsDevctlTransfer {
    unsigned reserved;
    unsigned count;
    void *buffer;
    unsigned item_bytes;
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

extern int D_001D01A4;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern int func_00195A10(int function);
extern void func_00195A40(void);
extern int func_00190D60(struct SemaParam *parameters);
extern int func_00190D70(int sema);
extern int func_00190DA0(int sema);
extern void func_001941C0(void *address, int bytes);
extern int func_001954A0(void *client, int command, int mode, void *request,
                       int request_size, void *reply, int reply_size,
                       void (*completion)(void *), void *argument, int no_retry);

extern struct FsDevctlRequest D_00291840;
extern char D_00205AA8[];
extern int func_00195B38(void);

int func_001988E0(const char *device, int command, const void *argument,
              unsigned argument_size, void *output, unsigned output_size)
{
    struct FsDevctlRequest *request;
    const unsigned char *bytes = argument;
    const struct FsDevctlTransfer *transfer = argument;
    struct SemaParam parameters;
    int sema;
    int result;
    int status;
    int rpc_command;
    int i;

    func_00195A10(0x17);
    request = &D_00291840;
    if (D_001D01A4 == 0) {
        func_00195B38();
    }
    for (i = 0; i < 0x400; ++i) {
        if ((request->device[i] = device[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        request->device[0x3FF] = 0;
    }
    if (argument_size > 0x400 || output_size > 0x400) {
        func_00195A40();
        return -22;
    }
    if (command == 0x4601) {
        if (transfer->count == 0) {
            func_00195A40();
            return 0;
        }
        if (transfer->item_bytes == 0) {
            func_00195A40();
            return -22;
        }
    }
    for (i = 0; (unsigned)i < argument_size; ++i) {
        request->argument[i] = bytes[i];
    }
    request->argument_size = argument_size;
    parameters.max_count = 1;
    parameters.option = (unsigned)D_00205AA8;
    request->command = command;
    parameters.init_count = 0;
    sema = func_00190D60(&parameters);
    request->output_size = output_size;
    request->result_size = 4;
    request->result = &result;
    request->output = output;
    request->sema = sema;
    if (command == 0x4601) {
        rpc_command = 0x1C;
        func_001941C0(transfer->buffer,
                              (int)(transfer->count * transfer->item_bytes));
    } else {
        rpc_command = 0x17;
    }
    func_001941C0(&D_00291840, 0x81C);
    if (func_001954A0(D_00292F40, rpc_command, 0, &D_00291840, 0x81C,
                    D_00292480, 4, 0, 0, 0) < 0) {
        func_00190D70(sema);
        func_00195A40();
        return -11;
    }
    status = *(int *)((unsigned)D_00292480 | 0x20000000U);
    func_00195A40();
    if (status == 0) {
        func_00190D70(sema);
        return -11;
    }
    func_00190DA0(sema);
    func_00190D70(sema);
    return result;
}
