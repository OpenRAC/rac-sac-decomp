/* func_00177EF0 -- 16 bytes.
 *
 * Starts the vector unit 0 program at the given address.
 */

/* Writes the start address of the next vector unit 0 program. */
static __inline__ void EeSetVectorStart(unsigned int value)
{
    __asm__ __volatile__("ctc2.ni %0,$vi27" : : "r"(value));
}

/* Starts the vector unit 0 program whose address is in the start address register. */
static __inline__ void EeVectorStart(void)
{
    __asm__ __volatile__("vcallmsr $vi27");
}

void func_00177EF0(unsigned short address)
{
    EeSetVectorStart(address);
    EeVectorStart();
}
