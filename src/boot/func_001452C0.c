/* func_001452C0 -- 44 bytes.
 *
 * A function of the boot executable at 0x001452C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the flags at offset 0x1C of the first voice of a channel. Returns 37
 * without a place for the result, 36 when the channel has no voice,
 * otherwise 0.
 */

typedef struct Real {
    char pad_00[0x1C];
    unsigned int flags;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
} Channel;

int func_001452C0(Channel *self, unsigned int *value)
{
    if (!value) return 37;
    if (!self->reals[0]) return 36;
    *value = self->reals[0]->flags;
    return 0;
}
