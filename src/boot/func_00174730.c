/* func_00174730 -- 144 bytes.
 *
 * A function of the boot executable at 0x00174730; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes the three ports: removes the command handler with interrupts off, stops
 * the thread and deletes the two semaphores of each. Returns 0.
 *
 * The packet counts, the two semaphore ids and the answer of a port are volatile,
 * because the packet handler, the queue thread and the callers share them.
 */

typedef struct Packet {
    int header[4];          /* 0x00 */
    int size;               /* 0x10 */
    int type;               /* 0x14 */
    int wait;               /* 0x18 */
    int port;               /* 0x1C */
    int data[16];           /* 0x20 */
} Packet;

typedef struct Reply {
    int data[12];
} Reply;

typedef struct Thread {
    char pad_000[0x124];
    const void *vtable;     /* 0x124 */
} Thread;

typedef struct Port {
    Packet queue[128];      /* 0x0000 */
    Packet command;         /* 0x3000 */
    Reply reply;            /* 0x3060 */
    char pad_3090[0x3060];
    void (*handler)(Packet *packet, void *argument); /* 0x60F0 */
    int commandId;          /* 0x60F4 */
    Thread thread;          /* 0x60F8 */
    volatile unsigned int readCount; /* 0x6220 */
    volatile unsigned int writeCount; /* 0x6224 */
    volatile int commandLock;        /* 0x6228 */
    volatile int replyLock;          /* 0x622C */
    volatile int result;             /* 0x6230 */
    void *argument;         /* 0x6234 */
    int pad_6238[2];
} Port;

extern Port D_001B8110[3];
extern int func_0015CC48(Thread *thread);
extern int func_00190D70(int semaphore);
extern void func_00193E70(int command);
extern int func_0019A4F0(void);
extern int func_0019A540(void);

int func_00174730(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        Port *self = &D_001B8110[i];

        func_0019A4F0();
        func_00193E70(self->commandId);
        func_0019A540();
        func_0015CC48(&self->thread);
        func_00190D70(self->replyLock);
        func_00190D70(self->commandLock);
    }
    return 0;
}
