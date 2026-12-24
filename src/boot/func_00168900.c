/* func_00168900 -- 424 bytes.
 *
 * A function of the boot executable at 0x00168900; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the position of a file object, from its start, the current position or
 * its end. The position is kept inside the file. A file that cannot seek
 * accepts only positions its buffer still holds, else the result is 20. With a
 * buffer only the offset in it is set, otherwise method 8 and the seek
 * callback, when there is one, are called. Returns 37 for an unknown origin.
 * The origin is compared with 2 although no other value is left there; the
 * retail code does this too.
 */

typedef struct Method {
    short offset;           /* 0x0 */
    short index;            /* 0x2 */
    int (*call)();          /* 0x4 */
} Method;

typedef struct Callbacks {
    char pad_000[0x968];
    int (*seek)(void *handle, unsigned int position, void *userData); /* 0x968 */
} Callbacks;

typedef struct File {
    char pad_000[0x10];
    int length;             /* 0x010 */
    char pad_014[8];
    void *userData;         /* 0x01C */
    void *handle;           /* 0x020 */
    char pad_024[0x124];
    int keyLength;          /* 0x148 */
    unsigned int keyOffset; /* 0x14C */
    unsigned int bufferOffset; /* 0x150 */
    unsigned int bufferSize; /* 0x154 */
    char pad_158[4];
    unsigned int blockSize; /* 0x15C */
    char pad_160[4];
    unsigned int position;  /* 0x164 */
    unsigned int filled;    /* 0x168 */
    char pad_16C[4];
    int start;              /* 0x170 */
    char pad_174[0x10];
    unsigned int flags;     /* 0x184 */
    Callbacks *callbacks;   /* 0x188 */
    char pad_18C[8];
    const Method *methods;  /* 0x194 */
} File;

/* Flag 1 marks a file that can seek. */
static __inline__ int CannotSeek(File *self)
{
    return self->flags & 1 ? 0 : 1;
}

int func_00168900(File *self, int offset, unsigned int origin)
{
    int result = 0;
    unsigned int position = 0;

    if (origin > 2) return 37;
    if (origin == 0) {
        position = self->start + offset;
    } else if (origin == 1) {
        position = self->position + offset;
    } else if (origin == 2) {
        position = self->start + self->length + offset;
    }
    if (position > self->start + self->length) {
        position = offset < 0 ? 0 : self->start + self->length;
    }
    if (!self->filled && CannotSeek(self)) {
        if (position >= self->blockSize) return 20;
    }
    if (self->blockSize == self->bufferSize && CannotSeek(self) && self->filled >= self->blockSize) {
        if (self->filled && position < self->filled - self->blockSize) return 20;
        if (position >= self->filled + self->blockSize) return 20;
    }
    self->position = position;
    if (self->keyLength) self->keyOffset = position % self->keyLength;
    if (self->bufferSize) {
        self->bufferOffset = self->position % self->bufferSize;
    } else {
        result = self->methods[8].call((char *)self + self->methods[8].offset, position);
        if (self->callbacks && self->callbacks->seek) {
            self->callbacks->seek(self->handle, position, self->userData);
        }
    }
    return result;
}
