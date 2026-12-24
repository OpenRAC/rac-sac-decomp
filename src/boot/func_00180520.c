/* func_00180520 -- 664 bytes.
 *
 * A function of the boot executable at 0x00180520; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets up the memory card library. It creates two semaphores on the first
 * call, waits for a running command, and binds the card service with up to 512
 * attempts. Then it starts the library's thread and asks the service for its
 * versions. Returns the first word of the reply, -101 when a semaphore or the
 * thread cannot be created, -91 when the service does not answer, and -120 or
 * -121 when one of the two card modules is too old. A failed bind call prints
 * a message and never returns.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceMcInit.c.
 */

struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned attr;
    unsigned option;
};

typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

extern int D_001CD8E4[], D_001CD8E8[], D_001CD8EC[];
extern MemoryCardRpcClient D_0028ACC0;
extern unsigned char D_0028AD40[];
extern int D_0028C280[];
extern char D_00204410[], D_00204420[], D_00204438[], D_00204450[];
extern char D_00204470[], D_00204498[];

extern int func_00190D60(struct SemaParam *p);
extern int func_00190D70(int sema);
extern int func_00190DA0(int sema);
extern int func_00190D80(int sema);
extern int func_00191DD8(int usec);
extern int func_00181038(int mode, int *command, int *result);
extern void func_00194270(unsigned int mode);
extern int func_00194A18(void *client, unsigned int service, int mode);
extern int func_00194BF8(void *client, int command, int mode, void *request,
                        int request_size, void *reply, int reply_size,
                        void (*completion)(void *), void *argument);
extern void func_00193810(const char *format, ...);
extern int func_00181E88(void);

int func_00180520(void)
{
    struct SemaParam parameters;
    int attempts = 0;

    if (D_001CD8E4[0] < 0) {
        parameters.init_count = 1;
        parameters.option = (unsigned)D_00204410;
        parameters.max_count = 1;
        D_001CD8E4[0] = func_00190D60(&parameters);
        if (D_001CD8E4[0] == -1) {
            return -101;
        }
        parameters.max_count = 1;
        parameters.init_count = 0;
        parameters.option = (unsigned)D_00204420;
        D_001CD8E8[0] = func_00190D60(&parameters);
        if (D_001CD8E8[0] == -1) {
            func_00190D70(D_001CD8E4[0]);
            D_001CD8E4[0] = -1;
            return -101;
        }
    }

    func_00181038(0, 0, 0);
    func_00190DA0(D_001CD8E4[0]);
    func_00194270(0);
    for (;;) {
        if (func_00194A18(&D_0028ACC0, 0x80000400U, 0) < 0) {
            func_00193810(D_00204438);
            for (;;) {
            }
        }
        if (D_0028ACC0.is_initialized) {
            break;
        }
        func_00191DD8(10000);
        if (++attempts >= 512) {
            /* Retail keeps the created semaphores on this timeout. */
            func_00193810(D_00204450);
            return -91;
        }
    }

    D_001CD8EC[0] = func_00181E88();
    if (D_001CD8EC[0] < 0) {
        func_00190D70(D_001CD8E4[0]);
        D_001CD8E4[0] = -1;
        func_00190D70(D_001CD8E8[0]);
        D_001CD8E8[0] = -1;
        return -101;
    }

    if (func_00194BF8(&D_0028ACC0, 0xFE, 0, D_0028AD40, 0x30,
                      D_0028C280, 0xC, 0, 0) < 0) {
        D_0028ACC0.is_initialized = 0;
        func_00190D70(D_001CD8E4[0]);
        D_001CD8E4[0] = -1;
        func_00190D70(D_001CD8E8[0]);
        D_001CD8E8[0] = -1;
        return -91;
    }

    if (D_0028C280[1] < 0x20A) {
        func_00193810(D_00204470);
        D_0028ACC0.is_initialized = 0;
        func_00190D70(D_001CD8E4[0]);
        D_001CD8E4[0] = -1;
        func_00190D70(D_001CD8E8[0]);
        D_001CD8E8[0] = -1;
        return -120;
    }
    if (D_0028C280[2] < 0x20E) {
        func_00193810(D_00204498);
        D_0028ACC0.is_initialized = 0;
        func_00190D70(D_001CD8E4[0]);
        D_001CD8E4[0] = -1;
        func_00190D70(D_001CD8E8[0]);
        D_001CD8E8[0] = -1;
        return -121;
    }

    func_00190D80(D_001CD8E4[0]);
    return D_0028C280[0];
}
