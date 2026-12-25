/* func_00174538 -- 308 bytes.
 *
 * A function of the boot executable at 0x00174538; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Handles the packets that wait in the queue of the port. A packet of type -1 is
 * a reply: its first word becomes the result, the next 48 bytes are copied to the
 * reply buffer, and the reply semaphore is signalled. Any other packet goes to the
 * handler of the port. Prints a warning when the port has no handler.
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

extern const char D_00203158[]; /* "FMOD : FMOD_Command_QueueThread : Warning! ..." */
extern int func_00186368(const char *format, ...);
extern int func_00190D80(int semaphore);

void func_00174538(Port *self)
{
    while (self->readCount < self->writeCount) {
        if (!self->handler) {
            func_00186368(D_00203158);
        } else {
            Packet *packet = &self->queue[self->readCount & 127];

            if (packet->type == -1) {
                self->result = packet->data[0];
                self->reply = *(Reply *)&packet->data[1];
                func_00190D80(self->replyLock);
            } else {
                self->handler(packet, self->argument);
            }
        }
        self->readCount++;
    }
}
