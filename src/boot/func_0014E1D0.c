/* func_0014E1D0 -- 136 bytes.
 *
 * A function of the boot executable at 0x0014E1D0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Releases a group with func_0014E258 and returns its result. The group that the
 * system holds at offset 0x92C cannot be released, which gives 36. When the
 * system has such a group, virtual method 32 of the first entry of this group is
 * called with it until the list of this group is empty.
 */

typedef struct Group Group;
typedef struct Method {
    short delta;
    short index;
    int (*call)(void *self, Group *group);
} Method;
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Sound {
    char pad_000[0x130];
    Method *methods;
} Sound;
typedef struct System {
    char pad_000[0x92C];
    Group *mainGroup;
} System;
struct Group {
    Node node;
    int unk_0C;
    System *system;
    void *field_14;
    Node sounds;
};
extern int func_0014E258(Group *self);

int func_0014E1D0(Group *self)
{
    if (self == self->system->mainGroup) return 36;
    if (self->system->mainGroup) {
        while (self->sounds.next != &self->sounds) {
            Sound *sound = self->sounds.next->data;
            sound->methods[32].call((char *)sound + sound->methods[32].delta, self->system->mainGroup);
        }
    }
    return func_0014E258(self);
}
