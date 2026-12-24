/* func_0013B6D0 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013B6D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a channel from its handle with func_00143A10. When that succeeds
 * (returns 0), the channel is handed to func_001419D0 with the remaining
 * arguments. Returns the status of the last call made.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_001419D0(void *channel, float *levels, int count);

int func_0013B6D0(unsigned int handle, float *levels, int count)
{
    void *channel;
    int status = func_00143A10(handle, &channel);

    if (status == 0) {
        status = func_001419D0(channel, levels, count);
    }
    return status;
}
