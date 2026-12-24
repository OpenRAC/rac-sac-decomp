/* func_0013B888 -- 76 bytes.
 *
 * A function of the boot executable at 0x0013B888; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a channel from its handle with func_00143A10. When that succeeds
 * (returns 0), the channel is handed to func_00142690 with the remaining
 * arguments. Returns the status of the last call made.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00142690(void *channel, unsigned int arg1, int arg2);

int func_0013B888(unsigned int handle, unsigned int arg1, int arg2)
{
    void *channel;
    int status = func_00143A10(handle, &channel);

    if (status == 0) {
        status = func_00142690(channel, arg1, arg2);
    }
    return status;
}
