/* func_0013ADB0 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013ADB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Asks func_0015B460 for an object (written through the second argument). A
 * nonzero result is returned; otherwise the object is handed to func_0015C720
 * together with the incoming float, and its result is returned.
 */

int func_0015B460(int self, int *out);
int func_0015C720(int object, float value);

int func_0013ADB0(int self, float value)
{
    int out;
    int result = func_0015B460(self, &out);

    if (result) return result;
    return func_0015C720(out, value);
}
