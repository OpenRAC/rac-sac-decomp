/* func_00143F00 -- 28 bytes.
 *
 * A function of the boot executable at 0x00143F00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the system a channel belongs to. Returns 37 without a place for the
 * result, otherwise 0.
 */

typedef struct System System;
typedef struct Channel {
    char pad_00[0x2C];
    System *system;
} Channel;

int func_00143F00(Channel *self, System **out)
{
    if (!out) return 37;
    *out = self->system;
    return 0;
}
