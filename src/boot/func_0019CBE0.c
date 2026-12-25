/* func_0019CBE0 -- 16 bytes.
 *
 * A function of the boot executable at 0x0019CBE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Kernel call -85, which the open ps2sdk names iPutTLBEntry.
 * The arguments and the result stay in the registers of the call.
 */

/* Enters the kernel with the number of the call in $3. */
static __inline__ void EeSyscall(int number)
{
    __asm__ __volatile__("li $3,%0\n\tsyscall" : : "i"(number));
}

void func_0019CBE0(void)
{
    EeSyscall(-85);
}
