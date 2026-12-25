/* func_00192018 -- 40 bytes.
 *
 * A function of the boot executable at 0x00192018; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Alarm handler: wakes the thread that waits on the semaphore of the alarm.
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

int func_00192018(int alarm, unsigned int time, void *arg, int semaphore)
{
    func_00190D90(semaphore);
    EeSync();
    EeEnableInterrupts();
    return 0;
}
