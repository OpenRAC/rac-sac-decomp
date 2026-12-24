/* func_0013BAC0 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013BAC0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up a channel from its handle with func_00143A10. When that succeeds
 * (returns 0), the channel is handed to func_00145170 with the remaining
 * argument. Returns the status of the last call made.
 */

extern int func_00143A10(unsigned int handle, void **out);
extern int func_00145170(void *channel, int arg1);

int func_0013BAC0(unsigned int handle, int arg1)
{
    void *channel;
    int status = func_00143A10(handle, &channel);

    if (status == 0) {
        status = func_00145170(channel, arg1);
    }
    return status;
}
