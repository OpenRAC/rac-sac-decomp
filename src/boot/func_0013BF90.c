/* func_0013BF90 -- 72 bytes.
 *
 * A function of the boot executable at 0x0013BF90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a value with func_00144AE8 for the channel of a handle. When the
 * handle is not valid, sets the value, if it was asked for, to 0 and returns
 * the error code.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00144AE8(void *channel, float *value);

int func_0013BF90(unsigned int handle, float *value)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (value) *value = 0;
        return result;
    }
    return func_00144AE8(channel, value);
}
