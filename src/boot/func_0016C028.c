/* func_0016C028 -- 328 bytes.
 *
 * Handles the commands that the I/O processor sends to the sound output of the
 * console: the end of one of the four stream transfers, which marks its slot and
 * releases its lock, and the end of the mixer call, which wakes its thread. It
 * prints a message for a command it does not know. When the sender waits, it
 * sends an answer packet back to it. Command 6 does nothing. The retail code also
 * clears the whole answer before it writes all of it, and copies the body of the
 * answer from a local record that is never filled in.
 */

#define SLOT_COUNT 4

enum {
    COMMAND_NONE = 6,
    COMMAND_TRANSFER_DONE = 8,
    COMMAND_MIXER_DONE = 12
};

typedef struct Packet {
    int header[4];              /* 0x00 */
    int size;                   /* 0x10 */
    int type;                   /* 0x14 */
    int wait;                   /* 0x18 */
    int port;                   /* 0x1C */
} Packet;

typedef struct Reply {
    int data[12];
} Reply;

typedef struct Answer {
    int result;                 /* 0x00 */
    Reply reply;                /* 0x04 */
} Answer;

typedef struct Output {
    char pad_000[0x298];
    void *locks[SLOT_COUNT];    /* 0x298 */
    volatile int done[SLOT_COUNT]; /* 0x2A8 */
    void *semaphore;            /* 0x2B8 */
} Output;

extern const char D_00202250[]; /* "OutputPS2::commandHandler ... Invalid command receieved!\n" */
extern int func_0014A2C0(void *lock);
extern int func_0014A498(void *semaphore, int fromInterrupt);
extern int func_00174988(int port, int type, void *data, unsigned int size, void *memory, void *address,
    int length, int wait);
extern void *func_001848AC(void *to, int value, unsigned int size);
extern int func_00186368(const char *format, ...);

void func_0016C028(Packet *packet, Output *self)
{
    int slot;

    switch (packet->type) {
    case COMMAND_NONE:
        break;
    case COMMAND_MIXER_DONE:
        func_0014A498(self->semaphore, 0);
        break;
    case COMMAND_TRANSFER_DONE:
    case COMMAND_TRANSFER_DONE + 1:
    case COMMAND_TRANSFER_DONE + 2:
    case COMMAND_TRANSFER_DONE + 3:
        slot = packet->type - COMMAND_TRANSFER_DONE;
        self->done[slot] = 1;
        func_0014A2C0(self->locks[slot]);
        break;
    default:
        func_00186368(D_00202250);
        break;
    }
    if (packet->wait) {
        Reply reply;
        Answer answer;

        func_001848AC(&answer, 0, sizeof(answer));
        answer.result = 0;
        answer.reply = reply;
        func_00174988(packet->port, -1, &answer, sizeof(answer), 0, 0, 0, 0);
    }
}
