/* func_00145390 -- 44 bytes.
 *
 * A function of the boot executable at 0x00145390; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at offset 0x30 of the first voice of a channel. Returns 37
 * without a place for the result, 36 when the channel has no voice,
 * otherwise 0.
 */

typedef struct Real {
    char pad_00[0x30];
    int unk_30;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
} Channel;

int func_00145390(Channel *self, int *value)
{
    if (!value) return 37;
    if (!self->reals[0]) return 36;
    *value = self->reals[0]->unk_30;
    return 0;
}
