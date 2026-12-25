/* func_00165318 -- 2064 bytes.
 *
 * Reads sound data of an uncompressed sound file into a buffer. The data comes
 * from the nested codec when there is one, else from the file: then 8-bit
 * samples become signed and samples with the other byte order are swapped. When
 * the caller wants more channels than the file has, the function spreads the
 * samples from the end of the buffer to its beginning: one channel is copied
 * to all of them, and channels that the file lacks get silence. Stores the
 * number of bytes read. Returns 0 or an error number.
 */

typedef struct Description {
    char pad_000[0x100];
    int format;                 /* 0x100 */
    int channels;               /* 0x104 */
    char pad_108[0xC];
    int blockSize;              /* 0x114 */
    char pad_118[0x18];
} Description;

typedef struct SubSound {
    char pad_00[0x30];
    unsigned int mode;          /* 0x30 */
} SubSound;

typedef struct Codec Codec;
struct Codec {
    char pad_000[0xFC];
    void *file;                 /* 0x0FC */
    char pad_100[0x1C];
    unsigned int flags;         /* 0x11C */
    char pad_120[0x18];
    SubSound **subSounds;       /* 0x138 */
    int unk_13C;
    SubSound *current;          /* 0x140 */
    int unk_144;
    int index;                  /* 0x148 */
    char pad_14C[0x8];
    Codec *nested;              /* 0x154 */
    int channels;               /* 0x158 */
};

extern int func_001630D0(Codec *codec, void *buffer, unsigned int size, unsigned int *read);
extern int func_00166290(Codec *self, int index, Description *description);
extern int func_001682C0(void *file, void *buffer, int size, unsigned int count, unsigned int *read);
extern void *func_00184704(void *destination, const void *source, unsigned int size);
extern void *func_001848AC(void *destination, int value, unsigned int size);

int func_00165318(Codec *self, char *buffer, unsigned int size, unsigned int *read)
{
    Description description;
    unsigned int got;
    int result;
    unsigned int mode;

    if (self->flags & 2)
        mode = self->current->mode;
    else
        mode = self->subSounds[self->index]->mode;
    func_00166290(self, self->index, &description);

    if (self->nested) {
        result = func_001630D0(self->nested, buffer, size * description.channels / self->channels, &got);
        if (result) return result;
    } else {
        result = func_001682C0(self->file, buffer, 1, size / self->channels * description.channels, &got);
        if (result && result != 22) return result;

        if (description.format == 1) {
            unsigned char *data = (unsigned char *)buffer;
            unsigned int count = got >> 3;

            while (count) {
                data[0] ^= 0x80;
                data[1] ^= 0x80;
                data[2] ^= 0x80;
                data[3] ^= 0x80;
                data[4] ^= 0x80;
                data[5] ^= 0x80;
                data[6] ^= 0x80;
                data[7] ^= 0x80;
                data += 8;
                count--;
            }
            count = got & 7;
            while (count) {
                *data++ ^= 0x80;
                count--;
            }
        }
        if (self->flags & 8) {
            if (description.format == 2) {
                unsigned short *data = (unsigned short *)buffer;
                unsigned int i;

                for (i = 0; i < got >> 1; i++) data[i] = (data[i] >> 8) | ((data[i] & 0xFF) << 8);
            } else if (description.format == 5) {
                unsigned int *data = (unsigned int *)buffer;
                unsigned int i;

                /* The retail code also uses the count of 16-bit samples here. */
                for (i = 0; i < got >> 1; i++)
                    data[i] = (data[i] << 24) | ((data[i] & 0xFF00) << 8) | ((data[i] & 0xFF0000) >> 8) |
                              ((data[i] & 0xFF000000) >> 24);
            }
        }
    }

    if (description.channels < self->channels) {
        int width;
        int count;
        int i;
        int j;
        char *source;
        char *target;

        if ((mode & 0x400000) && description.format == 7 && self->channels == 2)
            width = 4;
        else if (description.format == 6 || ((mode & 0x800000) && description.format == 2))
            width = 2;
        else
            width = description.blockSize / description.channels;

        source = buffer + got - width * description.channels;
        target = buffer + got / description.channels * self->channels - width * self->channels;
        count = got / (width * description.channels);
        if (width == 1) {
            if (description.channels == 1) {
                for (i = 0; i < count; i++) {
                    for (j = self->channels - 1; j >= 0; j--) target[j] = *source;
                    source--;
                    target -= self->channels;
                }
            } else {
                for (i = 0; i < count; i++) {
                    int k = description.channels - 1;

                    for (j = self->channels - 1; j >= 0; j--) {
                        if (k < j)
                            target[j] = 0;
                        else
                            target[j] = source[k--];
                    }
                    source -= description.channels;
                    target -= self->channels;
                }
            }
        } else if (width == 2) {
            short *from = (short *)source;
            short *to = (short *)target;

            if (description.channels == 1) {
                for (i = 0; i < count; i++) {
                    for (j = self->channels - 1; j >= 0; j--) to[j] = *from;
                    from--;
                    to -= self->channels;
                }
            } else {
                for (i = 0; i < count; i++) {
                    int k = description.channels - 1;

                    for (j = self->channels - 1; j >= 0; j--) {
                        if (k < j)
                            to[j] = 0;
                        else
                            to[j] = from[k--];
                    }
                    from -= description.channels;
                    to -= self->channels;
                }
            }
        } else if (width == 4) {
            int *from = (int *)source;
            int *to = (int *)target;

            if (description.channels == 1) {
                for (i = 0; i < count; i++) {
                    for (j = self->channels - 1; j >= 0; j--) to[j] = *from;
                    from--;
                    to -= self->channels;
                }
            } else {
                for (i = 0; i < count; i++) {
                    int k = description.channels - 1;

                    for (j = self->channels - 1; j >= 0; j--) {
                        if (k < j)
                            to[j] = 0;
                        else
                            to[j] = from[k--];
                    }
                    from -= description.channels;
                    to -= self->channels;
                }
            }
        } else {
            if (description.channels == 1) {
                for (i = 0; i < count; i++) {
                    for (j = self->channels - 1; j >= 0; j--) func_00184704(target + j * width, source, width);
                    source -= width;
                    target -= width * self->channels;
                }
            } else {
                for (i = 0; i < count; i++) {
                    int k = description.channels - 1;

                    for (j = self->channels - 1; j >= 0; j--) {
                        if (k < j) {
                            func_001848AC(target + j * width, 0, width);
                        } else {
                            func_00184704(target + j * width, source + k * width, width);
                            k--;
                        }
                    }
                    source -= width * description.channels;
                    target -= width * self->channels;
                }
            }
        }
        *read = got * self->channels / description.channels;
    } else {
        *read = got;
    }
    return result;
}
