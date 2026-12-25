/* func_001918A8 -- 104 bytes.
 *
 * A function of the boot executable at 0x001918A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes one kernel call that changes an interrupt mask, with interrupts off.
 */

#define STATUS_INTERRUPTS 0x10000

extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern int func_00190AA0(int cause);

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Reads the status register of the processor. */
static __inline__ unsigned int EeStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$12" : "=r"(r));
    return r;
}

int func_001918A8(int cause)
{
    unsigned int enabled = EeStatus();
    int result;

    enabled &= STATUS_INTERRUPTS;
    if (enabled != 0) {
        func_0019A4F0();
    }
    result = func_00190AA0(cause);
    EeSync();
    if (enabled != 0) {
        func_0019A540();
    }
    return result;
}
