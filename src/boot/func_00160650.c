/* func_00160650 -- 104 bytes.
 *
 * A function of the boot executable at 0x00160650; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs an asynchronous thread object: its list node, thread, queue and
 * callback list are set up and its fields cleared. Creates the lock
 * D_001B7EA4 when there is none yet. Returns the object.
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

extern void *D_001B7EA4;
extern void func_0013DA78(Node *node);
extern int func_0014A108(void **lock, int use_static);
extern void *func_0015CDD8(void *thread);

AsyncThread *func_00160650(AsyncThread *self)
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
    return self;
}
