/* func_00160080 -- 284 bytes.
 *
 * A function of the boot executable at 0x00160080; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases an asynchronous thread object: frees its callback entries under its
 * lock, takes it out of its list, closes its thread, destroys the lock and
 * frees the object. The results of the calls are not used. Returns 0.
 */

typedef struct Node {
    struct Node *next; /* 0x00 */
    struct Node *prev; /* 0x04 */
    void *data;        /* 0x08 */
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
typedef struct Globals {
    int unk_00;
    void *pool; /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);
extern int func_0014A1E8(void *lock);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0015CC48(void *thread);

static __inline__ void Node_Remove(Node *self)
{
    self->prev->next = self->next;
    self->next->prev = self->prev;
    self->prev = self;
    self->next = self;
    self->data = 0;
}

#define FREE(block, line) func_00138FD8(D_001B7E50->pool, block, "../src/fmod_async.cpp", line, 0)

int func_00160080(AsyncThread *self)
{
    Node *node, *next;

    func_0014A258(self->lock);
    for (node = self->callbacks.next; node != &self->callbacks; node = next) {
        next = node->next;
        Node_Remove(node);
        FREE(node, 327);
    }
    func_0014A2C0(self->lock);
    Node_Remove(&self->node);
    self->running = 0;
    func_0015CC48(self->thread);
    if (self->lock) func_0014A1E8(self->lock);
    FREE(self, 347);
    return 0;
}
