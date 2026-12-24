/* func_0013C548 -- 128 bytes.
 *
 * A function of the boot executable at 0x0013C548; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads two values with func_00143620 for the channel of a handle, passing on
 * two more arguments. When the handle is not valid, sets the values that were
 * asked for to 0 and returns the error code.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00143620(void *channel, int *a, int b, int *c, int d);

int func_0013C548(unsigned int handle, int *a, int b, int *c, int d)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (a) *a = 0;
        if (c) *c = 0;
        return result;
    }
    return func_00143620(channel, a, b, c, d);
}
