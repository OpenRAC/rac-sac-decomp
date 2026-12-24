/* func_001743A8 -- 164 bytes.
 *
 * A function of the boot executable at 0x001743A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs or destroys the static objects of one source file when the priority
 * is 0xFFFF: the thread object in each of the three ports, first to last when
 * the flag is set, or last to first otherwise, where only the table of methods
 * has to be set again. The original tests the address of the first port before
 * the backward loop.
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
    unsigned int readCount; /* 0x6220 */
    unsigned int writeCount; /* 0x6224 */
    int commandLock;        /* 0x6228 */
    int replyLock;          /* 0x622C */
    int result;             /* 0x6230 */
    void *argument;         /* 0x6234 */
    int pad_6238[2];
} Port;

extern Port D_001B8110[3];
extern const char D_002017C0[];
extern Thread *func_0015CDD8(Thread *thread);

static __inline__ void ConstructPorts(Port *port)
{
    int i;

    for (i = 2; i != -1; i--) {
        func_0015CDD8(&port->thread);
        port++;
    }
}

static __inline__ void DestroyPorts(Port *first)
{
    Port *port;

    if (first) {
        port = &D_001B8110[3];
        while (port != first) {
            port--;
            port->thread.vtable = D_002017C0;
        }
    }
}

void func_001743A8(int initialize, int priority)
{
    if (priority == 0xFFFF) {
        if (initialize) {
            ConstructPorts(D_001B8110);
        } else {
            DestroyPorts(D_001B8110);
        }
    }
}
