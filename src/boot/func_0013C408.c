/* func_0013C408 -- 72 bytes.
 *
 * A function of the boot executable at 0x0013C408; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads a value with func_001452C0 for the channel of a handle. When the
 * handle is not valid, sets the value, if it was asked for, to 0 and returns
 * the error code.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001452C0(void *channel, int *value);

int func_0013C408(unsigned int handle, int *value)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (value) *value = 0;
        return result;
    }
    return func_001452C0(channel, value);
}
