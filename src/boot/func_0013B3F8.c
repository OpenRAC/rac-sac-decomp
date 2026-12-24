/* func_0013B3F8 -- 112 bytes.
 *
 * A function of the boot executable at 0x0013B3F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a channel from its handle with func_00143A10. When that succeeds
 * (returns 0), the channel is handed to func_001441D0 with the remaining
 * arguments. When it fails, zero is stored through each of the two result
 * pointers that is not null. Returns the status of the last call made.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001441D0(void *channel, int which, unsigned int *first, unsigned int *second);

int func_0013B3F8(unsigned int handle, int which, unsigned int *first, unsigned int *second)
{
    void *channel;
    int status = func_00143A10(handle, &channel);

    if (status != 0) {
        if (first != 0) {
            *first = 0;
        }
        if (second != 0) {
            *second = 0;
        }
    } else {
        status = func_001441D0(channel, which, first, second);
    }
    return status;
}
