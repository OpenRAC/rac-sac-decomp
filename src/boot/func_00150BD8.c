/* func_00150BD8 -- 308 bytes.
 *
 * A function of the boot executable at 0x00150BD8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Moves the object into a group, or into the default group of the system when
 * none is given; a second object that belongs to it follows. The object's link
 * goes to the end of the group's list and the group to the front of the
 * system's list of groups, both under a lock. Returns 0.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;

typedef struct Group {
    Node node;             /* 0x00 */
    char pad_0C[0xC];
    Node sounds;           /* 0x18 */
} Group;

typedef struct System {
    char pad_000[0x92C];
    Group *defaultGroup;   /* 0x92C */
    Node groups;           /* 0x930 */
} System;

typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self);
} Method;

typedef struct Sound {
    char pad_000[0xF4];
    System *system;        /* 0x0F4 */
    char pad_0F8[0x18];
    Group *group;          /* 0x110 */
    Node groupNode;        /* 0x114 */
    char pad_120[0x10];
    Method *methods;       /* 0x130 */
    char pad_134[0x14];
    struct Sound *sample;  /* 0x148 */
} Sound;

extern void *D_001B7E8C;

extern int func_0014A258(void *section);
extern int func_0014A2C0(void *section);

static __inline__ int IsStream(Sound *self)
{
    Method *method = &self->methods[3];
    return method->call((char *)self + method->delta);
}

static __inline__ void Remove(Node *node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
    node->data = 0;
}

static __inline__ void AddBefore(Node *node, Node *place)
{
    node->prev = place->prev;
    node->next = place;
    place->prev = node;
    node->prev->next = node;
}

static __inline__ void SetData(Node *node, void *data)
{
    node->data = data;
}

static __inline__ void AddAfter(Node *node, Node *place)
{
    node->next = place->next;
    node->prev = place;
    node->next->prev = node;
    node->prev->next = node;
}

int func_00150BD8(Sound *self, Group *group)
{
    Sound *other = 0;

    if (IsStream(self)) other = self->sample;
    self->group = group;
    if (other) other->group = group;
    if (!self->group) {
        self->group = self->system->defaultGroup;
        if (other) other->group = self->system->defaultGroup;
    }

    func_0014A258(D_001B7E8C);
    Remove(&self->groupNode);
    AddBefore(&self->groupNode, &self->group->sounds);
    SetData(&self->groupNode, self);
    Remove(&self->group->node);
    AddAfter(&self->group->node, &self->system->groups);
    func_0014A2C0(D_001B7E8C);
    return 0;
}
