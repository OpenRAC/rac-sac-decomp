/* func_0014A4F0 -- 36 bytes.
 *
 * A function of the boot executable at 0x0014A4F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Alarm handler: raises the semaphore given as its argument.
 */

extern int func_00190D90(int semaphore);

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Lets the processor take interrupts. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

void func_0014A4F0(int alarm, unsigned int time, int semaphore)
{
    func_00190D90(semaphore);
    EeSync();
    EeEnableInterrupts();
}
