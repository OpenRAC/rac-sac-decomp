/* func_00149F08 -- 44 bytes.
 *
 * A function of the boot executable at 0x00149F08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the number that func_00190C50 returns in thread
 * and returns 0.
 */

extern int func_00190C50(void);

int func_00149F08(int *thread)
{
    *thread = func_00190C50();
    return 0;
}
