/* func_0013B200 -- 64 bytes.
 *
 * A function of the boot executable at 0x0013B200; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_143A10 for an object (written through the second argument) and
 * returns the error code when that call gives one. Otherwise hands the object
 * to func_140FC0 with the incoming float and the flag 0 and returns the result
 * of that call.
 */

int func_143A10(int self, int *out);
int func_140FC0(int object, int flag, float value);

int func_0013B200(int self, float value)
{
    int out;
    int result;

    result = func_143A10(self, &out);
    if (result)
        return result;
    return func_140FC0(out, 0, value);
}
