/* func_00143A10 -- 212 bytes.
 *
 * A function of the boot executable at 0x00143A10; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns a channel handle into the address of the channel. The upper four bits
 * select the system, the next twelve the channel and the lower sixteen are a
 * serial number. Returns 0 or an error code: 37 without a place for the
 * result, 36 for a handle that is not valid and 78 for a system without
 * channels. A serial number of 0 is not checked. Otherwise a handle that is not
 * the one of the channel gives 36 when the serial number of the channel is the
 * same or one higher, and 11 when it is any other.
 */

typedef struct Channel {
    char pad_00[0x74];
    unsigned int handle;
    char pad_78[0x148];
} Channel;
typedef struct System {
    char pad_00[0x154];
    int channelCount;
    Channel *channels;
} System;
extern int func_0015B408(unsigned int id, System **out);

int func_00143A10(unsigned int handle, Channel **out)
{
    System *system;
    Channel *channel;
    unsigned int id = handle >> 28;
    int index = (handle >> 16) & 0xFFF;
    unsigned int serial = handle & 0xFFFF;
    if (!out) return 37;
    *out = 0;
    if (func_0015B408(id, &system)) return 36;
    if (!system->channels) return 78;
    if (index >= system->channelCount) return 36;
    channel = &system->channels[index];
    if (serial && channel->handle != handle) {
        if ((channel->handle & 0xFFFF) - serial > 1) return 11;
        return 36;
    }
    *out = channel;
    return 0;
}
