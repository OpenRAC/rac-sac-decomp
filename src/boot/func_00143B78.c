/* func_00143B78 -- 96 bytes.
 *
 * A function of the boot executable at 0x00143B78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a channel its next handle: the system number in the upper four bits
 * and the channel number in the next twelve are kept, the serial number in the
 * lower sixteen goes up by one and starts again at 1 after 0xFFFF. The serial
 * number comes from the handle itself when advance is set, and the new handle is
 * then stored in both fields; otherwise it comes from the other field. Returns 0.
 */

typedef struct Channel {
    char pad_00[0x28];
    unsigned int baseHandle;
    char pad_2C[0x48];
    unsigned int handle;
} Channel;

int func_00143B78(Channel *self, int advance)
{
    unsigned int id = self->handle >> 28;
    unsigned int index = (self->handle >> 16) & 0xFFF;
    unsigned int serial;
    if (advance) serial = self->handle & 0xFFFF;
    else serial = self->baseHandle & 0xFFFF;
    serial++;
    if (serial > 0xFFFF) serial = 1;
    self->handle = (id << 28) | (index << 16) | serial;
    if (advance) self->baseHandle = self->handle;
    return 0;
}
