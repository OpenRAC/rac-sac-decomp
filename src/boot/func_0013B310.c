/* func_0013B310 -- 64 bytes.
 *
 * A function of the boot executable at 0x0013B310; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_00143A10 for an object (written through the second argument) and
 * returns the error code when that call gives one. Otherwise hands the object
 * to func_001411D8 with the incoming float and the flag 1 and returns the result
 * of that call. Same shape as func_0013B200, but the second call receives 1
 * instead of 0.
 */

int func_00143A10(int self, int *out);
int func_001411D8(int object, int flag, float value);

int func_0013B310(int self, float value)
{
    int out;
    int result;

    result = func_00143A10(self, &out);
    if (result)
        return result;
    return func_001411D8(out, 1, value);
}
