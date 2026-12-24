/* func_0014E820 -- 120 bytes.
 *
 * A function of the boot executable at 0x0014E820; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes the number 60 and, when the object has a name, the size of the name with
 * its end mark to func_001494C8. A second function follows, which makes a list
 * node an empty list of its own.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct System System;
typedef struct Group {
    Node node;
    int unk_0C;
    System *system;
    void *field_14;
    Node sounds;
    char *name;
    int field_28;
    int field_2C;
    int unk_30;
    float field_34;
    float field_38;
} Group;

extern int func_001532B0(const char *text);
extern void func_001494C8(int *table, int kind, int size);

int func_0014E820(Group *self, int *table)
{
    func_001494C8(table, 11, 60);
    if (self->name) func_001494C8(table, 1, func_001532B0(self->name) + 1);
    return 0;
}

void func_0014E888(Node *self)
{
    self->next = self;
    self->prev = self;
    self->data = 0;
}
