/* func_001682C0 -- 1600 bytes.
 *
 * A function of the boot executable at 0x001682C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reads elements from a file object into memory, through its block buffer or, for
 * whole blocks, directly. Then swaps the bytes of 2 and 4 byte elements and
 * undoes the key of the data when these are requested, and stores the number
 * of elements read. Returns an error code: 22 when the end was reached.
 * The size is set to 0 just before the return for a position beyond the end; that
 * store has no effect.
 */

typedef struct Node {
    struct Node *next;            /* 0x00 */
    struct Node *prev;            /* 0x04 */
    void *data;                   /* 0x08 */
} Node;

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)();
} VirtualEntry;

typedef struct Owner {
    char pad_000[0x964];
    int (*readCallback)(void *handle, void *buffer, unsigned int size, unsigned int *read, void *userData);  /* 0x964 */
    int (*seekCallback)(void *handle, unsigned int position, void *userData);                                /* 0x968 */
} Owner;

typedef struct Reader {
    Node node;                    /* 0x000 */
    char pad_00C[0x12C];
    Node files;                   /* 0x138 */
    char pad_144[0x8];
    void *lock;                   /* 0x14C */
} Reader;

typedef struct File {
    Node node;                    /* 0x000 */
    int unk_00C;
    int length;                   /* 0x010 */
    char pad_014[0x8];
    void *userData;               /* 0x01C */
    void *handle;                 /* 0x020 */
    char pad_024[0x104];
    unsigned char key[0x20];      /* 0x128 */
    int keyLength;                /* 0x148 */
    int keyPosition;              /* 0x14C */
    unsigned int bufferPosition;  /* 0x150 */
    unsigned int bufferSize;      /* 0x154 */
    unsigned int unk_158;
    unsigned int blockSize;       /* 0x15C */
    unsigned int unk_160;
    unsigned int position;        /* 0x164 */
    unsigned int nextPosition;    /* 0x168 */
    unsigned int lastPosition;    /* 0x16C */
    unsigned int startOffset;     /* 0x170 */
    int percent;                  /* 0x174 */
    int result;                   /* 0x178 */
    Reader *reader;               /* 0x17C */
    void *semaphore;              /* 0x180 */
    unsigned int flags;           /* 0x184 */
    Owner *owner;                 /* 0x188 */
    unsigned char *buffer;        /* 0x18C */
    unsigned char *bufferMemory;  /* 0x190 */
    VirtualEntry *methods;        /* 0x194 */
} File;

extern int func_0014A468(void *semaphore);
extern int func_0014A498(void *semaphore, int arg1);
extern int func_00167E70(File *self);
extern void *func_00184704(void *destination, const void *source, unsigned int size);

#define REVERSE_BITS(c) \
    ((((c) & 0x01) << 7) | (((c) & 0x02) << 5) | (((c) & 0x04) << 3) | (((c) & 0x08) << 1) | \
     (((c) & 0x10) >> 1) | (((c) & 0x20) >> 3) | (((c) & 0x40) >> 5) | (((c) & 0x80) >> 7))

/* Moves the block buffer to the block that holds the current position. */
static __inline__ int SeekToBlock(File *self)
{
    unsigned int position;
    int result;

    if (self->semaphore && (self->flags & 0x10)) {
        func_0014A468(self->semaphore);
        func_0014A498(self->semaphore, 0);
    }
    position = self->position;
    position = position / self->bufferSize * self->bufferSize;
    self->flags &= ~0x100;
    self->flags &= ~0x200;
    self->unk_160 = 0;
    self->unk_158 = 0;
    self->nextPosition = position;
    self->bufferPosition = self->position - position;
    self->lastPosition = position;
    result = self->methods[8].function((char *)self + self->methods[8].delta, position);
    if (self->owner && self->owner->seekCallback) {
        self->owner->seekCallback(self->handle, position, self->userData);
    }
    return result;
}

int func_001682C0(File *self, void *buffer, unsigned int size, unsigned int count, unsigned int *read)
{
    unsigned int elementSize = size;
    unsigned int total = 0;
    unsigned int remaining;
    unsigned int elements;
    int result = 0;
    int atEnd = 0;

    if (!buffer || (int)(size * count) < 0) {
        return 37;
    }
    size *= count;
    if (self->position + size > self->startOffset + self->length) {
        if (self->startOffset + self->length < self->position) {
            size = 0;
            return 19;
        }
        size = self->startOffset + self->length - self->position;
        atEnd = 1;
    }
    remaining = size;
    while (remaining) {
        size = remaining;
        if (self->blockSize == self->bufferSize && size > self->blockSize &&
            self->bufferPosition == 0 && (self->flags & 1)) {
            if (self->blockSize) {
                if (self->position != self->nextPosition) {
                    result = SeekToBlock(self);
                    if (result != 0) {
                        return result;
                    }
                }
                size = size / self->blockSize * self->blockSize;
            }
            result = self->methods[7].function((char *)self + self->methods[7].delta,
                                               (unsigned char *)buffer + total, size, &size);
            self->flags &= ~0x10;
            if (self->owner && self->owner->readCallback) {
                self->owner->readCallback(self->handle, (unsigned char *)buffer + total, size, 0, self->userData);
            }
            if (result != 0 && result != 22) {
                return result;
            }
            self->lastPosition = self->nextPosition;
            self->nextPosition += size;
            if (size == 0) {
                result = 22;
            }
            if (result == 22) {
                break;
            }
        } else {
            result = func_00167E70(self);
            if (result == 22 && !(self->blockSize == self->bufferSize && self->length == -1)) {
                result = 0;
            }
            if (result != 0) {
                break;
            }
            if (size > self->blockSize - self->bufferPosition % self->blockSize) {
                size = self->blockSize - self->bufferPosition % self->blockSize;
            }
            func_00184704((unsigned char *)buffer + total, self->buffer + self->bufferPosition, size);
            self->bufferPosition += size;
            if (self->bufferPosition >= self->bufferSize) {
                self->bufferPosition = 0;
            }
        }
        total += size;
        remaining -= size;
        self->position += size;
    }
    if (elementSize == 2) {
        if (self->flags & 8) {
            unsigned short *data = (unsigned short *)buffer;
            unsigned int i;
            for (i = 0; i < total / elementSize; i++) {
                data[i] = (data[i] >> 8) | ((data[i] & 0xFF) << 8);
            }
        }
    } else if (elementSize == 4) {
        if (self->flags & 8) {
            unsigned int *data = (unsigned int *)buffer;
            unsigned int i;
            for (i = 0; i < total / elementSize; i++) {
                data[i] = (data[i] << 24) | ((data[i] & 0xFF00) << 8) |
                          ((data[i] & 0xFF0000) >> 8) | ((data[i] & 0xFF000000) >> 24);
            }
        }
    }
    elements = total / elementSize;
    if (self->keyLength) {
        unsigned char *data = (unsigned char *)buffer;
        unsigned int i;
        if (self->flags & 0x400) {
            for (i = 0; i < elements; i++) {
                unsigned char c = data[i] ^ self->key[self->keyPosition];
                data[i] = REVERSE_BITS(c);
                self->keyPosition++;
                if (self->keyPosition >= self->keyLength) {
                    self->keyPosition = 0;
                }
            }
        } else {
            for (i = 0; i < elements; i++) {
                data[i] = REVERSE_BITS(data[i]);
                data[i] ^= self->key[self->keyPosition];
                self->keyPosition++;
                if (self->keyPosition >= self->keyLength) {
                    self->keyPosition = 0;
                }
            }
        }
    }
    if (read) {
        *read = elements;
    }
    if (result == 0 && atEnd) {
        result = 22;
    }
    return result;
}
