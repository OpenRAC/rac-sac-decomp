/* func_00167718 -- 244 bytes.
 *
 * A function of the boot executable at 0x00167718; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases all file threads of the global list: unlinks each one, stops its
 * thread, deletes its lock and frees it. Then deletes the global lock at 0x34
 * when there is one. Returns 0.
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

extern Global *D_001B7E50;
extern const char D_00201E50[];
extern void func_00138FD8(Pool *pool, void *memory, const char *file, int line, unsigned int type);
extern int func_0014A1E8(void *lock);
extern int func_0015CC48(void *thread);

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

int func_00167718(void)
{
    FileThread *thread = (FileThread *)D_001B7E50->threads.next;

    while (thread != (FileThread *)&D_001B7E50->threads) {
        FileThread *next = (FileThread *)thread->node.next;

        ReleaseThread(thread);
        thread = next;
    }
    if (D_001B7E50->lock) {
        func_0014A1E8(D_001B7E50->lock);
        D_001B7E50->lock = 0;
    }
    return 0;
}
