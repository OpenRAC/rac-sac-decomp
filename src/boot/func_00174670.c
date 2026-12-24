/* func_00174670 -- 28 bytes.
 *
 * A function of the boot executable at 0x00174670; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the reply buffer of the port with the given index.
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

Reply *func_00174670(int port)
{
    Port *self = &D_001B8110[port];

    return &self->reply;
}
