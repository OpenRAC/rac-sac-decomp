/* sceVpu0Reset -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets vector unit 0 and its interface: clears the error mask and the mark, resets the
 * interface and the unit, and gives the interface two quadwords of setup codes. Interrupts
 * are off meanwhile. The reset of the unit is one statement on a register of its own, as
 * the retail code shows.
 *
 * SYSTEM BLOCK: docs/system-blocks.md has the evidence of the one statement.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

/* The codes that set the interface up again. */
extern u128 D_FE_0010A8D0[2];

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

extern int DIntr(void);
extern int EIntr(void);

void sceVpu0Reset(void)
{
    int enabled = DIntr();

    (*(volatile unsigned int *)0x10003830) = 0;
    (*(volatile unsigned int *)0x10003820) = 0;
    (*(volatile unsigned int *)0x10003810) = 1;
    EeVu0Reset();
    (*(volatile u128 *)0x10004000) = D_FE_0010A8D0[0];
    (*(volatile u128 *)0x10004000) = D_FE_0010A8D0[1];
    if (enabled)
        EIntr();
}
