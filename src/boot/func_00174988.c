/* func_00174988 -- 500 bytes.
 *
 * A function of the boot executable at 0x00174988; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sends a command with up to 64 bytes of data to a port, together with a block
 * of memory when one is given, and waits for the answer when the last argument is
 * set. Returns the result of the answer, 0 without waiting, 37 when there is too
 * much data or when an address or the length is not a multiple of 16, after an
 * error message for each of them, 33 when the port has no handler, or 13 when
 * sending failed.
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
extern const char D_00203580[]; /* "FMOD_Command_Send ... (>>src %p<< dest %p len %08X\n" */
extern const char D_002035E0[]; /* "FMOD_Command_Send ... (src %p >>dest %p<< len %08X\n" */
extern const char D_00203640[]; /* "FMOD_Command_Send ... (src %p dest %p >>len %08X<<\n" */
extern const char D_002036A0[]; /* "FMOD_Command_Send : failed to send command! ..." */
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern int func_00186368(const char *format, ...);
extern int func_00190D80(int semaphore);
extern int func_00190DA0(int semaphore);
extern long func_00193FF8(int command, void *packet, int size, int source,
                          int destination, int length);

int func_00174988(int port, int type, void *data, int size, void *source,
                  void *destination, int length, int wait)
{
    Port *self = &D_001B8110[port];
    int result = 0;

    if (size > 64) return 37;
    if (!self->handler) return 33;
    if (((int)source & 15) || ((int)destination & 15) || (length & 15)) {
        if ((int)source & 15) {
            func_00186368(D_00203580, source, destination, length);
        }
        if ((int)destination & 15) {
            func_00186368(D_002035E0, source, destination, length);
        }
        if (length & 15) {
            func_00186368(D_00203640, source, destination, length);
        }
        return 37;
    }
    func_00190DA0(self->commandLock);
    self->command.port = port;
    self->command.size = size;
    self->command.type = type;
    self->command.wait = wait;
    if (data) {
        func_00184704(self->command.data, data, size);
    }
    if (func_00193FF8(self->commandId, &self->command, sizeof(Packet), (int)source,
                      (int)destination, length)) {
        if (wait) {
            func_00190DA0(self->replyLock);
            result = self->result;
        }
    } else {
        func_00186368(D_002036A0, self->commandId, type, &self->command, sizeof(Packet),
                      source, destination, length);
        result = 13;
    }
    func_00190D80(self->commandLock);
    return result;
}
