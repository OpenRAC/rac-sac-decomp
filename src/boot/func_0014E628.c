/* func_0014E628 -- 76 bytes.
 *
 * A function of the boot executable at 0x0014E628; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds up the values at offset 0x120 of all entries of the group. Returns 37
 * without a place for the result, otherwise 0.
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
typedef struct Sound {
    char pad_000[0x120];
    int field_120;
} Sound;

int func_0014E628(Group *self, int *total)
{
    Node *node;
    if (!total) return 37;
    node = self->sounds.next;
    *total = 0;
    for (; node != &self->sounds; node = node->next) {
        *total += ((Sound *)node->data)->field_120;
    }
    return 0;
}
