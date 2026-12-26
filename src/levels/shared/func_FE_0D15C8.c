/* func_FE_0D15C8 -- 12 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a memory card command that returns no data: signals the semaphore that
 * the wait function of the library waits for. Runs as a completion callback in
 * interrupt context.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC3DC0.c.
 */

extern int D_FE_0010A908;
extern int iSignalSema(int);

void func_FE_0D15C8(void)
{
    iSignalSema(D_FE_0010A908);
}
