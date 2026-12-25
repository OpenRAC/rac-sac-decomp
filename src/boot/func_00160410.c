/* func_00160410 -- 476 bytes.
 *
 * A function of the boot executable at 0x00160410; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives a sound the asynchronous thread that is to open it. Creates the lock
 * of the thread list on first use and takes the first thread of the list; if
 * there is none yet, a new one is allocated, started with func_00160630 and
 * added to the end of the list. Returns 0, 43 if memory runs out, or the error
 * of the call that failed. The lock of an existing thread is only taken and
 * released again. The construction of a thread object creates the lock of the
 * list a second time if it is missing; the result of that call is not used.
 * Nor are the results of the calls that take and release locks and of
 * func_0015CDD8. The thread starts as 0, a value that is never read.
 */

typedef struct Node {
    struct Node *next;       /* 0x00 */
    struct Node *prev;       /* 0x04 */
    void *data;              /* 0x08 */
} Node;

typedef struct AsyncThread {
    Node node;               /* 0x000 */
    char thread[0x128];      /* 0x00C */
    int running;             /* 0x134 */
    Node queue;              /* 0x138 */
    void *lock;              /* 0x144 */
    int unk_148;             /* 0x148 */
    int busy;                /* 0x14C */
    int unk_150;             /* 0x150 */
    Node callbacks;          /* 0x154 */
} AsyncThread;

typedef struct Request {
    char name[0x200];        /* 0x000 */
    AsyncThread *thread;     /* 0x200 */
} Request;

typedef struct Sound {
    char pad_000[0x108];
    Request *request;        /* 0x108 */
} Sound;

typedef struct Memory {
    int unk_00;
    void *pool;              /* 0x04 */
} Memory;

extern Memory *D_001B7E50;
extern Node D_001B7E98;
extern void *D_001B7EA4;
extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_0013DA78(Node *node);
extern int func_0014A108(void **lock, int useStatic);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern void *func_0015CDD8(void *thread);
extern int func_0015CE10(void *thread, const char *name, int (*entry)(void *), void *argument,
                         int priority, void *stack, int stackSize, int useSemaphore, int sleepTime);
extern int func_00160630(void *self);

static __inline__ void Construct(AsyncThread *self)
{
    func_0013DA78(&self->node);
    func_0015CDD8(self->thread);
    func_0013DA78(&self->queue);
    func_0013DA78(&self->callbacks);
    self->lock = 0;
    self->running = 0;
    self->busy = 0;
    self->unk_150 = 0;
    if (!D_001B7EA4) func_0014A108(&D_001B7EA4, 0);
}

static __inline__ void AddBefore(Node *self, Node *head)
{
    self->prev = head->prev;
    self->next = head;
    head->prev = self;
    self->prev->next = self;
}

static __inline__ int Start(AsyncThread *self)
{
    int result;

    self->unk_148 = 0;
    result = func_0014A108(&self->lock, 0);
    if (result) return result;
    result = func_0015CE10(self->thread, "FMOD thread for FMOD_NONBLOCKING", func_00160630, self, 1, 0, 0x8000, 1, 0);
    if (result) return result;
    self->running = 1;
    func_0014A258(D_001B7EA4);
    AddBefore(&self->node, &D_001B7E98);
    func_0014A2C0(D_001B7EA4);
    return 0;
}

int func_00160410(Sound *sound)
{
    AsyncThread *thread = 0;
    int found = 0;
    int result;

    if (!D_001B7EA4) {
        result = func_0014A108(&D_001B7EA4, 0);
        if (result) return result;
    }
    func_0014A258(D_001B7EA4);
    if (D_001B7E98.next != &D_001B7E98) {
        thread = (AsyncThread *)D_001B7E98.next;
        found = 1;
        func_0014A258(thread->lock);
        func_0014A2C0(thread->lock);
    }
    func_0014A2C0(D_001B7EA4);
    if (!found) {
        AsyncThread *created;

        thread = created = func_00138058(D_001B7E50->pool, sizeof(AsyncThread), "../src/fmod_async.cpp", 631, 0, 0);
        if (created) Construct(created);
        if (!thread) return 43;
        result = Start(thread);
        if (result) return result;
    }
    if (sound) sound->request->thread = thread;
    return 0;
}
