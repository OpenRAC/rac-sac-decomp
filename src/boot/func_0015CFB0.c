/* func_0015CFB0 -- 32 bytes.
 *
 * A function of the boot executable at 0x0015CFB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its second argument to func_00149F08 and returns 0.
 */

extern int func_00149F08(int *value);

int func_0015CFB0(void *self, int *value)
{
    func_00149F08(value);
    return 0;
}
