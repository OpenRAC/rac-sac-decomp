/* func_0015C418 -- 328 bytes.
 *
 * A function of the boot executable at 0x0015C418; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds a channel with func_00154A18, starts the sound on it and stores the
 * handle of the channel through handle. With an index of -2 the channel of
 * the handle passed in is looked up first. The handle is then set to 0, and is
 * read again later for that index, without a null test, to decide whether the
 * word at 0x28 of the channel becomes its handle or func_00143B78 is called.
 * Returns 0, 37 without a sound or the error of a call that failed.
 */

typedef struct Channel {
    char pad_00[0x28];
    unsigned int field_28;
    char pad_2C[0x48];
    unsigned int handle;
} Channel;

extern int func_00143A10(unsigned int handle, Channel **out);
extern int func_00154A18(void *self, int index, void *sound, Channel **out);
extern int func_0013FD68(Channel *self, void *sound, int paused, int first, int second);
extern int func_001409D0(Channel *self, int flags);
extern int func_0013EC58(Channel *self);
extern int func_00143B78(Channel *self, int flag);

int func_0015C418(void *self, int index, void *sound, int paused, unsigned int *handle)
{
    Channel *channel = 0;
    int result;

    if (!sound) return 37;
    if (handle) {
        if (index == -2) func_00143A10(*handle, &channel);
        *handle = 0;
    }
    result = func_00154A18(self, index, sound, &channel);
    if (result) return result;
    result = func_0013FD68(channel, sound, paused, 1, 0);
    if (result) {
        func_001409D0(channel, 86);
        return result;
    }
    result = func_0013EC58(channel);
    if (result) return result;
    if (index == -2 && *handle) {
        channel->handle = channel->field_28;
    } else {
        result = func_00143B78(channel, 1);
        if (result) {
            if (handle) *handle = 0;
            return result;
        }
    }
    if (handle) *handle = channel->handle;
    return 0;
}
