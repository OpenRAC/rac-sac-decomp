/* func_00160750 -- 244 bytes.
 *
 * A function of the boot executable at 0x00160750; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds a callback to the first asynchronous thread. Allocates the entry,
 * calls func_00160410, which makes sure that there is a thread, and links the
 * entry at the end of the callback list of the thread. Stores the thread in
 * *thread when that is given. Returns 0, 43 without memory, 33 without a
 * thread, or the error of func_00160410.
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
extern Node D_001B7E98;
extern void *D_001B7EA4;
extern const char D_002018A0[];
extern void *func_00138058(void *pool, int size, const char *file, int line, unsigned int type, int clear);
extern void func_0013DA78(Node *node);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00160410(void *sound);

static __inline__ Node *Node_Construct(Node *self)
{
    func_0013DA78(self);
    return self;
}

static __inline__ void Node_AddBefore(Node *self, Node *node)
{
    self->prev = node->prev;
    self->next = node;
    node->prev = self;
    self->prev->next = self;
}

int func_00160750(int (*callback)(void), AsyncThread **thread)
{
    void *memory;
    Node *node;
    AsyncThread *first;
    int result;

    if (thread) *thread = 0;
    memory = func_00138058(D_001B7E50->pool, sizeof(Node), D_002018A0, 138, 0, 0);
    node = memory ? Node_Construct(memory) : memory;
    if (!node) return 43;
    node->data = callback;
    result = func_00160410(0);
    if (result != 0) return result;
    first = (AsyncThread *)D_001B7E98.next;
    if (&first->node == &D_001B7E98) return 33;
    func_0014A258(D_001B7EA4);
    Node_AddBefore(node, &first->callbacks);
    func_0014A2C0(D_001B7EA4);
    if (thread) *thread = first;
    return 0;
}
