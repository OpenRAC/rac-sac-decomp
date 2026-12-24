/* func_00168E78 -- 168 bytes.
 *
 * A function of the boot executable at 0x00168E78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Goes through the file objects of a reader thread and reads for each one that has
 * the flag bit 0x80, with the lock of the list released meanwhile. Returns 0.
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

typedef struct File {
    Node node;                    /* 0x000 */
    char pad_00C[0x178];
    unsigned int flags;           /* 0x184 */
} File;

extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_00167BF0(File *file, int wait);

int func_00168E78(Reader *self)
{
    if (self->running) {
        func_0014A258(self->lock);
        for (self->current = self->files.next; self->current != &self->files; self->current = self->following) {
            File *file = (File *)self->current;

            self->following = file->node.next;
            if (file->flags & 0x80) {
                func_0014A2C0(self->lock);
                func_00167BF0(file, 0);
                func_0014A258(self->lock);
            }
        }
        func_0014A2C0(self->lock);
    }
    return 0;
}
