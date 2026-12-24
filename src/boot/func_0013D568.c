/* func_0013D568 -- 744 bytes.
 *
 * A function of the boot executable at 0x0013D568; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes one group a subgroup of another. The group is taken out of its list
 * and its unit is passed to func_00148A00; the head of the list of subgroups
 * is created when the parent has none yet; the group goes to the end of that
 * list. When the parent has a unit at 0x1C, it is passed with the unit of the
 * group to func_001489E0, or set for a group without a unit by func_0013D460.
 * In this program func_00148A00 and func_001489E0 only return the constant 50.
 * Then the pause and mute settings, the volume and the pitch that depend on
 * the parent are set again for all subgroups and channels. Returns 37 without
 * a group, 43 when the list head cannot be created, or the error code of a
 * step that fails.
 */

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    void *data;
} Node;
typedef struct Channel {
    char pad_00[0x78];
    int flags;
} Channel;
typedef struct Group {
    Node node;
    char pad_0C[0xC];
    void *head;
    void *unk_1C;
    struct Group *parent;
    struct Group *groups;
    Node channels;
    char pad_34[8];
    float volume;
    float realVolume;
    float unk_44;
    float unk_48;
    float unk_4C;
    float unk_50;
    float pitch;
    float realPitch;
    int mute;
    int paused;
    void *methods;
} Group;
typedef struct Globals {
    int unk_00;
    void *pool;
} Globals;
extern Globals *D_001B7E50;
extern char D_00200600[];
extern char D_00200628[];
extern void *func_00139130(void *pool, int size, const char *file, int line, int flags);
extern int func_0013D288(Group *self);
extern int func_0013D460(Group *self, void *unit);
extern void func_0013DA78(Node *node);
extern int func_0013DC88(Group *self);
extern int func_0013DE30(Group *self, int value, int unk);
extern int func_0013DF08(Group *self, int value, int unk);
extern int func_00140E58(Channel *channel, int value);
extern int func_00141B40(Channel *channel, int value);
extern int func_00144028(Channel *channel, float value);
extern int func_00144158(Channel *channel, float *value);
extern int func_001489E0(void *unit, void *input, int arg3, int arg4, int arg5);
extern int func_00148A00(void *unit, int arg2, int arg3);

static __inline__ void Node_AddBefore(Node *self, Node *node)
{
    self->prev = node->prev;
    self->next = node;
    node->prev = self;
    self->prev->next = self;
}

static __inline__ Group *Group_Construct(Group *self)
{
    if (self) {
        func_0013DA78(&self->node);
        self->methods = D_00200628;
        func_0013DA78(&self->channels);
        self->volume = self->realVolume = 1.0f;
        self->pitch = self->realPitch = 1.0f;
        self->unk_44 = self->unk_48 = 0.0f;
        self->unk_4C = self->unk_50 = 1.0f;
    }
    return self;
}

int func_0013D568(Group *self, Group *group)
{
    Node *node, *link;
    int result, paused, mute;
    float pitch;
    if (group == 0) return 37;
    group->node.prev->next = group->node.next;
    group->node.next->prev = group->node.prev;
    group->node.prev = &group->node;
    group->node.next = &group->node;
    group->node.data = 0;
    if (group->head) func_00148A00(group->head, 0, 1);
    if (self->groups == 0) {
        self->groups = Group_Construct(func_00139130(D_001B7E50->pool, sizeof(Group), D_00200600, 1183, 0));
        if (self->groups == 0) return 43;
    }
    Node_AddBefore(&group->node, &self->groups->node);
    if (self->unk_1C) {
        if (group->head) {
            result = func_001489E0(self->unk_1C, group->head, 0, 0, 0);
            if (result != 0) return result;
        } else {
            result = func_0013D460(group, self->unk_1C);
            if (result != 0) return result;
        }
    }
    group->parent = self;
    paused = self->paused;
    if (group->groups) {
        for (node = group->groups->node.next; node != &group->groups->node; node = node->next) {
            func_0013DE30((Group *)node, paused, 0);
        }
    }
    for (node = group->channels.next; node != &group->channels; node = node->next) {
        Channel *channel = node->data;
        int set = 0;
        if (channel->flags & 1) set = 1;
        func_00140E58(channel, set);
    }
    mute = self->mute;
    if (group->groups) {
        for (node = group->groups->node.next; node != &group->groups->node; node = node->next) {
            func_0013DF08((Group *)node, mute, 0);
        }
    }
    for (node = group->channels.next; node != &group->channels; node = node->next) {
        Channel *channel = node->data;
        func_00141B40(channel, channel->flags & 2 ? 1 : 0);
    }
    result = func_0013D288(group);
    if (result != 0) return result;
    pitch = group->pitch;
    group->realPitch = group->parent ? group->parent->realPitch * pitch : pitch;
    if (group->groups) {
        for (node = group->groups->node.next; node != &group->groups->node; node = node->next) {
            func_0013DC88((Group *)node);
        }
    }
    for (link = group->channels.next; link != &group->channels; link = link->next) {
        Channel *channel = link->data;
        float current;
        func_00144158(channel, &current);
        func_00144028(channel, current);
    }
    return 0;
}
