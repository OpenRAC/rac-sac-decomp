/* func_00171000 -- 412 bytes.
 *
 * A function of the boot executable at 0x00171000; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the play position of a voice, taken from the shared table, in the
 * unit asked for: 2 for samples, 4 for bytes and 1 for milliseconds. Nothing is
 * stored for other units. Returns 0.
 */

struct Table {
    char pad_000[0x2C4];
    unsigned int position[64];          /* 0x2C4 */
};

struct Sound {
    char pad_00[0x14];
    int format;                         /* 0x14 */
    char pad_18[0x28];
    int channels;                       /* 0x40 */
    int unk_44;
    float frequency;                    /* 0x48 */
};

struct Voice {
    char pad_00[0x14];
    struct Sound *sound;                /* 0x14 */
    char pad_18[0xC];
    int index;                          /* 0x24 */
    char pad_28[0x28];
    struct Table *table;                /* 0x50 */
};

extern int func_00152420(int format, int *bits);

/* Converts a number of samples to bytes, as func_00152170 does. */
static __inline__ int SamplesToBytes(unsigned int samples, unsigned int *bytes,
                                     int channels, int format)
{
    int bits = 0;

    func_00152420(format, &bits);
    if (bits) {
        *bytes = (unsigned long long)samples * bits / 8;
    } else {
        switch (format) {
        case 6:
            *bytes = (samples + 13) / 14 * 8;
            break;
        case 7:
            *bytes = (samples + 63) / 64 * 36;
            break;
        case 8:
            *bytes = (samples + 27) / 28 * 16;
            break;
        case 9:
        case 10:
            *bytes = samples;
            return 0;
        case 0:
            *bytes = 0;
            break;
        default:
            return 25;
        }
    }
    *bytes *= channels;
    return 0;
}

int func_00171000(struct Voice *self, unsigned int *position, int unit)
{
    unsigned int samples = self->table->position[self->index];

    if (unit == 2) {
        *position = samples;
    } else if (unit == 4) {
        SamplesToBytes(samples, position, self->sound->channels, self->sound->format);
    } else if (unit == 1) {
        *position = (unsigned int)((float)samples / self->sound->frequency * 1000.0f);
    }
    return 0;
}
