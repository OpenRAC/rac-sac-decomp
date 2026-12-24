/* func_0013B720 -- 88 bytes.
 *
 * A function of the boot executable at 0x0013B720; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a channel from its handle with func_00143A10. When that succeeds
 * (returns 0), the channel is handed to func_001443E8 with the remaining
 * arguments. When it fails, zero is stored through the result pointer if it
 * is not null. Returns the status of the last call made.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001443E8(void *channel, float *result, int count);

int func_0013B720(unsigned int handle, float *result, int count)
{
    void *channel;
    int status = func_00143A10(handle, &channel);

    if (status != 0) {
        if (result != 0) {
            *result = 0;
        }
    } else {
        status = func_001443E8(channel, result, count);
    }
    return status;
}
