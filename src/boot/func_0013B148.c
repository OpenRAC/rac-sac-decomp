/* func_0013B148 -- 44 bytes.
 *
 * A function of the boot executable at 0x0013B148; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a channel from its handle with func_00143A10. When that succeeds
 * (returns 0), the channel is handed to func_00143F60. Returns the status of
 * the last call made.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00143F60(void *channel);

int func_0013B148(unsigned int handle)
{
    void *channel;
    int status = func_00143A10(handle, &channel);

    if (status == 0) {
        status = func_00143F60(channel);
    }
    return status;
}
