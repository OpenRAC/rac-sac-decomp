/* func_0017A738 -- 128 bytes.
 *
 * Resets vector unit 0 and its interface: clears the error mask and the mark, resets the
 * interface and the unit, and gives the interface two quadwords of setup codes. Interrupts
 * are off meanwhile. The reset of the unit is one statement on a register of its own, as
 * the retail code shows.
 *
 * SYSTEM BLOCK: docs/system-blocks.md has the evidence of the one statement.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

#define VIF0_FBRST (*(volatile unsigned int *)0x10003810)
#define VIF0_ERR (*(volatile unsigned int *)0x10003820)
#define VIF0_MARK (*(volatile unsigned int *)0x10003830)
#define VIF0_FIFO (*(volatile u128 *)0x10004000)

/* The codes that set the interface up again. */
extern u128 D_001CD8B0[2];

/* Sets the reset bit of vector unit 0 in the control register of the vector units. */
static __inline__ void EeVu0Reset(void)
{
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "cfc2.ni $8,$vi28\n\t"
        "ori $8,$8,2\n\t"
        "ctc2.ni $8,$vi28\n\t"
        "sync.p\n\t"
        ".set reorder"
        :
        :
        : "$8");
}

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_0017A738(void)
{
    int enabled = func_0019A4F0();

    VIF0_MARK = 0;
    VIF0_ERR = 0;
    VIF0_FBRST = 1;
    EeVu0Reset();
    VIF0_FIFO = D_001CD8B0[0];
    VIF0_FIFO = D_001CD8B0[1];
    if (enabled)
        func_0019A540();
}
