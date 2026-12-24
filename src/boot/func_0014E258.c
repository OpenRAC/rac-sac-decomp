/* func_0014E258 -- 156 bytes.
 *
 * A function of the boot executable at 0x0014E258; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Frees the name of the object, takes the object out of the list it is in and
 * frees the object itself. The numbers 129 and 134 are passed to the free
 * routine together with the text at D_00201178.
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
typedef struct Globals {
    int unk_00;
    void *pool;
} Globals;
extern Globals *D_001B7E50;
extern const char D_00201178[];
extern void func_00138FD8(void *pool, void *memory, const char *file, int line, unsigned int type);

static __inline__ void RemoveNode(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

int func_0014E258(Group *self)
{
    if (self->name) func_00138FD8(D_001B7E50->pool, self->name, D_00201178, 129, 0);
    RemoveNode(&self->node);
    func_00138FD8(D_001B7E50->pool, self, D_00201178, 134, 0);
    return 0;
}
