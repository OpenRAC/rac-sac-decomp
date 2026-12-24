/* func_0013B398 -- 92 bytes.
 *
 * A function of the boot executable at 0x0013B398; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a channel from its handle with func_00143A10. When that succeeds
 * (returns 0), the channel is handed to func_00141340 with the remaining
 * arguments. Returns the status of the last call made.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00141340(void *channel, int which, unsigned int arg2, unsigned int arg3);

int func_0013B398(unsigned int handle, int which, unsigned int arg2, unsigned int arg3)
{
    void *channel;
    int status = func_00143A10(handle, &channel);

    if (status == 0) {
        status = func_00141340(channel, which, arg2, arg3);
    }
    return status;
}
