/* func_0014E180 -- 76 bytes.
 *
 * A function of the boot executable at 0x0014E180; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Constructs the object: prepares the list nodes at offsets 0x00 and 0x18 with
 * func_0013DA78, sets the first values and returns the object.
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

extern void func_0013DA78(Node *node);

Group *func_0014E180(Group *self)
{
    func_0013DA78(&self->node);
    func_0013DA78(&self->sounds);
    self->name = 0;
    self->field_28 = -1;
    self->field_34 = 0.0f;
    self->field_38 = 1.0f;
    return self;
}
