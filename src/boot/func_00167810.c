/* func_00167810 -- 556 bytes.
 *
 * A function of the boot executable at 0x00167810; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Opens a file object. Clears its state, stores the size, the unicode flag and
 * at most 32 bytes of the key, allocates the buffer when a block size is set
 * and there is no buffer yet, and calls method 5. After a failure the buffer is
 * freed. Otherwise keeps the name when flag 2 is set and calls the open
 * callback when there is one. Returns 0, 43 without memory, or the error of the
 * method.
 */

typedef struct Node {
    struct Node *next;      /* 0x0 */
    struct Node *previous;  /* 0x4 */
    void *data;             /* 0x8 */
} Node;

typedef struct Pool Pool;
typedef struct File File;

typedef struct FileThread {
    Node node;              /* 0x000 */
    char thread[0x128];     /* 0x00C */
    int running;            /* 0x134 */
    Node unk_138;           /* 0x138 */
    File *current;          /* 0x144 */
    File *following;        /* 0x148 */
    void *lock;             /* 0x14C */
    int type;               /* 0x150 */
    int own;                /* 0x154 */
} FileThread;               /* 0x158 */

typedef struct Global {
    int unk_00;
    Pool *pool;             /* 0x04 */
    char pad_08[0x20];
    Node threads;           /* 0x28 */
    void *lock;             /* 0x34 */
} Global;

typedef struct Method {
    short offset;           /* 0x0 */
    short index;            /* 0x2 */
    int (*call)();          /* 0x4 */
} Method;

typedef struct Callbacks {
    char pad_000[0x95C];
    int (*open)(const char *name, int unicode, unsigned int *size, void **handle, void **userData); /* 0x95C */
    int (*close)(void *handle, void *userData); /* 0x960 */
    int (*read)(void *handle, void *buffer, unsigned int size, unsigned int *read, void *userData); /* 0x964 */
} Callbacks;

struct File {
    Node node;              /* 0x000 */
    int unk_0C;
    int unk_10;             /* 0x010 */
    unsigned int unk_14;    /* 0x014 */
    unsigned int size;      /* 0x018 */
    void *userData;         /* 0x01C */
    void *handle;           /* 0x020 */
    int unk_24;
    char name[256];         /* 0x028 */
    char key[32];           /* 0x128 */
    int keyLength;          /* 0x148 */
    int unk_14C;            /* 0x14C */
    unsigned int unk_150;   /* 0x150 */
    unsigned int bufferSize; /* 0x154 */
    unsigned int filled;    /* 0x158 */
    unsigned int blockSize; /* 0x15C */
    unsigned int offset;    /* 0x160 */
    unsigned int unk_164;   /* 0x164 */
    int unk_168;            /* 0x168 */
    unsigned int position;  /* 0x16C */
    int unk_170;            /* 0x170 */
    int percent;            /* 0x174 */
    int result;             /* 0x178 */
    FileThread *thread;     /* 0x17C */
    void *semaphore;        /* 0x180 */
    unsigned int flags;     /* 0x184 */
    Callbacks *callbacks;   /* 0x188 */
    char *buffer;           /* 0x18C */
    char *memory;           /* 0x190 */
    const Method *methods;  /* 0x194 */
};

extern Global *D_001B7E50;
extern const char D_00201E50[];
extern void func_00138FD8(Pool *pool, void *memory, const char *file, int line, unsigned int type);
extern void *func_00139130(Pool *pool, int size, const char *file, int line, unsigned int type);
extern int func_001532B0(const char *text);
extern char *func_00153328(char *to, const char *from, int count);
extern void *func_001848AC(void *to, int value, unsigned int size);

int func_00167810(File *self, const char *name, unsigned int size, int unicode, const char *key)
{
    int result;

    self->unk_170 = 0;
    self->unk_164 = 0;
    self->unk_168 = 0;
    self->position = 0;
    self->offset = 0;
    self->unk_150 = 0;
    self->filled = 0;
    self->result = 0;
    self->flags &= ~8;
    self->flags &= ~0x40;
    self->flags &= ~0x20;
    self->keyLength = 0;
    self->unk_14C = 0;
    self->unk_10 = size;
    self->size = size;
    if (unicode) {
        self->flags |= 4;
    } else {
        self->flags &= ~4;
    }
    if (key) {
        self->keyLength = func_001532B0(key);
        if (self->keyLength > 32) self->keyLength = 32;
        func_001848AC(self->key, 0, 32);
        func_00153328(self->key, key, self->keyLength);
    }
    self->bufferSize = self->blockSize;
    if (self->blockSize && !self->buffer) {
        self->memory = func_00139130(D_001B7E50->pool, self->blockSize, D_00201E50, 582, 0);
        if (!self->memory) return 43;
        self->buffer = self->memory;
    }
    result = self->methods[5].call((char *)self + self->methods[5].offset, name, &self->size);
    if (result) {
        if (self->memory) {
            func_00138FD8(D_001B7E50->pool, self->memory, D_00201E50, 600, 0);
            self->memory = 0;
            self->buffer = 0;
        }
        return result;
    }
    if (name && (self->flags & 2)) {
        func_00153328(self->name, name, 256);
        self->name[255] = 0;
    }
    if (self->callbacks && self->callbacks->open) {
        self->callbacks->open(name, unicode, &self->size, &self->handle, &self->userData);
    }
    if (!self->unk_10) self->unk_10 = self->size;
    self->unk_14 = self->unk_10;
    return 0;
}
