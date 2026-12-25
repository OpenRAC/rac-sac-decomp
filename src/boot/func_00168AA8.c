/* func_00168AA8 -- 428 bytes.
 *
 * Gives a file that is read in blocks a buffer for reading ahead. The size is
 * at least 2,048 bytes and at least one block, and is cut to whole blocks; the
 * buffer holds two such parts. When the caller passes the data read so far, it
 * is copied into a new buffer, otherwise the old buffer is made larger. The
 * file then gets a reader thread, joins the list of its files, and the first
 * read is started. Returns 43 without memory, the error of a failed call, or 0,
 * also when the end of the file was reached.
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

typedef struct Global {
    int unk_00;
    void *pool;                   /* 0x04 */
} Global;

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

extern Global *D_001B7E50;
extern const char D_00201E50[];
extern void *func_00138438(void *pool, void *memory, int size, const char *file, int line, unsigned int type);
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0014A340(void **semaphore);
extern int func_0014A498(void *semaphore, int unk);
extern int func_00167580(File *self);
extern int func_00167E70(File *self);
extern void *func_00184704(void *to, const void *from, unsigned int size);

static __inline__ void AddAfter(Node *self, Node *position)
{
    self->next = position->next;
    self->prev = position;
    self->next->prev = self;
    self->prev->next = self;
}

int func_00168AA8(File *self, unsigned int size, void *data)
{
    unsigned int oldSize;
    unsigned int block;
    int result;

    if (!self->blockSize) return 0;

    result = func_0014A340(&self->semaphore);
    if (result) return result;
    func_0014A498(self->semaphore, 0);

    block = self->blockSize;
    oldSize = self->bufferSize;
    if (size < 2048) size = 2048;
    if (size < block) size = block;
    self->blockSize = size;
    self->blockSize /= block;
    self->unk_158 = block;
    self->unk_160 = 0;
    self->blockSize *= self->unk_158;
    self->nextPosition = self->blockSize;
    self->lastPosition = self->blockSize;
    self->bufferSize = self->blockSize * 2;

    if (data) {
        self->bufferMemory = func_00139130(D_001B7E50->pool, self->bufferSize, D_00201E50, 1962, 0);
        if (!self->bufferMemory) return 43;
        func_00184704(self->bufferMemory, data, oldSize);
    } else {
        self->bufferMemory = func_00138438(D_001B7E50->pool, self->bufferMemory, self->bufferSize,
                                           D_00201E50, 1971, 0);
        if (!self->bufferMemory) return 43;
    }
    self->buffer = self->bufferMemory;

    result = func_00167580(self);
    if (result) return result;
    func_0014A258(self->reader->lock);
    AddAfter(&self->node, &self->reader->files);
    func_0014A2C0(self->reader->lock);
    result = func_00167E70(self);
    if (result && result != 22) return result;
    return 0;
}
