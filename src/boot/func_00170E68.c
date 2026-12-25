/* func_00170E68 -- 404 bytes.
 *
 * Sets the end position of a hardware voice, given in samples, bytes or
 * milliseconds. The position is changed to samples and kept in the table that
 * the voices share, and the address of the end, in blocks of 28 samples, is put
 * in the command of the voice with a flag that says it changed. Returns 25 for
 * another unit, 37 without a sound, otherwise 0.
 */

typedef struct __attribute__((packed)) Command {
    int unk_00;
    unsigned int flags;                 /* 0x04 */
    char pad_08[0x20];
    unsigned int end;                   /* 0x28 */
    int unk_2C;
} Command;                              /* 0x30 */

typedef struct Table {
    char pad_000[0x2C4];
    unsigned int length[64];            /* 0x2C4 */
    Command commands[64];               /* 0x3C4 */
} Table;

typedef struct Sound {
    char pad_00[0x40];
    int channels;                       /* 0x40 */
    int unk_44;
    float rate;                         /* 0x48 */
} Sound;

typedef struct Voice {
    char pad_00[0x14];
    Sound *sound;                       /* 0x14 */
    char pad_18[0xC];
    int index;                          /* 0x24 */
    char pad_28[0x28];
    Table *table;                       /* 0x50 */
} Voice;

extern int func_00152420(int format, int *bits);

/* Converts a number of bytes to samples, as func_001522D0 does. */
static __inline__ int BytesToSamples(unsigned int bytes, unsigned int *samples, int channels, int format)
{
    int bits = 0;

    if (!channels) return 37;
    func_00152420(format, &bits);
    if (bits) {
        *samples = (unsigned long long)bytes * 8 / bits;
    } else {
        switch (format) {
        case 6:
            *samples = bytes * 14 / 8;
            break;
        case 7:
            *samples = bytes * 64 / 36;
            break;
        case 8:
            *samples = bytes * 28 / 16;
            break;
        case 9:
        case 10:
            *samples = bytes;
            return 0;
        case 0:
            *samples = 0;
            break;
        default:
            return 25;
        }
    }
    *samples /= channels;
    return 0;
}

int func_00170E68(Voice *self, unsigned int position, unsigned int unit)
{
    unsigned int samples;
    Command *command = &self->table->commands[self->index];

    if (unit != 1 && unit != 2 && unit != 4) return 25;
    if (!self->sound) return 37;

    if (unit == 2) {
        samples = position;
    } else if (unit == 4) {
        BytesToSamples(position, &samples, self->sound->channels, 2);
    } else if (unit == 1) {
        samples = (unsigned int)((float)position / 1000.0f * self->sound->rate);
    }
    self->table->length[self->index] = samples;
    command->flags |= 0x80;
    command->end = (samples + 27) / 28 * 16;
    return 0;
}
