/* func_001441D0 -- 176 bytes.
 *
 * A function of the boot executable at 0x001441D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives one of four pairs of values of a channel, chosen by a number from 0 to
 * 3; the second value of pair 0 is always 0. Each result is optional. Returns 36
 * for a channel without a voice, 37 for any other number, otherwise 0.
 */

typedef struct Real Real;
typedef struct Channel {
    char pad_00[0x34];
    Real *reals[16];
    char pad_74[0x34];
    unsigned int unk_A8;
    char pad_AC[0x4];
    unsigned int unk_B0;
    unsigned int unk_B4;
    unsigned int unk_B8;
    unsigned int unk_BC;
    unsigned int unk_C0;
    unsigned int unk_C4;
} Channel;

int func_001441D0(Channel *self, int which, unsigned int *first, unsigned int *second)
{
    if (!self->reals[0]) return 36;
    if (first) {
        if (which == 0) *first = self->unk_A8;
        else if (which == 1) *first = self->unk_B4;
        else if (which == 2) *first = self->unk_BC;
        else if (which == 3) *first = self->unk_C4;
        else return 37;
    }
    if (second) {
        if (which == 0) *second = 0;
        else if (which == 1) *second = self->unk_B0;
        else if (which == 2) *second = self->unk_B8;
        else if (which == 3) *second = self->unk_C0;
        else return 37;
    }
    return 0;
}
