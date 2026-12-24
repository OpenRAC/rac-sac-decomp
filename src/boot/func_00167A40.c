/* func_00167A40 -- 432 bytes.
 *
 * A function of the boot executable at 0x00167A40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Closes a file object. Calls func_00169180, waits for its semaphore while a
 * read is under way, takes the object out of the list of its thread and
 * releases a thread of its own. Then calls method 6, deletes the semaphore,
 * calls the close callback when there is one and frees the buffer. Returns the
 * result of the method.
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
extern int func_0014A1E8(void *lock);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0014A400(void *semaphore);
extern int func_0014A468(void *semaphore);
extern int func_0014A498(void *semaphore, int flag);
extern int func_0015CC48(void *thread);
extern int func_00169180(File *self);

static __inline__ void RemoveNode(Node *node)
{
    node->previous->next = node->next;
    node->next->previous = node->previous;
    node->previous = node;
    node->next = node;
    node->data = 0;
}

static __inline__ void ReleaseThread(FileThread *self)
{
    RemoveNode(&self->node);
    self->running = 0;
    func_0015CC48(self->thread);
    if (self->lock) func_0014A1E8(self->lock);
    func_00138FD8(D_001B7E50->pool, self, D_00201E50, 311, 0);
}

int func_00167A40(File *self)
{
    int result;

    func_00169180(self);
    if (self->semaphore && (self->flags & 0x10)) {
        func_0014A468(self->semaphore);
        func_0014A498(self->semaphore, 0);
    }
    if (self->thread) {
        func_0014A258(self->thread->lock);
        if (self == self->thread->following) self->thread->following = (File *)self->node.next;
        RemoveNode(&self->node);
        func_0014A2C0(self->thread->lock);
        if (self->thread->own) ReleaseThread(self->thread);
        self->thread = 0;
    }
    result = self->methods[6].call((char *)self + self->methods[6].offset);
    if (self->semaphore) func_0014A400(self->semaphore);
    if (self->callbacks && self->callbacks->close) self->callbacks->close(self->handle, self->userData);
    if (self->memory) {
        func_00138FD8(D_001B7E50->pool, self->memory, D_00201E50, 701, 0);
        self->memory = 0;
        self->buffer = 0;
    }
    return result;
}
