/* func_0013C2A0 -- 120 bytes.
 *
 * A function of the boot executable at 0x0013C2A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the channel of a handle and passes it with the other four arguments
 * to func_001450D8, which uses none of them and returns the constant 79. When
 * the handle is not valid, sets the value, if there is a place for it, to 0
 * and returns the error code.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001450D8(void *channel, int *value, int b, int c, int d);

int func_0013C2A0(unsigned int handle, int *value, int b, int c, int d)
{
    void *channel;
    int result = func_00143A10(handle, &channel);
    if (result) {
        if (value) *value = 0;
        return result;
    }
    return func_001450D8(channel, value, b, c, d);
}
