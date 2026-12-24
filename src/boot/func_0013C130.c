/* func_0013C130 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013C130; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes two pointers to func_00145220 for the channel of a handle. When the
 * handle is not valid, returns the error code instead.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00145220(void *channel, void *a, void *b);

int func_0013C130(unsigned int handle, void *a, void *b)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) return result;
    return func_00145220(channel, a, b);
}
