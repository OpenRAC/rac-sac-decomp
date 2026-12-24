/* func_0013B608 -- 96 bytes.
 *
 * A function of the boot executable at 0x0013B608; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a channel from its handle with func_00143A10. When that succeeds
 * (returns 0), the channel is handed to func_00141708 with the remaining
 * arguments and the constant 1. Returns the status of the last call made.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00141708(void *channel, int row, float *levels, int count, int flag);

int func_0013B608(unsigned int handle, int row, float *levels, int count)
{
    void *channel;
    int status = func_00143A10(handle, &channel);

    if (status == 0) {
        status = func_00141708(channel, row, levels, count, 1);
    }
    return status;
}
