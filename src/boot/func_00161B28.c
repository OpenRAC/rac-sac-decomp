/* func_00161B28 -- 396 bytes.
 *
 * A function of the boot executable at 0x00161B28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Forwards a value to each voice of the channel. With two or more voices, mode
 * 2 of the output calls virtual function 21 with it when field_138 is set, and
 * mode 1 calls virtual function 19 with the eight levels of the output instead.
 * In every other case virtual function 15 gets the value. Returns the last
 * result, or 0 without voices. The original code also tests the number of
 * voices again before mode 1.
 */

typedef struct VirtualEntry {
    short delta;            /* 0x00 */
    short index;            /* 0x02 */
    int (*func)();          /* 0x04 */
} VirtualEntry;

typedef struct Voice {
    char pad_00[0x4C];
    VirtualEntry *vtable;   /* 0x4C */
} Voice;

typedef int (*SetValue)(void *self, float value);
typedef int (*SetLevels)(void *self, float level0, float level1, float level2, float level3,
    float level4, float level5, float level6, float level7);

typedef struct Output {
    char pad_000[0x7C];
    int mode;               /* 0x07C */
    char pad_080[0x58];
    float levels[8];        /* 0x0D8 */
    char pad_0F8[0x40];
    int field_138;          /* 0x138 */
} Output;

typedef struct Channel {
    char pad_00[0x0C];
    Output *output;         /* 0x0C */
    char pad_10[0x74];
    int voiceCount;         /* 0x84 */
    Voice *voices[16];      /* 0x88 */
} Channel;

int func_00161B28(Channel *self, float value)
{
    int result = 0;
    int i;

    if (self->voiceCount >= 2 && self->output->field_138 && self->output->mode == 2) {
        for (i = 0; i < self->voiceCount; i++) {
            Voice *voice = self->voices[i];

            result = ((SetValue)voice->vtable[21].func)((char *)voice + voice->vtable[21].delta, value);
        }
    } else if (self->voiceCount >= 2 && self->output->mode == 1) {
        for (i = 0; i < self->voiceCount; i++) {
            Voice *voice = self->voices[i];

            result = ((SetLevels)voice->vtable[19].func)((char *)voice + voice->vtable[19].delta,
                self->output->levels[0], self->output->levels[1],
                self->output->levels[2], self->output->levels[3],
                self->output->levels[4], self->output->levels[5],
                self->output->levels[6], self->output->levels[7]);
        }
    } else {
        for (i = 0; i < self->voiceCount; i++) {
            Voice *voice = self->voices[i];

            result = ((SetValue)voice->vtable[15].func)((char *)voice + voice->vtable[15].delta, value);
        }
    }
    return result;
}
