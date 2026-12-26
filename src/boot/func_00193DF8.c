/* func_00193DF8 -- 120 bytes.
 *
 * Registers the function for one command from the I/O processor, with its
 * argument and the global pointer that it needs. A number with the top bit set
 * goes into the table of the system, any other into that of the user.
 *
 * Ported from OpenRAC/rac4-decomp, src/core/00129918.c (GPL-3.0).
 */

typedef struct CommandHandler {
    void (*function)(void *packet, void *argument);
    void *argument;
    void *gp;
} CommandHandler;

typedef struct CommandState {
    void *received;
    int unk4;
    int unk8;
    CommandHandler *systemHandlers;
    int systemCount;
    CommandHandler *userHandlers;
    int userCount;
} CommandState;

extern CommandState D_0028FD98;

/* Reads the global pointer, which C cannot name. */
static __inline__ void *EeGetGp(void)
{
    void *r;

    __asm__ __volatile__("move %0,$28" : "=r"(r));
    return r;
}

void func_00193DF8(int command, void (*function)(void *, void *), void *argument)
{
    if (command < 0) {
        unsigned int index = command & 0x7FFFFFFF;
        CommandHandler *handlers = D_0028FD98.systemHandlers;

        handlers[index].function = function;
        handlers[index].argument = argument;
        D_0028FD98.systemHandlers[index].gp = EeGetGp();
    } else {
        CommandHandler *handlers = D_0028FD98.userHandlers;

        handlers[command].function = function;
        handlers[command].argument = argument;
        D_0028FD98.userHandlers[command].gp = EeGetGp();
    }
}
