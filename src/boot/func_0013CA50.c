/* func_0013CA50 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013CA50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_0013DB70 for an object, written through the second argument, and
 * returns its result if it is not 0. Otherwise the object is passed to
 * func_0013E108, whose result is returned. The float argument is kept across
 * the first call and passed on to the second.
 */

int func_0013DB70(int self, int *out);
int func_0013E108(int object, float value);

int func_0013CA50(int self, float value)
{
    int out;
    int result = func_0013DB70(self, &out);

    if (result != 0)
        return result;
    return func_0013E108(out, value);
}
