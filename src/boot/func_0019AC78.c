/* func_0019AC78 -- 16 bytes.
 *
 * A function of the boot executable at 0x0019AC78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Kernel call 91, which the open ps2sdk names GetEntryAddress.
 * The arguments and the result stay in the registers of the call.
 */

/* Enters the kernel with the number of the call in $3. */
static __inline__ void EeSyscall(int number)
{
    __asm__ __volatile__("li $3,%0\n\tsyscall" : : "i"(number));
}

void func_0019AC78(void)
{
    EeSyscall(91);
}
