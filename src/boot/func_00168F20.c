/* func_00168F20 -- 76 bytes.
 *
 * A function of the boot executable at 0x00168F20; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs a reader thread object: its list node, its thread and the list of its
 * file objects, and clears the other fields. Returns the object.
 */

typedef struct Node {
    struct Node *next;            /* 0x00 */
    struct Node *prev;            /* 0x04 */
    void *data;                   /* 0x08 */
} Node;

typedef struct Reader {
    Node node;                    /* 0x000 */
    char thread[0x128];           /* 0x00C */
    int running;                  /* 0x134 */
    Node files;                   /* 0x138 */
    Node *current;                /* 0x144 */
    Node *following;              /* 0x148 */
    void *lock;                   /* 0x14C */
    int unk_150;
    int unk_154;
} Reader;

extern void func_0013DA78(Node *node);
extern void *func_0015CDD8(void *thread);

Reader *func_00168F20(Reader *self)
{
    func_0013DA78(&self->node);
    func_0015CDD8(self->thread);
    func_0013DA78(&self->files);
    self->lock = 0;
    self->current = 0;
    self->following = 0;
    self->running = 0;
    self->unk_150 = 0;
    return self;
}
