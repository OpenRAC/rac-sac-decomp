/* func_00167BF0 -- 636 bytes.
 *
 * Reads the next block of a file into its buffer, in as many parts as the
 * reader needs. The reader and an optional callback get each part. When the end
 * is found in a file of unknown length, the length is set. After each part the
 * share of the buffer that was read is updated. Marks the half of the buffer
 * that was filled, moves on to the other half, keeps the result and frees the
 * semaphore. Returns the result of the reader.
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
    int fullLength;               /* 0x014 */
    int unk_018;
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
extern int func_0014A498(void *semaphore, int unk);

int func_00167BF0(File *self, int wait)
{
    int result = 0;
    unsigned char *to;
    unsigned int left;

    if (wait && self->semaphore) func_0014A468(self->semaphore);
    self->flags |= 0x10;
    left = self->blockSize - self->unk_158;
    to = self->buffer + self->unk_160 + self->unk_158;
    while (left) {
        unsigned int read = 0;

        result = self->methods[7].function((char *)self + self->methods[7].delta, to, left, &read);
        if (result) {
            left = read;
            if (self->length == -1 && result == 22 && self->lastPosition) {
                self->fullLength = self->lastPosition;
                self->unk_018 = self->lastPosition;
                self->length = self->lastPosition;
            }
        }
        if (self->owner && self->owner->readCallback) {
            self->owner->readCallback(self->handle, to, read, 0, self->userData);
        }
        if (!read || read > left) break;
        left -= read;
        to += read;
        self->lastPosition += read;
        self->percent = (int)(((float)self->lastPosition - (float)self->position) / (float)self->bufferSize * 100.0f);
        if (self->percent < 0) self->percent = 0;
        if (self->flags & 0x40) break;
    }
    if (!self->unk_160) {
        self->flags |= 0x100;
    } else {
        self->flags |= 0x200;
    }
    self->unk_160 += self->blockSize;
    if (self->unk_160 >= self->bufferSize) self->unk_160 = 0;
    self->unk_158 = 0;
    self->flags &= ~0x80;
    self->flags &= ~0x10;
    self->result = result;
    if (self->semaphore) func_0014A498(self->semaphore, 0);
    return result;
}
