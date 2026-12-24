/* func_0013C4D8 -- 108 bytes.
 *
 * A function of the boot executable at 0x0013C4D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes four values to func_00143250 for the channel of a handle. When the
 * handle is not valid, returns the error code instead.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00143250(void *channel, int a, int b, int c, int d);

int func_0013C4D8(unsigned int handle, int a, int b, int c, int d)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) return result;
    return func_00143250(channel, a, b, c, d);
}
