/* func_001505C0 -- 336 bytes.
 *
 * A function of the boot executable at 0x001505C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the length of the object in the unit asked for: 1 milliseconds,
 * 2 samples, 4 bytes, 0x80000 entries of its list. Other units are passed on
 * to the object at offset 0x3C. Returns 0 or an error code.
 */

typedef struct Sound {
    char pad_00[0x14];
    int format;            /* 0x14 */
    unsigned int mode;     /* 0x18 */
    char pad_1C[8];
    unsigned int length;   /* 0x24 */
    char pad_28[0x14];
    void *codec;           /* 0x3C */
    int channels;          /* 0x40 */
    char pad_44[4];
    float frequency;       /* 0x48 */
    char pad_4C[0x50];
    int listCount;         /* 0x9C */
} Sound;

extern int func_00152170(unsigned int samples, unsigned int *bytes, int channels, int format);
extern int func_00163D38(void *codec, unsigned int *length, unsigned int unit);

int func_001505C0(Sound *self, unsigned int *length, unsigned int unit)
{
    if (!length) return 37;

    if (unit == 0x80000) {
        *length = self->listCount;
    } else if (unit == 2) {
        *length = self->length;
    } else if (unit == 1) {
        if (self->frequency == 0.0f) {
            *length = 0xFFFFFFFF;
        } else if (self->length == 0xFFFFFFFF) {
            *length = self->length;
        } else {
            *length = (unsigned long long)self->length * 1000 / (unsigned long long)self->frequency;
        }
    } else if (unit == 4) {
        if (self->length == 0xFFFFFFFF) {
            *length = self->length;
        } else if (self->mode & 0x200) {
            int frameSize = self->channels * 2;

            *length = self->length * frameSize;
        } else {
            func_00152170(self->length, length, self->channels, self->format);
        }
    } else {
        if (!self->codec) return 37;
        return func_00163D38(self->codec, length, unit);
    }
    return 0;
}
