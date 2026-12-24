/* func_00165E88 -- 276 bytes.
 *
 * A function of the boot executable at 0x00165E88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gets the position of the object's file, takes off the start offset of the
 * current entry and converts the rest from bytes to samples per channel.
 * Only unit 2 and format 6 are accepted, anything else returns 37. The
 * conversion uses the bits per sample when func_00152420 gives some, else
 * multiplies by 14 and divides by 8. Without channels nothing is stored.
 */

typedef struct Description {
    char name[0x100];           /* 0x000 */
    int format;                 /* 0x100 */
    int channels;               /* 0x104 */
    char pad_108[0x20];
} Description;

typedef struct Codec {
    char pad_00[0xFC];
    void *file;                 /* 0x0FC */
    char pad_100[0x44];
    unsigned int *offsets;      /* 0x144 */
    int current;                /* 0x148 */
} Codec;

extern int func_00152420(int format, int *bits);
extern int func_00166290(Codec *self, int index, Description *description);
extern int func_00169620(void *file, unsigned int *position);

static __inline__ int BytesToSamples(unsigned int bytes, unsigned int *samples, int channels, int format)
{
    int bits = 0;

    if (channels == 0) return 0;
    func_00152420(format, &bits);
    if (bits) {
        *samples = (unsigned long long)bytes * 8 / bits;
    } else {
        *samples = bytes * 14 / 8;
    }
    *samples /= channels;
    return 0;
}

int func_00165E88(Codec *self, unsigned int *position, int unit)
{
    Description description;
    unsigned int bytes;
    int result;

    func_00166290(self, self->current, &description);
    result = func_00169620(self->file, &bytes);
    if (result) return result;
    bytes -= self->offsets[self->current];
    if (unit == 2) {
        if (description.format == 6) {
            BytesToSamples(bytes, position, description.channels, description.format);
        } else {
            return 37;
        }
    } else {
        return 37;
    }
    return 0;
}
