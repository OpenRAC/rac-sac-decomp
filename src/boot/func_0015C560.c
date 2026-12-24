/* func_0015C560 -- 72 bytes.
 *
 * A function of the boot executable at 0x0015C560; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds the handle of a channel: the number of the system in the upper four
 * bits and the index in the next twelve. Returns 37 without a place for the
 * result or for an index out of range, otherwise 0.
 */

typedef struct System {
    char pad_000[0x154];
    int channelCount;
    char pad_158[0x748];
    unsigned int id;
} System;

int func_0015C560(System *self, int index, unsigned int *handle)
{
    if (!handle) return 37;
    if (index < 0 || index >= self->channelCount) return 37;
    *handle = (self->id << 28) | ((index << 16) & 0x0FFF0000);
    return 0;
}
