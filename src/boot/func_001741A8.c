/* func_001741A8 -- 508 bytes.
 *
 * A function of the boot executable at 0x001741A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets up one entry of a table of command channels: installs the command
 * handler, creates two semaphores and the thread that serves the entry, sends a
 * first packet to the other processor and waits, for at most 60 calls of
 * func_00176A48, until the status changes. Returns 0, the status that came
 * back, or an error code: 43 when a semaphore cannot be created, 41 when the
 * wait runs out, otherwise the one of the thread creation. Prints a message
 * for the failures of its own and for status 81. As in the retail code, it
 * passes 0 to func_00176A48, whose own source takes no parameter. The results
 * of func_0019A4F0, func_0019A540, func_00193FF8, func_00176A48 and
 * func_00190DA0 are not used.
 *
 * The packet counts, the two semaphore ids and the status of a channel are
 * volatile, because the packet handler, the queue thread and the callers share
 * them.
 */

typedef struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

typedef struct Packet {
    int header[4];
    int unk_10;
    int command;                    /* 0x14 */
    int unk_18;
    int channel;                    /* 0x1C */
    int unk_20[16];
} Packet;

typedef struct Channel {
    Packet received[128];           /* 0x0000 */
    Packet packet;                  /* 0x3000 */
    int reply[20];                  /* 0x3060 */
    SemaParam threadSemaParam;      /* 0x30B0 */
    unsigned char unk_30C8[8];
    SemaParam replySemaParam;       /* 0x30D0 */
    unsigned char unk_30E8[8];
    unsigned char stack[0x3000];    /* 0x30F0 */
    void *callback;                 /* 0x60F0 */
    int commandId;                  /* 0x60F4 */
    unsigned char thread[0x128];    /* 0x60F8 */
    volatile unsigned int readCount;         /* 0x6220 */
    volatile unsigned int writeCount;        /* 0x6224 */
    volatile int threadSema;                 /* 0x6228 */
    volatile int replySema;                  /* 0x622C */
    volatile unsigned int status;            /* 0x6230 */
    void *callbackData;             /* 0x6234 */
    unsigned char unk_6238[8];
} Channel;

extern Channel D_001B8110[];
extern const char D_002031B0[];
extern const char D_00203210[];
extern const char D_00203270[];
extern const char D_00203290[];
extern const char D_002032E8[];
extern void func_00174450(void *packet, void *data);
extern void func_00174538(Channel *channel);
extern int func_0015CE10(void *thread, const char *name, int (*entry)(void *), void *argument,
                         int priority, void *stack, int stackSize, int unk_7, int unk_8);
extern int func_00176A48(int mode);
extern int func_00186368(const char *format, ...);
extern int func_00190D60(SemaParam *param);
extern int func_00190DA0(int semaphore);
extern void func_00193DF8(unsigned int command, void (*handler)(void *, void *), void *data);
extern long func_00193FF8(int command, void *packet, int packetSize, int source, int dest, int size);
extern int func_0019A4F0(void);
extern int func_0019A540(void);

int func_001741A8(int index, int commandId, void *callback, void *callbackData)
{
    Channel *channel = &D_001B8110[index];
    int error;
    int tries;

    channel->callbackData = callbackData;
    channel->commandId = commandId;
    channel->callback = callback;
    func_0019A4F0();
    func_00193DF8(channel->commandId, func_00174450, channel);
    func_0019A540();

    channel->replySemaParam.maxCount = 1;
    channel->replySemaParam.initCount = 0;
    channel->replySemaParam.attr = 0;
    channel->replySemaParam.option = 0;
    channel->replySema = func_00190D60(&channel->replySemaParam);
    if (channel->replySema < 0) {
        func_00186368(D_002031B0);
        return 43;
    }
    channel->threadSemaParam.initCount = 1;
    channel->threadSemaParam.maxCount = 1;
    channel->threadSemaParam.attr = 0;
    channel->threadSemaParam.option = 0;
    channel->threadSema = func_00190D60(&channel->threadSemaParam);
    if (channel->threadSema < 0) {
        func_00186368(D_00203210);
        return 43;
    }

    error = func_0015CE10(channel->thread, D_00203270,
                          (int (*)(void *))func_00174538, channel, 3,
                          channel->stack, sizeof(channel->stack), 1, 0);
    if (error) {
        func_00186368(D_00203290);
        return error;
    }

    channel->packet.unk_10 = 0;
    channel->packet.command = -2;
    channel->packet.unk_18 = 1;
    channel->packet.channel = index;
    channel->status = 0xFFFFFFFF;
    func_00193FF8(channel->commandId, &channel->packet, sizeof(channel->packet), 0, 0, 0);

    for (tries = 0; (int)channel->status == -1 && tries < 60; tries++)
        func_00176A48(0);
    if (tries != 60) {
        func_00190DA0(channel->replySema);
        if (channel->status == 0)
            return 0;
        if (channel->status == 81)
            func_00186368(D_002032E8, channel->reply[0], 0x42400);
        return channel->status;
    }
    return 41;
}
