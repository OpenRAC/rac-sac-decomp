/* func_0014DD88 -- 60 bytes.
 *
 * A function of the boot executable at 0x0014DD88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_14E158 for an object, written through the second argument. When
 * that call fails (returns non-zero), returns its result. Otherwise returns
 * the result of func_14E3C0 for the object. The float argument is kept across
 * the first call and passed on to the second.
 */

int func_14E158(int self, int *out);
int func_14E3C0(int object, float value);

int func_0014DD88(int self, float value)
{
    int out;
    int result = func_14E158(self, &out);

    if (result) return result;
    return func_14E3C0(out, value);
}
