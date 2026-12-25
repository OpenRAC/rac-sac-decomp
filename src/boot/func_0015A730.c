/* func_0015A730 -- 300 bytes.
 *
 * A function of the boot executable at 0x0015A730; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Creates a channel group with an optional name, puts it into the list of the
 * system and stores it through the last argument. A group whose name equals the
 * string at 0x00201750 is also kept by the output. Returns 37 without a place
 * for the result, 43 without memory, otherwise 0. The new group is tested a
 * second time after its construction, and the name again after it is copied.
 */

typedef struct Node Node;
struct Node {
    Node *next;
    Node *prev;
    void *data;
    unsigned int priority;
};
typedef struct Globals {
    int unk_00;
    void *pool;                     /* 0x04 */
} Globals;
typedef struct System System;
typedef struct Group {
    Node node;                      /* 0x00 */
    System *system;                 /* 0x10 */
    char pad_14[0x14];
    Node channels;                  /* 0x28 */
    char *name;                     /* 0x38 */
    float unk_3C;                   /* 0x3C */
    float unk_40;                   /* 0x40 */
    int unk_44;                     /* 0x44 */
    int unk_48;                     /* 0x48 */
    float unk_4C;                   /* 0x4C */
    float unk_50;                   /* 0x50 */
    float unk_54;                   /* 0x54 */
    float unk_58;                   /* 0x58 */
    char pad_5C[8];
    const void *methods;            /* 0x64 */
} Group;                            /* 0x68 */
typedef struct Output {
    char pad_00[0x40];
    Group *group;                   /* 0x40 */
} Output;
struct System {
    char pad_000[0x4F0];
    Output *output;                 /* 0x4F0 */
    char pad_4F4[0x3D0];
    Node groups;                    /* 0x8C4 */
};

extern Globals *D_001B7E50;
extern const char D_002015C0[];
extern const char D_00201750[];
extern const char D_00200628[];
extern void *func_00139130(void *pool, int size, const char *file, int line, unsigned int type);
extern void func_0013DA78(Node *node);
extern char *func_001537C8(const char *text);
extern int func_00153490(const char *a, const char *b);

static __inline__ Group *ConstructGroup(Group *group)
{
    func_0013DA78(&group->node);
    group->methods = D_00200628;
    func_0013DA78(&group->channels);
    group->unk_48 = 0;
    group->unk_40 = 1.0f;
    group->unk_3C = 1.0f;
    group->unk_58 = 1.0f;
    group->unk_54 = 1.0f;
    group->unk_44 = 0;
    group->unk_50 = 1.0f;
    group->unk_4C = 1.0f;
    return group;
}

static __inline__ void AddAfter(Node *node, Node *head)
{
    node->next = head->next;
    node->prev = head;
    node->next->prev = node;
    node->prev->next = node;
}

int func_0015A730(System *self, const char *name, Group **out)
{
    Group *memory;
    Group *group;

    if (!out) return 37;
    memory = func_00139130(D_001B7E50->pool, sizeof(Group), D_002015C0, 9010, 0);
    group = memory;
    if (memory) group = ConstructGroup(memory);
    if (!group) return 43;
    AddAfter(&group->node, &self->groups);
    group->system = self;
    if (name) {
        group->name = func_001537C8(name);
        if (!group->name) return 43;
    } else {
        group->name = 0;
    }
    if (name && !func_00153490(D_00201750, name)) self->output->group = group;
    *out = group;
    return 0;
}
