/* func_0016E9A0 -- 2092 bytes.
 *
 * A function of the boot executable at 0x0016E9A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Unlocks the range of a sound made of several parts that func_0016E048
 * locked. Without parts it calls virtual function 52 of the sound itself.
 * Otherwise it locks the matching range of every part (slot 8), copies the
 * part's share of the interleaved data into it and unlocks it (slot 9), then
 * leaves the lock of the system at 0x954. Returns 37 without data or length,
 * 25 for an unknown format, otherwise 0.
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

int func_0016E9A0(Sound *self, void *ptr1, void *ptr2, unsigned int len1, unsigned int len2)
{
    unsigned int samples = 0;
    unsigned int partLength;
    unsigned int partOffset;
    int i;

    if (!ptr1 || !len1) return 37;
    if (self->count <= 0) {
        return self->vtable[52].func((char *)self + self->vtable[52].delta, ptr1, ptr2, len1, len2);
    }
    func_001522D0(self->lockLength, &samples, self->channels, self->format);
    partLength = self->lockLength / self->count;
    partOffset = self->lockOffset / self->count;
    for (i = 0; i < self->count; i++) {
        unsigned int n;
        void *data;
        void *data2;
        unsigned int size;
        unsigned int size2;

        self->parts[i]->vtable[8].func((char *)self->parts[i] + self->parts[i]->vtable[8].delta,
                                       partOffset, partLength, &data, &data2, &size, &size2);
        switch (self->format) {
        case 1: {
            unsigned char *in = (unsigned char *)ptr1 + i;
            unsigned char *out = data;

            n = samples >> 3;
            while (n) {
                out[0] = in[0];
                out[1] = in[self->count];
                out[2] = in[self->count * 2];
                out[3] = in[self->count * 3];
                out[4] = in[self->count * 4];
                out[5] = in[self->count * 5];
                out[6] = in[self->count * 6];
                out[7] = in[self->count * 7];
                out += 8;
                in += self->count * 8;
                n--;
            }
            n = samples & 7;
            while (n) {
                *out++ = *in;
                in += self->count;
                n--;
            }
            break;
        }
        case 6:
            samples = partLength / 2;
        case 2: {
            unsigned short *in = (unsigned short *)ptr1 + i;
            unsigned short *out = data;

            n = samples >> 3;
            while (n) {
                out[0] = in[0];
                out[1] = in[self->count];
                out[2] = in[self->count * 2];
                out[3] = in[self->count * 3];
                out[4] = in[self->count * 4];
                out[5] = in[self->count * 5];
                out[6] = in[self->count * 6];
                out[7] = in[self->count * 7];
                out += 8;
                in += self->count * 8;
                n--;
            }
            n = samples & 7;
            while (n) {
                *out++ = *in;
                in += self->count;
                n--;
            }
            break;
        }
        case 3: {
            for (n = 0; n < samples; n++) {
                ((unsigned char *)data)[n * 3] = ((unsigned char *)ptr1)[(self->count * n + i) * 3];
                ((unsigned char *)data)[n * 3 + 1] = ((unsigned char *)ptr1)[(self->count * n + i) * 3 + 1];
                ((unsigned char *)data)[n * 3 + 2] = ((unsigned char *)ptr1)[(self->count * n + i) * 3 + 2];
            }
            break;
        }
        case 4:
        case 5: {
            unsigned int *in = (unsigned int *)ptr1 + i;
            unsigned int *out = data;

            n = samples >> 3;
            while (n) {
                out[0] = in[0];
                out[1] = in[self->count];
                out[2] = in[self->count * 2];
                out[3] = in[self->count * 3];
                out[4] = in[self->count * 4];
                out[5] = in[self->count * 5];
                out[6] = in[self->count * 6];
                out[7] = in[self->count * 7];
                out += 8;
                in += self->count * 8;
                n--;
            }
            n = samples & 7;
            while (n) {
                *out++ = *in;
                in += self->count;
                n--;
            }
            break;
        }
        case 7:
            if (self->count == 2) {
                unsigned int *in = (unsigned int *)ptr1 + i;
                unsigned int *out = data;

                samples = partLength / 4;
                n = samples >> 3;
                while (n) {
                    out[0] = in[0];
                    out[1] = in[self->count];
                    out[2] = in[self->count * 2];
                    out[3] = in[self->count * 3];
                    out[4] = in[self->count * 4];
                    out[5] = in[self->count * 5];
                    out[6] = in[self->count * 6];
                    out[7] = in[self->count * 7];
                    out += 8;
                    in += self->count * 8;
                    n--;
                }
                n = samples & 7;
                while (n) {
                    *out++ = *in;
                    in += self->count;
                    n--;
                }
                break;
            }
        case 8: {
            unsigned int *in = (unsigned int *)ptr1 + i * 4;
            unsigned int blocks = partLength / 16;
            unsigned int *out = data;

            for (n = 0; n < blocks; n++) {
                out[0] = in[0];
                out[1] = in[1];
                out[2] = in[2];
                out[3] = in[3];
                out += 4;
                in += self->count * 4;
            }
            break;
        }
        case 9: {
            unsigned char *in = (unsigned char *)ptr1 + i;
            unsigned char *out = data;

            n = samples >> 3;
            while (n) {
                out[0] = in[0];
                out[1] = in[self->count];
                out[2] = in[self->count * 2];
                out[3] = in[self->count * 3];
                out[4] = in[self->count * 4];
                out[5] = in[self->count * 5];
                out[6] = in[self->count * 6];
                out[7] = in[self->count * 7];
                out += 8;
                in += self->count * 8;
                n--;
            }
            n = samples & 7;
            while (n) {
                *out++ = *in;
                in += self->count;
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
    func_0014A2C0(self->system->lock);
    return 0;
}
