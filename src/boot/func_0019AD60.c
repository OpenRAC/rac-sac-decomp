/* func_0019AD60 -- 112 bytes.
 *
 * Stores a word at an address that only the kernel may write: turns interrupts
 * off, goes into kernel mode for the store, and returns to the caller through an
 * error return, which goes back to user mode. Interrupts are on again if they
 * were on.
 *
 * Behaviour as described in OpenRAC/rac4-decomp, src/core/0012DB90.c (GPL-3.0).
 */

#define STATUS_INTERRUPTS 0x10000
#define STATUS_ERROR_LEVEL 4
#define STATUS_EXCEPTION_LEVEL 2

/* Waits until the instructions before it are complete. */
static __inline__ void EeSyncP(void)
{
    __asm__ __volatile__("sync.p");
}

/* Stops the processor from taking interrupts and reads the status register, which shows whether that took effect. */
static __inline__ unsigned int EeDisableInterruptsStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("di\n\tsync.p\n\tmfc0 %0,$12" : "=r"(r));
    return r;
}

/* Reads the status register of the processor. */
static __inline__ unsigned int EeStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$12" : "=r"(r));
    return r;
}

/* Writes the status register of the processor. */
static __inline__ void EeSetStatus(unsigned int status)
{
    __asm__ __volatile__("mtc0 %0,$12" : : "r"(status));
}

/* Sets the address where an error return goes on to the return address of the function, which C cannot name. */
static __inline__ void EeSetErrorEpcToReturn(void)
{
    __asm__ __volatile__("mtc0 $31,$30");
}

/* Returns from the exception state to the address in the exception register. It must not stand in a delay slot. */
static __inline__ void EeExceptionReturn(void)
{
    __asm__ __volatile__(".set noreorder\n\teret\n\t.set reorder");
}

void func_0019AD60(int *address, int value)
{
    unsigned int enabled;
    unsigned int status;

    enabled = EeStatus();
    enabled &= STATUS_INTERRUPTS;
    if (enabled != 0) {
        do {
            status = EeDisableInterruptsStatus();
            status &= STATUS_INTERRUPTS;
        } while (status != 0);
    }
    status = EeStatus();
    EeSyncP();
    status |= STATUS_ERROR_LEVEL | STATUS_EXCEPTION_LEVEL;
    status ^= STATUS_EXCEPTION_LEVEL;
    EeSetStatus(status | enabled);
    EeSyncP();
    *address = value;
    EeSetErrorEpcToReturn();
    EeSyncP();
    EeExceptionReturn();
}
