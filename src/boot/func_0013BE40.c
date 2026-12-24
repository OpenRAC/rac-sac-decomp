/* func_0013BE40 -- 96 bytes.
 *
 * A function of the boot executable at 0x0013BE40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads two values with func_001448A0 for the channel of a handle. When the
 * handle is not valid, sets the values that were asked for to 0 and returns
 * the error code.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001448A0(void *channel, int *a, int *b);

int func_0013BE40(unsigned int handle, int *a, int *b)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (a) *a = 0;
        if (b) *b = 0;
        return result;
    }
    return func_001448A0(channel, a, b);
}
