/* func_00144438 -- 48 bytes.
 *
 * A function of the boot executable at 0x00144438; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tells whether the flag 2 of a channel is set. Returns 37 without a place for
 * the result, otherwise 0.
 */

typedef struct Channel {
    char pad_00[0x78];
    unsigned int flags;
} Channel;

int func_00144438(Channel *self, int *out)
{
    if (!out) return 37;
    if (self->flags & 2) *out = 1;
    else *out = 0;
    return 0;
}
