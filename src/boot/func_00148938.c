/* func_00148938 -- 100 bytes.
 *
 * A function of the boot executable at 0x00148938; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores a value at offset 0x100 of the object and, recursively, of every
 * object reached from the circular list at offset 0x2C. Returns 0.
 */

typedef struct Object Object;
typedef struct Entry {
    char pad_00[0x3C];
    Object *object;
} Entry;
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    Entry *entry;
} Node;
struct Object {
    char pad_00[0x2C];
    Node list;     /* 0x2C */
    char pad_38[0xC8];
    int field_100; /* 0x100 */
};

int func_00148938(Object *self, int value)
{
    Node *node;
    self->field_100 = value;
    for (node = self->list.next; node != &self->list; node = node->next)
        func_00148938(node->entry->object, value);
    return 0;
}
