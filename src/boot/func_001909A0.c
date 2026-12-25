/* func_001909A0 -- 16 bytes.
 *
 * A function of the boot executable at 0x001909A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Kernel call 6, which the open ps2sdk names LoadExecPS2.
 * The arguments and the result stay in the registers of the call.
 */

/* Enters the kernel with the number of the call in $3. */
static __inline__ void EeSyscall(int number)
{
    __asm__ __volatile__("li $3,%0\n\tsyscall" : : "i"(number));
}

void func_001909A0(void)
{
    EeSyscall(6);
}
