/* func_00180868 -- 12 bytes.
 *
 * A function of the boot executable at 0x00180868; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Ends a memory card command that returns no data: signals the semaphore that
 * the wait function of the library waits for. Runs as a completion callback in
 * interrupt context.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC3DC0.c.
 */

extern int D_001CD8E8;
extern int func_00190D90(int);

void func_00180868(void)
{
    func_00190D90(D_001CD8E8);
}
