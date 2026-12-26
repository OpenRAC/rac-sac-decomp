/* func_0019B6A8 -- 124 bytes.
 *
 * The system time in ticks of the bus clock, read with interrupts off: the 16
 * bits of timer 0 below the number of its overflows, scaled by the clock that
 * the timer counts. An overflow that no interrupt has counted yet is added.
 *
 * SYSTEM BLOCK: the read is one unscheduled run of ordinary instructions in
 * $t0 to $t2 while lower registers are free; func_0019B658 is the same block as
 * a routine of its own. docs/system-blocks.md has the evidence.
 *
 * Reference: OpenRAC/rac4-decomp, src/core/0012E370.c.
 */

/* The number of overflows of timer 0. */
extern unsigned long D_001D1158;

extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* Reads timer 0 and its overflows; interrupts are off. */
static __inline__ long EeReadTimer(void)
{
    long ticks;

    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lwu %0,0(%1)\n\t"
        "lw $8,0x10(%1)\n\t"
        "ld $10,%2\n\t"
        "andi $9,$8,0x800\n\t"
        "beqz $9,1f\n\t"
        "addiu $9,$0,2\n\t"
        "lwu %0,0(%1)\n\t"
        "daddiu $10,$10,1\n\t"
        "1:\n\t"
        "andi $8,$8,3\n\t"
        "dsll $10,$10,16\n\t"
        "movz $9,$0,$8\n\t"
        "or %0,%0,$10\n\t"
        "dsllv $9,$9,$8\n\t"
        "dsllv %0,%0,$9\n\t"
        ".set reorder"
        : "=&r"(ticks)
        : "r"(0x10001000), "m"(D_001D1158)
        : "$8", "$9", "$10");
    return ticks;
}

long func_0019B6A8(void)
{
    int enabled = func_0019A4F0();
    long ticks = EeReadTimer();

    if (enabled)
        func_0019A540();
    return ticks;
}
