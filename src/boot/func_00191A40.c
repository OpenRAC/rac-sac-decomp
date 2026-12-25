/* func_00191A40 -- 32 bytes.
 *
 * A function of the boot executable at 0x00191A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes one kernel call for an interrupt handler and waits until its stores are done.
 */

extern int func_00190B30(int cause);

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

int func_00191A40(int cause)
{
    int result = func_00190B30(cause);

    EeSync();
    return result;
}
