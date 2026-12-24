/* func_0014E530 -- 92 bytes.
 *
 * A function of the boot executable at 0x0014E530; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies the name of the object, or the text at D_00201198 when it has none, to
 * buffer, at most 256 characters. Returns 37 without a buffer, otherwise 0.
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

extern const char D_00201198[];
extern char *func_00153328(char *to, const char *from, int count);

int func_0014E530(Group *self, char *buffer, int size)
{
    if (!buffer) return 37;
    if (size > 256) size = 256;
    if (self->name) {
        func_00153328(buffer, self->name, size);
    } else {
        func_00153328(buffer, D_00201198, size);
    }
    return 0;
}
