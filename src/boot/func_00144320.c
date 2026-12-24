/* func_00144320 -- 200 bytes.
 *
 * A function of the boot executable at 0x00144320; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the first count levels of one row of the level table of a channel, or
 * zeroes when the channel has no table. Returns 37 for a missing argument or a
 * row outside the table, 36 for a channel without a voice, otherwise 0.
 */

typedef struct Real Real;
typedef struct System {
    char pad_00[0x504];
    int inputCount;
    int outputCount;
} System;
typedef struct Channel {
    char pad_00[0x2C];
    System *system;
    char pad_30[0x4];
    Real *reals[16];
    char pad_74[0xC4];
    float *levels;
} Channel;

int func_00144320(Channel *self, int row, float *levels, int count)
{
    int i;
    if (!levels || !count) return 37;
    if (row < 0 || row >= self->system->outputCount) return 37;
    if (!self->reals[0]) return 36;
    if (self->levels) {
        for (i = 0; i < count; i++) levels[i] = self->levels[self->system->inputCount * row + i];
    } else {
        for (i = 0; i < count; i++) levels[i] = 0.0f;
    }
    return 0;
}
