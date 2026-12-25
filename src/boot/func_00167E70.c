/* func_00167E70 -- 1100 bytes.
 *
 * Makes sure that the buffer of a file holds the current position. Works out
 * how much of the buffer is read and how many blocks must be read. When the
 * position is outside the buffer, seeks to its block and reads from there. With
 * two blocks in the buffer, the next one can be left to the reader thread, which
 * is then woken. Returns 0, the last error of the file, the error of a call, or
 * 22 at the end of a file of unknown length.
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

extern int func_00149C90(void);
extern int func_0014A468(void *semaphore);
extern int func_0014A498(void *semaphore, int unk);
extern int func_0015CFD0(void *thread, int unk);
extern int func_00167BF0(File *self, int wait);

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

int func_00167E70(File *self)
{
    int result;
    int blocks;

    if (self->result && self->result != 22 && self->result != 21) return self->result;
    if (self->result == 21 && func_00149C90() == 21) return self->result;

    if (self->nextPosition < self->position || (self->bufferSize > self->blockSize && !(self->flags & 0x280) &&
               self->position < self->nextPosition - self->blockSize)) {
        blocks = -1;
    } else {
        self->percent = (int)(((float)self->lastPosition - (float)self->position) / (float)self->bufferSize * 100.0f);
        if (self->percent < 0 || self->unk_158) self->percent = 0;
        blocks = self->nextPosition - self->position;
        blocks += self->blockSize - 1; blocks = (unsigned)blocks / self->blockSize;
    }
    if (self->unk_158) {
        if (blocks >= 3) {
            self->unk_158 = 0;
        } else {
            self->lastPosition = self->unk_158;
            blocks = -1;
            self->nextPosition = self->position - self->bufferPosition;
        }
    }
    if (blocks != 2) {
        self->flags |= 0x20;
        if (self->flags & 0x10) {
            func_0014A468(self->semaphore);
            func_0014A498(self->semaphore, 0);
        }
        self->flags &= ~0x20;
    }
    if (blocks == 1 && self->bufferSize > self->blockSize) {
        self->flags |= 0x90;
        func_0014A468(self->semaphore);
        func_0015CFD0((char *)self->reader + 0xC, 0);
        self->lastPosition = self->nextPosition;
        self->nextPosition += self->blockSize;
        return 0;
    }
    if (self->bufferSize > self->blockSize && blocks == 2) return 0;
    if (self->bufferSize == self->blockSize && blocks == 1) return 0;

    if (blocks && (self->flags & 1)) {
        result = SeekToBlock(self);
        if (result) return result;
    }
    result = func_00167BF0(self, 1);
    if (result && result != 22) return result;
    if (self->bufferSize == self->blockSize && result == 22 && self->length == -1) return 22;
    self->lastPosition = self->nextPosition;
    self->nextPosition += self->blockSize;
    if (self->bufferPosition >= self->blockSize) {
        result = func_00167BF0(self, 1);
        if (result && result != 22) return result;
        self->lastPosition = self->nextPosition;
        self->nextPosition += self->blockSize;
    }
    return result;
}
