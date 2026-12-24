/* func_00160848 -- 200 bytes.
 *
 * A function of the boot executable at 0x00160848; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Looks up the entry for the given data in the callback list of the first
 * asynchronous thread, unlinks and frees it, all while the lock D_001B7EA4 is
 * held. Returns 0, or 33 without a thread.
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
    void *pool;  /* 0x04 */
} Globals;

extern Globals *D_001B7E50;
extern Node D_001B7E98;
extern void *D_001B7EA4;
extern const char D_002018A0[];
extern void func_00138FD8(void *pool, void *block, const char *file, int line, unsigned int type);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);

static __inline__ void RemoveNode(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

int func_00160848(void *data)
{
    AsyncThread *first = (AsyncThread *)D_001B7E98.next;
    Node *node;

    if (&first->node != &D_001B7E98) {
        func_0014A258(D_001B7EA4);
        for (node = first->callbacks.next; node != &first->callbacks; node = node->next) {
            if (node->data == data) {
                RemoveNode(node);
                func_00138FD8(D_001B7E50->pool, node, D_002018A0, 208, 0);
                break;
            }
        }
        func_0014A2C0(D_001B7EA4);
        return 0;
    }
    return 33;
}
