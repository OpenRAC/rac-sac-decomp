/* func_00195B38 -- 520 bytes.
 *
 * A function of the boot executable at 0x00195B38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Connects to the file server. Clears the callback, installs two command
 * handlers, binds the server with a delay between attempts, clears the 32 file
 * slots and exchanges the buffers. Keeps the server signature and whether its
 * version is 2. Returns 0, -22 when the binding fails or -0x10001 when the
 * first call fails.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceFsInit.c.
 */

struct FsInitSlot {
    int fd;
    int flags;
    int reserved8;
    int reservedC;
};

struct FsInitClient {
    int request;
    int rpc_id;
    int semaphore;
    unsigned char other[0x18];
    void *server;
};

struct FsInitCallback {
    void (*function)(void *);
    void *argument;
};

struct FsInitBuffers {
    unsigned char *reply[2];
};

struct FsInitWord {
    int value;
} __attribute__((packed));

struct FsInitReply {
    struct FsInitWord server_token;
    struct FsInitWord version;
} __attribute__((packed));

extern struct FsInitClient D_00292F40;
extern struct FsInitCallback D_00292FC0;
extern unsigned char D_00292F80[];
extern struct FsInitSlot D_00292D40[32];
extern struct FsInitBuffers D_00291800;
extern unsigned char D_002924C0[][0x440];
extern struct FsInitReply D_00292480;
extern struct FsInitWord D_00292F68;
extern int D_001D01A4;
extern int D_001D01A8;
extern int D_001D01B0;

extern void func_00194270(unsigned int mode);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_00193DF8(unsigned int command,
                                void (*handler)(void *, void *),
                                void *argument);
extern void func_00195600(void *packet, void *argument);
extern void func_00195AF0(void *packet, void *argument);
extern int func_00194A18(struct FsInitClient *client, int service, int mode);
extern void func_00195328(void);
extern int func_00190DA0(int semaphore);
extern int func_00190D80(int semaphore);
extern int func_001954A0(void *client, int command, int mode, void *request,
                      int request_size, void *reply, int reply_size,
                      void (*completion)(void *), void *argument, int no_retry);

int func_00195B38(void)
{
    struct FsInitCallback *callback = &D_00292FC0;
    int interrupts_enabled;
    int delay;
    struct FsInitSlot *slot;
    struct FsInitWord version;

    func_00194270(0);
    callback->function = 0;
    callback->argument = 0;
    interrupts_enabled = func_0019A4F0();
    func_00193DF8(0x80000011U, func_00195600, D_00292F80);
    func_00193DF8(0x80000013U, func_00195AF0, callback);
    if (interrupts_enabled)
        func_0019A540();

    for (;;) {
        if (func_00194A18(&D_00292F40, (int)0x80000001U, 0) < 0)
            return -22;
        if (D_00292F40.server != 0)
            break;
        for (delay = 0x100000; delay-- != 0; ) {
        }
    }

    func_00195328();
    func_00190DA0(D_001D01B0);
    for (slot = D_00292D40; slot < D_00292D40 + 32; ++slot)
        slot->flags = 0;
    func_00190D80(D_001D01B0);

    D_00291800.reply[0] = D_002924C0[0];
    D_00291800.reply[1] = D_002924C0[1];
    if (func_001954A0(&D_00292F40, 0xFF, 0, &D_00291800, 8,
                   &D_00292480, 8, 0, 0, 0) < 0)
        return -0x10001;

    D_00292F68 = *(struct FsInitWord *)((unsigned int)&D_00292480.server_token | 0x20000000U);
    version = *(struct FsInitWord *)((unsigned int)&D_00292480.version | 0x20000000U);

    D_001D01A8 = version.value == 2;
    D_001D01A4 = 1;
    return 0;
}
