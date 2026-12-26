/* func_00191EA0 -- 376 bytes.
 *
 * Starts a dormant thread on a clean register context at the top of its stack,
 * with one argument. Returns -1 when the interrupts of the kernel are off, when
 * the caller has them off, or when the thread is not dormant; an error of the
 * status query is returned as it is.
 *
 * SYSTEM BLOCK: the retail code clears the context in one unscheduled run of
 * quadword stores of $0 and then works in $t0 while lower registers are free;
 * docs/system-blocks.md has the evidence.
 *
 * Reference: OpenRAC/rac3-decomp,
 * src/boot_elf/core/startup/start_thread_clean_context.c.
 */

typedef struct ThreadStatus {
    int status;                 /* 0x00 */
    void *entry;                /* 0x04 */
    unsigned char *stack;       /* 0x08 */
    int stackSize;              /* 0x0C */
    int reserved[8];            /* 0x10 */
} ThreadStatus;

enum { THREAD_DORMANT = 0x10, CONTEXT_SIZE = 0x2A0 };

extern int func_00191830(void);
extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_00190C60(int thread, ThreadStatus *info);
extern int func_00190B80(int thread, int argument);

/* Clears the saved registers of a context, stores the argument and widens four words. */
static __inline__ void EeClearContext(unsigned char *context, int argument)
{
    __asm__ __volatile__(
        "sq $0,0(%0)\n\t"
        "sq $0,0x10(%0)\n\t"
        "sq $0,0x20(%0)\n\t"
        "sq $0,0x30(%0)\n\t"
        "sq $0,0x40(%0)\n\t"
        "sq $0,0x50(%0)\n\t"
        "sq $0,0x60(%0)\n\t"
        "sq $0,0x70(%0)\n\t"
        "sq $0,0x80(%0)\n\t"
        "sq $0,0x90(%0)\n\t"
        "sq $0,0xA0(%0)\n\t"
        "sq $0,0xB0(%0)\n\t"
        "sq $0,0xC0(%0)\n\t"
        "sq $0,0xD0(%0)\n\t"
        "sq $0,0xE0(%0)\n\t"
        "sq $0,0xF0(%0)\n\t"
        "sq $0,0x100(%0)\n\t"
        "sq $0,0x110(%0)\n\t"
        "sq $0,0x120(%0)\n\t"
        "sq $0,0x130(%0)\n\t"
        "sq $0,0x140(%0)\n\t"
        "sq $0,0x150(%0)\n\t"
        "sq $0,0x160(%0)\n\t"
        "sq $0,0x170(%0)\n\t"
        "sq $0,0x180(%0)\n\t"
        "sq $0,0x190(%0)\n\t"
        "sq $0,0x1A0(%0)\n\t"
        "sq $0,0x1B0(%0)\n\t"
        "sq $0,0x200(%0)\n\t"
        "sq $0,0x210(%0)\n\t"
        "sq $0,0x220(%0)\n\t"
        "sq $0,0x230(%0)\n\t"
        "sq $0,0x240(%0)\n\t"
        "sq $0,0x250(%0)\n\t"
        "sq $0,0x260(%0)\n\t"
        "sq $0,0x270(%0)\n\t"
        "sll $8,%1,0\n\t"
        "sd $8,0x40(%0)\n\t"
        "lw $8,0x1C0(%0)\n\t"
        "sd $8,0x1C0(%0)\n\t"
        "sd $0,0x1C8(%0)\n\t"
        "lw $8,0x1D0(%0)\n\t"
        "sd $8,0x1D0(%0)\n\t"
        "sd $0,0x1D8(%0)\n\t"
        "lw $8,0x1E0(%0)\n\t"
        "sd $8,0x1E0(%0)\n\t"
        "sd $0,0x1E8(%0)\n\t"
        "lw $8,0x1F0(%0)\n\t"
        "sd $8,0x1F0(%0)\n\t"
        "sd $0,0x1F8(%0)"
        :
        : "r"(context), "r"(argument)
        : "$8", "memory");
}

int func_00191EA0(int thread, int argument)
{
    ThreadStatus info;
    int result;

    if (func_00191830())
        return -1;
    if (!func_0019A4F0())
        return -1;
    result = func_00190C60(thread, &info);
    if (result < 0) {
        func_0019A540();
        return result;
    }
    if (info.status != THREAD_DORMANT) {
        func_0019A540();
        return -1;
    }
    EeClearContext(info.stack + info.stackSize - CONTEXT_SIZE, argument);
    func_0019A540();
    return func_00190B80(thread, argument);
}
