/* func_001450A8 -- 48 bytes.
 *
 * A function of the boot executable at 0x001450A8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at offset 0x18 of the first voice of a channel. Returns 37
 * without a place for the result and 36, with a result of 0, when the
 * channel has no voice.
 */

typedef struct Real {
    char pad_00[0x18];
    int unk_18;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
} Channel;

int func_001450A8(Channel *self, int *value)
{
    if (!value) return 37;
    if (!self->reals[0]) {
        *value = 0;
        return 36;
    }
    *value = self->reals[0]->unk_18;
    return 0;
}
