/* func_0013BCE0 -- 120 bytes.
 *
 * A function of the boot executable at 0x0013BCE0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads three values with func_001446F8 for the channel of a handle. When the
 * handle is not valid, sets the values that were asked for to 0 and returns
 * the error code.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001446F8(void *channel, float *a, float *b, float *c);

int func_0013BCE0(unsigned int handle, float *a, float *b, float *c)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (a) *a = 0;
        if (b) *b = 0;
        if (c) *c = 0;
        return result;
    }
    return func_001446F8(channel, a, b, c);
}
