/* func_0015C1E8 -- 320 bytes.
 *
 * A function of the boot executable at 0x0015C1E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates and sets up a group object of 104 bytes, adds it to the front of
 * the list at offset 0x8C4 of the system, copies the name if copyName is set
 * and stores the group through result. A group for which func_00153490 gives
 * 0 when comparing the text at D_00201750 with its name is also stored in the
 * output object. Returns 0, 37 without a place for the result or 43 if memory
 * runs out. The pointer is tested for null again after the setup.
 * The fourth argument is not used.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;

typedef struct Group {
    Node node;
    int unk_0C;
    struct System *system;
    char pad_14[0x14];
    Node field_28;
    int unk_34;
    char *name;
    float field_3C;
    float field_40;
    int field_44;
    int field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    char pad_5C[8];
    void *table;
} Group;

typedef struct Output {
    char pad_00[0x40];
    Group *group;
} Output;

typedef struct System {
    char pad_000[0x4F0];
    Output *output;
    char pad_4F4[0x3D0];
    Node groups;
} System;

typedef struct Memory {
    int unk_00;
    void *pool;
} Memory;

extern Memory *D_001B7E50;
extern char D_002015C0[];
extern char D_00201750[];
extern char D_00200628[];
extern void *func_00139130(void *pool, int size, const char *file, int line, int flags);
extern void func_0013DA78(Node *self);
extern char *func_001537C8(const char *text);
extern int func_00153490(const char *a, const char *b);

static __inline__ void Construct(Group *self)
{
    func_0013DA78(&self->node);
    self->table = D_00200628;
    func_0013DA78(&self->field_28);
    self->field_48 = 0;
    self->field_40 = 1.0f;
    self->field_3C = 1.0f;
    self->field_58 = 1.0f;
    self->field_54 = 1.0f;
    self->field_44 = 0;
    self->field_50 = 1.0f;
    self->field_4C = 1.0f;
}

static __inline__ Group *New(Group *self)
{
    if (self) Construct(self);
    return self;
}

static __inline__ void AddAfter(Node *self, Node *head)
{
    self->next = head->next;
    self->prev = head;
    self->next->prev = self;
    self->prev->next = self;
}

int func_0015C1E8(System *self, const char *name, Group **result, int unused, int copyName)
{
    Group *group;

    if (!result) return 37;
    group = func_00139130(D_001B7E50->pool, sizeof(Group), D_002015C0, 9010, 0);
    group = New(group);
    if (!group) return 43;
    AddAfter(&group->node, &self->groups);
    group->system = self;
    if (name && copyName) {
        group->name = func_001537C8(name);
        if (!group->name) return 43;
    } else {
        group->name = 0;
    }
    if (name && func_00153490(D_00201750, name) == 0) {
        self->output->group = group;
    }
    *result = group;
    return 0;
}
