/* func_001041B0 -- 56 bytes.
 *
 * A function of the boot executable at 0x001041B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Loads a level module: sets the word that func_00100298 returns to -1, records
 * the level to launch and starts the loading thread. Returns 1 whether or not the
 * thread started; the result of func_001042F0 is not used.
 */

extern int D_001AAE78;                      /* level to launch */
extern void func_00100288(int value);
extern int func_001042F0(void);

int func_001041B0(int level)
{
    func_00100288(-1);
    D_001AAE78 = level;
    func_001042F0();
    return 1;
}
