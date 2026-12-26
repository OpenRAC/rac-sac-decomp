/* sceGsResetPath -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the paths to the graphics synthesizer: the second vector interface, vector unit 1
 * and the graphics interface, and gives the second vector interface its setup codes. The
 * reset of the unit is one statement; the retail code hands it a zero, which the statement
 * replaces at once.
 *
 * SYSTEM BLOCK: docs/system-blocks.md has the evidence of the one statement.
 */

typedef unsigned int u128 __attribute__((mode(TI)));

/* The codes that set the interface up again. */
extern u128 D_FE_0010A7D0[2];

/* Sets the reset bit of vector unit 1 in the control register of the vector units. The
 * operand is only a register to work in. */
static __inline__ void EeVu1Reset(unsigned int work)
{
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "sync\n\t"
        "cfc2.ni %0,$vi28\n\t"
        "ori %0,%0,0x200\n\t"
        "ctc2.ni %0,$vi28\n\t"
        "sync.p\n\t"
        ".set reorder"
        :
        : "r"(work));
}

void sceGsResetPath(void)
{
    (*(volatile unsigned int *)0x10003C10) = 1;
    (*(volatile unsigned int *)0x10003C20) = 2;
    EeVu1Reset(0);
    (*(volatile u128 *)0x10005000) = D_FE_0010A7D0[0];
    (*(volatile u128 *)0x10005000) = D_FE_0010A7D0[1];
    (*(volatile unsigned int *)0x10003000) = 1;
}
