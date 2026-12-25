/* func_00144498 -- 28 bytes.
 *
 * A function of the boot executable at 0x00144498; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gets the priority of a channel. Returns 37 without a place for it,
 * otherwise 0.
 */

typedef struct Channel {
    char pad_00[0x80];
    int priority;
} Channel;

int func_00144498(Channel *self, int *priority)
{
    if (!priority) return 37;
    *priority = self->priority;
    return 0;
}
