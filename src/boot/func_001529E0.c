/* func_001529E0 -- 88 bytes.
 *
 * A function of the boot executable at 0x001529E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads the type, the format, the number of channels and the bits per sample
 * of the sound, each only when a destination is given. Returns 0.
 */

typedef struct Sound {
    char pad_00[0x10];
    int type;               /* 0x10 */
    int format;             /* 0x14 */
    char pad_18[0x28];
    int channels;           /* 0x40 */
} Sound;

extern int func_00152420(int format, int *bits);

int func_001529E0(Sound *self, int *type, int *format, int *channels, int *bits)
{
    if (type) *type = self->type;
    if (format) *format = self->format;
    if (channels) *channels = self->channels;
    if (bits) func_00152420(self->format, bits);
    return 0;
}
