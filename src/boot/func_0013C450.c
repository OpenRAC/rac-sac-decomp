/* func_0013C450 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013C450; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes a value to func_001452F0 for the channel of a handle. When the
 * handle is not valid, returns the error code instead.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001452F0(void *channel, int value);

int func_0013C450(unsigned int handle, int value)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) return result;
    return func_001452F0(channel, value);
}
