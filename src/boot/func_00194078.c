/* func_00194078 -- 328 bytes.
 *
 * Interrupt handler for a command from the I/O processor. Takes the packet out
 * of the receive buffer and calls the handler for its number, from the system's
 * table (numbers with the top bit set) or from the user's, with the global
 * pointer that was saved with the handler. The retail code also reads the global
 * pointer once more after the handler, without using it. The local copy has the
 * volatile type of the receive buffer although nothing else writes it: the retail
 * code reads the number of the command twice from it.
 *
 * Reconstructed form: after the copy, a check with an empty body asks whether the
 * last byte of the packet lies behind the copied quadwords while the packet is
 * larger than its local copy. The compiler removes it, so the retail code has no
 * instruction for it. It shows in the registers of the copy: the number of
 * quadwords is in $a1, the counter in $a0, the source in $a2 and the packet in
 * $a3. Without the check nothing keeps the number out of $a0: the counter then
 * needs no copy of its own, and the source and the packet move down by one
 * register.
 *
 * One variable, size, holds the size of the packet in bytes and then in quadwords. The
 * retail code has both in $a1, and no form with a variable for each value matches.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/00129B98.c (GPL-3.0).
 */

#define SYSTEM_COMMAND 0x80000000

typedef int Quad __attribute__((mode(TI)));

typedef struct CommandHandler {
    void (*function)(void *packet, void *argument);
    void *argument;
    void *gp;
} CommandHandler;

/* A command: its size in the first byte, its number in the third word. */
typedef union CommandPacket {
    Quad quads[7];
    volatile unsigned char size;        /* volatile: the I/O processor writes packets by DMA */
    volatile int words[28];             /* the same; only read in the local copy */
} CommandPacket;

typedef struct CommandState {
    CommandPacket *received;            /* the receive buffer */
    int unk_4;
    int unk_8;
    CommandHandler *systemHandlers;
    int systemCount;
    CommandHandler *userHandlers;
    int userCount;
} CommandState;

extern CommandState D_0028FD98;
extern int func_00191150(void);

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Lets the processor take interrupts. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

/* Reads the global pointer, which C cannot name. */
static __inline__ void *EeGetGp(void)
{
    void *r;

    __asm__ __volatile__("move %0,$28" : "=r"(r));
    return r;
}

/* Sets the global pointer, which C cannot name. */
static __inline__ void EeSetGp(void *p)
{
    __asm__ __volatile__("move $28,%0" : : "r"(p) : "memory");
}

/* Calls the handler for a number from a table, with its own global pointer. */
static __inline__ void CallHandler(CommandHandler **handlers, int number, CommandPacket *packet)
{
    void (*function)(void *packet, void *argument) = (*handlers)[number].function;

    if (function != 0) {
        void *gp = (*handlers)[number].gp;
        void *savedGp = EeGetGp();

        EeSetGp(gp);
        function(packet, (*handlers)[number].argument);
        EeGetGp();
        EeSetGp(savedGp);
    }
}

int func_00194078(void)
{
    CommandPacket packet;
    CommandState *state = &D_0028FD98;
    CommandPacket *received;
    Quad *from;
    Quad *to;
    int size;                           /* in bytes, then in quadwords */
    int left;
    int number;

    received = state->received;
    size = received->size;
    if (size == 0) {
        return 0;
    }
    size = (size + 15) / 16;
    received->size = 0;
    from = received->quads;
    if (size > 0) {
        left = size;
        to = packet.quads;
        do {
            *to++ = *from++;
        } while (--left);
    }
    if ((size * 16 - 1) / 16 >= size && size * 16.0f > sizeof(packet)) { }
    func_00191150();
    if (packet.words[2] < 0) {
        number = packet.words[2] & ~SYSTEM_COMMAND;
        if (number < state->systemCount) {
            CallHandler(&state->systemHandlers, number, &packet);
        }
    } else {
        number = packet.words[2];
        if (number < state->userCount) {
            CallHandler(&state->userHandlers, number, &packet);
        }
    }
    EeSync();
    EeEnableInterrupts();
    return 0;
}
