/* func_0013CA10 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013CA10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_0013DB70 for an object (written through the second argument) and
 * returns its result if it is not 0. Otherwise the object is handed to
 * func_0013E068 together with the incoming float, and the result of that call
 * is returned.
 */

int func_0013DB70(int self, int *out);
int func_0013E068(int object, float value);

int func_0013CA10(int self, float value)
{
    int out;
    int result = func_0013DB70(self, &out);

    if (result != 0)
        return result;
    return func_0013E068(out, value);
}
