/* func_00160910 -- 184 bytes.
 *
 * A function of the boot executable at 0x00160910; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts an asynchronous thread: stores the second argument in its field 0x148,
 * creates its lock, calls func_0015CE10 with its thread and the entry
 * func_00160630, then marks it as running and appends it to the list D_001B7E98
 * under the lock D_001B7EA4. Returns 0 or the first error.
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

extern Node D_001B7E98;
extern void *D_001B7EA4;
extern const char D_002018B8[];
extern int func_0014A108(void **lock, int use_static);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0015CE10(void *thread, const char *name, int (*entry)(void *), void *argument,
                         int fifth, void *sixth, int seventh, int eighth, int ninth);
extern int func_00160630(void *self);

static __inline__ void Node_AddBefore(Node *self, Node *node)
{
    self->prev = node->prev;
    self->next = node;
    node->prev = self;
    self->prev->next = self;
}

int func_00160910(AsyncThread *self, int value)
{
    int result;

    self->unk_148 = value;
    result = func_0014A108(&self->lock, 0);
    if (result) return result;
    result = func_0015CE10(self->thread, D_002018B8, func_00160630, self, 1, 0, 0x8000, 1, 0);
    if (result) return result;
    self->running = 1;
    func_0014A258(D_001B7EA4);
    Node_AddBefore(&self->node, &D_001B7E98);
    func_0014A2C0(D_001B7EA4);
    return 0;
}
