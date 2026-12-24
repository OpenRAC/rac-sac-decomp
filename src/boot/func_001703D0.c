/* func_001703D0 -- 208 bytes.
 *
 * A function of the boot executable at 0x001703D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the memory used by a stream to a table: 40 bytes of its own, the
 * attached sound through virtual function 2, the 200 bytes of the object at
 * 0x144, then what func_00151E08 counts. A sound or object that is also the
 * parent's is left out. Returns the first error or 0. The span also holds a
 * small function that empties a list node.
 */

typedef struct {
    short delta;
    short index;
    int (*func)(void *self, int *usage);
} VirtualEntry;

typedef struct Stream {
    char pad_000[0x90];
    struct Stream *parent; /* 0x090 */
    char pad_094[0x9C];
    VirtualEntry *vtable;  /* 0x130 */
    char pad_134[0x10];
    void *attached;        /* 0x144 */
    struct Stream *sound;  /* 0x148 */
} Stream;

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;

extern void func_001494C8(int *usage, int kind, int size);
extern int func_00151E08(Stream *self, int *usage);

int func_001703D0(Stream *self, int *usage)
{
    int result;

    func_001494C8(usage, 9, 40);
    if (self->sound && (!self->parent || self->parent->sound != self->sound)) {
        result = self->sound->vtable[2].func((char *)self->sound + self->sound->vtable[2].delta,
                                             usage);
        if (result) {
            return result;
        }
    }
    if (self->attached && (!self->parent || self->parent->attached != self->attached)) {
        func_001494C8(usage, 9, 200);
    }
    return func_00151E08(self, usage);
}

void func_00170490(Node *node)
{
    node->next = node;
    node->prev = node;
    node->data = 0;
}
