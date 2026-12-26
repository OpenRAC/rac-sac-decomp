/* func_0013C840 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013C840; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_0013DB70 for an object (written through the second argument) and
 * returns the error code when that call gives one. Otherwise hands the object
 * to func_0013DD60 with the incoming floats and returns the result of that call.
 */

int func_0013DB70(int self, int *out);
int func_0013DD60(int object, float value, float value2);

int func_0013C840(int self, float value, float value2)
{
    int out;
    int result;

    result = func_0013DB70(self, &out);
    if (result)
        return result;
    return func_0013DD60(out, value, value2);
}
