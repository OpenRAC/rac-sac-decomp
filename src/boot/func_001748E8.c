/* func_001748E8 -- 96 bytes.
 *
 * A function of the boot executable at 0x001748E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends the value to port 0 as a command of type 2 and waits for the answer.
 * Returns the first word of the reply buffer, or 0 when sending failed.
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

extern void *memcpy(void *destination, const void *source, unsigned int size);
extern Port D_001B8110[3];
extern int func_00174988(int port, int type, void *data, int size, void *source,
                         void *destination, int length, int wait);

int func_001748E8(int value)
{
    Port *port;
    void *reply;
    int result;

    if (func_00174988(0, 2, &value, 4, 0, 0, 0, 1)) return 0;
    port = &D_001B8110[0];
    reply = &port->reply;
    memcpy(&result, reply, sizeof(result));
    return result;
}
