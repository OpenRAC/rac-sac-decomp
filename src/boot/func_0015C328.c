/* func_0015C328 -- 236 bytes.
 *
 * A function of the boot executable at 0x0015C328; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Allocates an object of 60 bytes, constructs it with func_0014E180, adds it
 * to the front of the list at offset 0x93C of the system between
 * func_0014A258 and func_0014A2C0, copies the name if there is one and
 * stores the object through result. Returns 0, 37 without a place for the
 * result or 43 if memory runs out.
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
    char pad_14[0x10];
    char *name;
    char pad_28[0x14];
} Group;

typedef struct System {
    char pad_000[0x93C];
    Node groups;
} System;

typedef struct Memory {
    int unk_00;
    void *pool;
} Memory;

extern Memory *D_001B7E50;
extern void *D_001B7E8C;
extern char D_002015C0[];
extern void *func_00139130(void *pool, int size, const char *file, int line, int flags);
extern Group *func_0014E180(Group *self);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern char *func_001537C8(const char *text);

static __inline__ void AddAfter(Node *self, Node *head)
{
    self->next = head->next;
    self->prev = head;
    self->next->prev = self;
    self->prev->next = self;
}

int func_0015C328(System *self, const char *name, Group **result)
{
    Group *group;

    if (!result) return 37;
    group = func_00139130(D_001B7E50->pool, sizeof(Group), D_002015C0, 9161, 0);
    if (!group) return 43;
    group = func_0014E180(group);
    if (!group) return 43;
    func_0014A258(D_001B7E8C);
    AddAfter(&group->node, &self->groups);
    group->system = self;
    func_0014A2C0(D_001B7E8C);
    if (name) {
        group->name = func_001537C8(name);
        if (!group->name) return 43;
    } else {
        group->name = 0;
    }
    *result = group;
    return 0;
}
