/* func_00191460 -- 172 bytes.
 *
 * Moves the end of the heap up by the given number of bytes, with interrupts
 * off, and returns the old end. When the new end lies past the top of the heap,
 * the error number is set to "out of memory" and -1 is returned.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/00127298.c (GPL-3.0).
 */

#define STATUS_INTERRUPTS 0x10000
#define ERROR_NO_MEMORY 12

extern unsigned char *D_001D010C;
extern unsigned char *func_00190D40(void);
extern int *func_00184660(void);

/* Waits until the instructions before it are complete. */
static __inline__ void EeSyncP(void)
{
    __asm__ __volatile__("sync.p");
}

/* Lets the processor take interrupts. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

/* Stops the processor from taking interrupts. */
static __inline__ void EeDisableInterrupts(void)
{
    __asm__ __volatile__("di");
}

/* Reads the status register of the processor. */
static __inline__ unsigned int EeStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$12" : "=r"(r));
    return r;
}

void *func_00191460(int bytes)
{
    unsigned int enabled;
    unsigned char *end;
    unsigned char *old;

    enabled = EeStatus();
    enabled &= STATUS_INTERRUPTS;
    if (enabled != 0) {
        do {
            EeDisableInterrupts();
            EeSyncP();
        } while (EeStatus() & STATUS_INTERRUPTS);
    }
    end = D_001D010C + bytes;
    if (func_00190D40() < end) {
        *func_00184660() = ERROR_NO_MEMORY;
        if (enabled != 0) {
            EeEnableInterrupts();
        }
        return (void *)-1;
    }
    old = D_001D010C;
    D_001D010C = end;
    if (enabled != 0) {
        EeEnableInterrupts();
    }
    return old;
}
