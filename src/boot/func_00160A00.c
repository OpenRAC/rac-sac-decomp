/* func_00160A00 -- 136 bytes.
 *
 * A function of the boot executable at 0x00160A00; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00160080 for every asynchronous thread of the list D_001B7E98
 * whose field at 0x150 is set, while the lock D_001B7EA4 is held. Does nothing when there is
 * no lock. Returns 0.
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
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00160080(Node *thread);

int func_00160A00(void)
{
    if (D_001B7EA4) {
        Node *node;
        Node *next;

        func_0014A258(D_001B7EA4);
        for (node = D_001B7E98.next; node != &D_001B7E98; node = next) {
            next = node->next;
            if (((AsyncThread *)node)->unk_150) func_00160080(node);
        }
        func_0014A2C0(D_001B7EA4);
    }
    return 0;
}
