/* func_00177D50 -- 20 bytes.
 *
 * Tells whether vector unit 0 is running and reports no stop.
 */

/* Reads the status register of the vector units. The assembler must not add a wait after it. */
static __inline__ unsigned int EeVuStatus(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tcfc2.ni %0,$vi29\n\t.set reorder" : "=r"(r));
    return r;
}

int func_00177D50(void)
{
    return (EeVuStatus() & 0xF) == 1;
}
