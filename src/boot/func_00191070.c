/* func_00191070 -- 16 bytes.
 *
 * A function of the boot executable at 0x00191070; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Kernel call 111, which the open ps2sdk names GetOsdConfigParam2.
 * The arguments and the result stay in the registers of the call.
 */

/* Enters the kernel with the number of the call in $3. */
static __inline__ void EeSyscall(int number)
{
    __asm__ __volatile__("li $3,%0\n\tsyscall" : : "i"(number));
}

void func_00191070(void)
{
    EeSyscall(111);
}
