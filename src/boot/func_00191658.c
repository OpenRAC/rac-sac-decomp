/* func_00191658 -- 124 bytes.
 *
 * A function of the boot executable at 0x00191658; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Works on the data cache lines of an address range with interrupts off.
 */

#define STATUS_INTERRUPTS 0x10000
#define CACHE_LINE_MASK 0xFFFFFFC0

extern int func_0019A4F0(void);
extern int func_0019A540(void);
extern void func_001915B0(unsigned int first, unsigned int last);

/* Reads the status register of the processor. */
static __inline__ unsigned int EeStatus(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$12" : "=r"(r));
    return r;
}

void func_00191658(unsigned int first, unsigned int last)
{
    unsigned int enabled = EeStatus();

    enabled &= STATUS_INTERRUPTS;
    if (enabled != 0) {
        func_0019A4F0();
    }
    func_001915B0(first & CACHE_LINE_MASK, last & CACHE_LINE_MASK);
    if (enabled != 0) {
        func_0019A540();
    }
}
