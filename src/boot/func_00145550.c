/* func_00145550 -- 56 bytes.
 *
 * A function of the boot executable at 0x00145550; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds 448 to entry 5 of a table of memory use with func_001494C8 and returns
 * 0. The function behind it makes a list node that is linked to itself and
 * has no data.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;

extern void func_001494C8(void *usage, int kind, int size);

int func_00145550(void *self, void *usage)
{
    func_001494C8(usage, 5, 448);
    return 0;
}

void func_00145578(Node *self)
{
    self->next = self;
    self->prev = self;
    self->data = 0;
}
