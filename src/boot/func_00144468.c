/* func_00144468 -- 48 bytes.
 *
 * A function of the boot executable at 0x00144468; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the priority of a channel, from 0 to 256, and returns the result of
 * func_0013EC58 for the channel; returns 37 for a higher value.
 */

typedef struct Channel {
    char pad_00[0x80];
    unsigned int priority;
} Channel;
extern int func_0013EC58(Channel *self);

int func_00144468(Channel *self, unsigned int priority)
{
    if (priority > 256) return 37;
    self->priority = priority;
    return func_0013EC58(self);
}
