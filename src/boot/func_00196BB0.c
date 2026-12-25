/* func_00196BB0 -- 904 bytes.
 *
 * A function of the boot executable at 0x00196BB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Handles a control command for an open file. Command 1 tells whether an
 * asynchronous request is still running, command 2 returns the 4-byte result
 * and command 3 the 8-byte result of the last answer. Any other command is
 * sent to the file server with 1024 bytes of input, and the function waits for
 * the answer. Returns 0 or the server result, -9 for a bad descriptor or -11
 * when the call fails.
 * The variable of the return codes starts as 1 and is overwritten on every path
 * that uses it; the retail code also loads this 1 at the start. D_001D0120 is
 * volatile because the interrupt handler func_00195600 clears its entries.
 *
 * Adapted from rac-sac-decomp src/boot/func_00196F38.c.
 */

struct IoctlFileSlot {
    int fd;
    int flags;
    int reserved8;
    int reservedC;
};

struct IoctlInput {
    unsigned char bytes[0x400];
};

struct FsIoctlRequest {
    int semaphore;
    int *result;
    int result_size;
    int handle;
    int command;                    /* 0x010 */
    struct IoctlInput input;        /* 0x014 */
    void *output;                   /* 0x414 */
    unsigned int output_size;       /* 0x418 */
    unsigned int input_size;        /* 0x41C */
};

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern struct FsIoctlRequest D_00291840;
extern unsigned char D_00292F40[];
extern unsigned char D_00292480[];
extern unsigned char D_002924C0[2][0x440];
extern int *D_00291808;
extern int D_001D01A0;
extern int D_001D01A4;
extern int D_001D01B4;
extern volatile int D_001D0120[32];
extern const char D_00205958[];
extern struct IoctlFileSlot *func_00195590(unsigned int fd);
extern int func_00195A10(int operation);
extern void func_00195A40(void);
extern int func_00195B38(void);
extern int func_00190D60(struct SemaParam *parameters);
extern int func_00190D70(int semaphore);
extern int func_00190D80(int semaphore);
extern int func_00190DA0(int semaphore);
extern void func_001941C0(void *address, int size);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_00196BB0(int fd, int command, void *argument)
{
    struct FsIoctlRequest *request = &D_00291840;
    struct IoctlFileSlot *slot;
    struct SemaParam parameters;
    int result;
    int semaphore;
    int status;
    int i;
    int answer = 1;

    slot = func_00195590(fd);
    func_00195A10(5);
    D_00291808 = argument;
    if (D_001D01A4 == 0)
        func_00195B38();

    if (slot == 0 || slot->flags == 0) {
        func_00195A40();
        answer = -9;
        return answer;
    }
    request->output = 0;
    request->output_size = 0;

    switch (command) {
    case 1:
        func_00190DA0(D_001D01B4);
        for (i = 0; i < 32; i++) {
            if (D_001D0120[i] != -1)
                break;
        }
        if (i == 32)
            *D_00291808 = 0;
        else
            *D_00291808 = 1;
        func_00190D80(D_001D01B4);
        func_00195A40();
        answer = 0;
        return answer;
    case 2:
        *(int *)argument = *(int *)((unsigned int)&D_002924C0[D_001D01A0][0x10] | 0x20000000);
        func_00195A40();
        answer = 0;
        return answer;
    case 3:
        *(long *)argument = *(long *)((unsigned int)&D_002924C0[D_001D01A0][0x10] | 0x20000000);
        func_00195A40();
        answer = 0;
        return answer;
    }

    request->handle = slot->fd;
    request->command = command;
    if (argument == 0) {
        request->input_size = 0;
    } else {
        request->input_size = 0x400;
        request->input = *(struct IoctlInput *)argument;
    }
    parameters.max_count = 1;
    parameters.option = (unsigned int)D_00205958;
    parameters.init_count = 0;
    semaphore = func_00190D60(&parameters);
    request->semaphore = semaphore;
    request->result = &result;
    request->result_size = 4;
    func_001941C0(&D_00291840, sizeof(*request));

    if (func_001954A0(D_00292F40, 5, 0, &D_00291840, sizeof(*request),
                   D_00292480, 4, 0, 0, 0) < 0) {
        func_00190D70(semaphore);
        func_00195A40();
        answer = -11;
        return answer;
    }

    status = *(int *)((unsigned int)D_00292480 | 0x20000000);
    func_00195A40();
    if (status == 0) {
        func_00190D70(semaphore);
        answer = -11;
        return answer;
    }
    func_00190DA0(semaphore);
    func_00190D70(semaphore);
    return result;
}
