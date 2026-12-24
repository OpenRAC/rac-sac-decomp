/* func_0015B690 -- 96 bytes.
 *
 * A function of the boot executable at 0x0015B690; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the software output format of a system: rate, format, number of
 * output channels, number of input channels and resampling method. The two
 * channel counts are only stored when they are not 0 (the second when
 * positive). Returns 0, 32 once the system is initialised, 37 for a rate
 * below 8000, or 76 for more than 16 input or 2 output channels.
 */

typedef struct System {
    char pad_000[0x10];
    int initialised;
    char pad_014[0x4E4];
    int format;
    int rate;
    char pad_500[4];
    int inputChannels;
    int outputChannels;
    char pad_50C[0x43C];
    int resampleMethod;
    char pad_94C[0x38];
    int unk_984;
} System;

int func_0015B690(System *self, int rate, int format, int outputChannels, int inputChannels, int resampleMethod)
{
    if (self->initialised) return 32;
    if (rate < 8000) return 37;
    if (inputChannels > 16 || outputChannels > 2) return 76;
    self->rate = rate;
    self->format = format;
    self->resampleMethod = resampleMethod;
    if (outputChannels) {
        self->outputChannels = outputChannels;
        self->unk_984 = 0;
    }
    if (inputChannels > 0) self->inputChannels = inputChannels;
    return 0;
}
