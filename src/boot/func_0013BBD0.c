/* func_0013BBD0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013BBD0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_00143A10 for an object (written through the second argument) and
 * returns the error code when that call gives one. Otherwise hands the object
 * to func_00141E00 with the incoming floats and returns the result of that call.
 */

int func_00143A10(int self, int *out);
int func_00141E00(int object, float value, float value2);

int func_0013BBD0(int self, float value, float value2)
{
    int out;
    int result;

    result = func_00143A10(self, &out);
    if (result)
        return result;
    return func_00141E00(out, value, value2);
}
