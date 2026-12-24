/* func_00167580 -- 408 bytes.
 *
 * A function of the boot executable at 0x00167580; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the file object the thread of type 5. Looks for it in the global list
 * of file threads; when there is none, allocates and constructs one, creates
 * its lock, starts it with func_00168E58 and links it at the front of the list.
 * Stores it in the object. Returns 0, 43 without memory, or the error of a
 * failed call. The thread pointer is cleared before the search and tested twice
 * after the allocation; both are visible in the retail code.
 */

typedef struct Node {
    struct Node *next;      /* 0x0 */
    struct Node *previous;  /* 0x4 */
    void *data;             /* 0x8 */
} Node;

typedef struct Pool Pool;
typedef struct FileThread FileThread;

typedef struct File {
    char pad_000[0x17C];
    FileThread *thread;     /* 0x17C */
} File;

struct FileThread {
    Node node;              /* 0x000 */
    char thread[0x128];     /* 0x00C */
    int running;            /* 0x134 */
    Node unk_138;           /* 0x138 */
    File *current;          /* 0x144 */
    File *following;        /* 0x148 */
    void *lock;             /* 0x14C */
    int type;               /* 0x150 */
    int own;                /* 0x154 */
};                          /* 0x158 */

typedef struct Global {
    int unk_00;
    Pool *pool;             /* 0x04 */
    char pad_08[0x20];
    Node threads;           /* 0x28 */
    void *lock;             /* 0x34 */
} Global;

extern Global *D_001B7E50;
extern const char D_00201E50[];
extern const char D_00201E38[];
extern void func_0013DA78(Node *node);
extern void *func_00138058(Pool *pool, int size, const char *file, int line, unsigned int type, int clear);
extern int func_0014A108(void **lock, int use_static);
extern void *func_0015CDD8(void *thread);
extern int func_0015CE10(void *thread, const char *name, int (*entry)(void *), void *argument,
                         int priority, void *stack, int stackSize, int unk_7, int unk_8);
extern int func_00168E58(void *self);

static __inline__ void ConstructThread(FileThread *self)
{
    func_0013DA78(&self->node);
    func_0015CDD8(self->thread);
    func_0013DA78(&self->unk_138);
    self->lock = 0;
    self->current = 0;
    self->following = 0;
    self->running = 0;
    self->type = 0;
}

static __inline__ void AddAfter(Node *self, Node *position)
{
    self->next = position->next;
    self->previous = position;
    self->next->previous = self;
    self->previous->next = self;
}

static __inline__ int StartThread(FileThread *self, int type)
{
    int result;

    self->type = type;
    self->own = 0;
    result = func_0014A108(&self->lock, 0);
    if (result) return result;
    result = func_0015CE10(self->thread, D_00201E38, func_00168E58, self, 1, 0, 8192, 1, 0);
    if (result) return result;
    self->running = 1;
    AddAfter(&self->node, &D_001B7E50->threads);
    return 0;
}

int func_00167580(File *self)
{
    FileThread *thread = 0;
    Node *node;
    int found = 0;
    int type = 5;

    for (node = D_001B7E50->threads.next; node != &D_001B7E50->threads; node = node->next) {
        thread = (FileThread *)node;
        if (thread->type == 5) {
            found = 1;
            break;
        }
    }
    if (!found) {
        int result;
        void *memory = func_00138058(D_001B7E50->pool, sizeof(FileThread), D_00201E50, 383, 0, 0);

        thread = memory;
        if (memory) ConstructThread(thread);
        if (!thread) return 43;
        result = StartThread(thread, type);
        if (result) return result;
    }
    self->thread = thread;
    return 0;
}
