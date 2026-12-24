/* func_0014E5D8 -- 76 bytes.
 *
 * A function of the boot executable at 0x0014E5D8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Finds the entry with the given position in the list at offset 0x18 and writes
 * its data to *out. Returns 37 without a place for the result or when there is
 * no such entry.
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

int func_0014E5D8(Group *self, int index, void **out)
{
    Node *node;
    int i = 0;
    if (!out) return 37;
    *out = 0;
    for (node = self->sounds.next; node != &self->sounds; node = node->next) {
        if (i == index) {
            *out = node->data;
            return 0;
        }
        i++;
    }
    return 37;
}
