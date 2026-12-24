/* func_0013C3C8 -- 60 bytes.
 *
 * A function of the boot executable at 0x0013C3C8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the channel of a handle with func_00143A10 and passes the other
 * argument on to func_00142DE0. Returns the error code when the handle is
 * not valid.
 */

typedef struct Channel Channel;

extern int func_00143A10(unsigned int handle, Channel **out);
extern int func_00142DE0(Channel *channel, int mode);

int func_0013C3C8(unsigned int handle, int mode)
{
    Channel *channel;
    int result = func_00143A10(handle, &channel);
    if (result) return result;
    return func_00142DE0(channel, mode);
}
