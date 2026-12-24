/* func_00168F70 -- 160 bytes.
 *
 * A function of the boot executable at 0x00168F70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Starts a reader thread: keeps its two parameters, creates its lock and its thread
 * and puts the object in the list at 0x28 of the global system object. Returns
 * an error code.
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

typedef struct System {
    char pad_00[0x28];
    Node readers;                 /* 0x28 */
} System;

extern System *D_001B7E50;
extern const char D_00201E38[];
extern int func_0014A108(void **lock, int arg1);
extern int func_00168E58(void *self);
extern int func_0015CE10(void *thread, const char *name, int (*function)(void *), void *data, int arg4,
                         int arg5, int stackSize, int arg7, int arg8);

/* Puts a node in a list, after its head. */
static __inline__ void InsertAfter(Node *list, Node *node)
{
    Node *next = list->next;

    node->prev = list;
    node->next = next;
    node->next->prev = node;
    node->prev->next = node;
}

int func_00168F70(Reader *self, int arg1, int arg2)
{
    int result;

    self->unk_150 = arg1;
    self->unk_154 = arg2;
    result = func_0014A108(&self->lock, 0);
    if (result != 0) {
        return result;
    }
    result = func_0015CE10(self->thread, D_00201E38, func_00168E58, self, 1, 0, 0x2000, 1, 0);
    if (result != 0) {
        return result;
    }
    self->running = 1;
    InsertAfter(&D_001B7E50->readers, &self->node);
    return 0;
}
