/* func_0013D050 -- 568 bytes.
 *
 * A function of the boot executable at 0x0013D050; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases a group. With the second argument set, all its subgroups are
 * released first. Its channels go to the master group of the system, its two
 * units and its name are released, the subgroups that are left go to the
 * group that func_0015C5A8 delivers, and the group is taken out of its list
 * and freed. The unit at 0x18 is tested again after the one at 0x1C has been
 * released.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, int arg);
} Method;
typedef struct Unit {
    char pad_00[0x18];
    Method *methods;
} Unit;
struct Group;
typedef struct Reverb {
    char pad_00[0x40];
    struct Group *group;
} Reverb;
typedef struct System {
    char pad_000[0x4F0];
    Reverb *unk_4F0;
    char pad_4F4[0x3CC];
    struct Group *master;
} System;
typedef struct Group {
    Node node;
    char pad_0C[4];
    System *system;
    char pad_14[4];
    Unit *head;
    Unit *unk_1C;
    struct Group *parent;
    struct Group *groups;
    Node channels;
    char pad_34[4];
    char *name;
} Group;
typedef struct Globals {
    int unk_00;
    void *pool;
} Globals;
extern Globals *D_001B7E50;
extern char D_00200600[];
extern void func_00138FD8(void *pool, void *memory, const char *file, int line, unsigned int flags);
extern int func_0013D568(Group *self, Group *group);
extern int func_00144E08(void *channel, Group *group);
extern int func_0015C5A8(System *system, Group **group);

static __inline__ int Unit_Release(Unit *unit, int arg)
{
    Method *method = &unit->methods[6];
    return method->call((char *)unit + method->delta, arg);
}

int func_0013D050(Group *self, int releaseGroups)
{
    Node *node;
    if (self->groups && releaseGroups) {
        node = self->groups->node.next;
        while (node != &self->groups->node) {
            Group *group = (Group *)node;
            node = node->next;
            func_0013D050(group, 1);
        }
    }
    if (self->system->master && self != self->system->master) {
        while (self->channels.next != &self->channels) {
            func_00144E08(self->channels.next->data, self->system->master);
        }
    }
    if (self->head && self->unk_1C && self->unk_1C != self->head) {
        Unit_Release(self->unk_1C, 0);
        self->unk_1C = 0;
        if (self->head) {
            Unit_Release(self->head, 1);
            self->head = 0;
        }
    } else {
        if (self->head) {
            Unit_Release(self->head, 0);
            self->head = 0;
        }
        self->unk_1C = 0;
    }
    if (self->name) func_00138FD8(D_001B7E50->pool, self->name, D_00200600, 152, 0);
    node = (Node *)self->groups;
    if (node) {
        Group *master;
        node = node->next;
        func_0015C5A8(self->system, &master);
        if (master && self != master) {
            while (node != &self->groups->node) {
                Group *group = (Group *)node;
                node = node->next;
                func_0013D568(master, group);
            }
        }
        func_00138FD8(D_001B7E50->pool, self->groups, D_00200600, 177, 0);
    }
    if (self == self->system->unk_4F0->group) self->system->unk_4F0->group = 0;
    self->node.prev->next = self->node.next;
    self->node.next->prev = self->node.prev;
    self->node.prev = &self->node;
    self->node.next = &self->node;
    self->node.data = 0;
    func_00138FD8(D_001B7E50->pool, self, D_00200600, 187, 0);
    return 0;
}
