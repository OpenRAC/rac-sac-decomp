/* func_0014E048 -- 272 bytes.
 *
 * A function of the boot executable at 0x0014E048; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets field_2C of the group to a mode below 3; a larger mode returns 37.
 * When the mode changes from 1 to another value, it first walks the list
 * of the owner at offset 0x4E0: for each entry whose object has a nonzero
 * field_34 it asks func_00145068 for a pointer and counts the entries of
 * the group's own list that hold it. Each match counted beyond field_28
 * calls func_0015AB28 with the owner and the pointer. Returns 0.
 */

typedef struct Object {
    char pad_00[0x34];
    int field_34; /* 0x34 */
} Object;

typedef struct Node {
    struct Node *next; /* 0x00 */
    struct Node *prev; /* 0x04 */
    void *data;        /* 0x08 */
} Node;

typedef struct Owner {
    char pad_000[0x4E0];
    Node list; /* 0x4E0 */
} Owner;

typedef struct Group {
    char pad_00[0x10];
    Owner *owner;          /* 0x10 */
    char pad_14[0x4];
    Node list;             /* 0x18 */
    char pad_24[0x4];
    int field_28;          /* 0x28 */
    unsigned int field_2C; /* 0x2C */
} Group;

extern int func_00145068(Object *object, void **result);
extern int func_0015AB28(Owner *owner, void *data);

int func_0014E048(Group *self, unsigned int mode)
{
    Node *node;
    Node *next;
    Node *entry;
    Object *object;
    void *data;
    void *item;
    int count;

    if (mode >= 3) {
        return 37;
    }
    if (self->field_2C == 1 && mode != 1) {
        count = 0;
        for (node = self->owner->list.next; node != &self->owner->list; node = next) {
            object = node->data;
            next = node->next;
            if (object->field_34 != 0) {
                data = 0;
                func_00145068(object, &data);
                for (entry = self->list.next; entry != &self->list; entry = entry->next) {
                    item = entry->data;
                    if (data == item) {
                        count++;
                        if (count > self->field_28) {
                            func_0015AB28(self->owner, data);
                        }
                    }
                }
            }
        }
    }
    self->field_2C = mode;
    return 0;
}
