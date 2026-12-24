/* func_0016E048 -- 2388 bytes.
 *
 * A function of the boot executable at 0x0016E048; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Locks a range of a sound made of several parts. Without parts it calls
 * virtual function 51 of the sound itself. Otherwise the result is the shared
 * buffer at 0x138, and the matching range of every part that has the field at
 * 0xE8 set is locked (slot 8), copied into it interleaved with the others and
 * unlocked again (slot 9). Returns 37 without a destination, 25 for a sound
 * with mode bit 0x200 or an unknown format, otherwise 0. The lock of the
 * system at 0x954 stays entered until the range is unlocked.
 */

/* A virtual table entry: adjustment of the object pointer, then the code. */
typedef struct Slot {
    short delta;
    short index;
    int (*func)();
} Slot;

typedef struct Part {
    char pad_000[0xE8];
    int unk_E8;             /* 0x0E8 */
    char pad_0EC[0x44];
    Slot *vtable;           /* 0x130 */
} Part;

typedef struct SemaParam {
    int count;              /* 0x00 */
    int max_count;          /* 0x04 */
    int init_count;         /* 0x08 */
    int wait_threads;       /* 0x0C */
    unsigned int attr;      /* 0x10 */
    unsigned int option;    /* 0x14 */
} SemaParam;

typedef struct Lock {
    int semaphore;          /* 0x00 */
    SemaParam param;        /* 0x04 */
    unsigned int owner;     /* 0x1C */
    int depth;              /* 0x20 */
} Lock;

typedef struct System {
    char pad_000[0x954];
    Lock *lock;             /* 0x954 */
} System;

typedef struct Sound {
    char pad_000[0x14];
    int format;             /* 0x014 */
    unsigned int mode;      /* 0x018 */
    char pad_01C[0x24];
    int channels;           /* 0x040 */
    char pad_044[0x60];
    int count;              /* 0x0A4 */
    Part *parts[16];        /* 0x0A8; up to the next known field */
    char pad_0E8[0xC];
    System *system;         /* 0x0F4 */
    char pad_0F8[0x38];
    Slot *vtable;           /* 0x130 */
    int unk_134;            /* 0x134 */
    void *buffer;           /* 0x138 */
    unsigned int lockLength; /* 0x13C */
    unsigned int lockOffset; /* 0x140 */
} Sound;

extern int func_001522D0(unsigned int bytes, unsigned int *samples, int channels, int format);
extern int func_0014A2C0(Lock *lock);
extern int func_0014A258(Lock *lock);
extern int func_00152420(int format, int *bits);
extern void *func_00184704(void *destination, const void *source, unsigned int size);

/* Converts a number of samples to bytes, as func_00152170 does. */
static __inline__ int SamplesToBytes(unsigned int samples, unsigned int *bytes, int channels, int format)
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

/* The size of the smallest piece of one channel that can be copied. */
static __inline__ int BytesPerBlock(Sound *self, unsigned int *bytes)
{
    return SamplesToBytes(1, bytes, 1, self->format);
}

int func_0016E048(Sound *self, unsigned int offset, unsigned int length, void **ptr1, void **ptr2,
                  unsigned int *len1, unsigned int *len2)
{
    unsigned int samples = 0;
    int i;

    if (!ptr1 || !len1) return 37;
    if (self->count <= 0) {
        return self->vtable[51].func((char *)self + self->vtable[51].delta, offset, length, ptr1, ptr2, len1, len2);
    }
    if (self->mode & 0x200) return 25;
    func_0014A258(self->system->lock);
    *ptr1 = self->buffer;
    if (ptr2) *ptr2 = 0;
    *len1 = length;
    if (len2) *len2 = 0;
    self->lockLength = length;
    self->lockOffset = offset;
    func_001522D0(length, &samples, self->channels, self->format);
    length /= self->count;
    offset /= self->count;
    for (i = 0; i < self->count; i++) {
        unsigned int n;
        void *data;
        void *data2;
        unsigned int size;
        unsigned int size2;

        if (!self->parts[i]->unk_E8) continue;
        self->parts[i]->vtable[8].func((char *)self->parts[i] + self->parts[i]->vtable[8].delta,
                                       offset, length, &data, &data2, &size, &size2);
        switch (self->format) {
        case 1: {
            unsigned char *in = data;
            unsigned char *out = (unsigned char *)*ptr1 + i;

            n = samples >> 3;
            while (n) {
                out[0] = in[0];
                out[self->count] = in[1];
                out[self->count * 2] = in[2];
                out[self->count * 3] = in[3];
                out[self->count * 4] = in[4];
                out[self->count * 5] = in[5];
                out[self->count * 6] = in[6];
                out[self->count * 7] = in[7];
                in += 8;
                out += self->count * 8;
                n--;
            }
            n = samples & 7;
            while (n) {
                *out = *in++;
                out += self->count;
                n--;
            }
            break;
        }
        case 6:
            samples = length / 2;
        case 2: {
            unsigned short *in = data;
            unsigned short *out = (unsigned short *)*ptr1 + i;

            n = samples >> 3;
            while (n) {
                out[0] = in[0];
                out[self->count] = in[1];
                out[self->count * 2] = in[2];
                out[self->count * 3] = in[3];
                out[self->count * 4] = in[4];
                out[self->count * 5] = in[5];
                out[self->count * 6] = in[6];
                out[self->count * 7] = in[7];
                in += 8;
                out += self->count * 8;
                n--;
            }
            n = samples & 7;
            while (n) {
                *out = *in++;
                out += self->count;
                n--;
            }
            break;
        }
        case 3: {
            for (n = 0; n < samples; n++) {
                ((unsigned char *)*ptr1)[(self->count * n + i) * 3] = ((unsigned char *)data)[n * 3];
                ((unsigned char *)*ptr1)[(self->count * n + i) * 3 + 1] = ((unsigned char *)data)[n * 3 + 1];
                ((unsigned char *)*ptr1)[(self->count * n + i) * 3 + 2] = ((unsigned char *)data)[n * 3 + 2];
            }
            break;
        }
        case 4:
        case 5: {
            unsigned int *in = data;
            unsigned int *out = (unsigned int *)*ptr1 + i;

            n = samples >> 3;
            while (n) {
                out[0] = in[0];
                out[self->count] = in[1];
                out[self->count * 2] = in[2];
                out[self->count * 3] = in[3];
                out[self->count * 4] = in[4];
                out[self->count * 5] = in[5];
                out[self->count * 6] = in[6];
                out[self->count * 7] = in[7];
                in += 8;
                out += self->count * 8;
                n--;
            }
            n = samples & 7;
            while (n) {
                *out = *in++;
                out += self->count;
                n--;
            }
            break;
        }
        case 7:
            if (self->count == 2) {
                unsigned int *in = data;
                unsigned int *out = (unsigned int *)*ptr1 + i;

                samples = length / 4;
                n = samples >> 3;
                while (n) {
                    out[0] = in[0];
                    out[self->count] = in[1];
                    out[self->count * 2] = in[2];
                    out[self->count * 3] = in[3];
                    out[self->count * 4] = in[4];
                    out[self->count * 5] = in[5];
                    out[self->count * 6] = in[6];
                    out[self->count * 7] = in[7];
                    in += 8;
                    out += self->count * 8;
                    n--;
                }
                n = samples & 7;
                while (n) {
                    *out = *in++;
                    out += self->count;
                    n--;
                }
                break;
            }
        case 8: {
            unsigned int block = 0;
            unsigned char *out = *ptr1;
            unsigned char *in = data;
            unsigned int blocks;

            BytesPerBlock(self, &block);
            blocks = length / block;
            out += i * block;
            for (n = 0; n < blocks; n++) {
                func_00184704(out, in, block);
                in += block;
                out += block * self->count;
            }
            break;
        }
        case 9: {
            unsigned char *in = data;
            unsigned char *out = (unsigned char *)*ptr1 + i;

            n = samples >> 3;
            while (n) {
                out[0] = in[0];
                out[self->count] = in[1];
                out[self->count * 2] = in[2];
                out[self->count * 3] = in[3];
                out[self->count * 4] = in[4];
                out[self->count * 5] = in[5];
                out[self->count * 6] = in[6];
                out[self->count * 7] = in[7];
                in += 8;
                out += self->count * 8;
                n--;
            }
            n = samples & 7;
            while (n) {
                *out = *in++;
                out += self->count;
                n--;
            }
            break;
        }
        default:
            func_0014A2C0(self->system->lock);
            return 25;
        }
        self->parts[i]->vtable[9].func((char *)self->parts[i] + self->parts[i]->vtable[9].delta,
                                       data, data2, size, size2);
    }
    return 0;
}
