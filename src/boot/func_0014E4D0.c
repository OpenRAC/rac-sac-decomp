/* func_0014E4D0 -- 96 bytes.
 *
 * A function of the boot executable at 0x0014E4D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0015AB28 with the system for every entry of the group.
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

extern int func_0015AB28(System *system, void *sound);

int func_0014E4D0(Group *self)
{
    Node *node;
    for (node = self->sounds.next; node != &self->sounds; node = node->next) {
        func_0015AB28(self->system, node->data);
    }
    return 0;
}
