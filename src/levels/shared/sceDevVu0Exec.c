/* sceDevVu0Exec -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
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

void sceDevVu0Exec(unsigned short address)
{
    EeSetVectorStart(address);
    EeVectorStart();
}
