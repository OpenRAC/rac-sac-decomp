/* func_00145068 -- 60 bytes.
 *
 * A function of the boot executable at 0x00145068; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the word at offset 0xA0 of the object at offset 0x14 of the first
 * voice of a channel, 0 without such an object. Returns 37 without a place
 * for the result and 36, with a result of 0, when the channel has no voice.
 */

typedef struct Sound {
    char pad_00[0xA0];
    int unk_A0;
} Sound;
typedef struct Real {
    char pad_00[0x14];
    Sound *sound;
} Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
} Channel;

int func_00145068(Channel *self, int *value)
{
    if (!value) return 37;
    if (!self->reals[0]) {
        *value = 0;
        return 36;
    }
    if (self->reals[0]->sound) *value = self->reals[0]->sound->unk_A0;
    else *value = 0;
    return 0;
}
