/* func_0013C7C0 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013C7C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_0013DB70 for an object (written through the second argument) and
 * returns the error code when that call gives one. Otherwise hands the object
 * to func_0013DC58 with the incoming float and returns the result of that call.
 */

int func_0013DB70(int self, int *out);
int func_0013DC58(int object, float value);

int func_0013C7C0(int self, float value)
{
    int out;
    int result;

    result = func_0013DB70(self, &out);
    if (result)
        return result;
    return func_0013DC58(out, value);
}
