/* func_00145588 -- 28 bytes.
 *
 * A function of the boot executable at 0x00145588; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes a list node that is linked to itself, has no data and has all bits
 * of its last word set.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
    unsigned int unk_0C;
} Node;

void func_00145588(Node *self)
{
    self->data = 0;
    self->next = self;
    self->prev = self;
    self->unk_0C = 0xFFFFFFFF;
}
