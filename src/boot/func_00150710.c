/* func_00150710 -- 380 bytes.
 *
 * A function of the boot executable at 0x00150710; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports how far the object is with opening or reading: a state, a fill value
 * taken from its file, and whether bit 5 of the file's flags is set. Each place
 * for a result may be left out. Returns the value at offset 0x284 of the object
 * at offset 0x108, or 0 without one.
 */

typedef struct File {
    char pad_000[0x174];
    unsigned int field_174; /* 0x174 */
    char pad_178[0xC];
    int flags;             /* 0x184 */
} File;

typedef struct Codec {
    char pad_00[0xFC];
    File *file;            /* 0xFC */
} Codec;

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;

typedef struct System {
    char pad_00[0x1C];
    unsigned int flags;    /* 0x1C */
} System;

typedef struct Async {
    char pad_000[0x284];
    int result;            /* 0x284 */
} Async;

typedef struct Sound {
    char pad_000[0x38];
    unsigned int flags;    /* 0x038 */
    Codec *codec;          /* 0x03C */
    char pad_040[0xB4];
    System *system;        /* 0x0F4 */
    char pad_0F8[0x10];
    Async *async;          /* 0x108 */
    int openState;         /* 0x10C */
    char pad_110[0x20];
    Method *methods;       /* 0x130 */
} Sound;

static __inline__ int IsStream(Sound *self)
{
    Method *method = &self->methods[3];
    return method->call((char *)self + method->delta);
}

static __inline__ int IsThreaded(System *self)
{
    return !(self->flags & 1);
}

int func_00150710(Sound *self, int *state, unsigned int *percent, int *starving)
{
    if (state) {
        *state = self->openState;
        if (self->openState == 0 && (self->flags & 1)) *state = 4;
        if (*state == 0 && IsStream(self) && self->codec && IsThreaded(self->system)) {
            int busy = 0;

            if (self->codec->file) busy = (self->codec->file->flags >> 4) & 1;
            if ((self->flags & 0x44) == 4 || busy) *state = 6;
        }
    }
    if (percent) {
        if (self->codec) {
            if (self->codec->file) {
                if (self->openState == 4 || self->openState == 0) *percent = self->codec->file->field_174;
                else *percent = 0;
            } else {
                *percent = 0;
            }
        } else {
            *percent = 0;
        }
    }
    if (starving) {
        *starving = 0;
        if (self->codec && self->codec->file) *starving = (self->codec->file->flags >> 5) & 1;
    }
    if (self->async) return self->async->result;
    return 0;
}
