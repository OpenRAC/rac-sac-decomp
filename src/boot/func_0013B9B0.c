/* func_0013B9B0 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013B9B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_00143A10 for an object (written through the second argument) and
 * returns the error code when that call gives one. Otherwise hands the object
 * to func_001444B8 with the incoming float and returns the result of that call.
 */

int func_00143A10(int self, int *out);
int func_001444B8(int object, float value);

int func_0013B9B0(int self, float value)
{
    int out;
    int result;

    result = func_00143A10(self, &out);
    if (result)
        return result;
    return func_001444B8(out, value);
}
