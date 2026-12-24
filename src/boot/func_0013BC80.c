/* func_0013BC80 -- 92 bytes.
 *
 * A function of the boot executable at 0x0013BC80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes three values to func_00144670 for the channel of a handle. When the
 * handle is not valid, returns the error code instead.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00144670(void *channel, float a, float b, float c);

int func_0013BC80(unsigned int handle, float a, float b, float c)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) return result;
    return func_00144670(channel, a, b, c);
}
