/* func_0014DD08 -- 60 bytes.
 *
 * A function of the boot executable at 0x0014DD08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_0014E158 for an object, written through the second argument. When
 * that call fails (returns non-zero), returns its result. Otherwise returns
 * the result of func_0014E378 for the object. The float argument is kept across
 * the first call and passed on to the second.
 */

int func_0014E158(int self, int *out);
int func_0014E378(int object, float value);

int func_0014DD08(int self, float value)
{
    int out;
    int result = func_0014E158(self, &out);

    if (result) return result;
    return func_0014E378(out, value);
}
