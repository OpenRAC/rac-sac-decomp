/* func_00190990 -- 16 bytes.
 *
 * A function of the boot executable at 0x00190990; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Kernel call 5, which the open ps2sdk names ResumeIntrDispatch.
 * The arguments and the result stay in the registers of the call.
 */

/* Enters the kernel with the number of the call in $3. */
static __inline__ void EeSyscall(int number)
{
    __asm__ __volatile__("li $3,%0\n\tsyscall" : : "i"(number));
}

void func_00190990(void)
{
    EeSyscall(5);
}
